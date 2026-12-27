// Scripts ask the active creature to choose a target.
#pragma once

#include "core/game/game.h"

namespace ors::core {

enum class TargetKind { Anybody = 0, Party = 1, Encounter = 2 };

/// Null if there is nobody to choose, the player refuses, or the target resists with a vice.
/// 2004:Dt_Main.frm:2937
Task<CreaturePtr> target_creature(Game& game, int range, TargetKind kind, bool allow_dead);

/// Some skills and spells play on a vice, Globals::save_style tells on which one. A sentient target
/// throws a die to resist. 2004:Dt_Main.frm:2891
Task<bool> resists(Game& game, CreaturePtr target);

/// Things of CreatureNow, and those that lie here if no guard watches them.
/// 2004:Dt_Main.frm:3095
Task<ItemPtr> target_item(Game& game);

}  // namespace ors::core
