// Themes of a map: which creatures and things live in rooms that nobody has filled by hand.
#pragma once

#include "core/model/model.h"
#include "core/ruleset.h"
#include "core/vb.h"

namespace ors::core {

/// Gives free rooms to all themes of the map. 2004:Random.bas:1858
void spread_themes(vb::Random& random, const Ruleset& rules, Map& map);

/// Rooms of this theme begin anew, and it takes its share of the free ones. At first come
/// encounters that the author has prepared for the theme. 2004:Random.bas:1872
void spread_theme(vb::Random& random, const Ruleset& rules, Map& map, const Theme& theme);

/// Whether the encounter is one of the free ones.
bool waits_for_theme(const Encounter& encounter);

/// Adds random creatures and things from the theme of the encounter if the author wants that, and
/// finds places for everybody. 2004:Random.bas:2275
void make_encounter(vb::Random& random, const Ruleset& rules, const Map& map, Encounter& encounter);

/// The text that make_encounter() writes. 2004:Random.bas:2325
std::string description_of(const std::string& creature, bool several);

}  // namespace ors::core
