// Turns the areas of a map into something to look at: floors, walls, doors and stairs.
#pragma once

#include <memory>

#include "core/model/model.h"
#include "core/vb.h"

namespace ors::core {

/// Uses the tiles that the author of the map has marked for that. Two areas with a common border
/// get one door or arch in each direction. Moves the entry points of the map to random places.
/// 2004:Random.bas:958
void build_walls(vb::Random& random, Map& map);

/// Takes the exit away together with its stairs. 2004:Random.bas:496
void remove_exit(Map& map, const std::shared_ptr<EntryPoint>& exit);

}  // namespace ors::core
