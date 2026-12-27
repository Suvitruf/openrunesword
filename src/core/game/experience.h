// Experience and levels.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// How much experience the next level needs. 2004:Dt_Main.frm:5231
int experience_for_next_level(int level);

/// Shares the points between those who are alive, the rest of the division is lost.
/// 2004:Dt_Main.frm:5201
Task<> award_party(Game& game, int points, bool for_battle = false);

/// The dead learn nothing. 2004:Dt_Main.frm:5222
Task<> award_creature(Game& game, CreaturePtr creature, int points, bool for_battle = false);

}  // namespace ors::core
