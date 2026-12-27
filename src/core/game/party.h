// Who leads the party, and whether there is still somebody to lead.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// A living member that a player controls becomes the active one, if it is not one of them yet. In
/// the original it could stay a monster after a battle.
void appoint_leader(Game& game);

/// The game is over if there is no such member. 2004:Dt_Main.frm:5329
Task<> check_party(Game& game);

}  // namespace ors::core
