#include "engine/text.h"

#include <cmath>
#include <cstddef>

namespace ors::engine {
namespace {

struct Measured {
    float width = 0;
    char32_t previous = 0;

    /// Unknown characters look like a space.
    void add(Font& font, char32_t character) {
        const Glyph* glyph = font.glyph(character);
        if (glyph == nullptr) {
            glyph = font.glyph(U' ');
        }
        if (previous != 0) {
            width += font.kerning(previous, character);
        }
        width += glyph != nullptr ? glyph->advance : 0;
        previous = character;
    }
};

void draw_line(Canvas& canvas, Font& font, std::string_view text, float x, float y) {
    char32_t previous = 0;
    for (std::size_t position = 0; position < text.size();) {
        const char32_t character = next_character(text, position);
        const Glyph* glyph = font.glyph(character);
        if (glyph == nullptr) {
            glyph = font.glyph(U' ');
        }
        if (glyph == nullptr) {
            continue;
        }
        if (previous != 0) {
            x += font.kerning(previous, character);
        }
        if (glyph->texture != nullptr) {
            const SDL_Color colour = font.colour();
            SDL_SetTextureColorMod(glyph->texture, colour.r, colour.g, colour.b);
            const SDL_FRect target{x + glyph->place.x, y + glyph->place.y, glyph->place.w,
                                   glyph->place.h};
            canvas.draw_letter(glyph->texture, glyph->source, target);
        }
        x += glyph->advance;
        previous = character;
    }
}

}  // namespace

char32_t next_character(std::string_view text, std::size_t& position) {
    const char* start = text.data() + position;
    std::size_t left = text.size() - position;
    const Uint32 character = SDL_StepUTF8(&start, &left);
    position = text.size() - left;
    return character;
}

float text_width(Font& font, std::string_view text) {
    Measured measured;
    for (std::size_t position = 0; position < text.size();) {
        measured.add(font, next_character(text, position));
    }
    return measured.width;
}

std::vector<TextLine> break_lines(Font& font, std::string_view text, float width) {
    while (text.ends_with(' ')) {
        text.remove_suffix(1);
    }
    std::vector<TextLine> lines;
    std::size_t begin = 0;
    bool ended_with_break = false;
    while (begin < text.size() || ended_with_break) {
        ended_with_break = false;
        Measured measured;
        TextLine line{text.substr(begin, 0), 0};
        std::size_t next = text.size();
        bool has_space = false;
        std::size_t position = begin;
        while (true) {
            if (position >= text.size()) {
                line = {text.substr(begin), measured.width};
                next = text.size();
                break;
            }
            const std::size_t here = position;
            const char32_t character = next_character(text, position);
            if (character == U'\r' || character == U'\n') {
                line = {text.substr(begin, here - begin), measured.width};
                if (character == U'\r' && position < text.size() && text[position] == '\n') {
                    ++position;
                }
                next = position;
                ended_with_break = true;
                break;
            }
            if (character == U' ') {
                line = {text.substr(begin, here - begin), measured.width};
                next = position;
                has_space = true;
            }
            const float before = measured.width;
            measured.add(font, character);
            if (measured.width > width && character != U' ') {
                if (!has_space && here > begin) {  // the word is longer than the line
                    line = {text.substr(begin, here - begin), before};
                    next = here;
                    has_space = true;
                }
                if (has_space) {
                    break;
                }
            }
        }
        lines.push_back(line);
        begin = next;
    }
    return lines;
}

float text_height(Font& font, std::string_view text, float width) {
    return static_cast<float>(break_lines(font, text, width).size()) * font.line_step();
}

float draw_text(Canvas& canvas, Font& font, std::string_view text, const SDL_FRect& area,
                Align align) {
    float y = area.y;
    for (const TextLine& line : break_lines(font, text, area.w)) {
        if (y <= area.y + area.h && !canvas.is_blind()) {
            const float spare = area.w - line.width;
            const float shift = align == Align::Left    ? 0
                                : align == Align::Right ? spare
                                                        : spare / 2;
            draw_line(canvas, font, line.text, std::nearbyint(area.x + shift), y);
        }
        y += font.line_step();
    }
    return y - area.y;
}

}  // namespace ors::engine
