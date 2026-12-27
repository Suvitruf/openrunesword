// Maps that are different in every game.
#pragma once

#include "core/model/model.h"
#include "core/ruleset.h"
#include "core/vb.h"

namespace ors::core {

/// Does what the author of the map wants to happen when the party comes for the first time: makes
/// rooms and passages, or goes on with those that are there, and gives the rooms to the themes.
/// 2004:Random.bas:899
void make_map(vb::Random& random, const Ruleset& rules, Map& map);

}  // namespace ors::core
