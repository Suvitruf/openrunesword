// The field of a battle: neighbours, ranges and ways.
#include "core/game/battlefield.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cstdlib>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/vb.h"

using namespace ors::core;

namespace {

std::vector<Point> all_cells() {
    std::vector<Point> cells;
    for (int row = 0; row < Field::rows; ++row) {
        for (int column = 0; column < Field::columns; ++column) {
            cells.push_back({column, row});
        }
    }
    return cells;
}

using Cells = std::set<std::pair<int, int>>;

/// Everything that is one step away.
Cells around(Point cell) {
    Cells found;
    for (const Point other : all_cells()) {
        if (other != cell && combat_range(cell, other) == 1) {
            found.emplace(other.x, other.y);
        }
    }
    return found;
}

// ------------------------------------------------- The code of 2004, translated line by line

constexpr int width = 14;
constexpr int height = 13;

int sign(int number) { return number > 0 ? 1 : number < 0 ? -1 : 0; }
int limit(int number, int highest) { return std::max(std::min(number, highest), 0); }

// 2004:Dt_Main.frm:3779
int original_range(Point from, Point to) {
    int row = from.y, col = from.x, range = 0;
    bool found = false;
    do {
        if (std::abs(row - to.y) < 2 && std::abs(col - to.x) < 2) {
            if (row - to.y == 0) {
                found = true;
            } else {
                switch (row % 2) {
                    case 0:
                        if (col - to.x > -1) {
                            found = true;
                        }
                        break;
                    default:
                        if (col - to.x < 1) {
                            found = true;
                        }
                        break;
                }
            }
        }
        range = range + 1;
        if (!found) {
            row = limit(row + sign(to.y - row), height);
            col = limit(col + sign(to.x - col), width);
        }
    } while (!found);
    return range;
}

constexpr int dir_x[6]{0, 1, -1, 0, -1, -1};
constexpr int dir_y[6]{-1, 0, 0, 1, -1, 1};

// 2004:Dt_Main.frm:12523
std::vector<Point> original_way(const Field& field, Point from, int to_col, int to_row) {
    std::vector<Point> steps;
    if (from.y == to_row && from.x == to_col) {
        return steps;
    }
    int px[501], py[501], ll[501];
    int map[width + 2][height + 2];
    int sx = from.x, sy = from.y, num_points = 1, close_x = 0, close_y = 0;
    px[0] = sx;
    py[0] = sy;
    int dx = sx - to_col, dy = sy - to_row;
    ll[0] = dx * dx + dy * dy;
    for (auto& column : map) {
        std::fill(std::begin(column), std::end(column), 32700);
    }
    map[sx][sy] = 0;
    int total = 0, close_range = 32700, found = 0;
    do {
        ++total;
        if (total > 50) {
            found = 0;
            break;
        }
        int shortest = 0;
        for (int c = 0; c < num_points; ++c) {
            if (ll[c] < ll[shortest]) {
                shortest = c;
            }
        }
        sx = px[shortest];
        sy = py[shortest];
        px[shortest] = px[num_points - 1];
        py[shortest] = py[num_points - 1];
        ll[shortest] = ll[num_points - 1];
        --num_points;
        const int old = map[sx][sy];
        for (int dir = 0; dir < 6; ++dir) {
            const int tx = dir > 3 ? dir_x[dir] + 2 * (sy % 2) : dir_x[dir];
            const int mx = sx + tx, my = sy + dir_y[dir];
            if (!Field::contains({mx, my}) || field.at({mx, my}) == Field::Taken ||
                field.at({mx, my}) == Field::Blocked) {
                continue;
            }
            if (map[sx][sy] < map[mx][my]) {
                dx = mx - to_col;
                dy = my - to_row;
                map[mx][my] = old + 1;
                px[num_points] = mx;
                py[num_points] = my;
                ll[num_points] = dx * dx + dy * dy;
                if (ll[num_points] < close_range) {
                    close_x = mx;
                    close_y = my;
                    close_range = ll[num_points];
                }
                ++num_points;
                if (mx == to_col && my == to_row) {
                    found = 1;
                    break;
                }
            }
        }
        if (num_points == 0) {
            return steps;
        }
    } while (found != 1);
    if (found == 0) {
        to_col = close_x;
        to_row = close_y;
    }
    int ex = to_col, ey = to_row, nx = 0, ny = 0;
    while (ex != from.x || ey != from.y) {
        int c = 32700;
        for (int dir = 0; dir < 6; ++dir) {
            const int tx = dir > 3 ? dir_x[dir] + 2 * (ey % 2) : dir_x[dir];
            const int mx = limit(ex + tx, width), my = limit(ey + dir_y[dir], height);
            if (map[mx][my] < c) {
                c = map[mx][my];
                nx = mx;
                ny = my;
            }
        }
        steps.push_back({ex, ey});
        ex = nx;
        ey = ny;
    }
    std::reverse(steps.begin(), steps.end());
    return steps;
}

}  // namespace

TEST_CASE("Neighbours of a cell depend on its row") {
    CHECK(around({5, 4}) == Cells{{4, 4}, {6, 4}, {5, 3}, {5, 5}, {4, 3}, {4, 5}});
    CHECK(around({5, 5}) == Cells{{4, 5}, {6, 5}, {5, 4}, {5, 6}, {6, 4}, {6, 6}});
    CHECK(around({0, 0}) == Cells{{1, 0}, {0, 1}});
    CHECK(around({14, 13}) == Cells{{13, 13}, {14, 12}});
    CHECK(combat_range({3, 3}, {3, 3}) == 1);  // there is no zero
}

TEST_CASE("Ranges on the field are the same as in the original") {
    int different = 0;
    for (const Point from : all_cells()) {
        for (const Point to : all_cells()) {
            different += combat_range(from, to) == original_range(from, to) ? 0 : 1;
        }
    }
    CHECK(different == 0);
}

TEST_CASE("Ways on the field are the same as in the original") {
    vb::Random random(1);
    const auto random_cell = [&] {
        return Point{random.below(Field::columns), random.below(Field::rows)};
    };
    int empty = 0;
    int partly = 0;
    constexpr int count = 5000;
    for (int i = 0; i < count; ++i) {
        Field field;
        const int obstacles = random.below(120);
        for (int k = 0; k < obstacles; ++k) {
            field.set(random_cell(), random.below(2) == 0 ? Field::Blocked : Field::Taken);
        }
        const Point from = random_cell();
        // Somebody who flees may look for a cell outside of the field.
        const Point to = random.below(10) == 0 ? Point{-3, -7} : random_cell();
        const auto way = find_way(field, from, to);
        CAPTURE(i);
        REQUIRE(way == original_way(field, from, to.x, to.y));
        empty += way.empty() ? 1 : 0;
        partly += !way.empty() && way.back() != to ? 1 : 0;

        Point previous = from;
        for (const Point cell : way) {
            REQUIRE(combat_range(previous, cell) == 1);
            REQUIRE(field.at(cell) == Field::Free);
            previous = cell;
        }
    }
    // Otherwise the test would not see all cases.
    CHECK(empty > count / 100);
    CHECK(partly > count / 10);
    CHECK(partly < count / 2);
}

TEST_CASE("The author of a tome draws the field column by column") {
    std::string digits(Field::size, '0');
    digits[0] = '2';   // the first column, the nearest row
    digits[13] = '1';  // the same column, the farthest row
    digits[14] = '3';  // the next column
    digits[Field::size - 1] = '2';
    Encounter encounter;
    encounter.wallpaper = "grass1.bmp|" + digits;
    const Field field = Field::of(encounter);
    CHECK(field.at({0, 0}) == Field::ForParty);
    CHECK(field.at({0, 13}) == Field::Blocked);
    CHECK(field.at({1, 0}) == Field::ForEnemies);
    CHECK(field.cells(Field::ForParty) == std::vector<Point>{{0, 0}, {14, 13}});
    CHECK(field.cells(Field::Free).size() == Field::size - 4);

    encounter.wallpaper = "grass1.bmp";
    CHECK(Field::of(encounter).cells(Field::Free).size() == Field::size);
    encounter.wallpaper = "grass1.bmp|21x";
    CHECK(Field::of(encounter).cells(Field::Free).size() == Field::size - 2);

    // The same digits come back.
    encounter.wallpaper = "cave.bmp|21x";
    field.write_to(encounter);
    CHECK(encounter.wallpaper == "cave.bmp|" + digits);
    encounter.wallpaper.clear();
    field.write_to(encounter);
    CHECK(encounter.wallpaper == "|" + digits);
    CHECK(encounter.picture().empty());
    encounter.wallpaper = "cave.bmp|" + digits;
    Field().write_to(encounter);
    CHECK(encounter.wallpaper == "cave.bmp");
}

TEST_CASE("Who stands next to a foe walks around it") {
    Field field;
    field.set({6, 4}, Field::Taken);
    const auto way = find_way(field, {5, 4}, {6, 4});
    REQUIRE(!way.empty());
    CHECK(combat_range(way.back(), {6, 4}) == 1);

    // Nobody can leave a closed place, even to come a little closer.
    Field prison;
    for (const Point cell : {Point{1, 0}, {1, 1}, {0, 2}, {1, 2}}) {
        prison.set(cell, Field::Blocked);
    }
    CHECK(find_way(prison, {0, 0}, {9, 9}).empty());
}
