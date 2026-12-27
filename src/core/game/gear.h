// Things of 2.6.x are for a certain level and for a certain size of the creature. It cannot use
// what it does not understand, and bonuses that nobody has discovered work in secret.
#pragma once

#include <optional>

#include "core/game/game.h"

namespace ors::core {

/// Dt_Main.frm:3181
bool is_experienced_enough(const Creature& creature, const Item& item, const Ruleset& rules);

/// Why the creature cannot wear the thing or hold it. Monsters can do everything.
/// Dt_Main.frm:3703
std::optional<Message> why_not_wear(const Creature& creature, const Item& item,
                                    const Ruleset& rules);

/// Whether the creature sees a bonus of this size. Somebody may have examined the thing already.
/// Dt_Main.frm:10700
bool knows_bonus(const Creature& creature, const Item& item, int bonus);

/// The key of a word for the size of a creature or a thing.
const char* size_phrase(BodySize size);

struct GearBonuses {
    int attack = 0;
    int damage = 0;
    int defense = 0;
};

/// Bonuses that the creature wears and does not know. The dice count them, but the player sees all
/// numbers without them. Dt_Main.frm:2214
GearBonuses hidden_bonuses(const Creature& creature, const Ruleset& rules);

/// What the window with its things tells about a creature. Dt_Main.frm:2348
int known_attack(const Creature& creature, const Ruleset& rules);
int known_defense(const Creature& creature, const Ruleset& rules);

}  // namespace ors::core
