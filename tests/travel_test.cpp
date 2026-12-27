#include "core/game/travel.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <vector>

#include "core/game/clock.h"
#include "core/game/path.h"
#include "core/game/sight.h"
#include "core/game/turn.h"
#include "core/model/file_format.h"
#include "test_host.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

/// A map without walls, every cell costs `cost`.
Map open_map(int width, int height, int cost = 3) {
    Map map;
    map.resize(width - 1, height - 1);
    const auto tile = map.tiles.add();
    tile->movement_cost_code = cost;
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            map.at(x, y).bottom = tile->index;
        }
    }
    return map;
}

int add_wall_tile(Map& map, int walls) {
    const auto tile = map.tiles.add();
    tile->walls = walls;
    return tile->index;
}

std::vector<Map>& original_maps() {
    static std::vector<Map> maps;
    if (!maps.empty()) {
        return maps;
    }
    for (const auto& path : files_with(".rsa")) {
        const auto plot = from_bytes<Plot>(read_file(path));
        REQUIRE(plot.object);
        for (const auto& map : plot.object->maps) {
            maps.push_back(*map);
        }
    }
    return maps;
}

// ------------------------------------------------- The code of 2004, translated line by line

constexpr int dir_x[4]{0, 1, -1, 0};
constexpr int dir_y[4]{-1, 0, 0, 1};

struct OriginalPath {
    Point goal;
    std::vector<Point> steps;  // the last one is the first to go
};

// 2004:Dt_Main.frm:12674
OriginalPath original_find_path(const Map& map, Point start, Point move_to) {
    const auto size = static_cast<std::size_t>((map.last_x() + 1) * (map.last_y() + 1) + 2);
    std::vector<int> pxlist(size), pylist(size), llist(size);
    std::vector<int> lmap(size, 32700);
    const auto l = [&](int x, int y) -> int& {
        return lmap[static_cast<std::size_t>(y * (map.last_x() + 1) + x)];
    };
    if (start == move_to) {
        return {move_to, {}};
    }
    int sx = start.x, sy = start.y, path_found = 0;
    std::size_t num_points = 1;
    pxlist[0] = sx;
    pylist[0] = sy;
    int dx = sx - move_to.x, dy = sy - move_to.y;
    llist[0] = dx * dx + dy * dy;
    l(sx, sy) = 0;
    int total_tiles = 0, close_range = 32700, close_x = 0, close_y = 0;
    for (;;) {
        ++total_tiles;
        if (total_tiles > 250) {
            break;
        }
        std::size_t shortest = 0;
        for (std::size_t c = 0; c < num_points; ++c) {
            if (llist[c] < llist[shortest]) {
                shortest = c;
            }
        }
        sx = pxlist[shortest];
        sy = pylist[shortest];
        pxlist[shortest] = pxlist[num_points - 1];
        pylist[shortest] = pylist[num_points - 1];
        llist[shortest] = llist[num_points - 1];
        --num_points;
        const int oldmv = l(sx, sy);
        for (int dir = 0; dir < 4; ++dir) {
            if (!map.blocks_way(sx, sy, dir)) {
                const int mx = sx + dir_x[dir], my = sy + dir_y[dir];
                if (l(sx, sy) < l(mx, my)) {
                    dx = mx - move_to.x;
                    dy = my - move_to.y;
                    l(mx, my) = oldmv + 1;
                    pxlist[num_points] = mx;
                    pylist[num_points] = my;
                    llist[num_points] = dx * dx + dy * dy;
                    if (llist[num_points] < close_range) {
                        close_x = mx;
                        close_y = my;
                        close_range = llist[num_points];
                    }
                    ++num_points;
                    if (mx == move_to.x && my == move_to.y) {
                        path_found = 1;
                        break;
                    }
                    if (num_points > size - 2) {
                        path_found = -1;
                        break;
                    }
                }
            }
        }
        if (path_found != 0 || num_points == 0) {
            break;
        }
    }
    if (close_range == 32700) {
        return {start, {}};  // the original never ended here
    }
    if (path_found != 1) {
        move_to = {close_x, close_y};
    }
    OriginalPath result{move_to, {}};
    int ex = move_to.x, ey = move_to.y, nx = 0, ny = 0;
    while (ex != start.x || ey != start.y) {
        int c = 32700;
        for (int dir = 0; dir < 4; ++dir) {
            if (!map.blocks_way(ex, ey, dir)) {
                const int mx = std::clamp(ex + dir_x[dir], 0, map.last_x());
                const int my = std::clamp(ey + dir_y[dir], 0, map.last_y());
                if (l(mx, my) < c) {
                    c = l(mx, my);
                    nx = mx;
                    ny = my;
                }
            }
        }
        result.steps.push_back({ex, ey});
        ex = nx;
        ey = ny;
    }
    return result;
}

// 2004:Dt_Main.frm:12239
void original_look_around(Map& map, int mx, int my) {
    constexpr int los_dir[6][6]{{0, 0, 0, 0, -1, -1}, {0, 0, 1, 0, 0, -1}, {0, 1, 0, 1, 0, 1},
                                {1, 0, 1, 0, 1, 0},   {1, 1, 0, 1, 1, -1}, {1, 1, 1, 1, -1, -1}};
    map.at(mx, my).set(Cell::Hidden, false);
    for (int k = 0; k <= 3; ++k) {
        for (int c = 0; c <= 5; ++c) {
            int cx = mx, cy = my;
            for (int i = 0; i <= 5; ++i) {
                int cdir = los_dir[c][i];
                if ((k == 1 || k == 3) && los_dir[c][i] == 1) {
                    cdir = 2;
                }
                if ((k == 2 || k == 3) && los_dir[c][i] == 0) {
                    cdir = 3;
                }
                if (cdir == -1 || map.blocks_view(cx, cy, cdir)) {
                    break;
                }
                switch (cdir) {
                    case 0: cy = std::max(cy - 1, 0); break;
                    case 1: cx = std::min(cx + 1, map.last_x()); break;
                    case 2: cx = std::max(cx - 1, 0); break;
                    case 3: cy = std::min(cy + 1, map.last_y()); break;
                    default: break;
                }
                map.at(cx, cy).set(Cell::Hidden, false);
            }
        }
    }
}

int squared_distance(Point a, Point b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

}  // namespace

TEST_CASE("The clock counts turns, days, moons and years") {
    Tome tome;
    tome.turn = 200;
    tome.cycle = 50;
    tome.moon = 10;
    tome.year = 5000;
    advance_clock(tome);
    CHECK(tome.turn == 1);
    CHECK(tome.cycle == 1);
    CHECK(tome.moon == 1);
    CHECK(tome.year == 5001);
    advance_clock(tome);
    CHECK(tome.turn == 2);
}

TEST_CASE("It gets dark in five steps") {
    struct Range {
        int first, last, percent;
    };
    for (const auto& [first, last, percent] :
         {Range{0, 9, 80}, Range{10, 17, 60}, Range{18, 22, 40}, Range{23, 29, 20},
          Range{30, 169, 0}, Range{170, 176, 20}, Range{177, 185, 40}, Range{186, 199, 60},
          Range{200, 200, 80}}) {
        for (int turn = first; turn <= last; ++turn) {
            CAPTURE(turn);
            CHECK(darkness(turn) == percent);
        }
    }
}

TEST_CASE("The party walks around a wall") {
    Map map = open_map(5, 5);
    const int wall = add_wall_tile(map, 0b1000);  // closed below
    for (int x = 0; x < 3; ++x) {
        map.at(x, 2).top = wall;
    }
    const auto path = find_path(map, {0, 2}, {0, 3});
    REQUIRE_FALSE(path.empty());
    CHECK(path.back() == Point{0, 3});
    CHECK(path.size() == 3 + 1 + 3);  // through the nearest gap
    CHECK(path[3] == Point{3, 3});

    // A longer wall is too much for the search: it gives up after 250 cells and counts some of
    // them several times.
    Map long_wall = open_map(20, 8);
    const int tile = add_wall_tile(long_wall, 0b1000);
    for (int x = 0; x < 19; ++x) {
        long_wall.at(x, 3).top = tile;
    }
    CHECK(find_path(long_wall, {0, 0}, {0, 7}).back() == Point{0, 3});
}

TEST_CASE("The party goes to the nearest cell if the goal cannot be reached") {
    Map map = open_map(8, 3);
    const int closed = add_wall_tile(map, 0b1111);
    map.at(7, 1).top = closed;
    const auto path = find_path(map, {0, 1}, {7, 1});
    REQUIRE_FALSE(path.empty());
    CHECK(path.back() == Point{6, 1});

    // It is already there, so it stays.
    CHECK(find_path(map, {6, 1}, {7, 1}).empty());
    // A goal outside the map, and a party that cannot move at all.
    CHECK(find_path(map, {0, 0}, {-3, -3}).empty());
    CHECK(find_path(map, {7, 1}, {0, 0}).empty());
}

TEST_CASE("Paths on the maps of 2004 are the same as in the original") {
    vb::Random random(1);
    int compared = 0;
    int stayed = 0;
    for (const Map& map : original_maps()) {
        std::vector<Point> cells;
        for (int x = 0; x <= map.last_x(); ++x) {
            for (int y = 0; y <= map.last_y(); ++y) {
                if (!map.at(x, y).is_empty()) {
                    cells.push_back({x, y});
                }
            }
        }
        for (int i = 0; i < 40 && !cells.empty(); ++i) {
            const Point from =
                cells[static_cast<std::size_t>(random.below(static_cast<int>(cells.size())))];
            const Point to =
                cells[static_cast<std::size_t>(random.below(static_cast<int>(cells.size())))];
            CAPTURE(map.name);
            CAPTURE(from.x);
            CAPTURE(from.y);
            CAPTURE(to.x);
            CAPTURE(to.y);
            OriginalPath expected = original_find_path(map, from, to);
            const auto path = find_path(map, from, to);
            if (expected.goal != to &&
                squared_distance(from, to) <= squared_distance(expected.goal, to)) {
                CHECK(path.empty());
                ++stayed;
                continue;
            }
            std::reverse(expected.steps.begin(), expected.steps.end());
            CHECK(path == expected.steps);
            ++compared;
        }
    }
    MESSAGE("compared: " << compared << ", stayed: " << stayed);
    CHECK(compared > 1000);
}

TEST_CASE("The party sees the same cells as in the original") {
    const auto hide_everything = [](Map& map) {
        for (int x = 0; x <= map.last_x(); ++x) {
            for (int y = 0; y <= map.last_y(); ++y) {
                map.at(x, y).set(Cell::Hidden, true);
            }
        }
    };
    const auto visible_cells = [](const Map& map) {
        std::vector<Point> cells;
        for (int x = 0; x <= map.last_x(); ++x) {
            for (int y = 0; y <= map.last_y(); ++y) {
                if (!map.is_hidden(x, y)) {
                    cells.push_back({x, y});
                }
            }
        }
        return cells;
    };
    int compared = 0;
    for (Map& map : original_maps()) {
        for (int x = 0; x <= map.last_x(); x += 3) {
            for (int y = 0; y <= map.last_y(); y += 5) {
                if (map.at(x, y).is_empty()) {
                    continue;
                }
                CAPTURE(map.name);
                CAPTURE(x);
                CAPTURE(y);
                hide_everything(map);
                look_around(map, {x, y});
                const auto ours = visible_cells(map);
                hide_everything(map);
                original_look_around(map, x, y);
                REQUIRE(ours == visible_cells(map));
                ++compared;
            }
        }
    }
    MESSAGE("compared: " << compared);
    CHECK(compared > 1000);
}

namespace {

/// A game on a map in memory, without files.
struct Walkers {
    GameFiles files;
    TestHost host;
    Game game{files, host, 1};

    explicit Walkers(int members, Map map = open_map(40, 40)) {
        game.map = std::make_shared<Map>(std::move(map));
        for (int i = 0; i < members; ++i) {
            const auto hero = add_hero(game.tome);
            hero->map_x = 5;
            hero->map_y = 5;
        }
        game.active = game.tome.creatures[0];
        game.tome.map_x = 5;
        game.tome.map_y = 5;
    }

    /// Returns the number of steps.
    int walk() {
        int steps = 0;
        while (game.walk.moving && steps < 1000) {
            run(take_step(game));
            ++steps;
        }
        return steps;
    }
};

/// A tome of 2004 with a party of `members`.
struct Traveller {
    GameFiles files = original_files();
    TestHost host;
    Game game{files, host, 1};

    Traveller(const std::string& folder, const std::string& tome, int members) {
        const auto loaded = from_bytes<Tome>(files.read(folder + "/" + tome).value());
        REQUIRE(loaded.object);
        game.tome = std::move(*loaded.object);
        game.tome_folder = folder;
        for (int i = 0; i < members; ++i) {
            add_hero(game.tome);
        }
    }
};

}  // namespace

TEST_CASE("The party crosses a cell by thirds") {
    Walkers party(5);
    Game& game = party.game;
    const auto spots = [&] {
        std::vector<int> result;
        for (const auto& hero : game.tome.creatures) {
            CHECK(Point{hero->map_x, hero->map_y} == game.position());
            result.push_back(hero->tile_spot);
        }
        return result;
    };
    go_to_cell(game, {4, 5});
    CHECK(party.walk() == 3);
    CHECK(game.position() == Point{4, 5});
    CHECK(spots() == std::vector{0, 1, 2, 3, 4});

    // Nobody stands in the last row, so the way up is shorter by one step, but only once.
    go_to_cell(game, {4, 4});
    CHECK(party.walk() == 2);
    CHECK(spots() == std::vector{3, 4, 5, 6, 7});
    go_to_cell(game, {4, 3});  // every order begins from the same places
    CHECK(party.walk() == 2);
}

TEST_CASE("Both ways of walking take the same time") {
    std::vector<int> turns;
    for (const bool fast : {false, true}) {
        Walkers party(5);
        party.game.options.fast_move = fast;
        party.game.tome.turn = 50;
        go_to_cell(party.game, {35, 5});
        CHECK(party.walk() == (fast ? 30 : 90));
        CHECK(party.game.position() == Point{35, 5});
        turns.push_back(party.game.tome.turn);
    }
    CHECK(turns[0] > 50);
    CHECK(turns[0] == turns[1]);
}

TEST_CASE("A new goal on the way waits until the whole party is in one cell") {
    Walkers party(5);
    Game& game = party.game;
    go_to_cell(game, {10, 5});
    run(take_step(game));
    CHECK(game.walk.between_cells);
    go_to_cell(game, {6, 9});
    CHECK(party.walk() == 2 + 3 * 4);
    CHECK(game.position() == Point{6, 9});
    CHECK_FALSE(game.walk.between_cells);
}

TEST_CASE("The keyboard does not lead the party around a wall") {
    Map map = open_map(40, 40);
    map.at(5, 5).top = add_wall_tile(map, 0b0001);
    Walkers party(1, std::move(map));
    go_to_side(party.game, 0);
    CHECK_FALSE(party.game.walk.moving);
    go_to_cell(party.game, {5, 4});  // a click does
    CHECK(party.game.walk.moving);
}

TEST_CASE("The time of the day is announced") {
    Walkers party(1);
    party.game.tome.turn = 169;
    run(pass_turn(party.game));
    REQUIRE(party.host.lines.size() == 1);
    CHECK(party.host.lines[0].text == "time.dusk");
}

TEST_CASE("The party of Dragon Merchant visits every house of the village") {
    Traveller party("Tomes/DragonMerchant", "Dragon Merchant.tom", 5);
    Game& game = party.game;
    run(start_tome(game));
    REQUIRE(game.state == Game::State::Playing);
    CHECK(game.map->name == "Calm Village");
    CHECK(game.position() == Point{20, 13});
    CHECK(party.host.dialogs.empty());  // no question on arrival

    const auto village = game.map;
    int visited = 0;
    for (const auto& exit : village->entry_points) {
        if (exit->area_index == 0) {
            continue;
        }
        CAPTURE(exit->index);
        // The way inside, then the way back through the door the party stands on.
        Point outside;
        for (int side = 0; side < 4; ++side) {
            if (!village->blocks_way(exit->map_x, exit->map_y, side)) {
                outside = Map::neighbour(exit->map_x, exit->map_y, side);
            }
        }
        REQUIRE(outside != Point{});
        game.tome.map_x = outside.x;
        game.tome.map_y = outside.y;
        for (const auto& hero : game.tome.creatures) {
            hero->map_x = game.tome.map_x;
            hero->map_y = game.tome.map_y;
        }
        const auto questions = party.host.dialogs.size();
        const auto walk = [&](Point goal) {
            go_to_cell(game, goal);
            for (int i = 0; i < 500 && game.walk.moving; ++i) {
                run(take_step(game));
            }
        };
        walk({exit->map_x, exit->map_y});
        CHECK(party.host.dialogs.size() == questions + 1);
        REQUIRE(game.map->index == exit->map_index);
        const auto entry = game.map->entry_points.find(exit->entry_index);
        REQUIRE(entry);
        CHECK(game.position() == Point{entry->map_x, entry->map_y});
        CHECK(game.walk.goal == game.position());
        CHECK_FALSE(game.map->is_hidden(entry->map_x, entry->map_y));

        run(go_to_map(game, {.area = 1, .map = village->index, .entry = exit->index}));
        CHECK(game.map == village);
        ++visited;
    }
    CHECK(visited == 5);
}

TEST_CASE("An answer No leaves the party on the map, Yes ends the tome") {
    Traveller party("Tomes/The Ninth Mirror", "The Ninth Mirror.tom", 7);
    Game& game = party.game;
    run(start_tome(game));
    REQUIRE(game.state == Game::State::Playing);
    CHECK(game.position() == Point{4, 62});
    CHECK(game.tome.is(Tome::OnAdventure));

    for (const Button answer : {Button::No, Button::Yes}) {
        go_to_side(game, 0);
        for (int i = 0; i < 3; ++i) {
            run(take_step(game));
        }
        REQUIRE(game.position() == Point{4, 61});
        party.host.answer = answer;
        go_to_side(game, 3);
        while (game.walk.moving && game.state == Game::State::Playing) {
            run(take_step(game));
        }
        CHECK(party.host.dialogs.back().text.text == "exit.leave_tome");
        CHECK(game.state == (answer == Button::Yes ? Game::State::LeftTome : Game::State::Playing));
    }
    CHECK_FALSE(game.tome.is(Tome::OnAdventure));
}

TEST_CASE("A tome without a party, an area or a map is explained to the player") {
    const auto expect_refusal = [](Traveller& party, const std::string& phrase) {
        run(start_tome(party.game));
        CHECK(party.game.state == Game::State::LeftTome);
        REQUIRE(party.host.dialogs.size() == 1);
        CHECK(party.host.dialogs[0].text.text == phrase);
    };
    Traveller nobody("Tomes/The Hunt", "The Hunt.tom", 0);
    expect_refusal(nobody, "start.nobody");

    Traveller dead("Tomes/The Hunt", "The Hunt.tom", 1);
    dead.game.tome.creatures[0]->hp = 0;
    expect_refusal(dead, "start.everybody_is_dead");

    Traveller no_entry("Tomes/The Hunt", "The Hunt.tom", 1);
    no_entry.game.tome.map_index = 0;
    expect_refusal(no_entry, "start.no_entry");

    Traveller no_area("Tomes/The Hunt", "The Hunt.tom", 1);
    no_area.game.tome.area_index = 77;
    expect_refusal(no_area, "start.no_area");
}
