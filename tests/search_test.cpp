// The search of the editor, and copies that come instead of what it finds.
#include "creator/search.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/model/file_format.h"
#include "core/model/model.h"
#include "creator/document.h"
#include "creator/objects.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using Where = Query::Where;

namespace {

std::unique_ptr<Document> empty_tome() {
    return Document::create([](const std::string&) { return std::nullopt; }, false);
}

std::unique_ptr<Document> the_hunt() {
    static const core::GameFiles files = original_files();
    auto document = Document::open([](const std::string& name) { return files.read(name); },
                                   "Tomes/The Hunt", "The Hunt.tom");
    REQUIRE(document);
    return document;
}

std::vector<Found> look(const Document& document, const Query& query) {
    return search(document, 0, query);
}

/// "creature.name: Night Howler" with the found part in brackets.
std::string show(const Found& found) {
    std::string text = found.text;
    text.insert(found.to, "]");
    text.insert(found.from, "[");
    return std::string(found.key) +
           (found.line < 0 ? std::string() : " " + std::to_string(found.line)) + ": " + text;
}

std::vector<std::string> show(const std::vector<Found>& all) {
    std::vector<std::string> lines;
    for (const Found& found : all) {
        lines.push_back(show(found));
    }
    return lines;
}

using Lines = std::vector<std::string>;

const Path first_map{{Area, 1}, {Map, 1}};

/// A tome with an encounter that has two wolves, and one of them has a script.
std::unique_ptr<Document> tome_with_wolves() {
    auto document = empty_tome();
    const Path place = *document->add(first_map, Encounter);
    const auto encounter = document->find(place).as<core::Encounter>();
    encounter->name = "Den";
    encounter->first_entry = "You smell wolves.\r\nThe Wolf growls.";
    const Path wolf = *document->add(place, Creature);
    const Path grey = *document->add(place, Creature);
    document->find(wolf).as<core::Creature>()->name = "Wolf";
    document->find(wolf).as<core::Creature>()->move_sound = "wolf.wav";
    document->find(grey).as<core::Creature>()->name = "Grey Wolfhound";
    const Path script = *document->add(grey, Trigger);
    const auto trigger = document->find(script).as<core::Trigger>();
    trigger->name = "Howl";
    core::Statement sound;
    sound.kind = static_cast<int>(core::Op::PlaySound);
    sound.text = "wolf.wav";
    trigger->statements = {core::Statement{}, sound};
    document->touch(script);
    document->commit();
    return document;
}

}  // namespace

TEST_CASE("The search finds names, texts, files and lines of scripts") {
    const auto document = tome_with_wolves();
    CHECK(show(look(*document, {.text = "wolf"})) ==
          Lines{"encounter.first_entry: You smell wolves.  The [Wolf] growls.",
                "creature.name: [Wolf]", "sound.move: [wolf].wav",
                "creature.name: Grey [Wolf]hound", "page.script 1: PlaySound \"[wolf].wav\""});
    CHECK(show(look(*document, {.text = "WOLF", .where = Where::Names})) ==
          Lines{"creature.name: [Wolf]", "creature.name: Grey [Wolf]hound"});
    CHECK(show(look(*document, {.text = "wolf", .where = Where::Texts})) ==
          Lines{"encounter.first_entry: You smell wolves.  The [Wolf] growls."});
    CHECK(show(look(*document, {.text = "wolf", .where = Where::Scripts})) ==
          Lines{"page.script 1: PlaySound \"[wolf].wav\""});
    // Files in scripts are files too.
    CHECK(show(look(*document, {.text = "wolf", .where = Where::Files})) ==
          Lines{"sound.move: [wolf].wav", "page.script 1: [wolf].wav"});
}

TEST_CASE("The search can be narrower") {
    const auto document = tome_with_wolves();
    CHECK(look(*document, {.text = "wolf", .matches_case = true}).size() == 2);
    CHECK(look(*document, {.text = "Wolf", .matches_case = true}).size() == 3);
    CHECK(show(look(*document, {.text = "wolf", .where = Where::Names, .whole_words = true})) ==
          Lines{"creature.name: [Wolf]"});
    CHECK(look(*document, {.text = "wolf.wav", .whole_words = true}).size() == 2);
    CHECK(look(*document, {.text = "olf", .whole_words = true}).empty());
    CHECK(look(*document, {.text = "wolf", .kind = Creature}).size() == 3);
    CHECK(look(*document, {.text = "wolf", .kind = Item}).empty());
    CHECK(look(*document, {.text = ""}).empty());
}

TEST_CASE("Letter case does not matter in Cyrillic either") {
    const auto document = empty_tome();
    const Path place = *document->add(first_map, Encounter);
    document->find(place).as<core::Encounter>()->name =
        "\u0411\u043e\u043b\u044c\u0448\u043e\u0439 \u0412\u043e\u043b\u043a";
    const std::string wolf = "\u0432\u043e\u043b\u043a";
    CHECK(look(*document, {.text = wolf}).size() == 1);
    CHECK(look(*document, {.text = wolf, .whole_words = true}).size() == 1);
    CHECK(look(*document, {.text = "\u043e\u043b\u043a", .whole_words = true}).empty());
}

TEST_CASE("Only a piece of a long text is shown") {
    const auto document = empty_tome();
    const Path place = *document->add(first_map, Encounter);
    std::string text;
    for (int i = 0; i < 100; ++i) {
        text += "\u0436\u0436\u0436 ";  // two bytes for every letter
    }
    document->find(place).as<core::Encounter>()->first_entry = text + "wolf " + text;
    const std::vector<Found> found = look(*document, {.text = "wolf"});
    REQUIRE(found.size() == 1);
    CHECK(found[0].text.size() < 140);
    CHECK(found[0].text.starts_with("\u2026"));
    CHECK(found[0].text.ends_with("\u2026"));
    CHECK(found[0].text.substr(found[0].from, 4) == "wolf");
    CHECK(core::decode_text(found[0].text) == found[0].text);  // no letter is cut in two
}

TEST_CASE("The whole tome is searched, whatever part of it the author looks at") {
    const auto document = the_hunt();
    const std::vector<Found> howler =
        look(*document, {.text = "night howler", .where = Where::Names, .kind = Creature});
    REQUIRE_FALSE(howler.empty());
    for (const Found& found : howler) {
        CHECK(document->find(found.place).as<core::Creature>()->name.find("Night Howler") !=
              std::string::npos);
    }
    // A film in a script, a picture of a thing.
    CHECK(show(look(*document, {.text = "chest.avi"})).size() == 1);
    for (const Found& found : look(*document, {.text = "gold1.bmp", .where = Where::Files})) {
        CHECK(found.text.size() == 9);
    }
    // Every object with a text can be found.
    std::size_t texts = 0;
    visit_places(document->tome(), {}, [&](const Path& /*place*/, const Object& object) {
        for (const ObjectText& text : texts_of(object)) {
            texts += core::contains_ignoring_case(text.text, "a") ? 1U : 0U;
        }
    });
    CHECK(look(*document, {.text = "a", .where = Where::Names}).size() +
              look(*document, {.text = "a", .where = Where::Texts}).size() ==
          texts);
}

TEST_CASE("Copies come instead of other objects") {
    const auto document = tome_with_wolves();
    const Path den{{Area, 1}, {Map, 1}, look(*document, {.text = "Den"})[0].place.back()};
    const auto wolves = [&]() -> const core::Collection<core::Creature>& {
        return document->find(den).as<core::Encounter>()->creatures;
    };
    const auto first = wolves()[0];
    first->tile_spot = 5;
    first->facing = 1;
    const int index = first->index;
    const int x = first->map_x;
    const int y = first->map_y;
    document->touch(den);
    document->commit();
    const auto before = core::to_bytes(*document->tome()->areas[0]->plot);

    core::Creature bear;
    bear.name = "Bear";
    bear.map_x = 40;
    bear.items.add()->name = "Honey";
    const Object copy(std::make_shared<core::Creature>(bear));
    std::vector<Path> places;
    for (const Found& found : look(*document, {.text = "wolf", .where = Where::Names})) {
        places.push_back(found.place);
    }
    places.push_back(den);  // of another kind
    CHECK(document->replace(places, copy) == 2);
    REQUIRE(wolves().size() == 2);
    const auto now = wolves()[0];
    CHECK(now->name == "Bear");
    CHECK(now->items.size() == 1);
    CHECK(now->index == index);
    CHECK(now->map_x == x);
    CHECK(now->map_y == y);
    CHECK(now->tile_spot == 5);
    CHECK(now->facing == 1);
    CHECK(wolves()[1]->name == "Bear");
    CHECK(wolves()[1]->triggers.empty());
    CHECK(wolves()[1]->items[0] != now->items[0]);
    CHECK(document->knows_everything());

    // It is one change.
    document->undo();
    CHECK(core::to_bytes(*document->tome()->areas[0]->plot) == before);
}

TEST_CASE("A copy is not put into another copy") {
    const auto document = empty_tome();
    const Path den = *document->add(first_map, Encounter);
    const Path outer = *document->add(den, Trigger);
    const Path inner = *document->add(outer, Trigger);
    document->find(outer).as<core::Trigger>()->name = "Again";
    document->find(inner).as<core::Trigger>()->name = "Again";
    document->touch(den);
    const Object copy = copy_of(document->find(outer));
    CHECK(document->replace({outer, inner}, copy) == 1);
    CHECK(document->find(inner));
    CHECK(document->find(inner).as<core::Trigger>()->triggers.empty());
    CHECK(document->replace({{}, first_map, inner}, Object(document->tome())) == 0);
}

TEST_CASE("An encounter keeps its cells, and the new creatures come there") {
    const auto document = empty_tome();
    const auto map = document->find(first_map).as<core::Map>();
    const Path den = *document->add(first_map, Encounter, core::Point{2, 3});
    core::Encounter cave;
    cave.name = "Cave";
    const auto bear = cave.creatures.add();
    bear->map_x = 9;
    bear->map_y = 9;
    CHECK(document->replace({den}, Object(std::make_shared<core::Encounter>(cave))) == 1);
    const auto now = document->find(den).as<core::Encounter>();
    CHECK(now->name == "Cave");
    CHECK(map->encounter_at(2, 3) == now);
    REQUIRE(now->creatures.size() == 1);
    CHECK(now->creatures[0]->map_x == 2);
    CHECK(now->creatures[0]->map_y == 3);
}
