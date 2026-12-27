// What the dice can make while the author looks. The game does the same when the party comes.
#pragma once

#include "core/model/model.h"
#include "core/ruleset.h"
#include "core/vb.h"

namespace ors::creator {

/// Whether the map has tiles for a floor, a wall and a corner. Without them rooms and passages
/// would be there, but nobody could see them. A map with the layout "none" keeps its cells and
/// needs nothing. 2004:Random.bas:958
bool can_be_built(const core::Map& map);

/// How many encounters of the map belong to the theme, and how many wait for one.
struct Share {
    int own = 0;
    int free = 0;
};
Share share_of(const core::Map& map, const core::Theme& theme);

/// The cells of a map, its encounters and who lives there. Am_MapProp.frm:1101
void make_map(core::vb::Random& random, const core::Ruleset& rules, core::Map& map);

/// What the theme gives goes away and comes anew. All others stay where they are, the original sent
/// them to random cells. Am_EncProp.frm:928
void refill(core::vb::Random& random, const core::Ruleset& rules, const core::Map& map,
            core::Encounter& encounter);

/// "Random Weapon" becomes a sword that lies on the same place. Am_item.Frm:1009
void make_item(core::vb::Random& random, const core::Ruleset& rules, core::Item& item);

/// How much experience the party gets for a creature of this level. That is the first factor of
/// the original's button "XP Value". The rest of its formula was wrong: better armor made the
/// creature cheaper, and the bonus of an attack counted as damage. The authors of both releases
/// kept to the level alone. Bd.bas:2564
int usual_experience(int level);

}  // namespace ors::creator
