// What creatures wear and throw away.
#pragma once

#include "core/game/game.h"

namespace ors::core {

/// Fires an event for a creature, then for everything it wears, one item after another. ItemNow is
/// the item in the hand, then that item. False if a trigger failed.
Task<bool> fire_with_items(Game& game, CreaturePtr owner, Event event, CreaturePtr creature_now);
inline Task<bool> fire_with_items(Game& game, CreaturePtr owner, Event event) {
    return fire_with_items(game, owner, event, owner);
}

/// Puts an item on. Whatever is in its place goes back into the bag, unless it is cursed. By the
/// rules of 2.6.4 the thing has to fit, see gear.h. 2004:Dt_Main.frm:3180
Task<bool> ready_item(Game& game, CreaturePtr creature, ItemPtr item);

/// Takes an item off. True if it is not worn any more. By the rules of 2.6.4 there has to be room
/// for it in the bag, but only if it `stays` there. The original asked for room even if the thing
/// was given away, sold or dropped: a monster without arrows held on to its bow for ever.
/// 2004:Dt_Main.frm:3260, Dt_Main.frm:3846
Task<bool> unready_item(Game& game, CreaturePtr creature, ItemPtr item, bool stays = true);

/// Leaves an item on the ground where the party stands. 2004:Dt_Main.frm:9228
Task<bool> drop_item(Game& game, CreaturePtr creature, ItemPtr item);

/// Things on the ground belong to an encounter. Makes a new one if there is none in this cell.
/// 2004:Dt_Main.frm:9249
void ensure_encounter(Game& game);

/// Whether an item is in a list or inside a container that lies there.
bool has_item(const Collection<Item>& items, const Item& item);

/// Takes an item out of a list or out of a container that lies there.
bool remove_item(Collection<Item>& items, const ItemPtr& item);

}  // namespace ors::core
