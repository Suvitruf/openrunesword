// Attacks and damage. Traps and spells hurt outside battles too.
#pragma once

#include <functional>
#include <optional>

#include "core/game/game.h"

namespace ors::core {

/// Takes health away. Triggers of the target may change the damage or save it from death.
/// 2004:Dt_Main.frm:1511
Task<> apply_damage(Game& game, CreaturePtr target, int damage);

/// The active creature throws a die to hit the target, that is, CreatureTarget. The style is a
/// type of damage, 0 for none. 2004:Dt_Main.frm:3813
Task<bool> roll_attack(Game& game, int style, int bonus);

/// How much an attack hurts.
struct DamageRoll {
    std::optional<Dice> dice = {};
    /// Used if there are no dice. It is asked for after the triggers before the throw, and it
    /// replaces all bonuses instead of being added to them.
    std::function<int()> number = {};
    int style = 0;  // 1 Sharp ... 8 Mind
    bool check_armor = false;
    int bonus = 0;
};

/// The active creature has hit the target. Returns the damage. 2004:Dt_Main.frm:3881
Task<int> roll_damage(Game& game, DamageRoll roll);

/// Another line above the active creature on the field of a battle. Outside battles nobody sees it.
/// 2004:Dt_Main.frm:3517
void report(Game& game, Message message);

/// A short line that nobody has to answer. In a battle it stands above the active creature too.
/// 2004:Dt_Main.frm:3131
void show_line(Game& game, Message message);

}  // namespace ors::core
