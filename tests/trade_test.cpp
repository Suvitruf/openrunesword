// Merchants: prices, money and what scripts have to say about a deal.
#include "core/game/trade.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <iterator>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "camp.h"
#include "core/model/file_format.h"
#include "core/script/interpreter.h"
#include "data_files.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Sounds = std::vector<std::string>;

ItemPtr add_thing(Collection<Item>& items, const std::string& name, int value) {
    const auto item = items.add();
    item->name = name;
    item->value = value;
    return item;
}

/// The goblin sells a sword and wants a fifth of the price for itself.
struct Market : Camp {
    Market() {
        shop.merchant = goblin;
        shop.goods = std::shared_ptr<Collection<Item>>(goblin, &goblin->items);
        shop.rate = 20;
        borak->set_money(100, {});
    }

    Shop shop;
    ItemPtr sword = add_thing(goblin->items, "Sword", 50);
    ItemPtr ring = add_thing(borak->items, "Ring", 30);
};

std::vector<std::string> names(const Collection<Item>& items) {
    std::vector<std::string> names;
    std::transform(items.begin(), items.end(), std::back_inserter(names),
                   [](const ItemPtr& item) { return item->name; });
    return names;
}

bool opens_shop(const Topic& topic) {
    return std::any_of(topic.triggers.begin(), topic.triggers.end(), [](const TriggerPtr& trigger) {
        return std::any_of(trigger->statements.begin(), trigger->statements.end(),
                           [](const Statement& s) { return s.op() == Op::DialogBuySell; });
    });
}

}  // namespace

TEST_CASE("prices follow the formula of the original") {
    struct Row {
        int value, rate, price, offer;
    };
    // Halves go to the even neighbour: 27.5 and 22.5 are 28 and 22.
    for (const Row& row : {Row{50, 20, 60, 40}, Row{25, 10, 28, 22}, Row{50, 25, 62, 38},
                           Row{4000, 7, 4280, 3720}, Row{1, 29, 1, 1}, Row{2, 29, 3, 1},
                           Row{0, 29, 0, 0}, Row{75, 0, 75, 75}, Row{30000, 100, 60000, 0}}) {
        Item item;
        item.value = row.value;
        Shop shop;
        shop.rate = row.rate;
        CAPTURE(row.value);
        CAPTURE(row.rate);
        CHECK(shop.price_of(item) == row.price);
        CHECK(shop.offer_for(item) == row.offer);
    }
}

TEST_CASE("a thing changes hands for money") {
    Market market;
    run(buy(market.game, market.shop, market.sword));
    CHECK(market.goblin->items.empty());
    CHECK(names(market.borak->items) == std::vector<std::string>{"Ring", "Gold Coin", "Sword"});
    CHECK(market.borak->money() == 40);
    CHECK(market.game.globals.offer == 60);

    // The merchant never pays with its own money. Coins from a deal have another name.
    run(sell(market.game, market.shop, market.ring));
    CHECK(names(market.goblin->items) == std::vector<std::string>{"Ring"});
    CHECK(names(market.borak->items) ==
          std::vector<std::string>{"Gold Coin", "Sword", "Gold Piece"});
    CHECK(market.borak->money() == 64);
    run(sell(market.game, market.shop, market.borak->items[1]));
    CHECK(names(market.borak->items) == std::vector<std::string>{"Gold Coin", "Gold Piece"});
    CHECK(market.borak->items[1]->count == 64);
    CHECK(market.borak->items[1]->weight() == 0);
    CHECK(market.borak->money() == 104);
    CHECK(market.host.dialogs.empty());
}

TEST_CASE("merchants of 2.6.4 pay with the money of the world") {
    Market market;
    market.game.rules = community_rules();
    market.game.rules.currency = "Credits";
    market.game.rules.currency_picture = "card.bmp";
    run(sell(market.game, market.shop, market.ring));
    CHECK(names(market.borak->items) == std::vector<std::string>{"Gold Coin", "Credits"});
    CHECK(market.borak->items[1]->picture == "card.bmp");
    CHECK(market.borak->money() == 124);

    // Whoever buys something gets to know all about it.
    run(buy(market.game, market.shop, market.sword));
    CHECK(market.borak->money() == 64);
    REQUIRE(names(market.borak->items).back() == "Sword");
    CHECK(market.borak->items[market.borak->items.size() - 1]->is_examined());

    market.game.rules = {};
    run(sell(market.game, market.shop, market.borak->items[market.borak->items.size() - 1]));
    CHECK(names(market.borak->items).back() == "Gold Piece");
}

TEST_CASE("only things are for sale, coins are not") {
    Market market;
    CHECK(things_for_sale(market.borak->items) == std::vector{market.ring});
    market.goblin->set_money(5, {});
    CHECK(things_for_sale(market.goblin->items) == std::vector{market.sword});
}

TEST_CASE("nobody sells without money and nobody trades a full bag") {
    Market market;
    market.borak->set_money(59, {});
    run(buy(market.game, market.shop, market.sword));
    REQUIRE(market.host.dialogs.size() == 1);
    CHECK(market.host.dialogs[0].text.text == "shop.no_money");
    CHECK(market.goblin->items.contains(market.sword));
    CHECK(market.borak->money() == 59);

    for (const ItemPtr& bag : {market.sword, market.ring}) {
        bag->capacity = 50;
        add_thing(bag->items, "Torch", 1);
    }
    market.host.clear();
    run(buy(market.game, market.shop, market.sword));
    run(sell(market.game, market.shop, market.ring));
    REQUIRE(market.host.dialogs.size() == 2);
    CHECK(market.host.dialogs[0].text.text == "shop.cannot_buy");
    CHECK(market.host.dialogs[1].text.text == "shop.cannot_sell");
    CHECK(market.goblin->items.contains(market.sword));
    CHECK(market.borak->items.contains(market.ring));

    // An empty one is as good as any other thing.
    market.ring->items.clear();
    run(sell(market.game, market.shop, market.ring));
    CHECK_FALSE(market.borak->items.contains(market.ring));
}

TEST_CASE("scripts of both creatures and of the thing take part in a deal") {
    Market market;
    const auto add_sounds = [](Collection<Trigger>& triggers, const std::string& who) {
        add_sound(triggers, Event::PreSellItem, who + " may sell");
        add_sound(triggers, Event::PreBuyItem, who + " may buy");
        add_sound(triggers, Event::PostSellItem, who + " has sold");
        add_sound(triggers, Event::PostBuyItem, who + " has bought");
    };
    add_sounds(market.goblin->triggers, "goblin");
    add_sounds(market.borak->triggers, "borak");
    add_sounds(market.sword->triggers, "sword");

    run(buy(market.game, market.shop, market.sword));
    CHECK(market.host.sounds == Sounds{"goblin may sell", "sword may sell", "borak may buy",
                                       "sword may buy", "borak has bought", "sword has bought",
                                       "goblin has sold", "sword has sold"});
    CHECK(market.game.globals.creature_now == market.goblin);
    CHECK(market.game.globals.item_now == market.borak->items[2]);

    market.host.clear();
    run(sell(market.game, market.shop, market.borak->items[2]));
    CHECK(market.host.sounds == Sounds{"borak may sell", "sword may sell", "goblin may buy",
                                       "sword may buy", "goblin has bought", "sword has bought",
                                       "borak has sold", "sword has sold"});
}

TEST_CASE("a script refuses a deal") {
    for (const Event event : {Event::PreSellItem, Event::PreBuyItem}) {
        Market market;
        make_fail(*add_sound(market.sword->triggers, event, "no"));
        run(buy(market.game, market.shop, market.sword));
        CHECK(market.host.sounds == Sounds{"no"});
        CHECK(market.host.dialogs.empty());
        CHECK(market.goblin->items.contains(market.sword));
        CHECK(market.borak->money() == 100);
    }
}

TEST_CASE("the party member takes off what it sells") {
    Market market;
    market.ring->set_ready(true);
    add_sound(market.ring->triggers, Event::PostUnReady, "off");
    run(sell(market.game, market.shop, market.ring));
    CHECK(market.host.sounds == Sounds{"off"});
    REQUIRE(market.goblin->items.size() == 2);
    CHECK_FALSE(market.goblin->items[1]->is_ready());

    // A cursed one stays.
    const ItemPtr amulet = add_thing(market.borak->items, "Amulet", 30);
    amulet->set_ready(true);
    make_fail(*add_sound(amulet->triggers, Event::PreUnReady, "cursed"));
    const int money = market.borak->money();
    run(sell(market.game, market.shop, amulet));
    CHECK(market.borak->items.contains(amulet));
    CHECK(amulet->is_ready());
    CHECK(market.borak->money() == money);
}

TEST_CASE("what the merchant has worn, the party member wears at once") {
    Market market;
    market.sword->set_ready(true);
    add_sound(market.sword->triggers, Event::PostReady, "on");
    run(buy(market.game, market.shop, market.sword));
    CHECK(market.borak->items[2]->is_ready());
    CHECK(market.host.sounds.empty());
}

TEST_CASE("a script opens a shop") {
    Market market;
    Game& game = market.game;
    game.globals.creature_target = market.goblin;
    add_thing(market.encounter->items, "Bread", 2);
    const auto script = std::make_shared<Trigger>();
    add_thing(script->items, "Map", 100);
    const auto lists = std::make_shared<Collection<Trigger>>();
    constexpr int local = 27;
    constexpr int byte_a = 1;
    constexpr int text_a = 7;

    const auto open = [&](int owner, int variable) {
        market.host.clear();
        script->statements = {statement(Op::Let, {local, byte_a, 0, 29, 15}),
                              statement(Op::DialogBuySell, {local, variable, owner})};
        CHECK(run(fire_trigger(game, lists, script)));
        REQUIRE(market.host.shops.size() == 1);
        CHECK(market.host.shops[0].merchant == market.goblin);
        return market.host.shops[0];
    };
    Shop shop = open(0, byte_a);
    CHECK(shop.rate == 15);
    CHECK(names(*shop.goods) == std::vector<std::string>{"Sword"});
    shop = open(1, byte_a);
    CHECK(names(*shop.goods) == std::vector<std::string>{"Bread"});
    shop = open(2, byte_a);
    CHECK(names(*shop.goods) == std::vector<std::string>{"Map"});
    CHECK(open(0, text_a).rate == 0);  // not a number

    // The script goes on after the shop is closed.
    script->statements.push_back(statement(Op::PlaySound, {}, "bye"));
    market.host.shop = [&](const Shop& opened) { return buy(game, opened, market.sword); };
    CHECK(run(fire_trigger(game, lists, script)));
    CHECK(market.host.sounds == Sounds{"bye"});
    CHECK(market.goblin->items.empty());

    // Nobody is there.
    market.host.clear();
    game.globals.creature_target = nullptr;
    CHECK(run(fire_trigger(game, lists, script)));
    CHECK(market.host.shops.empty());
}

TEST_CASE("the merchants of 2004 have something to sell") {
    const GameFiles files = original_files();
    std::set<std::string> merchants;
    for (const auto& path : files_with(".rsa")) {
        const auto plot = from_bytes<Plot>(read_file(path)).object;
        for (const auto& map : plot->maps) {
            for (const auto& encounter : map->encounters) {
                for (const CreaturePtr& creature : encounter->creatures) {
                    for (const auto& conversation : creature->conversations) {
                        for (const TopicPtr& topic : conversation->topics) {
                            if (!opens_shop(*topic)) {
                                continue;
                            }
                            CAPTURE(creature->name);
                            TestHost host;
                            Game game(files, host, 1);
                            game.map = map;
                            game.encounter = encounter;
                            game.active = add_hero(game.tome);
                            game.globals.creature_target = creature;
                            run(fire(game, topic, Event::PreTopic));
                            run(fire(game, topic, Event::PostTopic));
                            REQUIRE(host.shops.size() == 1);
                            CHECK(host.shops[0].rate >= 6);
                            CHECK(host.shops[0].rate <= 30);
                            CHECK_FALSE(things_for_sale(*host.shops[0].goods).empty());
                            merchants.insert(creature->name);
                        }
                    }
                }
            }
        }
    }
    CHECK(merchants == std::set<std::string>{"Armor Merchant", "Bernard the Smith",
                                             "Herbert the Merchant", "Johan the Merchant",
                                             "Potion Merchant", "Weapon Merchant",
                                             "Wormy Sheaves"});
}
