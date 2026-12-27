// Skills and spells of a creature: the player raises them with points and uses them.
#pragma once

#include <optional>
#include <vector>

#include "core/game/game.h"

namespace ors::core {

/// A trigger of the creature, or a spell that a skill of the creature gives.
struct Skill {
    TriggerPtr trigger;
    TriggerPtr owner{};  // the skill with the spell inside, null for others
    friend bool operator==(const Skill&, const Skill&) = default;
};

/// Skills first, then spells. 2004:Dt_Main.frm:7876
std::vector<Skill> skills_of(const Creature& creature);

/// Skills that work all the time cannot be used.
bool is_usable(const Trigger& trigger);
bool is_spell(const Trigger& trigger);
/// Nothing for a spell and for a weakness, they cannot be raised.
std::optional<int> level_of(const Trigger& trigger);
/// The runes from 1 to 20 that a spell takes, 0 for none.
std::optional<Statement> runes_of(const Trigger& spell);

// The player spends points in a window. Points spent there can be taken back until it is closed,
// only then scripts change the creature.

void begin_raising(Creature& creature);
bool can_raise(const Creature& creature, const Trigger& trigger);
bool can_lower(const Trigger& trigger);
/// Scripts may forbid it. 2004:Dt_Main.frm:2416
Task<> raise_skill(Game& game, CreaturePtr creature, TriggerPtr trigger);
void lower_skill(Creature& creature, Trigger& trigger);
/// Fires Post-RaiseSkill for every new level. Call it before anything else happens to the party:
/// the original forgot it if a skill was used right away, and mixed the members up if
/// another one was chosen. 2004:Dt_Main.frm:7752
Task<> finish_raising(Game& game, CreaturePtr creature);

/// The active creature uses a skill or casts a spell. If there is no target yet, but the skill
/// needs one, the player chooses. 2004:Dt_Main.frm:7916
Task<> use_skill(Game& game, Skill skill, CreaturePtr target = nullptr);

/// The skill that the right button of the mouse uses.
std::optional<Skill> quick_skill(const Creature& creature);
bool is_quick(const Creature& creature, const Skill& skill);
void set_quick_skill(Creature& creature, const std::optional<Skill>& skill);

}  // namespace ors::core
