#include "core/game/map_walls.h"

#include <algorithm>
#include <cstddef>
#include <set>
#include <utility>
#include <vector>

namespace ors::core {
namespace {

/// What the generator uses a tile for: the field style.
enum class TileStyle {
    None,
    LeftWall,
    CornerWall,
    Floor,
    LeftArch,
    LeftDoor,
    ExitUp,
    ExitDown,
    FloorDecoration,
    WallDecoration,
    CornerArch,
};

/// Numbers of tiles. 0 is no tile at all.
struct Tiles {
    int left_wall = 0;
    int corner_wall = 0;
    int left_arch = 0;
    int room_floor = 0;
    int passage_floor = 0;
    int exit_up = 0;
    int exit_down = 0;
    std::vector<int> doors;
    std::vector<int> floor_decorations;
    std::vector<int> wall_decorations;
};

class Builder {
public:
    Builder(vb::Random& random, Map& map) : random_(random), map_(map) { choose_tiles(); }

    void build() {
        for (int x = 0; x <= map_.last_x(); ++x) {
            for (int y = 0; y <= map_.last_y(); ++y) {
                map_.at(x, y).set(Cell::Hidden, true);
                lay_floor(map_.at(x, y));
                if (map_.at(x, y).middle == 0) {
                    build_wall(x, y);
                }
            }
        }
        for (int x = 0; x < map_.last_x(); ++x) {
            for (int y = 1; y <= map_.last_y(); ++y) {
                build_door(x, y);
            }
        }
        for (const auto& entry : map_.entry_points) {
            place_entry(*entry);
        }
        const int decorations = vb::round(map_.last_x() * map_.last_y() / 50.0);
        if (!tiles_.floor_decorations.empty()) {
            for (int i = 0; i <= decorations; ++i) {
                decorate([&](Cell& cell) { return decorate_floor(cell); });
            }
        }
        if (!tiles_.wall_decorations.empty()) {
            for (int i = 0; i <= std::min(decorations, 50); ++i) {
                decorate([&](Cell& cell) { return decorate_wall(cell); });
            }
        }
    }

private:
    bool toss() { return random_.below(2) == 0; }

    int one_of(const std::vector<int>& tiles) { return tiles.empty() ? 0 : random_.one_of(tiles); }

    void choose_tiles() {
        constexpr std::size_t most = 16;
        const auto add = [](std::vector<int>& list, int tile) {
            if (list.size() < most) {
                list.push_back(tile);
            }
        };
        const auto may_replace = [&](int& chosen, int tile) {
            if (chosen == 0 || toss()) {
                chosen = tile;
            }
        };
        for (const auto& tile : map_.tiles) {
            switch (static_cast<TileStyle>(tile->style)) {
                case TileStyle::LeftWall: tiles_.left_wall = tile->index; break;
                case TileStyle::CornerWall: tiles_.corner_wall = tile->index; break;
                case TileStyle::LeftArch: tiles_.left_arch = tile->index; break;
                case TileStyle::Floor:
                    may_replace(tiles_.room_floor, tile->index);
                    may_replace(tiles_.passage_floor, tile->index);
                    break;
                case TileStyle::ExitUp: may_replace(tiles_.exit_up, tile->index); break;
                case TileStyle::ExitDown: may_replace(tiles_.exit_down, tile->index); break;
                case TileStyle::LeftDoor: add(tiles_.doors, tile->index); break;
                case TileStyle::FloorDecoration: add(tiles_.floor_decorations, tile->index); break;
                case TileStyle::WallDecoration: add(tiles_.wall_decorations, tile->index); break;
                case TileStyle::None:
                case TileStyle::CornerArch: break;
            }
        }
    }

    int area(int x, int y) const { return map_.at(x, y).encounter; }

    void lay_floor(Cell& cell) {
        if (cell.bottom == 0 && cell.encounter != 0) {
            cell.bottom = cell.encounter < 0 ? tiles_.passage_floor : tiles_.room_floor;
            cell.set(Cell::FlipBottom, toss());
        }
    }

    /// Passages are open to each other, but not at the upper edge of the map.
    static bool are_apart(int area, int other) {
        return area != other && (area >= 0 || other >= 0);
    }

    void build_wall(int x, int y) {
        const int here = area(x, y);
        bool on_left = false;
        bool on_right = false;
        if (y == 0) {
            on_left = here != 0;
            on_right = x < map_.last_x() ? here != area(x + 1, y) : here != 0;
        } else if (x == map_.last_x()) {
            on_right = here != 0;
        } else {
            on_left = are_apart(here, area(x, y - 1));
            on_right = are_apart(here, area(x + 1, y));
        }
        Cell& cell = map_.at(x, y);
        if (on_left && on_right) {
            cell.middle = tiles_.corner_wall;
        } else if (on_left || on_right) {
            cell.middle = tiles_.left_wall;
            cell.set(Cell::FlipMiddle, on_right);
        }
    }

    void build_door(int x, int y) {
        constexpr std::size_t most_doors = 500;
        Cell& cell = map_.at(x, y);
        if (cell.encounter == 0 || cell.middle == 0 || doors_.size() >= most_doors) {
            return;
        }
        const bool corner = cell.middle == tiles_.corner_wall;
        bool to_right = cell.middle != tiles_.left_wall || cell.is(Cell::FlipMiddle);
        if (corner && area(x + 1, y) == 0) {
            to_right = false;
        }
        const int there = to_right ? area(x + 1, y) : area(x, y - 1);
        if (there == 0 || !doors_.insert({cell.encounter, there}).second) {
            return;
        }
        if (corner) {  // the other wall stays
            cell.top = tiles_.left_wall;
            cell.set(to_right ? Cell::FlipMiddle : Cell::FlipTop, true);
        }
        cell.middle = tiles_.left_arch;
        if (cell.top == 0 && random_.below(100) > 5) {
            cell.top = one_of(tiles_.doors);
            cell.set(Cell::FlipTop, cell.is(Cell::FlipMiddle));
        }
    }

    /// Any cell but those at the left and at the upper edge.
    Point somewhere() { return {random_.die(map_.last_x()), random_.die(map_.last_y())}; }

    void place_entry(EntryPoint& entry) {
        const auto suits = [&](Point point) {
            const Cell& cell = map_.at(point.x, point.y);
            return cell.encounter != 0 && cell.top == 0 &&
                   (entry.style() != 1 || cell.middle == tiles_.left_wall) &&
                   (entry.style() != 2 || cell.middle == 0);
        };
        constexpr int most_tries = 1'000'000;  // the original looked for ever
        Point place = somewhere();
        for (int i = 0; i < most_tries && !suits(place); ++i) {
            place = somewhere();
        }
        if (!suits(place) || entry.style() > 2) {
            return;
        }
        entry.map_x = place.x;
        entry.map_y = place.y;
        Cell& cell = map_.at(place.x, place.y);
        if (entry.style() == 1) {
            cell.top = tiles_.exit_up;
            cell.set(Cell::FlipTop, cell.is(Cell::FlipMiddle));
        } else if (entry.style() == 2) {
            cell.top = tiles_.exit_down;
            cell.set(Cell::FlipTop, toss());
        }
    }

    template <class Put>
    void decorate(Put put) {
        constexpr int most_tries = 101;
        for (int i = 0; i < most_tries; ++i) {
            const Point place = somewhere();
            if (put(map_.at(place.x, place.y))) {
                return;
            }
        }
    }

    bool decorate_floor(Cell& cell) {
        if (cell.encounter == 0 || (cell.top != 0 && cell.middle != 0)) {
            return false;
        }
        const bool on_top = cell.top == 0;
        (on_top ? cell.top : cell.middle) = one_of(tiles_.floor_decorations);
        cell.set(on_top ? Cell::FlipTop : Cell::FlipMiddle, toss());
        return true;
    }

    bool decorate_wall(Cell& cell) {
        const bool corner = cell.middle == tiles_.corner_wall;
        if (cell.encounter <= 0 || cell.top != 0 || (cell.middle != tiles_.left_wall && !corner)) {
            return false;
        }
        cell.top = one_of(tiles_.wall_decorations);
        cell.set(Cell::FlipTop, corner ? toss() : cell.is(Cell::FlipMiddle));
        return true;
    }

    vb::Random& random_;
    Map& map_;
    Tiles tiles_;
    std::set<std::pair<int, int>> doors_;  // from one area to another
};

}  // namespace

void build_walls(vb::Random& random, Map& map) { Builder(random, map).build(); }

void remove_exit(Map& map, const std::shared_ptr<EntryPoint>& exit) {
    if (map.contains(exit->map_x, exit->map_y)) {
        Cell& cell = map.at(exit->map_x, exit->map_y);
        for (int* const number : {&cell.bottom, &cell.middle, &cell.top}) {
            const auto tile = map.tiles.find(*number);
            const auto style = tile ? static_cast<TileStyle>(tile->style) : TileStyle::None;
            if (style == TileStyle::ExitUp || style == TileStyle::ExitDown) {
                *number = 0;
            }
        }
    }
    map.entry_points.remove(exit);
}

}  // namespace ors::core
