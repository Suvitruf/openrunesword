// The party looks around for things.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// The active creature looks for traps on the ground and on everything that lies there, and removes
/// those that it finds. When the party has just come, there is only time for the place itself.
/// 2004:Dt_Main.frm:2769, Dt_Main.frm:3281
Task<> remove_traps(Game& game, bool only_place = false);

/// True if there is something on the ground to choose from. The dead leave everything they had.
/// Traps may be found and removed, the original had the rule and never used it.
/// 2004:Dt_Main.frm:2609
Task<bool> search(Game& game);

/// The whole search: looks around and lets the player take what is there.
Task<> search_here(Game& game);

/// The player has seen enough. 2004:Dt_Main.frm:2515
Task<> finish_search(Game& game);

}  // namespace ors::core
