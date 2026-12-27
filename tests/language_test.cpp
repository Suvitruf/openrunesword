#include "l10n/language.h"

#include <doctest/doctest.h>

#include <limits>

using namespace ors::l10n;

TEST_CASE("a language is found by a locale name") {
    CHECK(find_language("ru") == Language::Russian);
    CHECK(find_language("ru-RU") == Language::Russian);
    CHECK(find_language("ru_RU.UTF-8") == Language::Russian);
    CHECK(find_language("EN-us") == Language::English);
    CHECK_FALSE(find_language("rus"));
    CHECK_FALSE(find_language("de"));
    CHECK_FALSE(find_language(""));
}

TEST_CASE("Russian has three forms") {
    const auto form = [](std::int64_t number) { return plural_form(Language::Russian, number); };

    for (const std::int64_t number : {1, 21, 101, 1001, -1}) {
        CAPTURE(number);
        CHECK(form(number) == PluralForm::One);
    }
    for (const std::int64_t number : {2, 3, 4, 22, 104, -3}) {
        CAPTURE(number);
        CHECK(form(number) == PluralForm::Few);
    }
    for (const std::int64_t number : {0, 5, 10, 11, 12, 13, 14, 19, 20, 25, 111, 112, -11}) {
        CAPTURE(number);
        CHECK(form(number) == PluralForm::Many);
    }
    // ...808 at the end, and there is no positive number to turn it into.
    CHECK(form(std::numeric_limits<std::int64_t>::min()) == PluralForm::Many);
}

TEST_CASE("long numbers are split into groups") {
    const auto english = [](std::int64_t n) { return group_digits(Language::English, n); };
    const auto russian = [](std::int64_t n) { return group_digits(Language::Russian, n); };
    CHECK(english(0) == "0");
    CHECK(english(999) == "999");
    CHECK(english(1000) == "1,000");
    CHECK(english(-1000) == "-1,000");
    CHECK(english(-100) == "-100");
    CHECK(english(12345678) == "12,345,678");
    CHECK(russian(1000) == "1000");
    CHECK(russian(-1000) == "-1000");
    CHECK(russian(10000) == "10\u00A0000");
    CHECK(russian(1234567) == "1\u00A0234\u00A0567");
}

TEST_CASE("English has two forms") {
    CHECK(plural_form(Language::English, 1) == PluralForm::One);
    CHECK(plural_form(Language::English, -1) == PluralForm::One);
    CHECK(plural_form(Language::English, 0) == PluralForm::Other);
    CHECK(plural_form(Language::English, 21) == PluralForm::Other);
}
