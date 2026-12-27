// What the files of the original game cannot hold: whose turn it is, variables of scripts, bonuses
// and a battle that goes on. The original lost all that in saved games.
#pragma once

#include <string>
#include <string_view>

#include "core/game/game.h"

namespace ors::core {

/// Call it only while the game waits for the player: rules that are running cannot be written down.
std::string state_to_json(const Game& game);

/// The tome and the map where the party stands have to be in the game already. What is missing in
/// the file or damaged stays as in the beginning of a tome.
void state_from_json(Game& game, std::string_view text);

}  // namespace ors::core
