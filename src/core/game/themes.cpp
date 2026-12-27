#include "core/game/themes.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <memory>
#include <vector>

#include "core/game/place.h"
#include "core/game/treasure.h"

namespace ors::core {
namespace {

/// How dangerous a room may be, or how rich. The dice are thrown every time. 2004:Theme.cls:133
int points_of(vb::Random& random, const Theme& theme) {
    constexpr std::array for_level{1, 3, 6, 12};
    constexpr std::array for_party{1, 3, 5, 10};
    const int usual = for_level[static_cast<std::size_t>((theme.style & 0xC) / 4)] *
                      for_party[static_cast<std::size_t>(theme.style & 0x3)];
    const int roll = random.below(100);
    return roll == 0    ? usual / 4
           : roll <= 5  ? usual / 3
           : roll <= 15 ? usual / 2
           : roll <= 25 ? usual * 5 / 6
           : roll <= 75 ? usual
           : roll <= 85 ? usual * 6 / 5
           : roll <= 94 ? usual * 2
           : roll <= 98 ? usual * 3
                        : usual * 4;
}

}  // namespace

bool waits_for_theme(const Encounter& encounter) {
    return encounter.parent_theme == 0 && encounter.is(Encounter::GenerateUponEntry);
}

std::string description_of(const std::string& creature, bool several) {
    return several ? "You encounter some " + creature + "s."
                   : "You encounter one " + creature + ".";
}

void make_encounter(vb::Random& random, const Ruleset& rules, const Map& map,
                    Encounter& encounter) {
    const auto theme = map.themes.find(encounter.parent_theme);
    if (!theme) {
        return;
    }
    if (has_bit(encounter.regen_flags, Encounter::RegenCreatures) && !theme->creatures.empty()) {
        constexpr int most = 13;
        const Creature& kind = *random.one_of(theme->creatures);
        for (int i = 0, points = 0; i < most && points < points_of(random, *theme); ++i) {
            const auto creature = encounter.creatures.add();
            creature->copy_from(kind);
            creature->set_hp(vb::round(creature->hp * (1.2 - random.below(30) / 100.0)));
            points += creature->encounter_points();
        }
    }
    if (has_bit(encounter.regen_flags, Encounter::RegenItems) && !theme->items.empty()) {
        constexpr int most = 11;
        for (int i = 0, points = 0; i < most && points < points_of(random, *theme); ++i) {
            const auto item = encounter.items.add();
            item->copy_from(*random.one_of(theme->items));
            make_random_item(random, rules, *item);
            points += item->encounter_points();
        }
    }
    if (has_bit(encounter.regen_flags, Encounter::RegenTriggers) && !theme->triggers.empty()) {
        encounter.triggers.add()->copy_from(*random.one_of(theme->triggers));
    }

    const auto place_all = [](const auto& objects, const auto& place) {
        for (const auto& object : objects) {
            object->map_x = 0;
            object->map_y = 0;
            place(*object);
        }
    };
    place_all(encounter.creatures,
              [&](Creature& creature) { place_creature(random, map, encounter, creature); });
    place_all(encounter.items, [&](Item& item) { place_item(random, map, encounter, item); });

    if (has_bit(encounter.regen_flags, Encounter::RegenDescription) && theme->factoids.empty()) {
        encounter.name = theme->name + " #" + std::to_string(encounter.index);
        if (!encounter.creatures.empty()) {
            encounter.first_entry =
                description_of(encounter.creatures[0]->name, encounter.creatures.size() > 1);
        }
    }
    encounter.set(Encounter::GenerateUponEntry, false);
}

void spread_theme(vb::Random& random, const Ruleset& rules, Map& map, const Theme& theme) {
    std::vector<std::shared_ptr<Encounter>> rooms;  // of this theme
    std::map<int, int> shares;                      // how many rooms each theme has
    int available = 0;
    for (const auto& encounter : map.encounters) {
        if (waits_for_theme(*encounter)) {
            ++available;
        } else if (encounter->parent_theme > 0) {
            ++shares[encounter->parent_theme];
            if (encounter->parent_theme == theme.index) {
                Encounter blank;
                blank.parent_theme = theme.index;
                encounter->copy_from(blank);
                rooms.push_back(encounter);
            }
        }
    }
    constexpr int most_rounds = 500;
    for (int round = 0; round <= most_rounds && available > 0; ++round) {
        for (const auto& other : map.themes) {
            if (shares[other->index] < other->coverage) {
                ++shares[other->index];
                --available;
            }
        }
    }
    const auto share = static_cast<std::size_t>(std::max(shares[theme.index], 0));
    for (const auto& encounter : map.encounters) {
        if (rooms.size() < share && waits_for_theme(*encounter)) {
            encounter->parent_theme = theme.index;
            rooms.push_back(encounter);
        }
    }

    std::vector<std::shared_ptr<Encounter>> prepared(theme.encounters.begin(),
                                                     theme.encounters.end());
    random.shuffle(prepared);
    random.shuffle(rooms);
    const std::size_t count =
        std::min(rooms.size(), static_cast<std::size_t>(std::max(theme.coverage, 0)));
    for (std::size_t i = 0; i < count; ++i) {
        Encounter& room = *rooms[i];
        if (i < prepared.size()) {
            room.copy_from(*prepared[i]);
            room.parent_theme = theme.index;
        } else {
            room.regen_flags |= Encounter::RegenCreatures | Encounter::RegenItems |
                                Encounter::RegenTriggers | Encounter::RegenDescription;
        }
        make_encounter(random, rules, map, room);
    }
}

void spread_themes(vb::Random& random, const Ruleset& rules, Map& map) {
    for (const auto& theme : map.themes) {
        spread_theme(random, rules, map, *theme);
    }
}

}  // namespace ors::core
