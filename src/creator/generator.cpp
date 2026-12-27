#include "creator/generator.h"

#include <algorithm>
#include <array>

#include "core/game/map_layout.h"
#include "core/game/map_maker.h"
#include "core/game/themes.h"
#include "core/game/treasure.h"

namespace ors::creator {
namespace {

/// Those who are still there return to their places.
template <class T>
void restore_places(const core::Collection<T>& before, const core::Collection<T>& now) {
    for (const auto& former : before) {
        if (const auto same = now.find(former->index)) {
            same->map_x = former->map_x;
            same->map_y = former->map_y;
            same->tile_spot = former->tile_spot;
        }
    }
}

}  // namespace

bool can_be_built(const core::Map& map) {
    constexpr std::array styles{1, 2, 3};
    return map.default_style == static_cast<int>(core::MapStyle::None) ||
           std::ranges::all_of(styles, [&](int style) {
               return std::ranges::any_of(map.tiles,
                                          [&](const auto& tile) { return tile->style == style; });
           });
}

Share share_of(const core::Map& map, const core::Theme& theme) {
    Share share;
    for (const auto& encounter : map.encounters) {
        share.own += encounter->parent_theme == theme.index ? 1 : 0;
        share.free += core::waits_for_theme(*encounter) ? 1 : 0;
    }
    return share;
}

void make_map(core::vb::Random& random, const core::Ruleset& rules, core::Map& map) {
    const int width = map.default_width;
    const int height = map.default_height;
    core::make_map(random, rules, map);
    // The map has become larger if the rooms did not fit. The wish of the author is still the same.
    map.default_width = width;
    map.default_height = height;
}

void refill(core::vb::Random& random, const core::Ruleset& rules, const core::Map& map,
            core::Encounter& encounter) {
    const auto clear = [&](int flag, auto& list) {
        if (core::has_bit(encounter.regen_flags, flag)) {
            list.clear();
        }
    };
    clear(core::Encounter::RegenCreatures, encounter.creatures);
    clear(core::Encounter::RegenItems, encounter.items);
    clear(core::Encounter::RegenTriggers, encounter.triggers);
    const core::Encounter before = encounter;
    core::make_encounter(random, rules, map, encounter);
    restore_places(before.creatures, encounter.creatures);
    restore_places(before.items, encounter.items);
}

void make_item(core::vb::Random& random, const core::Ruleset& rules, core::Item& item) {
    const core::Item before = item;
    item.items.clear();
    core::make_random_item(random, rules, item);
    item.map_x = before.map_x;
    item.map_y = before.map_y;
    item.tile_spot = before.tile_spot;
}

int usual_experience(int level) {
    return level < 1 ? 0 : level * 90 + (level < 3 ? 10 : 5) * (level - 5);
}

}  // namespace ors::creator
