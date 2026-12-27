// What the author draws on a map in the editor, without the window.
#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/model/model.h"
#include "core/vb.h"
#include "creator/brush.h"

namespace core = ors::core;
using namespace ors::creator;

using core::Cell;
using core::Point;

namespace {

constexpr int floor_tile = 1;
constexpr int wall_tile = 2;  // closes the side to the right and down, that is y + 1
constexpr int door_tile = 3;  // the same with a door
constexpr int all_sides = 0xFF;

/// 8 x 6 cells with a floor.
core::Map make_ground() {
    core::Map map;
    map.resize(7, 5);
    map.index = 1;
    for (int i = floor_tile; i <= door_tile; ++i) {
        map.tiles.add();
    }
    map.tiles.find(wall_tile)->walls = all_sides & 0x88;
    map.tiles.find(door_tile)->walls = all_sides & 0x88;
    map.tiles.find(door_tile)->chance = 50;
    for (int y = 0; y <= map.last_y(); ++y) {
        for (int x = 0; x <= map.last_x(); ++x) {
            map.at(x, y).bottom = floor_tile;
        }
    }
    return map;
}

std::shared_ptr<core::Encounter> add_encounter(core::Map& map, const Cells& cells) {
    const auto encounter = map.encounters.add();
    for (const Point cell : cells) {
        map.at(cell.x, cell.y).encounter = encounter->index;
    }
    return encounter;
}

template <class T>
Point place_of(const T& somebody) {
    return {somebody.map_x, somebody.map_y};
}

std::size_t area(const core::Map& map) {
    return static_cast<std::size_t>((map.last_x() + 1) * (map.last_y() + 1));
}

}  // namespace

TEST_CASE("A piece is a tile with its direction") {
    Cell cell;
    put_piece(cell, Layer::Bottom, {5, true});
    put_piece(cell, Layer::Middle, {6, false});
    put_piece(cell, Layer::Top, {7, true});
    CHECK(cell.bottom == 5);
    CHECK(cell.middle == 6);
    CHECK(cell.top == 7);
    CHECK(cell.flags == (Cell::Hidden | Cell::FlipBottom | Cell::FlipTop));
    CHECK(piece_at(cell, Layer::Bottom) == Piece{5, true});
    CHECK(piece_at(cell, Layer::Middle) == Piece{6, false});
    CHECK(piece_at(cell, Layer::Top) == Piece{7, true});

    put_piece(cell, Layer::Bottom, {0, true});  // nothing has no direction
    CHECK(piece_at(cell, Layer::Bottom) == Piece{});
    CHECK(cell.is(Cell::Hidden));
}

TEST_CASE("A brush covers one cell or a square") {
    const core::Map map = make_ground();
    CHECK(cells_under(map, {3, 3}, 1) == Cells{{3, 3}});
    CHECK(cells_under(map, {3, 3}, 3).size() == 9);
    CHECK(cells_under(map, {3, 3}, 5).size() == 25);
    CHECK(cells_under(map, {0, 0}, 3) == Cells{{0, 0}, {1, 0}, {0, 1}, {1, 1}});
    CHECK(cells_under(map, {-1, 2}, 1).empty());
    CHECK(cells_under(map, {8, 5}, 3) == Cells{{7, 4}, {7, 5}});
}

TEST_CASE("A quick mouse leaves no gaps") {
    CHECK(cells_between({2, 2}, {2, 2}) == Cells{{2, 2}});
    CHECK(cells_between({0, 0}, {3, 0}) == Cells{{0, 0}, {1, 0}, {2, 0}, {3, 0}});
    CHECK(cells_between({3, 3}, {1, 1}) == Cells{{3, 3}, {2, 2}, {1, 1}});
    const Cells line = cells_between({1, 7}, {9, 2});
    CHECK(line.front() == Point{1, 7});
    CHECK(line.back() == Point{9, 2});
    for (std::size_t i = 1; i < line.size(); ++i) {
        CHECK(std::abs(line[i].x - line[i - 1].x) <= 1);
        CHECK(std::abs(line[i].y - line[i - 1].y) <= 1);
    }
}

TEST_CASE("Cells with the same tile are filled up to other ones") {
    core::Map map = make_ground();
    for (int y = 0; y <= map.last_y(); ++y) {
        map.at(3, y).bottom = wall_tile;
    }
    CHECK(cells_alike(map, {0, 0}, Layer::Bottom).size() == 18);
    CHECK(cells_alike(map, {5, 5}, Layer::Bottom).size() == 24);
    CHECK(cells_alike(map, {3, 0}, Layer::Bottom).size() == 6);
    CHECK(cells_alike(map, {0, 0}, Layer::Top).size() == area(map));  // nothing is a tile too
    CHECK(cells_alike(map, {0, 9}, Layer::Bottom).empty());

    map.at(3, 2).bottom = floor_tile;  // a gap
    CHECK(cells_alike(map, {0, 0}, Layer::Bottom).size() == 43);
    map.at(3, 2).set(Cell::FlipBottom, true);  // the direction does not matter
    CHECK(cells_alike(map, {0, 0}, Layer::Bottom).size() == 43);
}

TEST_CASE("A room ends at walls, at doors and at other encounters") {
    core::Map map = make_ground();
    CHECK(room_around(map, {2, 2}).size() == area(map));
    for (int x = 0; x <= map.last_x(); ++x) {
        map.at(x, 2).middle = wall_tile;
    }
    CHECK(room_around(map, {0, 0}).size() == 24);  // three rows
    CHECK(room_around(map, {0, 3}).size() == 24);
    map.at(4, 2).middle = door_tile;
    CHECK(room_around(map, {0, 0}).size() == 24);
    map.at(4, 2).middle = 0;
    CHECK(room_around(map, {0, 0}).size() == area(map));

    add_encounter(map, {{4, 3}});  // it stands in the gap
    CHECK(room_around(map, {0, 0}).size() == 24);
    CHECK(room_around(map, {4, 3}) == Cells{{4, 3}});

    map.at(6, 5) = Cell{};  // nobody can go there
    CHECK(room_around(map, {0, 5}).size() == 22);
}

TEST_CASE("Where a tile and an encounter are") {
    core::Map map = make_ground();
    map.at(2, 1).middle = wall_tile;
    map.at(5, 4).top = wall_tile;
    CHECK(cells_with_tile(map, wall_tile) == Cells{{2, 1}, {5, 4}});
    CHECK(cells_with_tile(map, floor_tile).size() == area(map));
    const auto encounter = add_encounter(map, {{1, 1}, {0, 5}});
    CHECK(cells_of_encounter(map, encounter->index) == Cells{{1, 1}, {0, 5}});
}

TEST_CASE("A stamp puts only the tiles that it has") {
    core::Map map = make_ground();
    map.at(1, 1).middle = wall_tile;
    map.at(1, 1).set(Cell::FlipMiddle, true);
    map.at(2, 2).bottom = 0;
    map.at(2, 2).top = door_tile;
    map.at(2, 2).encounter = 9;
    map.at(1, 1).set(Cell::Hidden, false);

    const Stamp stamp(map, {2, 2}, {1, 1});  // corners in any order
    CHECK_FALSE(stamp.empty());
    CHECK(stamp.width() == 2);
    CHECK(stamp.height() == 2);
    CHECK(stamp.corner_for({5, 5}) == Point{4, 4});

    map.at(5, 4).bottom = wall_tile;
    stamp.put(map, {4, 3});
    CHECK(piece_at(map.at(4, 3), Layer::Middle) == Piece{wall_tile, true});
    CHECK(map.at(4, 3).bottom == floor_tile);
    CHECK(map.at(4, 3).is(Cell::Hidden));  // the fog is not a part of it
    CHECK(map.at(5, 4).bottom == wall_tile);
    CHECK(map.at(5, 4).top == door_tile);
    CHECK(map.at(5, 4).encounter == 0);

    stamp.put(map, {7, 5});  // the rest is outside
    CHECK(map.at(7, 5).middle == wall_tile);
    stamp.put(map, {-1, -1});
    CHECK(map.at(0, 0).top == door_tile);

    CHECK(Stamp().empty());
    CHECK(Stamp(map, {-5, -5}, {20, 20}).width() == 8);
    CHECK(Stamp(map, {-5, -5}, {-1, 3}).empty());
}

TEST_CASE("Several creatures stand side by side") {
    core::Map map = make_ground();
    const auto encounter = add_encounter(map, {{2, 2}, {3, 2}});
    std::vector<int> spots;
    for (int i = 0; i < 6; ++i) {
        const auto creature = encounter->creatures.add();
        stand(*encounter, *creature, {2, 2});
        CHECK(place_of(*creature) == Point{2, 2});
        CHECK(is_on_map(map, *encounter, *creature));
        spots.push_back(creature->tile_spot);
    }
    CHECK(spots == std::vector{0, 1, 2, 3, 4, 0});  // there are only five

    core::Creature& last = *encounter->creatures[5];
    stand(*encounter, last, {3, 2}, 7);
    CHECK(last.tile_spot == 7);
    stand(*encounter, last, {3, 2}, 7);  // its own spot is free
    CHECK(last.tile_spot == 7);

    // Things have spots of their own.
    const auto item = encounter->items.add();
    stand(*encounter, *item, {2, 2}, 3);
    CHECK(item->tile_spot == 3);
    const auto other = encounter->items.add();
    stand(*encounter, *other, {2, 2}, 3);
    CHECK(other->tile_spot == 0);
}

TEST_CASE("Whoever loses the ground moves to other cells of the encounter") {
    core::Map map = make_ground();
    core::vb::Random random;
    const auto wolves = add_encounter(map, {{1, 1}, {2, 1}, {3, 1}});
    const auto wolf = wolves->creatures.add();
    const auto bone = wolves->items.add();
    const auto ambush = wolves->creatures.add();  // it stands nowhere
    stand(*wolves, *wolf, {2, 1});
    stand(*wolves, *bone, {3, 1});
    ambush->map_x = 0;
    ambush->map_y = 0;

    const Owners before(map);
    SUBCASE("if there are any") {
        map.at(2, 1).encounter = 0;
        before.settle(random, map);
        CHECK(is_on_map(map, *wolves, *wolf));
        CHECK(place_of(*wolf) != Point{2, 1});
        CHECK(place_of(*bone) == Point{3, 1});
        CHECK(place_of(*ambush) == Point{0, 0});
    }
    SUBCASE("or stays where it was") {
        for (int x = 1; x <= 3; ++x) {
            map.at(x, 1).encounter = 0;
        }
        before.settle(random, map);
        CHECK(place_of(*wolf) == Point{2, 1});
        CHECK(place_of(*bone) == Point{3, 1});

        // New ground brings everybody back.
        const Owners empty(map);
        map.at(6, 4).encounter = wolves->index;
        empty.settle(random, map);
        CHECK(place_of(*wolf) == Point{6, 4});
        CHECK(place_of(*bone) == Point{6, 4});
        CHECK(place_of(*ambush) == Point{6, 4});
    }
    SUBCASE("if another one takes the ground") {
        const auto bears = map.encounters.add();
        const auto bear = bears->creatures.add();
        map.at(3, 1).encounter = bears->index;
        before.settle(random, map);
        CHECK(place_of(*bear) == Point{3, 1});
        CHECK(is_on_map(map, *wolves, *bone));
        CHECK(place_of(*bone) != Point{3, 1});
        CHECK(place_of(*wolf) == Point{2, 1});
    }
}

TEST_CASE("Everybody comes to the encounter") {
    core::Map map = make_ground();
    core::vb::Random random;
    const auto wolves = add_encounter(map, {{5, 5}, {6, 5}});
    const auto here = wolves->creatures.add();
    const auto away = wolves->creatures.add();
    const auto bone = wolves->items.add();
    stand(*wolves, *here, {5, 5}, 4);
    stand(*wolves, *away, {0, 3});
    gather(random, map, *wolves);
    CHECK(place_of(*here) == Point{5, 5});
    CHECK(here->tile_spot == 4);
    CHECK(is_on_map(map, *wolves, *away));
    CHECK(is_on_map(map, *wolves, *bone));
}
