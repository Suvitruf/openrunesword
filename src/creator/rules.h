// What the editor knows about objects of a tome beyond their fields.
#pragma once

#include <span>

#include "core/model/model.h"
#include "creator/objects.h"

namespace ors::creator {

/// What a trigger of such an owner can wait for, "nothing" comes first. Inside of another trigger
/// it can be anything, such triggers wait until a script takes them out. Dm.Bas:60
/// Two events of 2.6.4 are not here, they never happen: On-EnterHome and Show-NewStat.
std::span<const core::Event> events_of(Kind owner, bool community);
/// The original offers some events that its game never begins, in 2004 there were more of them.
/// 2004:Dt_Main.frm:2769
bool ever_happens(core::Event event, bool community);

/// The party can come to this cell and leave it. AM_EntryPoint.frm:398
bool can_stand(const core::Map& map, core::Point cell);
/// Whether an area, a map in it and an entry point there lead to such a cell.
bool leads_somewhere(const core::Tome& tome, int area, int map, int entry);

/// The player cannot leave a creature that insists on talking until one of its topics ends the
/// conversation. Am_ConvoProp.frm:368
bool lets_go(const core::Creature& creature);

/// Another family needs other fields, all the rest becomes empty. Am_item.Frm:1698
void set_family(core::Item& item, int family);

/// Food of 2.6.x may go bad so many days after somebody has taken it, 0 is never. The game knows
/// nothing about that, so the editor writes two triggers. Am_item.Frm:1521
///
/// Those of the original are another matter: food went bad at once, a moon had 30 days instead of
/// 50, and the third one called itself for ever. The names are the same, so both editors find them.
void set_shelf_life(core::Item& food, int days);

/// Instead of all tiles there is one for each picture, and the cells are empty. Am_MapProp.frm:1207
void make_tiles(core::Map& map, int pictures);

}  // namespace ors::creator
