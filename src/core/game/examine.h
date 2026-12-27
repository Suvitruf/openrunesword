// A closer look at a thing, its lock and what is inside.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// Describes the item and unlocks it if it is a locked container. The player can use the item if
/// the active creature has it. True if the container is open now and its contents can be shown.
/// 2004:Dt_Main.frm:9012
Task<bool> examine_item(Game& game, ItemPtr item, bool can_use);

}  // namespace ors::core
