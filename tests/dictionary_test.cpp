#include "l10n/dictionary.h"

#include <doctest/doctest.h>

#include <filesystem>
#include <set>
#include <string>
#include <string_view>
#include <type_traits>

#include "core/game/character.h"
#include "core/game/examine.h"
#include "core/game/inventory.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "core/world.h"
#include "data_files.h"
#include "russian.h"
#include "session.h"

using namespace ors;
using namespace ors::tests;
using l10n::Dictionary;

namespace {

constexpr auto json = R"json({
    "text": {
        "The door is locked.": "Дверь заперта.",
        "[CreatureNow.Name] strikes [CreatureTarget.Name].":
            "[CreatureNow.Name] бьёт [CreatureTarget.Name:acc].",
        "There are [Local.IntegerA] cards left. * * *": "Осталось карт: [Local.IntegerA]. * * *",
        "[Local.TextA]": "[Local.TextA]!",
        "Not ready": ""
    },
    "names": {
        "Orc": {"nom": "Орк", "acc": "орка"},
        "Sword": "Меч",
        "Damaged *": {"nom": "Сломанный * (хлам)"}
    },
    "answers": {"neverwinter": ["невервинтер", "Невер"]}
})json";

Dictionary read(std::string_view text) {
    std::string error;
    auto result = Dictionary::parse(text, error);
    REQUIRE_MESSAGE(result, error);
    return *result;
}
Dictionary dictionary() { return read(json); }

/// The first thing with this name, wherever it is: on the ground, in a bag, in a script.
template <class T>
core::ItemPtr find_item(const T& object, std::string_view name) {
    core::ItemPtr found;
    const auto look = [&](const auto& objects) {
        for (const auto& one : objects) {
            if constexpr (std::is_same_v<decltype(one), const core::ItemPtr&>) {
                if (one->name == name) {
                    found = one;
                }
            }
            found = found ? found : find_item(*one, name);
            if (found) {
                return;
            }
        }
    };
    if constexpr (requires { object.maps; }) {
        look(object.maps);
    }
    if constexpr (requires { object.themes; }) {
        look(object.themes);
    }
    if constexpr (requires { object.encounters; }) {
        look(object.encounters);
    }
    if constexpr (requires { object.creatures; }) {
        look(object.creatures);
    }
    if constexpr (requires { object.items; }) {
        look(object.items);
    }
    if constexpr (requires { object.triggers; }) {
        look(object.triggers);
    }
    return found;
}

/// Uses the thing again and again and reads what it is like then.
template <class T>
void read_descriptions(const std::string& tome, const std::string& file, const char* name) {
    CAPTURE(name);
    const auto place = core::from_bytes<T>(read_file(original_data() / file));
    REQUIRE(place.object);
    const core::ItemPtr original = find_item(*place.object, name);
    REQUIRE(original);

    core::FilesInMemory files;
    Session session(files, original_tome(tome));
    core::Game& game = session.game;
    session.add_ready_party();
    run(core::start_tome(game));
    REQUIRE(game.active);
    const core::ItemPtr item = game.active->items.add();
    item->copy_from(*original);

    const Dictionary words = russian({tome, "common", "rules"});
    std::set<std::string> descriptions;
    for (int i = 0; i < 30 && game.active->items.contains(item); ++i) {
        session.host.clear();
        run(core::use_item(game, item));
        run(core::examine_item(game, item, false));
        for (const core::Dialog& dialog : session.host.dialogs) {
            const std::string& text = dialog.text.text;
            if (dialog.text.kind == core::Message::Kind::Tome) {
                descriptions.insert(text);
                CAPTURE(text);
                CHECK(words.text(text).value_or(text) != text);
            }
        }
    }
    CHECK(descriptions.size() >= 4);
}

}  // namespace

TEST_CASE("Texts are found as a whole") {
    const Dictionary words = dictionary();
    CHECK(words.text("The door is locked.") == "Дверь заперта.");
    CHECK(words.text(" The door is locked. ") == "Дверь заперта.");
    CHECK(words.text("The door is locked.\r\n\r\n") == "Дверь заперта.");
    CHECK_FALSE(words.text("The door is open."));
    CHECK_FALSE(words.text("Not ready"));
    // The places stay for the one who asks
    CHECK(words.text("[CreatureNow.Name] strikes [CreatureTarget.Name].") ==
          "[CreatureNow.Name] бьёт [CreatureTarget.Name:acc].");
}

TEST_CASE("Texts that a script has filled in are found too") {
    const Dictionary words = dictionary();
    CHECK(words.text("Orc strikes Orc.") == "Орк бьёт орка.");
    CHECK(words.text("Borak strikes Orc.") == "Borak бьёт орка.");
    CHECK(words.text("There are 5 cards left. * * *") == "Осталось карт: 5. * * *");
    CHECK_FALSE(words.text("There are 5 cards."));
    CHECK_FALSE(words.text("strikes"));
    CHECK_FALSE(words.text("Hello"));
}

TEST_CASE("Names have cases") {
    const Dictionary words = dictionary();
    CHECK(words.name("Orc", "nom") == "Орк");
    CHECK(words.name("Orc", "acc") == "орка");
    CHECK(words.name("Orc", "dat") == "Орк");
    CHECK(words.name("Sword", "acc") == "Меч");
    CHECK_FALSE(words.name("Borak", "nom"));
    CHECK(words.name("Damaged Sword", "nom") == "Сломанный Меч (хлам)");
    CHECK(words.name("Damaged Boot", "acc") == "Сломанный Boot (хлам)");
}

TEST_CASE("Names of people are translated word by word") {
    const Dictionary words =
        read(R"({"words": {"Baron": "Барон", "the": "", "Dark": "Тень", "Urate": "Урата"}})");
    CHECK(words.name("Baron Urate", "nom") == "Барон Урата");
    CHECK(words.name("Urate the Dark", "nom") == "Урата Тень");
    CHECK(words.name("Urate 2", "nom") == "Урата 2");
    CHECK_FALSE(words.name("Baron Borak", "nom"));
    CHECK_FALSE(words.name("the", "nom"));
    CHECK_FALSE(words.name("", "nom"));
}

TEST_CASE("Several dictionaries know more than one") {
    Dictionary words = read(R"json({
        "text": {
            "[ItemNow.Name] and [Local.IntegerA]": "[ItemNow.Name] и [Local.IntegerA]",
            "Hello": "Привет",
            "Bye": ""
        },
        "names": {"Orc": "Орк", "Troll": "", "Lizard": {"nom": ""}}
    })json");
    words.add(read(R"json({
        "text": {
            "The Lizard howls and attacks again": "Ящер воет и нападает снова",
            "[CreatureNow.Name] howls and [Local.IntegerA] others wake up":
                "[CreatureNow.Name] воет, и просыпаются ещё [Local.IntegerA]",
            "Hello": "Здравствуйте",
            "Bye": "Пока"
        },
        "names": {"Orc": "Орчище", "Troll": "Тролль", "Lizard": {"nom": "Ящер"}},
        "words": {"Baron": "Барон"}
    })json"));
    // What the first one says stays, what it has not translated yet does not count.
    CHECK(words.text("Hello") == "Привет");
    CHECK(words.text("Bye") == "Пока");
    CHECK(words.name("Orc", "acc") == "Орк");
    CHECK(words.name("Troll", "nom") == "Тролль");
    CHECK(words.name("Lizard", "acc") == "Ящер");
    // A text with gaps suits many others: the same text goes first, then the longest one.
    CHECK(words.text("The Lizard howls and attacks again") == "Ящер воет и нападает снова");
    CHECK(words.name("The Lizard howls and attacks again", "nom") == "Ящер воет и нападает снова");
    CHECK(words.text("Orc howls and 5 others wake up") == "Орк воет, и просыпаются ещё 5");
    CHECK(words.text("Orc and 5") == "Орк и 5");
    CHECK_FALSE(words.text("Orc and Baron"));  // not a number
    // What stands in a gap may be a word of any of them.
    CHECK(words.text("Baron and -5") == "Барон и -5");
}

TEST_CASE("A typed answer becomes the one that the script knows") {
    const Dictionary words = dictionary();
    CHECK(words.answer(" НЕВЕРВИНТЕР ") == "neverwinter");
    CHECK(words.answer("Пароль: Невервинтер!") == "neverwinter");
    CHECK(words.answer("невер") == "neverwinter");
    CHECK_FALSE(words.answer("neverwinter"));
    CHECK_FALSE(words.answer("не"));
    CHECK_FALSE(words.answer(""));
}

TEST_CASE("Mistakes in a dictionary are explained") {
    const auto error_of = [](std::string_view text) {
        std::string error;
        CHECK_FALSE(Dictionary::parse(text, error));
        return error;
    };
    CHECK(error_of("[]") == "this is not a JSON object");
    CHECK(error_of(R"({"text": 1})") == "\"text\" is not a JSON object");
    CHECK(error_of(R"({"text": {"a": 1}})") == "text, a: a wrong section or type");
    CHECK(error_of(R"({"names": {"a": {"nom": 1}}})") == "a: \"nom\" is not a string");
    CHECK(error_of(R"({"names": {"a": {"no": "x"}}})") == "a: \"no\" is not a case");
}

TEST_CASE("Dictionaries of the game can be read") {
    int count = 0;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(
             std::filesystem::path(ORS_SOURCE_DIR) / "assets" / "l10n")) {
        if (entry.path().extension() == ".json" && entry.path().parent_path().filename() == "ru") {
            CAPTURE(entry.path().filename().string());
            std::string error;
            CHECK_MESSAGE(Dictionary::parse(read_file(entry.path()), error), error);
            ++count;
        }
    }
    CHECK(count >= 3);
}

TEST_CASE("Everything that the player reads about a new character is translated") {
    const Dictionary words = russian({"common"});
    const auto worlds = core::load_worlds(original_files());
    REQUIRE(worlds.size() == 1);
    CHECK(words.name(worlds[0].name, "nom"));
    REQUIRE(worlds[0].kingdoms.size() == 12);
    for (const core::Kingdom& kingdom : worlds[0].kingdoms) {
        CAPTURE(kingdom.name);
        CHECK(words.name(kingdom.name, "nom"));
        CHECK(words.name(kingdom.character->name, "nom"));
        CHECK(words.text(kingdom.character->comments));
        for (const core::TriggerPtr& skill : core::skills_of(kingdom)) {
            CAPTURE(skill->name);
            CHECK(words.name(skill->name, "nom"));
            CHECK(words.text(skill->comments));
        }
    }
}

TEST_CASE("Bodies of the dead have names in Russian") {
    // By the rules of 2.6.4, for creatures that a dictionary knows and for others.
    const Dictionary words = russian({"The Hunt", "rules", "common"});
    REQUIRE(words.name("Giant Rat", "nom"));
    for (const char* grammar : {"nom", "acc"}) {
        CHECK(words.name("Dead body of Giant Rat", grammar) ==
              "Тело: " + *words.name("Giant Rat", "nom"));
        CHECK(words.name("Dead body of Zzyzx", grammar) == "Тело: Zzyzx");
    }
}

TEST_CASE("Descriptions that scripts put together are translated") {
    const auto potion = russian({"The Hunt"})
                            .text(
                                "This amber liquid when consumed will restore 3d6 health. There "
                                "are 5 drinks left.");
    REQUIRE(potion);
    CHECK(potion->ends_with("5."));
    CHECK_FALSE(potion->starts_with("This"));

    read_descriptions<core::Plot>("The Hunt", "Tomes/The Hunt/The Hunt1.rsa", "Potion of Health");
    read_descriptions<core::Plot>("The Ninth Mirror",
                                  "Tomes/The Ninth Mirror/The Ninth Mirror1.rsa", "Deck of Wonder");
    read_descriptions<core::Theme>("The Ninth Mirror", "Library/Fazzits Games/Wonder Wands.rsr",
                                   "Nod Staff of Wonder");
}
