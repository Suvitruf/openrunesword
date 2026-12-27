// What the dice make for the author of a tome: maps, their encounters and random things.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/game/map_layout.h"
#include "core/game/themes.h"
#include "core/game/treasure.h"
#include "core/model/file_format.h"
#include "core/player_files.h"
#include "core/ruleset.h"
#include "creator/document.h"
#include "creator/generator.h"
#include "creator/objects.h"
#include "data_files.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;

namespace {

/// A new tome of 2004, its map has tiles and waits for the generator.
struct Draft {
    Draft() {
        static const core::GameFiles files = original_files();
        document =
            Document::create([](const std::string& name) { return files.read(name); }, false);
        document->set_seed(1);
        const auto& area = document->tome()->areas[0];
        map = {{Area, area->index}, {Map, area->plot->maps[0]->index}};
        const auto theme = core::open_file<core::Theme>(
            "undead.rsr", files.read("Library/Fazzits Games/Undead Fill.rsr"));
        REQUIRE(theme);
        undead = *document->insert(map, Object(theme));
    }

    template <class T>
    T& get(const Path& place) const {
        const auto object = document->find(place).as<T>();
        REQUIRE(object);
        return *object;
    }
    core::Map& level() const { return get<core::Map>(map); }
    bool make(const Path& place) const { return document->make(place, core::Ruleset{}); }
    /// The contents of all files.
    std::vector<std::string> now() const {
        const core::Tome& tome = *document->tome();
        return {core::to_bytes(tome), core::to_bytes(*tome.areas[0]->plot)};
    }

    std::unique_ptr<Document> document;
    Path map;
    Path undead;
};

int count_floor(const core::Map& map) {
    int count = 0;
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            count += map.at(x, y).bottom != 0 ? 1 : 0;
        }
    }
    return count;
}

}  // namespace

TEST_CASE("The generator makes a map of a tome") {
    Draft draft;
    draft.level().default_width = 30;
    draft.level().default_height = 40;
    draft.level().default_encounters = 6;
    draft.document->touch(draft.map);
    draft.document->commit();
    const auto before = draft.now();
    REQUIRE(count_floor(draft.level()) == 0);

    REQUIRE(draft.document->can_make(draft.map));
    CHECK(draft.make(draft.map));
    CHECK(count_floor(draft.level()) > 100);
    CHECK(draft.level().encounters.size() >= 6);
    CHECK(share_of(draft.level(), draft.get<core::Theme>(draft.undead)).own > 0);
    // The wish of the author stays, though the real map may be a little larger or smaller.
    CHECK(draft.level().default_width == 30);
    CHECK(draft.level().default_height == 40);
    CHECK(draft.document->knows_everything());
    const auto after = draft.now();

    // It is one step, and the next map is another one.
    CHECK(draft.document->undo() == draft.map);
    CHECK(draft.now() == before);
    CHECK(draft.document->redo());
    CHECK(draft.now() == after);
    CHECK(draft.make(draft.map));
    CHECK(draft.now() != after);
}

TEST_CASE("A map without a floor cannot be made") {
    const auto document =
        Document::create([](const std::string&) { return std::nullopt; }, /*community=*/false);
    const Path map{{Area, 1}, {Map, 1}};
    CHECK_FALSE(document->can_make(map));
    CHECK_FALSE(document->make(map, core::Ruleset{}));
    CHECK_FALSE(document->can_undo());
    CHECK_FALSE(document->can_make({}));
    CHECK_FALSE(document->can_make({{Area, 1}}));
    // This one is laid out by the author, only its themes are to be spread.
    document->find(map).as<core::Map>()->default_style = static_cast<int>(core::MapStyle::None);
    CHECK(document->can_make(map));
}

TEST_CASE("A theme takes encounters that wait for one") {
    Draft draft;
    while (!draft.level().encounters.empty()) {
        draft.document->remove(draft.map / Step{Encounter, draft.level().encounters[0]->index});
    }
    CHECK_FALSE(draft.document->can_make(draft.undead));  // there is nothing to fill
    const Path finished = *draft.document->add(draft.map, Encounter);
    draft.get<core::Encounter>(finished).name = "Finished";
    for (int i = 0; i < 4; ++i) {
        const Path room = *draft.document->add(draft.map, Encounter);
        draft.get<core::Encounter>(room).set(core::Encounter::GenerateUponEntry, true);
    }
    draft.document->touch(draft.map);
    draft.document->commit();
    const auto share = [&] {
        return share_of(draft.level(), draft.get<core::Theme>(draft.undead));
    };
    CHECK(share().own == 0);
    CHECK(share().free == 4);

    REQUIRE(draft.document->can_make(draft.undead));
    CHECK(draft.make(draft.undead));
    CHECK(share().own > 0);
    CHECK(share().own + share().free == 4);
    CHECK(draft.get<core::Encounter>(finished).name == "Finished");
    CHECK(draft.get<core::Encounter>(finished).creatures.empty());
    CHECK(draft.document->knows_everything());
    CHECK(draft.document->undo() == draft.undead);
    CHECK(share().own == 0);
}

TEST_CASE("An encounter gets other inhabitants") {
    Draft draft;
    const Path room = *draft.document->add(draft.map, Encounter);
    const auto encounter = [&]() -> core::Encounter& { return draft.get<core::Encounter>(room); };
    const Path guard = *draft.document->add(room, Creature);
    draft.get<core::Creature>(guard).name = "Guard";
    draft.get<core::Creature>(guard).map_x = 5;
    draft.get<core::Creature>(guard).map_y = 7;
    draft.get<core::Creature>(guard).tile_spot = 3;
    const Path chest = *draft.document->add(room, Item);
    draft.get<core::Item>(chest).name = "Chest";
    encounter().name = "Tomb";
    draft.document->touch(room);
    CHECK_FALSE(draft.document->can_make(room));  // it has no theme

    encounter().parent_theme = draft.undead.back().index;
    CHECK_FALSE(draft.document->can_make(room));  // and nothing is wanted from it
    encounter().regen_flags = core::Encounter::RegenItems | core::Encounter::RegenTriggers;
    REQUIRE(draft.document->can_make(room));
    CHECK(draft.make(room));
    CHECK(encounter().name == "Tomb");
    REQUIRE(encounter().creatures.size() == 1);
    CHECK(encounter().creatures[0]->name == "Guard");
    CHECK(encounter().creatures[0]->map_x == 5);
    CHECK(encounter().creatures[0]->map_y == 7);
    CHECK(encounter().creatures[0]->tile_spot == 3);
    CHECK(std::ranges::none_of(encounter().items,
                               [](const auto& item) { return item->name == "Chest"; }));

    encounter().regen_flags = core::Encounter::RegenCreatures;
    draft.document->touch(room);
    CHECK(draft.make(room));
    CHECK(encounter().creatures.size() > 0);
    CHECK(std::ranges::none_of(encounter().creatures,
                               [](const auto& creature) { return creature->name == "Guard"; }));
    CHECK(draft.document->knows_everything());
    CHECK(draft.document->undo() == room);
    CHECK(encounter().creatures[0]->name == "Guard");
}

TEST_CASE("A random thing becomes a certain one") {
    Draft draft;
    const Path room = *draft.document->add(draft.map, Encounter);
    const Path place = *draft.document->add(room, Item);
    const auto item = [&]() -> core::Item& { return draft.get<core::Item>(place); };
    CHECK_FALSE(draft.document->can_make(place));
    item().family = static_cast<int>(core::ItemFamily::RandomWeapon);
    item().map_x = 4;
    item().map_y = 9;
    item().tile_spot = 2;
    draft.document->touch(place);
    REQUIRE(core::is_random(item()));
    REQUIRE(draft.document->can_make(place));
    CHECK(draft.make(place));
    CHECK_FALSE(core::is_random(item()));
    CHECK(item().damage > 0);
    CHECK(item().map_x == 4);
    CHECK(item().map_y == 9);
    CHECK(item().tile_spot == 2);
    CHECK(item().index == place.back().index);
    CHECK_FALSE(draft.document->can_make(place));
    CHECK(draft.document->knows_everything());
    CHECK(draft.document->undo() == place);
    CHECK(core::is_random(item()));
}

TEST_CASE("Experience for a creature follows its level") {
    constexpr std::array expected{0, 50, 150, 260, 355, 450, 545, 640, 735, 830, 925};
    for (int level = 0; level < static_cast<int>(expected.size()); ++level) {
        CHECK(usual_experience(level) == expected.at(static_cast<std::size_t>(level)));
    }
}

TEST_CASE("A tome from the wizard belongs to nobody yet") {
    const auto tome = std::make_shared<core::Tome>();
    tome->name = "Depths";
    const auto area = tome->areas.add();
    area->plot = std::make_shared<core::Plot>();
    const auto map = area->plot->maps.add();
    map->name = "Cave";
    map->version = 250;  // it comes from 2.6.x
    const auto document = Document::of(tome, /*community=*/false);
    CHECK_FALSE(document->is_saved());
    CHECK_FALSE(document->can_undo());
    CHECK(document->folder().empty());
    CHECK(document->knows_everything());
    CHECK(map->version < 249);  // the game of 2004 could not read it

    const Path place{{Area, area->index}, {Map, map->index}};
    document->find(place).as<core::Map>()->name = "Deep Cave";
    document->touch(place);
    CHECK(document->commit());
    CHECK(document->undo() == place);
    CHECK(document->find(place).as<core::Map>()->name == "Cave");
    CHECK_FALSE(document->is_saved());  // not even as it was at first

    core::FilesInMemory files;
    REQUIRE(document->save(files, "Tomes/Depths", "Depths.tom"));
    CHECK(document->is_saved());
    CHECK(files.list("Tomes/Depths").size() == 2);
}
