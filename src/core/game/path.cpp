#include "core/game/path.h"

#include <algorithm>
#include <cstddef>

namespace ors::core {
namespace {

constexpr int not_reached = 32700;

int squared_distance(Point a, Point b) {
    const int dx = a.x - b.x;
    const int dy = a.y - b.y;
    return dx * dx + dy * dy;
}

}  // namespace

// 2004:Dt_Main.frm:12674. A greedy search: it always goes on from the cell that is nearest to the
// goal as the crow flies, and gives up after 250 cells. It may come to the same cell several times.
std::vector<Point> find_path(const Map& map, Point from, Point to) {
    struct Open {
        Point cell;
        int distance;
    };
    std::vector<Open> open{{from, squared_distance(from, to)}};
    const auto width = static_cast<std::size_t>(map.last_x() + 1);
    std::vector<int> steps(width * static_cast<std::size_t>(map.last_y() + 1), not_reached);
    const auto steps_to = [&](Point cell) -> int& {
        return steps[static_cast<std::size_t>(cell.y) * width + static_cast<std::size_t>(cell.x)];
    };
    steps_to(from) = 0;

    // The original did not compare with the cell where the party stands, and walked away from it
    // even if every other cell is farther from the goal.
    Open nearest = open.front();
    bool found = from == to;

    constexpr int most_cells = 250;
    bool too_many = false;  // only happens on tiny maps
    for (int count = 0; count < most_cells && !open.empty() && !found && !too_many; ++count) {
        const auto best =
            std::min_element(open.begin(), open.end(),
                             [](const Open& a, const Open& b) { return a.distance < b.distance; });
        const Point cell = best->cell;
        *best = open.back();
        open.pop_back();

        const int next_step = steps_to(cell) + 1;
        for (int side = 0; side < 4 && !found && !too_many; ++side) {
            if (map.blocks_way(cell.x, cell.y, side)) {
                continue;
            }
            const Point next = Map::neighbour(cell.x, cell.y, side);
            if (next_step > steps_to(next)) {
                continue;
            }
            steps_to(next) = next_step;
            open.push_back({next, squared_distance(next, to)});
            if (open.back().distance < nearest.distance) {
                nearest = open.back();
            }
            found = next == to;
            too_many = open.size() > steps.size();
        }
    }

    // Back from the goal along the smallest numbers of steps.
    std::vector<Point> path;
    for (Point cell = found ? to : nearest.cell; cell != from;) {
        path.push_back(cell);
        Point previous = cell;
        for (int side = 0; side < 4; ++side) {
            if (!map.blocks_way(cell.x, cell.y, side)) {
                const Point next = Map::neighbour(cell.x, cell.y, side);
                if (steps_to(next) < steps_to(previous)) {
                    previous = next;
                }
            }
        }
        if (previous == cell) {
            return {};  // cannot happen: every reached cell has a neighbour with a smaller number
        }
        cell = previous;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

}  // namespace ors::core
