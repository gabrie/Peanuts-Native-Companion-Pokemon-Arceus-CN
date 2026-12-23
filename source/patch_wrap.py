import pathlib
root = pathlib.Path('/opt/peanuts-work/arceus-game/src-cn/native/modules')

def sub(fn, pairs):
    p = root/fn; s = p.read_text()
    for a,b in pairs:
        assert a in s, (fn, a[:60])
        s = s.replace(a,b)
    p.write_text(s); print(fn,'ok')

# pokedex lines
sub('pla_pokedex_images.h', [(
"""            while (at < text.size()) {
                while (at < text.size() && text[at] == ' ') ++at;
                if (at == text.size()) break;
                const auto end = text.find(' ', at);
                const auto word = text.substr(at, end == std::string::npos ? end : end - at);
                const auto next = line.empty() ? word : line + " " + word;
                if (!line.empty() && DockTextWidth(font, next) > width) break;
                line = next;
                if (end == std::string::npos) { at = text.size(); break; }
                at = end + 1;
            }""",
"""            while (at < text.size()) {
                while (at < text.size() && text[at] == ' ') ++at;
                if (at == text.size()) break;
                // Chinese: break per codepoint (no spaces in the text).
                size_t len = (uint8_t(text[at]) & 0x80) ? ((uint8_t(text[at]) & 0xe0) == 0xc0 ? 2 : (uint8_t(text[at]) & 0xf0) == 0xe0 ? 3 : 4) : 0;
                if (len) {
                    const auto word = text.substr(at, len);
                    const auto next = line + word;
                    if (!line.empty() && DockTextWidth(font, next) > width) break;
                    line = next; at += len; continue;
                }
                const auto end = text.find(' ', at);
                const auto word = text.substr(at, end == std::string::npos ? end : end - at);
                const auto next = line.empty() ? word : line + " " + word;
                if (!line.empty() && DockTextWidth(font, next) > width) break;
                line = next;
                if (end == std::string::npos) { at = text.size(); break; }
                at = end + 1;
            }""")])

sub('pla_mission_images.h', [(
"""        else while (at < text.size()) {
            while (at < text.size() && text[at] == ' ') ++at;
            if (at == text.size()) break;
            const auto end = text.find(' ', at);
            const auto word = text.substr(at, end == std::string::npos ? end : end-at);
            const auto next = value.empty() ? word : value + " " + word;
            if (!value.empty() && DockTextWidth(font, next) > width) break;
            value = next;
            if (end == std::string::npos) { at = text.size(); break; }
            at = end + 1;
        }""",
"""        else while (at < text.size()) {
            while (at < text.size() && text[at] == ' ') ++at;
            if (at == text.size()) break;
            size_t len = (uint8_t(text[at]) & 0x80) ? ((uint8_t(text[at]) & 0xe0) == 0xc0 ? 2 : (uint8_t(text[at]) & 0xf0) == 0xe0 ? 3 : 4) : 0;
            if (len) {
                const auto word = text.substr(at, len);
                const auto next = value + word;
                if (!value.empty() && DockTextWidth(font, next) > width) break;
                value = next; at += len; continue;
            }
            const auto end = text.find(' ', at);
            const auto word = text.substr(at, end == std::string::npos ? end : end-at);
            const auto next = value.empty() ? word : value + " " + word;
            if (!value.empty() && DockTextWidth(font, next) > width) break;
            value = next;
            if (end == std::string::npos) { at = text.size(); break; }
            at = end + 1;
        }""")])

sub('pla_pokemon_images.h', [(
"""            while (at < text.size()) {
                const auto end = text.find_first_of(" \\n", at);
                const auto word = text.substr(at, end == std::string::npos ? end : end - at);
                const auto next = line.empty() ? word : line + " " + word;
                if (!line.empty() && DockTextWidth(font, next) > width) break;
                line = next;
                if (end == std::string::npos) { at = text.size(); break; }
                at = end + 1;
            }""",
"""            while (at < text.size()) {
                while (at < text.size() && text[at] == ' ') ++at;
                if (at == text.size()) break;
                size_t len = (uint8_t(text[at]) & 0x80) ? ((uint8_t(text[at]) & 0xe0) == 0xc0 ? 2 : (uint8_t(text[at]) & 0xf0) == 0xe0 ? 3 : 4) : 0;
                if (len) {
                    const auto word = text.substr(at, len);
                    const auto next = line + word;
                    if (!line.empty() && DockTextWidth(font, next) > width) break;
                    line = next; at += len; continue;
                }
                const auto end = text.find_first_of(" \\n", at);
                const auto word = text.substr(at, end == std::string::npos ? end : end - at);
                const auto next = line.empty() ? word : line + " " + word;
                if (!line.empty() && DockTextWidth(font, next) > width) break;
                line = next;
                if (end == std::string::npos) { at = text.size(); break; }
                at = end + 1;
            }""")])

# dock item description
sub('pla_dock_images.h', [(
"""            while (start < description.size() && y <= 206) {
                const auto end = description.find_first_of(" \\n", start);
                const auto word = description.substr(start, end == std::string::npos ? end : end - start);
                const auto candidate = line.empty() ? word : line + " " + word;
                if (!line.empty() && DockTextWidth(i.secondary, candidate) > 900) {
                    DockText(im, i.secondary, line, 21, 164, y, 900, 44, DockInk);
                    line.clear(); y += 34;
                }
                line += line.empty() ? word : " " + word;
                if (end == std::string::npos) { start = description.size(); break; }
                start = end + 1;""",
"""            while (start < description.size() && y <= 206) {
                while (start < description.size() && description[start] == ' ') ++start;
                if (start >= description.size()) break;
                size_t len = (uint8_t(description[start]) & 0x80) ? ((uint8_t(description[start]) & 0xe0) == 0xc0 ? 2 : (uint8_t(description[start]) & 0xf0) == 0xe0 ? 3 : 4) : 0;
                if (len) {
                    const auto word = description.substr(start, len);
                    if (!line.empty() && DockTextWidth(i.secondary, line + word) > 900) {
                        DockText(im, i.secondary, line, 21, 164, y, 900, 44, DockInk);
                        line.clear(); y += 34;
                        if (y > 206) break;
                    }
                    line += word; start += len;
                    if (y >= 206 && start < description.size()) {
                        line += description.substr(start); break;
                    }
                    continue;
                }
                const auto end = description.find_first_of(" \\n", start);
                const auto word = description.substr(start, end == std::string::npos ? end : end - start);
                const auto candidate = line.empty() ? word : line + " " + word;
                if (!line.empty() && DockTextWidth(i.secondary, candidate) > 900) {
                    DockText(im, i.secondary, line, 21, 164, y, 900, 44, DockInk);
                    line.clear(); y += 34;
                }
                line += line.empty() ? word : " " + word;
                if (end == std::string::npos) { start = description.size(); break; }
                start = end + 1;""")])
print('all ok')
