// Lines of text: where they break and how they are drawn.
#pragma once

#include <string_view>
#include <vector>

#include "engine/canvas.h"
#include "engine/font.h"

namespace ors::engine {

enum class Align { Left, Centre, Right };

struct TextLine {
    std::string_view text;  // a part of the original string
    float width = 0;
};

/// The next character of a UTF-8 string, `position` moves behind it.
char32_t next_character(std::string_view text, std::size_t& position);

float text_width(Font& font, std::string_view text);

/// Lines break at spaces, and a word that is too long breaks anywhere.
std::vector<TextLine> break_lines(Font& font, std::string_view text, float width);
float text_height(Font& font, std::string_view text, float width);

/// The first line starts at the top of the area. Lines that start below it are not drawn.
/// Returns the height of the text.
float draw_text(Canvas& canvas, Font& font, std::string_view text, const SDL_FRect& area,
                Align align = Align::Left);

}  // namespace ors::engine
