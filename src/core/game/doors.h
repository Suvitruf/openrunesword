// Doors are tiles of the map that disappear when they are opened.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// The active creature opens a door in the cell of the party or in one of the two cells below it
/// on the screen: a door belongs to the cell behind it. Without a door offers the exit from the
/// map, if there is one. 2004:Dt_Main.frm:8796
Task<> open_door(Game& game);

/// 2004:Dt_Main.frm:2441
Task<> listen(Game& game);

}  // namespace ors::core
