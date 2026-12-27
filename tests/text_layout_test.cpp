#include "engine/text.h"

#include <doctest/doctest.h>

#include <string>
#include <vector>

using namespace ors::engine;

namespace {

/// Every letter is 10 wide, a space is 5.
class TestFont final : public Font {
public:
    TestFont() {
        height_ = 14;
        line_step_ = 16;
    }
    bool has(char32_t /*character*/) const override { return true; }
    const Glyph* glyph(char32_t character) override {
        glyph_.advance = character == U' ' ? 5 : 10;
        return &glyph_;
    }

private:
    Glyph glyph_;
};

std::vector<std::string> lines(std::string_view text, float width) {
    TestFont font;
    std::vector<std::string> result;
    for (const TextLine& line : break_lines(font, text, width)) {
        CHECK(line.width == text_width(font, line.text));
        result.emplace_back(line.text);
    }
    return result;
}

using Lines = std::vector<std::string>;

}  // namespace

TEST_CASE("lines break at spaces") {
    CHECK(lines("", 100).empty());
    CHECK(lines("   ", 100).empty());
    CHECK(lines("one two", 100) == Lines{"one two"});
    CHECK(lines("one two", 65) == Lines{"one two"});  // fits exactly
    CHECK(lines("one two", 64) == Lines{"one", "two"});
    CHECK(lines("one two three  ", 70) == Lines{"one two", "three"});
    CHECK(lines("дверь заперта", 80) == Lines{"дверь", "заперта"});
}

TEST_CASE("line breaks of the text are kept") {
    CHECK(lines("one\r\ntwo", 100) == Lines{"one", "two"});
    CHECK(lines("one\n\ntwo", 100) == Lines{"one", "", "two"});
    CHECK(lines("one\r\n", 100) == Lines{"one", ""});
}

TEST_CASE("a word that is longer than the line is cut") {
    CHECK(lines("abcdefgh", 30) == Lines{"abc", "def", "gh"});
    CHECK(lines("a bcdefgh", 30) == Lines{"a", "bcd", "efg", "h"});
    CHECK(lines("abc", 5) == Lines{"a", "b", "c"});  // no endless loop
}
