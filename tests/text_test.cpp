#include "core/text.h"

#include <doctest/doctest.h>

using namespace ors::core;

TEST_CASE("Text of the old files becomes UTF-8") {
    CHECK(decode_text("") == "");
    CHECK(decode_text("Sir Boris") == "Sir Boris");
    CHECK(decode_text("caf\xE9") == "café");
    CHECK(decode_text("don\x92t \x85 \x80") == "don’t … €");
    CHECK(decode_text("Борис") == "Борис");
    // Not UTF-8: a cut letter, an overlong zero, half of a pair of UTF-16.
    CHECK(decode_text("\xD0") == "Ð");
    CHECK(decode_text("\xC0\x80") == "À€");
    CHECK(decode_text("\xED\xA0\x80") == "í\u00A0€");
}

TEST_CASE("Trim removes only spaces") {
    CHECK(trim("  a b ") == "a b");
    CHECK(trim("\ta\n") == "\ta\n");
    CHECK(trim("   ") == "");
}

TEST_CASE("Names are compared without letter case") {
    CHECK(to_lower("ABCxyz") == "abcxyz");
    CHECK(to_lower("ЁЖИК Ёж Яр") == "ёжик ёж яр");
    CHECK(to_lower("ÀÉ×") == "àé×");
    CHECK(to_upper("abcXYZ ёжик яр — àé÷ÿ") == "ABCXYZ ЁЖИК ЯР — ÀÉ÷ÿ");
    CHECK(equal_ignoring_case("Torch", "TORCH"));
    CHECK_FALSE(equal_ignoring_case("Torch", "Torches"));
    CHECK(contains_ignoring_case("Old Rusty Key", "rusty"));
}

TEST_CASE("Parts of a string are separated with bars as in BreakText") {
    CHECK(part_of("a|b|c", 1) == "a");
    CHECK(part_of("a|b|c", 2) == "b");
    CHECK(part_of("a|b|c", 3) == "c");
    CHECK(part_of("a|b|c", 5) == "c");
    CHECK(part_of("a", 1) == "a");
    CHECK(part_of("a", 2) == "");
    CHECK(part_of("a|", 2) == "");
    CHECK(part_of("", 1) == "");
}

TEST_CASE("English words are found by their letters") {
    CHECK(has_latin_letters("Орк Bob"));
    CHECK(has_latin_letters("Z"));
    CHECK_FALSE(has_latin_letters("Орк: 5 %, [«»]"));
    CHECK_FALSE(has_latin_letters(""));
}

TEST_CASE("Letters are counted, not bytes") {
    CHECK(length("Борис") == 5);
    CHECK(first_characters("Борис", 2) == "Бо");
    CHECK(first_characters("Борис", 20) == "Борис");
}
