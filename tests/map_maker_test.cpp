// Maps that are different in every game: rooms, walls, doors, and who lives there.
#include "core/game/map_maker.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "core/game/map_layout.h"
#include "core/game/themes.h"
#include "core/game/travel.h"
#include "core/model/file_format.h"
#include "core/player_files.h"
#include "map_walk.h"
#include "session.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

/// All maps of 2004 that are made up on the first visit.
const std::vector<Map>& drafts() {
    static const std::vector<Map> all = [] {
        std::vector<Map> maps;
        const auto add = [&](const Map& map) {
            if (has_bit(map.generate, Map::UponEntry) &&
                (static_cast<MapStyle>(map.default_style) != MapStyle::None ||
                 has_bit(map.generate, Map::Append))) {
                maps.push_back(map);
            }
        };
        for (const auto& path : files_with(".rsa")) {
            const auto plot = from_bytes<Plot>(read_file(path));
            REQUIRE(plot.object);
            for (const auto& map : plot.object->maps) {
                add(*map);
            }
        }
        for (const auto& path : files_with(".rsm")) {
            const auto map = from_bytes<Map>(read_file(path));
            REQUIRE(map.object);
            add(*map.object);
        }
        return maps;
    }();
    return all;
}

const Map& draft(const std::string& name) {
    const auto found = std::find_if(drafts().begin(), drafts().end(),
                                    [&](const Map& map) { return map.name == name; });
    REQUIRE(found != drafts().end());
    return *found;
}

/// Names of the encounters, how many times each of them is there.
std::map<std::string, int> names(const Collection<Encounter>& encounters, int theme) {
    std::map<std::string, int> result;
    for (const auto& encounter : encounters) {
        if (theme == 0 || encounter->parent_theme == theme) {
            ++result[encounter->name];
        }
    }
    return result;
}

}  // namespace

TEST_CASE("The party can visit every room of a map that is made up") {
    CHECK(drafts().size() == 14);
    vb::Random random(1);
    for (const Map& before : drafts()) {
        CAPTURE(before.name);
        for (int i = 0; i < 20; ++i) {
            CAPTURE(i);
            Map map = before;
            make_map(random, {}, map);
            CHECK_FALSE(has_bit(map.generate, Map::UponEntry));

            const bool append = has_bit(before.generate, Map::Append);
            std::set<int> rooms;
            int mistakes = 0;
            for_every_cell(map, [&](const Cell& cell, Point point) {
                if (cell.encounter != 0) {
                    rooms.insert(cell.encounter);
                }
                const bool is_new = !append || before.at(point.x, point.y).bottom == 0;
                mistakes += cell.encounter < 0 || (cell.encounter > 0 && cell.bottom == 0) ||
                                    (is_new && !cell.is(Cell::Hidden))
                                ? 1
                                : 0;
            });
            CHECK(mistakes == 0);
            CHECK(rooms.size() == map.encounters.size());
            CHECK(std::all_of(rooms.begin(), rooms.end(),
                              [&](int room) { return map.encounters.find(room) != nullptr; }));
            const auto start = append ? cells_with_floor(before) : std::set<Point>{};
            CHECK(cells_out_of_reach(map, start).empty());
        }
    }
}

TEST_CASE("Every way to lay out a map makes rooms for all encounters") {
    vb::Random random(1);
    for (const MapStyle style : {MapStyle::Tetris, MapStyle::Cavern, MapStyle::Tubes,
                                 MapStyle::Rectangles, MapStyle::HugeCavern}) {
        CAPTURE(static_cast<int>(style));
        Map before = draft("Morga's Crypt");
        before.default_style = static_cast<int>(style);
        before.default_width = 60;
        before.default_height = 60;
        std::set<Point> sizes;
        for (int i = 0; i < 20; ++i) {
            Map map = before;
            make_map(random, {}, map);
            CHECK(map.encounters.size() == 12);
            CHECK(map.last_x() >= 54);
            CHECK(map.last_x() <= 66);
            CHECK(map.last_y() >= 54);
            CHECK(map.last_y() <= 66);
            sizes.insert({map.last_x(), map.last_y()});
        }
        CHECK(sizes.size() > 5);
    }
}

TEST_CASE("Rooms are shared between the themes, encounters that are ready come first") {
    vb::Random random(1);
    int ready = 0;
    for (const Map& before : drafts()) {
        CAPTURE(before.name);
        Map map = before;
        make_map(random, {}, map);
        for (const auto& theme : before.themes) {
            CAPTURE(theme->name);
            const auto there = names(map.encounters, theme->index);
            for (const auto& [name, count] : names(theme->encounters, 0)) {
                CAPTURE(name);
                ready += count;
                CHECK(there.contains(name));
                CHECK((there.contains(name) ? there.at(name) : 0) == count);
            }
        }
    }
    CHECK(ready >= 50);
}

TEST_CASE("A map may only be continued") {
    vb::Random random(1);
    const Map& before = draft("Regular Dungeon I");
    const auto count = before.encounters.size();
    Map map = before;
    make_map(random, {}, map);
    CHECK(map.encounters.size() > count);
    CHECK(cells_with_floor(map).size() > cells_with_floor(before).size());
    for (const auto& encounter : before.encounters) {
        const auto same = map.encounters.find(encounter->index);
        REQUIRE(same);
        CHECK(to_bytes(*same) == to_bytes(*encounter));
    }
    for (const Point point : cells_with_floor(before)) {
        CHECK(map.at(point.x, point.y).bottom == before.at(point.x, point.y).bottom);
        CHECK(map.at(point.x, point.y).encounter == before.at(point.x, point.y).encounter);
    }
}

TEST_CASE("The theme decides who lives in a room") {
    Map map;
    map.resize(9, 9);
    const auto theme = map.themes.add();
    theme->name = "Rats";
    theme->style = 4 + 1;  // 9 points
    theme->creatures.add()->name = "Rat";
    theme->creatures[0]->level = 2;
    theme->creatures[0]->hp = theme->creatures[0]->hp_max = 100;
    theme->items.add()->name = "Cheese";
    theme->triggers.add()->name = "Squeak";
    const auto room = map.encounters.add();
    map.at(3, 4).encounter = room->index;
    map.at(4, 4).encounter = room->index;

    vb::Random random(1);
    make_encounter(random, {}, map, *room);  // of no theme
    CHECK(room->creatures.empty());

    std::map<std::size_t, int> crowds;
    std::set<int> health;
    for (int i = 0; i < 300; ++i) {
        const Encounter blank;
        room->copy_from(blank);
        room->regen_flags = 0;
        room->set(Encounter::GenerateUponEntry, true);
        room->parent_theme = theme->index;
        make_encounter(random, {}, map, *room);
        CHECK(room->creatures.empty());
        CHECK_FALSE(room->is(Encounter::GenerateUponEntry));

        room->regen_flags = Encounter::RegenCreatures | Encounter::RegenItems |
                            Encounter::RegenTriggers | Encounter::RegenDescription;
        make_encounter(random, {}, map, *room);
        ++crowds[room->creatures.size()];
        CHECK(!room->items.empty());
        CHECK(room->items.size() <= 11);
        CHECK(room->triggers.size() == 1);
        CHECK(room->name == "Rats #1");
        REQUIRE(!room->creatures.empty());
        CHECK(room->first_entry == description_of("Rat", room->creatures.size() > 1));
        for (const auto& creature : room->creatures) {
            health.insert(creature->hp);
            CHECK(map.at(creature->map_x, creature->map_y).encounter == room->index);
        }
    }
    // Usually 9 points or a little more or less, two for every rat.
    CHECK(crowds.begin()->first == 1);
    CHECK(crowds.rbegin()->first <= 13);
    CHECK(crowds[4] + crowds[5] > 150);
    CHECK(*health.begin() == 91);
    CHECK(*health.rbegin() == 100);
}

TEST_CASE("A map is made up only once") {
    FilesInMemory files;
    Session session(files, original_tome("The Hunt"));
    session.add_ready_party();
    Game& game = session.game;
    run(start_tome(game));
    const int jungle = game.map->index;

    run(go_to_map(game, {.area = 1, .map = 4, .entry = 1}));
    REQUIRE(game.map->name == "Den of Disease");
    CHECK(game.map->at(game.tome.map_x, game.tome.map_y).bottom != 0);
    CHECK(game.map->entry_points[0]->map_x == game.tome.map_x);
    CHECK(game.map->entry_points[0]->map_y == game.tome.map_y);
    const std::string there = to_bytes(*game.map);

    run(go_to_map(game, {.area = 1, .map = jungle, .entry = 1}));
    CHECK(game.map->name == "Trapper Jungle");
    run(go_to_map(game, {.area = 1, .map = 4, .entry = 1}));
    CHECK(to_bytes(*game.map) == there);
}
