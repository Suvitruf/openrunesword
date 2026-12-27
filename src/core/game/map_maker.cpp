#include "core/game/map_maker.h"

#include <algorithm>
#include <cstddef>
#include <set>
#include <utility>
#include <vector>

#include "core/game/map_layout.h"
#include "core/game/map_walls.h"
#include "core/game/themes.h"

namespace ors::core {
namespace {

template <class Visit>
void for_every_cell(Map& map, Visit visit) {
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            visit(map.at(x, y), Point{x, y});
        }
    }
}

/// Cells where the party can come from the first ones if somebody opens the doors for it.
class Walk {
public:
    Walk(const Map& map, std::vector<Point> from)
        : map_(map), seen_(static_cast<std::size_t>((map.last_x() + 1) * (map.last_y() + 1))) {
        for (const Point& start : from) {
            come(start);
        }
        while (!edge_.empty()) {
            const Point here = edge_.back();
            edge_.pop_back();
            for (int side = 0; side < 4; ++side) {
                if (!map.has_wall(here.x, here.y, side)) {
                    come(Map::neighbour(here.x, here.y, side));
                }
            }
        }
    }

    bool has_seen(Point cell) const { return seen_[position(cell)]; }

private:
    std::size_t position(Point cell) const {
        return static_cast<std::size_t>(cell.x * (map_.last_y() + 1) + cell.y);
    }
    void come(Point cell) {
        if (!seen_[position(cell)]) {
            seen_[position(cell)] = true;
            edge_.push_back(cell);
        }
    }

    const Map& map_;
    std::vector<bool> seen_;
    std::vector<Point> edge_;
};

/// Whether the party can come to all entries and to every cell of every room. `from` is what was
/// on the map before, scripts lead there.
bool is_whole(Map& map, std::vector<Point> from) {
    std::vector<Point> goals;
    for (const auto& entry : map.entry_points) {
        goals.push_back({entry->map_x, entry->map_y});
    }
    std::set<int> rooms;
    for_every_cell(map, [&](const Cell& cell, Point point) {
        if (cell.encounter > 0) {
            goals.push_back(point);
            rooms.insert(cell.encounter);
        }
    });
    if (rooms.size() < map.encounters.size()) {
        return false;  // others took its place
    }
    if (from.empty() && !goals.empty()) {
        from.push_back(goals[0]);
    }
    const Walk walk(map, std::move(from));
    return std::all_of(goals.begin(), goals.end(), [&](Point goal) { return walk.has_seen(goal); });
}

}  // namespace

void make_map(vb::Random& random, const Ruleset& rules, Map& map) {
    const auto style = static_cast<MapStyle>(map.default_style);
    const bool append = has_bit(map.generate, Map::Append);
    std::vector<Point> old_cells;
    if (append) {
        for_every_cell(map, [&](Cell& cell, Point point) {
            if (cell.bottom > 0) {
                old_cells.push_back(point);
                if (cell.encounter == 0) {
                    cell.encounter = -1;  // a passage like any other
                }
            }
        });
    } else if (style != MapStyle::None) {
        for_every_cell(map, [](Cell& cell, Point) { cell = {.flags = 0}; });
        map.encounters.clear();
    }

    if (append || style != MapStyle::None) {
        // The original made one map. Often a part of it could not be reached. If there is
        // too little space for all the rooms, they cover each other, so every attempt gets more.
        constexpr int most_attempts = 100;
        Map draft = map;
        for (int attempt = 0; attempt < most_attempts; ++attempt) {
            map = draft;
            lay_out(random, map, style);
            build_walls(random, map);
            if (is_whole(map, old_cells)) {
                break;
            }
            ++draft.default_width;
            ++draft.default_height;
        }
    }
    map.generate = with_bit(map.generate, Map::UponEntry, false);
    spread_themes(random, rules, map);
    for_every_cell(map, [](Cell& cell, Point) { cell.encounter = std::max(cell.encounter, 0); });
}

}  // namespace ors::core
