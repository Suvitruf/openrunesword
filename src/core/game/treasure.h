// Things that nobody has made up beforehand.
#pragma once

#include "core/model/model.h"
#include "core/ruleset.h"
#include "core/vb.h"

namespace ors::core {

/// Whether the thing is "Random Weapon", "Random Junk" and so on.
bool is_random(const Item& item);

/// Turns "Random Weapon", "Random Junk" and so on into a real thing. Others stay as they are.
/// 2004:Random.bas:1960
void make_random_item(vb::Random& random, const Ruleset& rules, Item& item);

}  // namespace ors::core
