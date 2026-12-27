// Where the party can go on a map.
#pragma once

#include <set>
#include <vector>

#include "core/model/model.h"

namespace ors::tests {

template <class Visit>
void for_every_cell(const core::Map& map, Visit visit) {
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            visit(map.at(x, y), core::Point{x, y});
        }
    }
}

inline std::set<core::Point> cells_with_floor(const core::Map& map) {
    std::set<core::Point> cells;
    for_every_cell(map, [&](const core::Cell& cell, core::Point point) {
        if (cell.bottom != 0) {
            cells.insert(point);
        }
    });
    return cells;
}

/// Opens every door like the player does, then walks everywhere.
inline std::set<core::Point> walk(core::Map map, const std::set<core::Point>& from) {
    for (int x = 0; x <= map.last_x(); ++x) {
        for (int y = 0; y <= map.last_y(); ++y) {
            core::Cell& cell = map.at(x, y);
            for (int* layer : {&cell.bottom, &cell.middle, &cell.top}) {
                const auto tile = map.tiles.find(*layer);
                if (tile && tile->is_door()) {
                    *layer = tile->swap_tile;
                }
            }
        }
    }
    std::set<core::Point> seen = from;
    std::vector<core::Point> edge(from.begin(), from.end());
    while (!edge.empty()) {
        const core::Point here = edge.back();
        edge.pop_back();
        for (int side = 0; side < 4; ++side) {
            const core::Point next = core::Map::neighbour(here.x, here.y, side);
            if (!map.blocks_way(here.x, here.y, side) && seen.insert(next).second) {
                edge.push_back(next);
            }
        }
    }
    return seen;
}

/// Exits and cells of rooms where the party never comes to. It begins on the first exit or on one
/// of these cells.
inline std::vector<core::Point> cells_out_of_reach(const core::Map& map,
                                                   std::set<core::Point> from = {}) {
    std::vector<core::Point> goals;
    for (const auto& entry : map.entry_points) {
        goals.push_back({entry->map_x, entry->map_y});
    }
    for_every_cell(map, [&](const core::Cell& cell, core::Point point) {
        if (cell.encounter != 0) {
            goals.push_back(point);
        }
    });
    if (from.empty() && !goals.empty()) {
        from.insert(goals.front());
    }
    const std::set<core::Point> seen = walk(map, from);
    std::erase_if(goals, [&](core::Point goal) { return seen.contains(goal); });
    return goals;
}

}  // namespace ors::tests
