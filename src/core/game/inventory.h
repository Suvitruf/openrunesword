// The player moves things with the mouse: between the bag, the body, a container, the ground and
// other members of the party.
#pragma once

#include "core/game/game.h"

namespace ors::core {

enum class ItemList { Worn, Bag, Container, Ground, Friend };

struct ItemMove {
    ItemPtr item{};
    ItemList from = ItemList::Bag;
    ItemList to = ItemList::Bag;
    CreaturePtr owner{};     // who wears the item or has it in the bag
    CreaturePtr receiver{};  // who gets it, or who moves it if nobody gets it
    ItemPtr container{};     // the open one
    ItemPtr onto{};          // what lies where the item is put
    int spot = 0;            // the place in the window, see Item::inventory_spot
    bool searching = false;  // things on the ground are in view, every movement counts as taking
};

/// False if the item stays where it was. Otherwise it is a new object in another list, it may
/// have joined a pile there. 2004:Dt_Main.frm:3364
Task<bool> move_item(Game& game, ItemMove move);

/// Adds the item to a pile of the same things, also inside containers. Null if there is none. For
/// coins the case of letters does not matter, only in the data of 2.6.x are there such names.
/// 2004:Dt_Main.frm:3294, Dt_Main.frm:3876
ItemPtr add_to_pile(Collection<Item>& items, const Item& item);

/// The active creature uses a thing, or divides a pile that cannot be used. By the rules of 2.6.4
/// it needs enough experience for that, and split_pile() is something else.
/// 2004:Dt_Main.frm:2682, Dt_Main.frm:3044
Task<> use_item(Game& game, ItemPtr item);

/// The larger half stays. 2004:Dt_Main.frm:2738, modDialog.bas:948
Task<> split_pile(Game& game, ItemPtr item);

}  // namespace ors::core
