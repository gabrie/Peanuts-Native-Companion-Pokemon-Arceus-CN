// SPDX-FileCopyrightText: Copyright 2026 igawa6
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "acnh_types.h"
#include "core/mods/dsmod_module_extensions.h"
#include <memory>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>
namespace pla {
struct Font {
    std::vector<uint8_t> rgba;
    std::vector<EdenDsmodFontGlyph> glyphs;
    // CN: on-demand CJK glyphs rasterised from the system zh font / game face.
    unsigned cap = 23;
    float scale_x = 0, scale_y = 0;
    std::shared_ptr<const std::vector<uint8_t>> game_face;
    mutable std::unordered_map<unsigned, EdenDsmodFontGlyph> extra;
    mutable std::unordered_map<unsigned, std::vector<uint8_t>> extra_pixels;
};
void SetSysfontBytes(std::vector<uint8_t> org, std::vector<uint8_t> ext);
int Advance(const Font &font, unsigned cp);
bool Covers(const Font &font, unsigned cp);
bool BuildFont(std::span<const uint8_t> file, Font &out, unsigned cap = 23);
acnh::Image TextImage(const Font &font, std::string_view text, unsigned cap, int w, int h,
                      bool left = false);
} // namespace pla
