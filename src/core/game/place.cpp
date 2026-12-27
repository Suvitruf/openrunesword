#include "core/game/place.h"

#include <array>
#include <cstddef>
#include <vector>

namespace ors::core {
namespace {

bool has(const Map& map, const Encounter& encounter) {
    return map.encounters.find(encounter.index).get() == &encounter;
}

/// Scripts change encounters on other maps too. The original always looked at the current one.
const Map& map_of(const Game& game, const Encounter& encounter) {
    if (!has(*game.map, encounter) && game.area && game.area->plot) {
        for (const auto& map : game.area->plot->maps) {
            if (has(*map, encounter)) {
                return *map;
            }
        }
    }
    return *game.map;
}

std::vector<Point> cells_of(const Map& map, int encounter) {
    std::vector<Point> cells;
    for (int y = 0; y <= map.last_y(); ++y) {
        for (int x = 0; x <= map.last_x(); ++x) {
            if (map.at(x, y).encounter == encounter) {
                cells.push_back({x, y});
            }
        }
    }
    return cells;
}

template <class T>
void place(vb::Random& random, const Map& map, const Encounter& encounter,
           const Collection<T>& others, T& object) {
    constexpr int most_tries = 100;
    constexpr std::size_t used_spots = 5;  // of the nine places in a cell, see the party
    const std::vector<Point> cells = cells_of(map, encounter.index);
    for (int i = 0; i < most_tries && !cells.empty(); ++i) {
        const Point cell = random.one_of(cells);
        object.map_x = cell.x;
        object.map_y = cell.y;
        std::array<bool, used_spots> taken{};
        for (const auto& other : others) {
            const auto spot = static_cast<std::size_t>(other->tile_spot);
            if (other.get() != &object && spot < used_spots &&
                Point{other->map_x, other->map_y} == cell) {
                taken[spot] = true;
            }
        }
        for (std::size_t spot = 0; spot < used_spots; ++spot) {
            if (!taken[spot]) {
                object.tile_spot = static_cast<int>(spot);
                return;
            }
        }
    }
}

}  // namespace

void place_creature(vb::Random& random, const Map& map, const Encounter& encounter,
                    Creature& creature) {
    place(random, map, encounter, encounter.creatures, creature);
}

void place_item(vb::Random& random, const Map& map, const Encounter& encounter, Item& item) {
    place(random, map, encounter, encounter.items, item);
}

void place_creature(Game& game, const Encounter& encounter, Creature& creature) {
    place_creature(game.random, map_of(game, encounter), encounter, creature);
}

void place_item(Game& game, const Encounter& encounter, Item& item) {
    place_item(game.random, map_of(game, encounter), encounter, item);
}

void place_new_items(Game& game, const Encounter& encounter) {
    for (const ItemPtr& item : encounter.items) {
        if (item->map_x == 0 && item->map_y == 0) {
            place_item(game, encounter, *item);
        }
    }
}

}  // namespace ors::core
