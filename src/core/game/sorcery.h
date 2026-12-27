// Runes and spells. A caster takes runes from the map and puts them into a queue of six. A spell is
// a trigger whose first statement tells the runes.
#pragma once

#include <array>

#include "core/game/game.h"

namespace ors::core {

/// Runes from 1 to 20, 0 for none.
using Runes = std::array<int, 6>;

enum class RuneResult { Taken, NoActionPoints, NotOnMap };

/// Takes the runes of a spell that are not in the queue yet, and casts whatever they make.
/// 2004:Dt_Main.frm:11185
Task<RuneResult> take_runes(Game& game, CreaturePtr caster, Runes runes);

/// Only looks whether take_runes would succeed.
RuneResult can_take_runes(const Game& game, const Creature& caster, const Runes& runes);

/// Takes one rune from the map, 0-19. 2004:Dt_Main.frm:11099
bool take_rune(Game& game, Creature& caster, int rune);

/// Casts all spells of the creature that match its queue. 2004:Dt_Main.frm:11291
Task<> cast(Game& game, CreaturePtr caster);

/// In a battle long spells need several turns, two runes a turn. 2004:Dt_Main.frm:11274
Task<> go_on_casting(Game& game, CreaturePtr caster);

}  // namespace ors::core
