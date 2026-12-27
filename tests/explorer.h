// Goes everywhere in a tome that nobody has seen before, because the wizard has just made it.
#pragma once

#include <doctest/doctest.h>

#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "leader.h"
#include "map_walk.h"

namespace ors::tests {

inline std::vector<int> numbers_of(const auto& objects) {
    std::vector<int> numbers;
    for (const auto& object : objects) {
        numbers.push_back(object->index);
    }
    return numbers;
}

/// The exits that lead from the map with the party to this one.
inline std::vector<int> way_to(const core::Game& game, int map) {
    const core::Collection<core::Map>& maps = game.area->plot->maps;
    std::map<int, std::vector<int>> ways{{game.map->index, {}}};
    std::deque<int> next{game.map->index};
    while (!next.empty() && !ways.contains(map)) {
        const int here = next.front();
        next.pop_front();
        for (const auto& exit : maps.find(here)->entry_points) {
            if (exit->area_index > 0 && !ways.contains(exit->map_index)) {
                std::vector<int> way = ways.at(here);
                way.push_back(exit->index);
                ways.emplace(exit->map_index, way);
                next.push_back(exit->map_index);
            }
        }
    }
    return ways.at(map);
}

inline void go_to(Leader& leader, int map) {
    for (const int exit : way_to(leader.game(), map)) {
        leader.play([&] { leader.leave_through(exit); });
    }
}

/// Every room of every map. Some drafts of 2.6.2 have rooms that are nowhere on the map.
inline void visit_everything(Leader& leader) {
    for (const int map : numbers_of(leader.game().area->plot->maps)) {
        go_to(leader, map);
        std::set<int> rooms;
        for_every_cell(*leader.game().map,
                       [&](const core::Cell& cell, core::Point) { rooms.insert(cell.encounter); });
        for (const int place : numbers_of(leader.game().map->encounters)) {
            if (rooms.contains(place)) {
                leader.play([&] { leader.travel(place); });
            }
        }
    }
}

inline int map_with(const core::Game& game, const std::string& place) {
    for (const auto& map : game.area->plot->maps) {
        for (const auto& encounter : map->encounters) {
            if (encounter->name == place) {
                return map->index;
            }
        }
    }
    FAIL("there is no such place: ", place);
    return 0;
}

}  // namespace ors::tests
