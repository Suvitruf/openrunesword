// The party buys and sells things.
#pragma once

#include <memory>
#include <vector>

#include "core/game/game.h"

namespace ors::core {

struct Shop {
    CreaturePtr merchant{};
    /// What the merchant sells. The things may belong to an encounter or to a script as well.
    std::shared_ptr<Collection<Item>> goods{};
    int rate = 0;  // per cent, the merchant earns so much on every deal

    int price_of(const Item& item) const;   // for the party
    int offer_for(const Item& item) const;  // what the party gets for its own thing
};

/// Everything but coins.
std::vector<ItemPtr> things_for_sale(const Collection<Item>& items);

/// The active creature buys one of the goods. 2004:Dt_Main.frm:10810
Task<> buy(Game& game, const Shop& shop, ItemPtr item);

/// The active creature sells its own thing, the merchant always has enough money.
Task<> sell(Game& game, const Shop& shop, ItemPtr item);

}  // namespace ors::core
