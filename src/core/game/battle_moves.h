// What the active creature does on the field of a battle: goes somewhere and strikes. Players,
// monsters and scripts use the same rules. Scripts run on every step, so after any of these
// functions the battle may be over and the creature may be dead.
#pragma once

#include <optional>
#include <string>

#include "core/game/battlefield.h"
#include "core/game/combat.h"
#include "core/game/game.h"

namespace ors::core {

/// Values of Creature::combat_attitude: what it does until its next turn.
namespace attitude {
constexpr int waits = 1;
constexpr int has_waited = 2;
constexpr int defends = 3;
constexpr int guards = 4;
}  // namespace attitude

// Scripts give the numbers of both.
enum class Heading { Toward = 0, Away = 1, Cell = 2, Flee = 3 };
enum class Motive { Closest = 0, Farthest = 1, Strongest = 2, Weakest = 3, Random = 4, Target = 5 };

bool are_enemies(const Creature& a, const Creature& b);

/// Whether the creature still has its turn and can go on with it.
bool keeps_turn(const Game& game, const std::shared_ptr<Battle>& battle,
                const CreaturePtr& creature);

/// The field with everybody who stands in the way of the creature.
Field field_around(const Game& game, const CreaturePtr& creature);

/// How many cells the creature can go. The last step is free if the points are not enough for it.
int possible_steps(const Creature& creature, const Ruleset& rules);

/// Goes as far as action points allow. Enemies who defend themselves strike on the way. The motive
/// chooses whom the heading means, without one it is CreatureTarget. 2004:Dt_Main.frm:4198
Task<> move_active(Game& game, Heading heading, std::optional<Motive> motive = {}, Point cell = {});

/// Finds an enemy of the creature who is alive. It becomes the target of the battle and
/// CreatureTarget. Without enemies this is the creature itself. 2004:Dt_Main.frm:3533
CreaturePtr choose_target(Game& game, CreaturePtr creature, Motive motive);

/// Goes to CreatureTarget and strikes it with claws, teeth and so on. The player reads the name.
/// 2004:Dt_Main.frm:3660
Task<> attack_with_body(Game& game, Message name, DamageRoll damage);

/// Strikes CreatureTarget with the weapon in the hand. An empty hand takes a weapon first, the one
/// with this name if there is one. 2004:Dt_Main.frm:3694
Task<> attack_with_weapon(Game& game, std::string name = {});

/// Goes to where the weapon in the hand reaches CreatureTarget, and strikes. A player strikes only
/// enemies and learns why it is impossible. True if there was a blow.
Task<bool> strike(Game& game, bool by_player);

/// The weapon in the hand needs arrows, and there are none.
bool lacks_ammo(const Creature& creature);

/// The turn of a creature that the computer controls. 2004:Dt_Main.frm:3588, Dt_Main.frm:4259
Task<> act_as_monster(Game& game);

}  // namespace ors::core
