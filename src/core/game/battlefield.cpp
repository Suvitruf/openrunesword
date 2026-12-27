#include "core/game/battlefield.h"

#include <algorithm>
#include <cstdlib>
#include <string>
#include <string_view>

#include "core/text.h"

namespace ors::core {
namespace {

/// The six neighbours in the order in which the search looks at them. Some may be outside.
std::array<Point, 6> neighbours(Point cell) {
    // In the next row there are two: straight ahead and this one.
    const int other = cell.y % 2 == 0 ? cell.x - 1 : cell.x + 1;
    return {{{cell.x, cell.y - 1},
             {cell.x + 1, cell.y},
             {cell.x - 1, cell.y},
             {cell.x, cell.y + 1},
             {other, cell.y - 1},
             {other, cell.y + 1}}};
}

bool are_neighbours(Point from, Point to) {
    if (std::abs(from.y - to.y) > 1 || std::abs(from.x - to.x) > 1) {
        return false;
    }
    if (from.y == to.y) {
        return true;
    }
    return from.y % 2 == 0 ? from.x >= to.x : from.x <= to.x;
}

int step_towards(int from, int to, int highest) {
    return std::clamp(from + (to > from ? 1 : to < from ? -1 : 0), 0, highest);
}

int squared_distance(Point a, Point b) {
    const int dx = a.x - b.x;
    const int dy = a.y - b.y;
    return dx * dx + dy * dy;
}

}  // namespace

std::string_view wallpaper_of_tiles(const Map& map, Point place) {
    const Cell& cell = map.at(place.x, place.y);
    for (const int number : {cell.middle, cell.top, cell.bottom}) {
        const auto tile = map.tiles.find(number);
        // By its number as in 2.6.4, not by its place in the list. In files of the original it is
        // the same, but an author may remove a set.
        const auto set = tile ? map.tile_sets.find(tile->tile_set) : nullptr;
        if (set && !set->picture.empty()) {
            return set->picture;
        }
    }
    return {};
}

Field Field::of(const Encounter& encounter) {
    Field field;
    const std::string_view digits = part_of(encounter.wallpaper, 2);
    std::size_t next = 0;
    for (int column = 0; column < columns; ++column) {
        for (int row = 0; row < rows; ++row, ++next) {
            if (next < digits.size() && digits[next] >= '0' && digits[next] <= '9') {
                field.set({column, row}, digits[next] - '0');
            }
        }
    }
    return field;
}

void Field::write_to(Encounter& encounter) const {
    std::string digits;
    for (int column = 0; column < columns; ++column) {
        for (int row = 0; row < rows; ++row) {
            digits += static_cast<char>('0' + at({column, row}));
        }
    }
    const bool is_empty = digits.find_first_not_of('0') == std::string::npos;
    encounter.wallpaper = std::string(encounter.picture());
    if (!is_empty) {
        encounter.wallpaper += "|" + digits;
    }
}

std::vector<Point> Field::cells(int ground) const {
    std::vector<Point> found;
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (at({column, row}) == ground) {
                found.push_back({column, row});
            }
        }
    }
    return found;
}

int combat_range(Point from, Point to) {
    int range = 1;
    // Nobody stands outside the field, the limit is for a script that puts someone there.
    constexpr int longest = 100;
    while (!are_neighbours(from, to) && range < longest) {
        from.y = step_towards(from.y, to.y, Field::rows - 1);
        from.x = step_towards(from.x, to.x, Field::columns - 1);
        ++range;
    }
    return range;
}

// A greedy search like the one on the map: it always goes on from the cell that is nearest to the
// goal as the crow flies, and gives up after 50 cells. It may come to the same cell several times.
std::vector<Point> find_way(const Field& field, Point from, Point to) {
    if (from == to || !Field::contains(from)) {
        return {};
    }
    constexpr int not_reached = 32700;
    constexpr int most_cells = 50;
    struct Open {
        Point cell;
        int distance;
    };
    std::vector<Open> open{{from, squared_distance(from, to)}};
    std::array<int, Field::size> steps{};
    steps.fill(not_reached);
    const auto steps_to = [&](Point cell) -> int& { return steps[Field::position(cell)]; };
    steps_to(from) = 0;

    // The cell where the creature stands does not count, so one that is next to its goal walks
    // around it.
    Open nearest{from, not_reached};
    bool found = false;
    for (int count = 0; count < most_cells && !found; ++count) {
        const auto best =
            std::min_element(open.begin(), open.end(),
                             [](const Open& a, const Open& b) { return a.distance < b.distance; });
        const Point cell = best->cell;
        *best = open.back();
        open.pop_back();

        for (const Point next : neighbours(cell)) {
            if (!Field::contains(next) || field.at(next) == Field::Blocked ||
                field.at(next) == Field::Taken || steps_to(cell) >= steps_to(next)) {
                continue;
            }
            steps_to(next) = steps_to(cell) + 1;
            open.push_back({next, squared_distance(next, to)});
            if (open.back().distance < nearest.distance) {
                nearest = open.back();
            }
            if (next == to) {
                found = true;
                break;
            }
        }
        if (open.empty()) {
            return {};  // locked in: the original does not go even a part of the way
        }
    }

    // Back from the goal along the smallest numbers of steps.
    std::vector<Point> way;
    for (Point cell = found ? to : nearest.cell; cell != from;) {
        way.push_back(cell);
        Point previous = cell;
        for (const Point next : neighbours(cell)) {
            if (Field::contains(next) && steps_to(next) < steps_to(previous)) {
                previous = next;
            }
        }
        if (previous == cell) {
            return {};  // cannot happen: every reached cell has a neighbour with a smaller number
        }
        cell = previous;
    }
    std::reverse(way.begin(), way.end());
    return way;
}

}  // namespace ors::core
