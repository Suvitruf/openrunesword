// Where the files of the original game are.
#pragma once

#include <string>

#include "core/files.h"

namespace ors::app {

/// Opens the folder with Data, Roster and Tomes, and together with it the folder of an installed
/// 2.6.x if there is one. For an empty name the usual places are checked. The result is empty if
/// there is no game. Nothing is ever written into these folders.
///
/// The port adds its films in Data/Video and its replacement sounds at their old paths in Data.
core::GameFiles open_game_folder(const std::string& folder, const std::string& community = {});

/// RuneSword 2.6.x has been installed there.
bool has_community_game(const std::string& folder);

}  // namespace ors::app
