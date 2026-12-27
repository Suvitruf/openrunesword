// Mistakes of the authors that do not let the player finish a tome. They are corrected in memory
// when a file of the game has been read, the file itself never changes. All other mistakes of the
// tomes stay.
#pragma once

#include <string_view>

#include "core/model/model.h"

namespace ors::core {

/// The library of 2004 has the tome Calm Village twice. In the older copy the healer takes all the
/// money of the party for any help, so nothing is made of it.
bool is_outdated(std::string_view file);

/// Whether the tomes in this folder of the game are corrected. Those of 2.6.x are played as they
/// are, but its library is material for new tomes.
bool has_corrections(std::string_view folder);

/// Only for a file of the game. A copy that belongs to the player has everything corrected.
void correct_mistakes(Tome& tome);
void correct_mistakes(Plot& plot, std::string_view tome_name);
/// The same for a map of the library that does not belong to a tome.
void correct_mistakes(Map& map);

}  // namespace ors::core
