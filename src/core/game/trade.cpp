#include "core/game/trade.h"

#include <algorithm>
#include <iterator>

#include "core/game/dialog.h"
#include "core/game/inventory.h"
#include "core/game/items.h"
#include "core/script/interpreter.h"
#include "core/vb.h"

namespace ors::core {
namespace {

/// Asks the scripts of the creature, then those of the thing that changes hands. `now` is what
/// they see as ItemNow. False if one of them is against it.
Task<bool> ask(Game& game, CreaturePtr creature, ItemPtr thing, ItemPtr now, Event event) {
    const auto remember = [&] {
        game.globals.creature_now = creature;
        game.globals.item_now = now;
    };
    remember();
    if (!co_await fire(game, creature, event)) {
        co_return false;
    }
    remember();
    co_return co_await fire(game, thing, event);
}

/// These coins weigh nothing.
void pay(Creature& creature, int price, const Ruleset& rules) {
    Item coins;
    coins.name = rules.worlds_have_money ? rules.currency : "Gold Piece";
    coins.family = static_cast<int>(ItemFamily::Money);
    coins.value = price;
    coins.set_count(price);
    coins.set(Item::CanCombine, true);
    coins.picture = rules.worlds_have_money ? rules.currency_picture : "gold1.bmp";
    if (!add_to_pile(creature.items, coins)) {
        creature.items.add()->copy_from(coins);
    }
}

Task<> trade(Game& game, Shop shop, ItemPtr item, bool buying) {
    const CreaturePtr member = game.active;
    const CreaturePtr& seller = buying ? shop.merchant : member;
    const CreaturePtr& buyer = buying ? member : shop.merchant;
    Collection<Item>& from = buying ? *shop.goods : member->items;
    Collection<Item>& to = buying ? member->items : *shop.goods;
    const int price = buying ? shop.price_of(*item) : shop.offer_for(*item);
    game.globals.offer = price;

    const bool agreed = co_await ask(game, seller, item, item, Event::PreSellItem) &&
                        co_await ask(game, buyer, item, item, Event::PreBuyItem);
    if (item->capacity > 0 && !item->items.empty()) {
        co_await tell(game, Message::phrase(buying ? "shop.cannot_buy" : "shop.cannot_sell",
                                            {{"item", item->name}}));
        co_return;
    }
    if (!agreed || !from.contains(item)) {
        co_return;
    }
    if (buying) {
        if (member->money() < price) {
            co_await tell(game, Message::phrase("shop.no_money",
                                                {{"name", member->name}, {"item", item->name}}));
            co_return;
        }
        member->set_money(member->money() - price, game.rules);
    } else {
        if (!co_await unready_item(game, member, item, /*stays=*/false) || !from.contains(item)) {
            co_return;
        }
        pay(*member, price, game.rules);
    }

    from.remove(item);
    // What the merchant has worn, the party member wears at once and without any events.
    const ItemPtr sold = to.add();
    sold->copy_from(*item);
    if (co_await ask(game, buyer, item, sold, Event::PostBuyItem)) {
        co_await ask(game, seller, item, sold, Event::PostSellItem);
    }
    if (game.rules.things_have_limits) {
        sold->set_examined(true);  // they have told each other everything. modDialog.bas:654
    }
}

}  // namespace

int Shop::price_of(const Item& item) const {
    return vb::round(item.value + item.value * (rate / 100.0));
}

int Shop::offer_for(const Item& item) const {
    return vb::round(item.value - item.value * (rate / 100.0));
}

std::vector<ItemPtr> things_for_sale(const Collection<Item>& items) {
    std::vector<ItemPtr> things;
    std::copy_if(items.begin(), items.end(), std::back_inserter(things),
                 [](const ItemPtr& item) { return !item->is_money(); });
    return things;
}

Task<> buy(Game& game, const Shop& shop, ItemPtr item) {
    return trade(game, shop, std::move(item), true);
}

Task<> sell(Game& game, const Shop& shop, ItemPtr item) {
    return trade(game, shop, std::move(item), false);
}

}  // namespace ors::core
