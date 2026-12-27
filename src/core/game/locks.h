// Keys and the skill of picking locks, for doors and for chests.
#pragma once

#include "core/game/game.h"

namespace ors::core {

enum class Lock { Door, Container };

/// A key of the active creature that fits these bits of a lock, or null. A chest in the bag has
/// such bits too, and it opens doors. For a door of 2.6.x the key needs all bits of the lock, it
/// may have others. 2004:Dt_Main.frm:8830, 2004:Dt_Main.frm:9067, Dt_Main.frm:10393
ItemPtr find_key(const Game& game, Lock kind, int bits);

/// Skills and tools of the active creature change Globals::pick_lock_chance, a number of percent
/// that begins at `chance`. The caller asks the lock itself afterwards. 2004:Dt_Main.frm:9082
Task<> ask_skills(Game& game, int chance);

}  // namespace ors::core
