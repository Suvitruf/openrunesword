#include "creator/brush.h"

#include <algorithm>
#include <cstdlib>

#include "core/game/place.h"

namespace ors::creator {
namespace {

using core::Cell;
using core::Point;

/// Calls look(cell, point) for the whole map.
void for_all_cells(const core::Map& map, auto&& look) {
    for (int y = 0; y <= map.last_y(); ++y) {
        for (int x = 0; x <= map.last_x(); ++x) {
            look(map.at(x, y), Point{x, y});
        }
    }
}

/// The cell and everything that is connected with it. `goes_on` decides about a way from one cell
/// through one of its sides to the next one.
Cells spread(const core::Map& map, Point start, auto&& goes_on) {
    if (!map.contains(start.x, start.y)) {
        return {};
    }
    const int columns = map.last_x() + 1;
    std::vector<bool> known(static_cast<std::size_t>(columns * (map.last_y() + 1)));
    const auto is_new = [&](Point cell) {
        const auto position = static_cast<std::size_t>(cell.y * columns + cell.x);
        const bool result = !known[position];
        known[position] = true;
        return result;
    };
    Cells found{start};
    is_new(start);
    for (std::size_t i = 0; i < found.size(); ++i) {
        const Point cell = found[i];
        for (int side = 0; side < 4; ++side) {
            const Point next = core::Map::neighbour(cell.x, cell.y, side);
            if (map.contains(next.x, next.y) && goes_on(cell, side, next) && is_new(next)) {
                found.push_back(next);
            }
        }
    }
    return found;
}

template <class T>
void stand_beside(const core::Collection<T>& others, T& object, Point cell, int spot) {
    // The game has nine spots for creatures on a cell and five for things, but it gives only the
    // first five to anybody. 2004:Random.bas:2339
    constexpr int used_spots = 5;
    const auto is_free = [&](int wanted) {
        return std::ranges::none_of(others, [&](const auto& other) {
            return other.get() != &object && other->tile_spot == wanted &&
                   Point{other->map_x, other->map_y} == cell;
        });
    };
    for (int next = 0; next < used_spots && !is_free(spot); ++next) {
        spot = is_free(next) ? next : spot;
    }
    object.map_x = cell.x;
    object.map_y = cell.y;
    object.tile_spot = spot;
}

}  // namespace

Piece piece_at(const Cell& cell, Layer layer) {
    switch (layer) {
        case Layer::Bottom: return {cell.bottom, cell.is(Cell::FlipBottom)};
        case Layer::Middle: return {cell.middle, cell.is(Cell::FlipMiddle)};
        default: return {cell.top, cell.is(Cell::FlipTop)};
    }
}

void put_piece(Cell& cell, Layer layer, Piece piece) {
    const bool flipped = piece.tile != 0 && piece.flipped;
    switch (layer) {
        case Layer::Bottom:
            cell.bottom = piece.tile;
            cell.set(Cell::FlipBottom, flipped);
            break;
        case Layer::Middle:
            cell.middle = piece.tile;
            cell.set(Cell::FlipMiddle, flipped);
            break;
        default:
            cell.top = piece.tile;
            cell.set(Cell::FlipTop, flipped);
            break;
    }
}

// ------------------------------------------------------------------------------- Cells

Cells cells_under(const core::Map& map, Point middle, int width) {
    Cells cells;
    const int side = width / 2;
    for (int y = middle.y - side; y <= middle.y + side; ++y) {
        for (int x = middle.x - side; x <= middle.x + side; ++x) {
            if (map.contains(x, y)) {
                cells.push_back({x, y});
            }
        }
    }
    return cells;
}

Cells cells_between(Point from, Point to) {
    const int steps = std::max(std::abs(to.x - from.x), std::abs(to.y - from.y));
    Cells cells{from};
    for (int i = 1; i <= steps; ++i) {
        const auto part = [&](int begin, int end) {
            const double way = static_cast<double>(end - begin) * i / steps;
            return begin + core::vb::round(way);
        };
        cells.push_back({part(from.x, to.x), part(from.y, to.y)});
    }
    return cells;
}

Cells cells_alike(const core::Map& map, Point start, Layer layer) {
    return spread(map, start, [&](Point cell, int, Point next) {
        return piece_at(map.at(cell.x, cell.y), layer).tile ==
               piece_at(map.at(next.x, next.y), layer).tile;
    });
}

Cells room_around(const core::Map& map, Point start) {
    return spread(map, start, [&](Point cell, int side, Point next) {
        return !map.blocks_way(cell.x, cell.y, side) &&
               map.at(cell.x, cell.y).encounter == map.at(next.x, next.y).encounter;
    });
}

Cells cells_with_tile(const core::Map& map, int tile) {
    Cells cells;
    for_all_cells(map, [&](const Cell& cell, Point place) {
        if (cell.bottom == tile || cell.middle == tile || cell.top == tile) {
            cells.push_back(place);
        }
    });
    return cells;
}

Cells cells_of_encounter(const core::Map& map, int encounter) {
    Cells cells;
    for_all_cells(map, [&](const Cell& cell, Point place) {
        if (cell.encounter == encounter) {
            cells.push_back(place);
        }
    });
    return cells;
}

// ------------------------------------------------------------------------------- Stamps

Stamp::Stamp(const core::Map& map, Point one, Point other) {
    const Point from{std::max(std::min(one.x, other.x), 0), std::max(std::min(one.y, other.y), 0)};
    const Point to{std::min(std::max(one.x, other.x), map.last_x()),
                   std::min(std::max(one.y, other.y), map.last_y())};
    width_ = std::max(to.x - from.x + 1, 0);
    height_ = std::max(to.y - from.y + 1, 0);
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            cells_.push_back(map.at(from.x + x, from.y + y));
        }
    }
}

void Stamp::put(core::Map& map, Point corner) const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            const Point place{corner.x + x, corner.y + y};
            if (!map.contains(place.x, place.y)) {
                continue;
            }
            for (const Layer layer : all_layers) {
                if (const Piece piece = piece_at(at(x, y), layer); piece.tile != 0) {
                    put_piece(map.at(place.x, place.y), layer, piece);
                }
            }
        }
    }
}

// ------------------------------------------------------------------------ Inhabitants

void stand(const core::Encounter& encounter, core::Creature& creature, Point cell, int spot) {
    stand_beside(encounter.creatures, creature, cell, spot);
}

void stand(const core::Encounter& encounter, core::Item& item, Point cell, int spot) {
    stand_beside(encounter.items, item, cell, spot);
}

void gather(core::vb::Random& random, const core::Map& map, core::Encounter& encounter) {
    for (const auto& creature : encounter.creatures) {
        if (!is_on_map(map, encounter, *creature)) {
            core::place_creature(random, map, encounter, *creature);
        }
    }
    for (const auto& item : encounter.items) {
        if (!is_on_map(map, encounter, *item)) {
            core::place_item(random, map, encounter, *item);
        }
    }
}

Owners::Owners(const core::Map& map) : last_x_(map.last_x()), last_y_(map.last_y()) {
    for_all_cells(map, [&](const Cell& cell, Point) { encounters_.push_back(cell.encounter); });
}

int Owners::at(int x, int y) const {
    const bool is_inside = x >= 0 && y >= 0 && x <= last_x_ && y <= last_y_;
    return is_inside ? encounters_[static_cast<std::size_t>(y * (last_x_ + 1) + x)] : 0;
}

void Owners::settle(core::vb::Random& random, const core::Map& map) const {
    for (const auto& encounter : map.encounters) {
        if (std::ranges::find(encounters_, encounter->index) == encounters_.end()) {
            gather(random, map, *encounter);
            continue;
        }
        const auto has_lost_cell = [&](const auto& object) {
            return at(object.map_x, object.map_y) == encounter->index &&
                   !is_on_map(map, *encounter, object);
        };
        for (const auto& creature : encounter->creatures) {
            if (has_lost_cell(*creature)) {
                core::place_creature(random, map, *encounter, *creature);
            }
        }
        for (const auto& item : encounter->items) {
            if (has_lost_cell(*item)) {
                core::place_item(random, map, *encounter, *item);
            }
        }
    }
}

}  // namespace ors::creator
