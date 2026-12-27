#include "l10n/string_table.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <regex>

#include "core/log.h"

using namespace ors;
using l10n::Language;
using l10n::StringTable;

namespace {

int logged_errors = 0;

/// Counts messages instead of printing them.
class LogCounter {
public:
    LogCounter() : previous_(core::set_log_sink(count)) { logged_errors = 0; }
    ~LogCounter() { core::set_log_sink(previous_); }
    LogCounter(const LogCounter&) = delete;
    LogCounter& operator=(const LogCounter&) = delete;

private:
    static void count(core::LogLevel /*level*/, std::string_view /*text*/) { ++logged_errors; }
    core::LogSink previous_;
};

StringTable table(Language language, std::string_view json) {
    std::string error;
    auto result = StringTable::parse(language, json, error);
    REQUIRE_MESSAGE(result, error);
    return *result;
}

std::string parse_error(Language language, std::string_view json) {
    std::string error;
    CHECK_FALSE(StringTable::parse(language, json, error));
    return error;
}

std::string read_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    REQUIRE_MESSAGE(file, path);
    return {std::istreambuf_iterator<char>(file), {}};
}

constexpr auto russian_turns =
    R"({"turns": {"number": "count", "one": "{name}: {count} ход", "few": "{name}: {count} хода",
                  "many": "{name}: {count} ходов"}})";

}  // namespace

TEST_CASE("a phrase is filled in") {
    const auto strings = table(Language::English, R"({
        "hit": "{who} hits for {damage}.",
        "plain": "Exit",
        "points": "{points} or {points:,}",
        "thing": "You see {thing:a}.",
        "braces": "{{not a parameter}}"})");

    CHECK(strings.text("hit", {{"damage", 5}, {"who", "Goran"}}) == "Goran hits for 5.");
    CHECK(strings.text("plain") == "Exit");
    CHECK(strings.text("points", {{"points", 12000}}) == "12000 or 12,000");
    CHECK(strings.text("thing", {{"thing", "Sword"}}) == "You see a Sword.");
    CHECK(strings.text("thing", {{"thing", "Axe"}}) == "You see an Axe.");
    CHECK(strings.text("braces") == "{not a parameter}");
}

TEST_CASE("the form depends on the number") {
    const auto strings = table(Language::Russian, russian_turns);
    const auto turns = [&](std::int64_t count) {
        return strings.text("turns", {{"count", count}, {"name", "Горан"}});
    };
    CHECK(turns(1) == "Горан: 1 ход");
    CHECK(turns(3) == "Горан: 3 хода");
    CHECK(turns(11) == "Горан: 11 ходов");
    CHECK(turns(21) == "Горан: 21 ход");
}

TEST_CASE("mistakes in the code stay visible and are logged") {
    const auto strings = table(Language::Russian, russian_turns);
    const LogCounter counter;

    CHECK(strings.text("no.such.phrase") == "no.such.phrase");
    CHECK(logged_errors == 1);
    CHECK(strings.text("turns", {{"count", 2}}) == "{name}: 2 хода");
    CHECK(logged_errors == 2);
    CHECK(strings.text("turns", {{"name", "Горан"}}) == "Горан: {count} ходов");
}

TEST_CASE("mistakes in a table are explained") {
    CHECK(parse_error(Language::English, "{") == "this is not a JSON object");
    CHECK(parse_error(Language::English, "[]") == "this is not a JSON object");
    CHECK(parse_error(Language::English, R"({"a": 1})") ==
          "a: a phrase must be a string or an object");
    CHECK(parse_error(Language::English, R"({"a": "x", "b": "y", "a": "z"})") ==
          "a: the key is repeated");
    CHECK(parse_error(Language::English, R"({"a": {"one": "x", "other": "y"}})") ==
          "a: \"number\" must name the parameter that chooses the form");
    CHECK(parse_error(Language::Russian, R"({"a": {"number": "n", "one": "x", "many": "y"}})") ==
          "a: the form \"few\" is missing");
    CHECK(parse_error(Language::English,
                      R"({"a": {"number": "n", "one": "x", "few": "y", "other": "z"}})") ==
          "a: there are forms that \"en\" does not have");
    for (const char* phrase : {"{", "}", "{}", "{a", "a}", "{a{b}"}) {
        CAPTURE(phrase);
        const std::string json = std::format(R"({{"a": "{}"}})", phrase);
        CHECK(parse_error(Language::English, json) ==
              "a: a brace has no pair or a parameter has no name");
    }
}

TEST_CASE("differences between languages are found") {
    const auto english = table(Language::English, R"({"both": "{a} {b}", "lost": "x"})");
    const auto russian = table(Language::Russian, R"({"both": "{a} {c}", "extra": "y"})");

    CHECK(StringTable::find_differences(english, russian) ==
          std::vector<std::string>{
              "both: only \"en\" has the parameter b", "lost: only \"en\" has this phrase",
              "both: only \"ru\" has the parameter c", "extra: only \"ru\" has this phrase"});
    CHECK(StringTable::find_differences(english, english).empty());
}

TEST_CASE("the tables of the port match each other") {
    for (const std::string folder : {"/assets/l10n/", "/assets/creator/l10n/"}) {
        const auto english =
            table(Language::English, read_file(ORS_SOURCE_DIR + folder + "en.json"));
        const auto russian =
            table(Language::Russian, read_file(ORS_SOURCE_DIR + folder + "ru.json"));
        for (const std::string& difference : StringTable::find_differences(english, russian)) {
            FAIL_CHECK(difference);
        }
    }
}

TEST_CASE("every phrase in the code is in the tables") {
    const std::string sources = ORS_SOURCE_DIR;
    const auto of_game = table(Language::English, read_file(sources + "/assets/l10n/en.json"));
    const auto of_editor =
        table(Language::English, read_file(sources + "/assets/creator/l10n/en.json"));
    // "combat.hit" in the code, but not "combat.hit_part." + number and not names of files
    const std::regex key(R"re("([a-z]+\.(?!(?:bmp|db|ini|json|png|rsc|tom|wav)")[a-z_]+)")re");
    int found = 0;
    LogCounter log;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(sources + "/src")) {
        if (entry.path().extension() != ".cpp") {
            continue;
        }
        const bool is_editor =
            entry.path().parent_path().generic_string().find("src/creator") != std::string::npos;
        const StringTable& english = is_editor ? of_editor : of_game;
        const std::string code = read_file(entry.path().string());
        for (std::sregex_iterator match(code.begin(), code.end(), key), end; match != end;
             ++match) {
            ++found;
            if (!english.contains((*match)[1].str())) {
                FAIL_CHECK(entry.path().filename().string() << ": " << (*match)[1].str());
            }
        }
    }
    CHECK(found > 200);
}
