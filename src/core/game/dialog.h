// Windows that the rules open.
#pragma once

#include <string_view>

#include "core/game/game.h"

namespace ors::core {

/// The Game Master says something, the player presses Done. 2004:Dt_Main.frm:4795
Task<> tell(Game& game, Message text);

/// The player presses Roll and sees what falls. The code of the dice is that of scripts, codes
/// from 24 on mean one die with 20 sides. 2004:Dt_Main.frm:10537
Task<int> roll_openly(Game& game, CreaturePtr speaker, Message text, int dice_code);

/// Whom a script calls the speaker: a name, a part of it or CreatureTarget. Null is the Game
/// Master. 2004:Dt_Main.frm:10715
CreaturePtr find_speaker(const Game& game, std::string_view name);

/// Throws dice and remembers for scripts which ones. 2004:Dt_Main.frm:5089
std::vector<int> throw_dice(Game& game, int count, int sides);

}  // namespace ors::core
