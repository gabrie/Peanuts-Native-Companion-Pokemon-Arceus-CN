// SPDX-FileCopyrightText: Copyright 2026 igawa6
// SPDX-License-Identifier: GPL-3.0-or-later
#include "pla_font.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "third_party/stb_truetype.h"

namespace pla {
namespace {
uint32_t Be32(const uint8_t *p) {
    return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}
std::shared_ptr<const std::vector<uint8_t>> g_sys_org, g_sys_ext;
struct FaceInfo { stbtt_fontinfo info{}; bool ok = false; float sx = 0, sy = 0; };
bool InitFace(std::span<const uint8_t> bytes, unsigned cap, FaceInfo &f) {
    if (bytes.empty() || !stbtt_InitFont(&f.info, bytes.data(), 0)) return false;
    int x0,y0,x1,y1;
    if (!stbtt_GetCodepointBox(&f.info,'H',&x0,&y0,&x1,&y1) || y1<=y0) return false;
    float lo=0, hi=float(cap+2)/(y1-y0);
    for (int n=0;n<32;++n){ float mid=(lo+hi)/2; int bx0,by0,bx1,by1;
        stbtt_GetCodepointBitmapBox(&f.info,'H',mid*1.22f,mid,&bx0,&by0,&bx1,&by1);
        if (by1-by0<=int(cap)) lo=mid; else hi=mid; }
    f.sy=lo; f.sx=lo*1.22f; f.ok=true; return true;
}
// Rasterise one codepoint from sysfont (zh) first, then the game face.
bool Raster(const Font &font, unsigned cp, EdenDsmodFontGlyph &g, std::vector<uint8_t> &pix) {
    const std::shared_ptr<const std::vector<uint8_t>> faces[3] = {g_sys_org, g_sys_ext, font.game_face};
    for (auto &face : faces) {
        if (!face || face->empty()) continue;
        FaceInfo f; if (!InitFace(*face, font.cap, f)) continue;
        if (!stbtt_FindGlyphIndex(&f.info, int(cp))) continue;
        int w,h,bx,by,advance,lsb;
        auto *bitmap = stbtt_GetCodepointBitmap(&f.info, f.sx, f.sy, int(cp), &w,&h,&bx,&by);
        stbtt_GetCodepointHMetrics(&f.info, int(cp), &advance, &lsb);
        g = {0,0,uint16_t(std::max(w,0)),uint16_t(std::max(h,0)),int16_t(bx),int16_t(-by),
             uint16_t(std::lround(advance*f.sx))};
        pix.assign(size_t(std::max(w,0))*std::max(h,0), 0);
        if (bitmap && w>0 && h>0) std::memcpy(pix.data(), bitmap, pix.size());
        stbtt_FreeBitmap(bitmap, nullptr);
        return g.advance != 0;
    }
    return false;
}
const EdenDsmodFontGlyph *Lookup(const Font &font, unsigned cp) {
    if (cp >= 32 && cp - 32 < font.glyphs.size() && font.glyphs[cp-32].advance)
        return &font.glyphs[cp-32];
    auto it = font.extra.find(cp);
    if (it != font.extra.end()) return it->second.advance ? &it->second : nullptr;
    EdenDsmodFontGlyph g{}; std::vector<uint8_t> pix;
    if (!Raster(font, cp, g, pix)) { font.extra[cp] = {}; return nullptr; }
    font.extra_pixels[cp] = std::move(pix);
    return &font.extra.emplace(cp, g).first->second;
}
} // namespace
void SetSysfontBytes(std::vector<uint8_t> org, std::vector<uint8_t> ext) {
    if (!org.empty()) g_sys_org = std::make_shared<const std::vector<uint8_t>>(std::move(org));
    if (!ext.empty()) g_sys_ext = std::make_shared<const std::vector<uint8_t>>(std::move(ext));
}
int Advance(const Font &font, unsigned cp) {
    if (cp == 32) return font.glyphs.empty() ? int(font.cap/2) : font.glyphs[0].advance;
    const auto *g = Lookup(font, cp);
    return g ? g->advance : 0;
}
bool Covers(const Font &font, unsigned cp) { return cp==32 || Lookup(font,cp) != nullptr; }
bool BuildFont(std::span<const uint8_t> file, Font &out, unsigned cap) {
    // Same BFOTF container as Sword; only the player's bytes are ever decoded.
    constexpr uint32_t Key = 0x49621806;
    if (file.size() < 8 || file.size() > 16u << 20 || (Be32(file.data()) ^ Key) != 0x7F9A0218)
        return false;
    const uint32_t size = Be32(file.data() + 4) ^ Key;
    if (size < 12 || size > file.size() - 8 || size % 4)
        return false;
    std::vector<uint8_t> bytes(size);
    for (size_t i = 0; i < size; i += 4) {
        const uint32_t w = Be32(file.data() + 8 + i) ^ Key;
        for (int j = 0; j < 4; ++j)
            bytes[i + j] = static_cast<uint8_t>(w >> (24 - j * 8));
    }
    if (std::memcmp(bytes.data(), "OTTO", 4) != 0)
        return false;
    // Bound every SFNT table before passing trusted game font data to the
    // existing rasterizer.
    const unsigned tables = unsigned(bytes[4]) << 8 | bytes[5];
    if (!tables || 12 + tables * 16 > size)
        return false;
    for (unsigned i = 0; i < tables; ++i) {
        const auto *t = bytes.data() + 12 + i * 16;
        const uint32_t offset = Be32(t + 8), length = Be32(t + 12);
        if (offset > size || length > size - offset)
            return false;
    }
    stbtt_fontinfo info{};
    if (!stbtt_InitFont(&info, bytes.data(), 0))
        return false;
    int x0, y0, x1, y1;
    if (!stbtt_GetCodepointBox(&info, 'H', &x0, &y0, &x1, &y1) || y1 <= y0)
        return false;
    // Quantise against raster coverage, not outline units (H crosses two pixel
    // rows).
    float lo = 0, hi = float(cap + 2) / (y1 - y0);
    for (int n = 0; n < 32; ++n) {
        const float mid = (lo + hi) / 2;
        int bx0, by0, bx1, by1;
        stbtt_GetCodepointBitmapBox(&info, 'H', mid * 1.22f, mid, &bx0, &by0, &bx1, &by1);
        if (by1 - by0 <= int(cap))
            lo = mid;
        else
            hi = mid;
    }
    const float sy = lo, sx = sy * 1.22f;
    Font result;
    result.rgba.assign(1024 * 1024 * 4, 0);
    int px = 2, py = 2, row = 0;
    for (int cp = 32; cp <= 0x203a; ++cp) {
        // Dense ABI metrics, packed pixels only for Latin + typographic
        // punctuation.
        if (!((cp <= 255) || cp == 0x152 || cp == 0x153 || cp == 0x178 ||
              (cp >= 0x2000 && cp <= 0x203a))) {
            result.glyphs.push_back({});
            continue;
        }
        if (!stbtt_FindGlyphIndex(&info, cp)) {
            result.glyphs.push_back({});
            continue;
        }
        int w, h, bx, by, advance, lsb;
        auto *bitmap = stbtt_GetCodepointBitmap(&info, sx, sy, cp, &w, &h, &bx, &by);
        if (w < 0 || h < 0 || w > 1020 || h > 1020 || (w && h && !bitmap)) {
            stbtt_FreeBitmap(bitmap, nullptr);
            return false;
        }
        if (px + w + 2 > 1024) {
            px = 2;
            py += row + 2;
            row = 0;
        }
        if (py + h + 2 > 1024) {
            stbtt_FreeBitmap(bitmap, nullptr);
            return false;
        }
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                auto *p = result.rgba.data() + ((py + y) * 1024 + px + x) * 4;
                p[0] = p[1] = p[2] = 255;
                p[3] = bitmap[y * w + x];
            }
        stbtt_FreeBitmap(bitmap, nullptr);
        stbtt_GetCodepointHMetrics(&info, cp, &advance, &lsb);
        result.glyphs.push_back({uint16_t(px), uint16_t(py), uint16_t(w), uint16_t(h), int16_t(bx),
                                 int16_t(-by), uint16_t(std::lround(advance * sx))});
        px += w + 2;
        row = std::max(row, h);
    }
    result.cap = cap; result.scale_x = sx; result.scale_y = sy;
    result.game_face = std::make_shared<const std::vector<uint8_t>>(bytes);
    // Pack manifest Chinese glyphs into the host atlas and extend the dense
    // glyph table to cover them (host text: version page, area button).
    static const char kManifest[] =
        "支持的游戏版本请将游戏更新至其他版本下本插件不会启用地区自动祝庆村手动选择"
        "地图宝可梦图鉴包包任务设置战斗暂不可用队伍没有道具：／～";
    std::vector<unsigned> cps;
    for (size_t i=0;kManifest[i];) { unsigned cp=uint8_t(kManifest[i++]);
        if (cp>=0xc0){ unsigned n=cp<0xe0?1:cp<0xf0?2:3; cp&=(1u<<(6-n))-1;
            while(n--) cp=(cp<<6)|(uint8_t(kManifest[i++])&63); }
        cps.push_back(cp); }
    unsigned maxcp = 0; for (auto cp: cps) maxcp = std::max(maxcp, cp);
    if (maxcp >= 32 && result.glyphs.size() < maxcp - 32 + 1)
        result.glyphs.resize(maxcp - 32 + 1);
    for (auto cp : cps) {
        if (cp < 32 || result.glyphs[cp-32].advance) continue;
        EdenDsmodFontGlyph g{}; std::vector<uint8_t> pix;
        Font probe; probe.cap = cap; probe.game_face = result.game_face;
        if (!Raster(probe, cp, g, pix) || !g.w || !g.h) continue;
        if (px + g.w + 2 > 1024) { px = 2; py += row + 2; row = 0; }
        if (py + g.h + 2 > 1024) break;
        for (int y=0;y<g.h;++y) for (int x=0;x<g.w;++x) {
            auto *q = result.rgba.data() + ((py+y)*1024 + px + x)*4;
            q[0]=q[1]=q[2]=255; q[3]=pix[size_t(y)*g.w+x]; }
        g.x = uint16_t(px); g.y = uint16_t(py);
        result.glyphs[cp-32] = g;
        px += g.w + 2; row = std::max(row, int(g.h));
    }
    out = std::move(result);
    return true;
}
acnh::Image TextImage(const Font &font, std::string_view text, unsigned cap, int w, int h,
                      bool left) {
    acnh::Image out(w, h);
    std::vector<unsigned> cps;
    for (size_t i = 0; i < text.size();) {
        unsigned cp = uint8_t(text[i++]);
        if (cp >= 0xc0) {
            unsigned n = cp < 0xe0 ? 1 : cp < 0xf0 ? 2 : 3;
            cp &= (1u << (6 - n)) - 1;
            if (n > text.size() - i)
                break;
            while (n--)
                cp = (cp << 6) | (uint8_t(text[i++]) & 63);
        }
        cps.push_back(cp);
    }
    int width = 0;
    for (auto cp : cps) width += Advance(font, cp);
    int pen = left ? 16 : (w - width) / 2;
    const int baseline = (h - int(cap)) / 2 + cap;
    for (auto cp : cps) {
        if (cp < 32) continue;
        if (cp == 32) { pen += Advance(font, cp); continue; }
        const auto *gp = Lookup(font, cp);
        if (!gp) continue;
        const auto &g = *gp;
        const bool in_atlas = cp >= 32 && cp - 32 < font.glyphs.size() &&
                              font.glyphs[cp-32].advance && &g == &font.glyphs[cp-32];
        const auto &pix = font.extra_pixels[cp];
        for (int y = 0; y < g.h; ++y)
            for (int x = 0; x < g.w; ++x) {
                const int dx = pen + g.bearing_x + x, dy = baseline - g.bearing_y + y;
                if (dx < 0 || dx >= w || dy < 0 || dy >= h) continue;
                auto *p = out.At(dx, dy);
                p[0] = 51; p[1] = 77; p[2] = 103;
                const unsigned a = in_atlas
                    ? font.rgba[((g.y + y) * 1024 + g.x + x) * 4 + 3]
                    : (size_t(y)*g.w+x < pix.size() ? pix[size_t(y)*g.w+x] : 0);
                p[3] = std::max(p[3], uint8_t(a));
            }
        pen += g.advance;
    }
    return out;
}
} // namespace pla
