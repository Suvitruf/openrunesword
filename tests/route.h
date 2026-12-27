// The best way for a party that knows the map. The game itself leads it only to near places.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <queue>
#include <utility>
#include <vector>

#include "core/model/model.h"

namespace ors::tests {

/// The closed doors that the party has to open for a step to this side, in the order of the game:
/// it finds the doors of this cell first, then those of the left one and of the lower one.
inline std::vector<std::shared_ptr<core::Tile>> doors_to(const core::Map& map, core::Point cell,
                                                         int side) {
    std::vector<std::shared_ptr<core::Tile>> doors;
    if (!map.blocks_way(cell.x, cell.y, side) || map.has_wall(cell.x, cell.y, side)) {
        return doors;
    }
    const core::Point owner = side >= 2 ? core::Map::neighbour(cell.x, cell.y, side) : cell;
    for (const core::Point point :
         {cell, core::Point{cell.x - 1, cell.y}, core::Point{cell.x, cell.y + 1}}) {
        if (map.contains(point.x, point.y)) {
            const core::Cell& place = map.at(point.x, point.y);
            for (const int number : {place.bottom, place.middle, place.top}) {
                if (auto tile = map.tiles.find(number); tile && tile->is_door()) {
                    doors.push_back(std::move(tile));
                }
            }
        }
        if (point == owner) {
            break;
        }
    }
    return doors;
}

/// Some places move the party to another cell of the same map as soon as it steps on them.
inline core::Point landing(const core::Map& map, core::Point cell) {
    constexpr int number = 29;  // the parameter after it
    const auto encounter = map.encounter_at(cell.x, cell.y);
    if (encounter && encounter->is_active()) {
        for (const core::TriggerPtr& trigger : encounter->triggers) {
            const auto& statements = trigger->statements;
            const auto first = std::find_if(
                statements.begin(), statements.end(),
                [](const auto& statement) { return statement.op() != core::Op::PlaySound; });
            if (trigger->event() == core::Event::PostEnterEncounter && first != statements.end()) {
                const auto& b = first->b;
                if (first->op() == core::Op::MoveParty && b[5] == map.index && b[0] == number &&
                    b[3] == number) {
                    return {b[1], b[4]};
                }
            }
        }
    }
    return cell;
}

/// Whoever stops there is asked to leave the map.
inline bool is_exit(const core::Map& map, core::Point cell) {
    return std::any_of(map.entry_points.begin(), map.entry_points.end(), [&](const auto& entry) {
        return core::Point{entry->map_x, entry->map_y} == cell;
    });
}

inline bool has_enemies(const core::Map& map, core::Point cell) {
    const auto encounter = map.encounter_at(cell.x, cell.y);
    return encounter && encounter->is_active() && encounter->is(core::Encounter::CanFight) &&
           std::any_of(encounter->creatures.begin(), encounter->creatures.end(),
                       [](const core::CreaturePtr& creature) { return creature->is_alive(); });
}

/// The cells to step on up to the nearest goal, empty if there is no way. It is better to walk
/// around enemies and closed doors. `price` tells how many steps a door is worth, a negative number
/// if nobody can open it.
inline std::vector<core::Point> find_route(const core::Map& map, core::Point from,
                                           const std::function<bool(core::Point)>& is_goal,
                                           const std::function<int(const core::Tile&)>& price) {
    constexpr int far_away = std::numeric_limits<int>::max();
    constexpr int price_of_enemies = 40;
    const auto height = static_cast<std::size_t>(map.last_y() + 1);
    const auto number = [&](core::Point cell) {
        return static_cast<std::size_t>(cell.x) * height + static_cast<std::size_t>(cell.y);
    };
    std::vector<int> costs(static_cast<std::size_t>(map.last_x() + 1) * height, far_away);
    std::vector<core::Point> previous(costs.size());
    std::vector<core::Point> steps(costs.size());  // others than the landings
    using Open = std::pair<int, core::Point>;
    std::priority_queue<Open, std::vector<Open>, std::greater<>> edge;
    costs[number(from)] = 0;
    edge.emplace(0, from);
    while (!edge.empty()) {
        const auto [cost, here] = edge.top();
        edge.pop();
        if (cost > costs[number(here)]) {
            continue;
        }
        if (here != from && is_goal(here)) {
            std::vector<core::Point> route;
            for (core::Point cell = here; cell != from; cell = previous[number(cell)]) {
                route.push_back(steps[number(cell)]);
            }
            std::reverse(route.begin(), route.end());
            return route;
        }
        for (int side = 0; side < 4; ++side) {
            const auto doors = doors_to(map, here, side);
            if (doors.empty() ? map.blocks_way(here.x, here.y, side)
                              : std::any_of(doors.begin(), doors.end(),
                                            [&](const auto& door) { return price(*door) < 0; })) {
                continue;
            }
            int step = 1;
            for (const auto& door : doors) {
                step += price(*door);
            }
            const core::Point neighbour = core::Map::neighbour(here.x, here.y, side);
            const core::Point next = landing(map, neighbour);
            step += has_enemies(map, neighbour) ? price_of_enemies : 0;
            if (cost + step < costs[number(next)]) {
                costs[number(next)] = cost + step;
                previous[number(next)] = here;
                steps[number(next)] = neighbour;
                edge.emplace(cost + step, next);
            }
        }
    }
    return {};
}

}  // namespace ors::tests
