// The party trades with the merchants of The Hunt.
#include "app/windows/shop_window.h"

#include <doctest/doctest.h>

#include <format>
#include <string>

#include "app/windows/talk_window.h"
#include "core/game/gear.h"
#include "running_game.h"

using namespace ors;
using ors::tests::RunningGame;

namespace {

class Market : public RunningGame {
public:
    explicit Market(l10n::Language language = l10n::Language::English)
        : RunningGame("The Hunt", language) {
        skip_introduction();
        for (const auto& map : game().area->plot->maps) {
            for (const auto& place : map->encounters) {
                if (place->name == "Cloth Merchant and Friends") {
                    game().encounter = place;
                }
            }
        }
        for (const auto& creature : game().encounter->creatures) {
            if (creature->name == "Weapon Merchant") {
                merchant = creature;
            }
        }
        REQUIRE(merchant);
        game().active->set_money(500, {});
    }

    bool is_open() {
        return dynamic_cast<app::ShopWindow*>(adventure().windows().top()) != nullptr;
    }

    core::CreaturePtr merchant;
};

core::Shop shop_of(const core::CreaturePtr& merchant, int rate) {
    core::Shop shop;
    shop.merchant = merchant;
    shop.goods = std::shared_ptr<core::Collection<core::Item>>(merchant, &merchant->items);
    shop.rate = rate;
    return shop;
}

constexpr int left = 57;
constexpr int top = 30;

std::string click(int x, int y) { return std::format("click {} {}\nwait 2", left + x, top + y); }
/// Rows of goods and of things of the party member, counted from 0.
std::string goods(int row) { return click(200, 100 + 102 * row); }
std::string own(int row) { return click(450, 100 + 102 * row); }

const std::string buy = click(86, 371);
const std::string sell = click(396, 371);
const std::string done = click(629, 371);

}  // namespace

TEST_CASE("the party buys and sells with the mouse") {
    Market market;
    const core::Shop shop = shop_of(market.merchant, 20);
    const auto task = market.start(market.adventure().show_shop(shop));
    REQUIRE(market.is_open());
    market.shot("shop");

    core::Creature& buyer = *market.game().active;
    const auto goods_before = core::things_for_sale(*shop.goods);
    const auto own_before = core::things_for_sale(buyer.items);
    const std::string name = goods_before[1]->name;
    market.play(goods(1));
    market.play(buy);
    CHECK(shop.goods->size() == goods_before.size() - 1);
    CHECK(core::things_for_sale(buyer.items).size() == own_before.size() + 1);
    CHECK(core::things_for_sale(buyer.items).back()->name == name);
    CHECK(buyer.money() == 500 - shop.price_of(*goods_before[1]));

    // The last thing of the party member is far below, the scroll bar brings it into view.
    const int pages = static_cast<int>(own_before.size());
    for (int i = 0; i < pages; ++i) {
        market.play(click(653, 347));
    }
    market.play(own(2));
    market.shot("shop_bought");
    market.play(sell);
    CHECK(core::things_for_sale(buyer.items).size() == own_before.size());
    CHECK(shop.goods->size() == goods_before.size());
    CHECK((*shop.goods)[shop.goods->size() - 1]->name == name);
    CHECK(buyer.money() ==
          500 - shop.price_of(*goods_before[1]) + shop.offer_for(*goods_before[1]));

    market.play(done);
    CHECK(task.done());
}

TEST_CASE("the party buys and sells with the keys") {
    Market market(l10n::Language::Russian);
    const core::Shop shop = shop_of(market.merchant, 20);
    const auto task = market.start(market.adventure().show_shop(shop));
    market.shot("shop_russian");

    core::Creature& buyer = *market.game().active;
    const auto goods_before = core::things_for_sale(*shop.goods);
    const auto own_before = core::things_for_sale(buyer.items);
    market.play("key Down\nkey Down\nkey Down\nkey b\nwait 2");
    CHECK_FALSE(shop.goods->contains(goods_before[3]));
    CHECK(core::things_for_sale(buyer.items).back()->name == goods_before[3]->name);

    market.play("key Right\nkey End\nwait 1\nkey s\nwait 2");
    CHECK(core::things_for_sale(buyer.items).size() == own_before.size());
    market.play("key Tab\nkey Home\nwait 1\nkey b\nwait 2");
    CHECK_FALSE(shop.goods->contains(goods_before[0]));

    market.play("key Escape\nwait 2");
    CHECK(task.done());
}

TEST_CASE("the party buys and sells with a gamepad") {
    Market market;
    const core::Shop shop = shop_of(market.merchant, 20);
    const auto task = market.start(market.adventure().show_shop(shop));
    const auto press = [&](const char* button) {
        market.play(std::format("pad {}\nwait 2", button));
    };

    core::Creature& buyer = *market.game().active;
    const auto goods_before = core::things_for_sale(*shop.goods);
    const auto own_before = core::things_for_sale(buyer.items);
    press("dpdown");  // the pointer comes to the first thing
    press("dpdown");
    press("a");
    market.shot("shop_gamepad");
    press("start");
    CHECK_FALSE(shop.goods->contains(goods_before[1]));
    CHECK(core::things_for_sale(buyer.items).size() == own_before.size() + 1);

    // The same button sells when something of the party is chosen.
    press("dpright");
    press("a");
    press("start");
    CHECK(core::things_for_sale(buyer.items).size() == own_before.size());
    CHECK(shop.goods->size() == goods_before.size());

    press("b");
    CHECK(task.done());
}

TEST_CASE("the first thing is the next one after a purchase") {
    Market market;
    const core::Shop shop = shop_of(market.merchant, 0);
    const auto task = market.start(market.adventure().show_shop(shop));
    const auto goods_before = core::things_for_sale(*shop.goods);
    market.play("key b\nwait 2\nkey b\nwait 2");
    CHECK_FALSE(shop.goods->contains(goods_before[0]));
    CHECK_FALSE(shop.goods->contains(goods_before[1]));
    CHECK(shop.goods->contains(goods_before[2]));
    market.play("key Escape\nwait 2");
    CHECK(task.done());
}

TEST_CASE("a shop of 2.6.x tells more about its things") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        const std::string suffix = language == l10n::Language::English ? "" : "_russian";
        Market market(language);
        core::Ruleset& rules = market.game().rules;
        rules = core::community_rules();
        rules.currency = "Credits";
        rules.money_is_gold = false;
        const core::Shop shop = shop_of(market.merchant, 20);
        const auto goods_before = core::things_for_sale(*shop.goods);
        REQUIRE(goods_before.size() > 3);
        goods_before[0]->set_min_level(5);
        goods_before[0]->set_size(core::BodySize::Large);
        goods_before[1]->name = "Two-Handed Sword of the Ancient Kings";
        goods_before[1]->set_min_level(12);
        goods_before[1]->set_size(core::BodySize::Tiny);
        goods_before[1]->value = 12345;
        const auto task = market.start(market.adventure().show_shop(shop));
        market.shot("shop_community" + suffix);

        // Every size has its place in the row.
        const app::Texts& texts = market.ui().texts;
        for (int size = 1; size <= 5; ++size) {
            const std::string word =
                texts.phrase(core::size_phrase(static_cast<core::BodySize>(size)));
            CHECK(market.text_width(app::styles::text,
                                    texts.phrase("shop.only_for", {{"size", word}})) < 214);
        }

        market.play("key b\nwait 2");
        CHECK_FALSE(shop.goods->contains(goods_before[0]));
        CHECK(core::things_for_sale(market.game().active->items).back()->is_examined());
        const auto money = market.game().active->money();
        market.play("key Right\nkey End\nwait 1\nkey s\nwait 2");
        CHECK(market.game().active->money() == money + shop.offer_for(*goods_before[0]));
        CHECK(market.game().active->items[market.game().active->items.size() - 1]->name ==
              "Credits");

        // Somebody has bought everything.
        shop.goods->clear();
        market.play("key b\nwait 2");
        CHECK(market.is_open());
        market.shot("shop_empty" + suffix);
        market.play("key Escape\nwait 2");
        CHECK(task.done());
    }
}

TEST_CASE("another member of the party goes on, without money it buys nothing") {
    Market market;
    const core::Shop shop = shop_of(market.merchant, 20);
    const auto task = market.start(market.adventure().show_shop(shop));
    const core::CreaturePtr first = market.game().active;
    market.play("click 270 540\nwait 2");  // the portrait of the second member
    CHECK(market.game().active != first);
    market.game().active->set_money(0, {});
    const auto count = shop.goods->size();
    market.play(buy);
    CHECK_FALSE(market.is_open());  // a message is over it
    market.shot("shop_no_money");
    market.play("key Return\nwait 2");
    CHECK(market.is_open());
    CHECK(shop.goods->size() == count);
    market.play(done);
    CHECK(task.done());
}
