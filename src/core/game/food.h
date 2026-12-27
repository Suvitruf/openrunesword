// Food of 2.6.x. The active creature eats it at once, and it is good or bad for its health.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// False for food without any effect that has scripts for its use. The original ate it, and no
/// script ever ran: herbs of Dovan Torr did not heal, and its strange seed was lost.
bool is_eaten(const Item& item, const Ruleset& rules);

/// The active creature eats one piece, not the whole pile. It does not need any action
/// points. Dt_Main.frm:3062
void eat(Game& game, ItemPtr food);

}  // namespace ors::core
