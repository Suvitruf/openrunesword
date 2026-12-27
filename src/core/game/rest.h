// The party sleeps, and monsters that wander over the map look for it. Only in 2.6.4.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// Whether the author allows the party to sleep here.
bool can_camp(const Game& game);

/// The party sleeps for some hours, longer at night, and everybody gets well. If monsters come, the
/// night goes on all the same, and the battle begins after it: the function returns when a player
/// has the first turn. Dt_Main.frm:2602
Task<> camp(Game& game);

/// After the battle that has disturbed the party in its sleep.
Task<> wake_up(Game& game);

/// Once after every step monsters may find the party on an empty cell and attack it. True if they
/// have done it. Dt_Main.frm:2657
Task<bool> meet_wanderers(Game& game);

/// After a battle those who are still alive go on wandering. In the original they went along with
/// the party over all empty cells, until the next ones came. If somebody has died, the place
/// is not empty any more, and they stay there with the bodies.
void let_wanderers_go(Game& game);

}  // namespace ors::core
