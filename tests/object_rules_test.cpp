// What the editor knows about the parts of a tome: events, cells, conversations, kinds of things.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <memory>
#include <set>
#include <string>
#include <utility>

#include "camp.h"
#include "core/game/examine.h"
#include "core/game/inventory.h"
#include "core/log.h"
#include "creator/rules.h"
#include "small_world.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using core::Event;
using core::Item;
using core::ItemFamily;

namespace {

/// Mistakes in scripts go to the log.
class CleanLog {
public:
    CleanLog() : previous_(core::set_log_sink(complain)) {}
    ~CleanLog() { core::set_log_sink(previous_); }
    CleanLog(const CleanLog&) = delete;
    CleanLog& operator=(const CleanLog&) = delete;

private:
    static void complain(core::LogLevel level, std::string_view text) {
        if (level >= core::LogLevel::Warning) {
            FAIL_CHECK(std::string(text));
        }
    }
    core::LogSink previous_;
};

core::ItemPtr add_thing(core::Collection<Item>& items, ItemFamily family) {
    const auto item = items.add();
    item->name = "Bread";
    item->family = static_cast<int>(family);
    item->count = 1;
    return item;
}

}  // namespace

TEST_CASE("The owner of a trigger decides which events it can wait for") {
    for (const bool community : {false, true}) {
        for (const Kind owner : {Kind::Tome, Kind::Encounter, Kind::Theme, Kind::Creature,
                                 Kind::Item, Kind::Topic, Kind::Trigger}) {
            const auto events = events_of(owner, community);
            CHECK(events.front() == Event::None);
            CHECK(std::set(events.begin(), events.end()).size() == events.size());
        }
    }
    const auto knows = [](Kind owner, Event event, bool community = false) {
        return std::ranges::count(events_of(owner, community), event) == 1;
    };
    CHECK(events_of(Kind::Topic, false).size() == 3);
    CHECK(knows(Kind::Tome, Event::PostEnterTome));
    CHECK_FALSE(knows(Kind::Tome, Event::OnAttack));
    CHECK(knows(Kind::Theme, Event::PreEnterEncounter));
    CHECK(knows(Kind::Item, Event::OnUseOnCreature));
    CHECK(knows(Kind::Creature, Event::OnRealTime));
    CHECK_FALSE(knows(Kind::Creature, Event::PreApplyDamage));
    CHECK(knows(Kind::Creature, Event::PreApplyDamage, true));
    CHECK(knows(Kind::Trigger, Event::PostTopic));

    CHECK_FALSE(ever_happens(Event::PreSplit, true));
    CHECK_FALSE(ever_happens(Event::PreSearchTraps, false));
    CHECK(ever_happens(Event::PreSearchTraps, true));
    CHECK(ever_happens(Event::PreTake, false));
}

TEST_CASE("The party can stand on the ground with a way out") {
    core::Tome tome;
    const auto area = tome.areas.add();
    area->plot = std::make_shared<core::Plot>();
    area->plot->maps.append(
        std::make_shared<core::Map>(small_map("Meadow", core::Map::Kind::Wilderness)));
    core::Map& map = *area->plot->maps[0];
    add_exit(map, "Gate", {2, 3});
    CHECK(can_stand(map, {2, 3}));
    CHECK_FALSE(can_stand(map, {2, 6}));
    CHECK_FALSE(can_stand(map, {-1, 0}));
    CHECK(leads_somewhere(tome, 1, 1, 1));
    CHECK_FALSE(leads_somewhere(tome, 2, 1, 1));
    CHECK_FALSE(leads_somewhere(tome, 1, 2, 1));
    CHECK_FALSE(leads_somewhere(tome, 1, 1, 2));

    // One side is enough, whether the wall is here or in the next cell.
    const auto block = map.tiles.add();
    block->set_style(11);
    map.at(2, 3).middle = block->index;
    CHECK_FALSE(can_stand(map, {2, 3}));
    CHECK_FALSE(leads_somewhere(tome, 1, 1, 1));
    block->walls = 0xFE;
    CHECK(can_stand(map, {2, 3}));

    map.at(2, 3) = {};
    CHECK_FALSE(can_stand(map, {2, 3}));
}

TEST_CASE("A creature that nobody can ignore must let the party go") {
    core::Creature creature;
    creature.set(core::Creature::Aggressive, true);
    CHECK(lets_go(creature));  // it says nothing at all
    const auto topic = creature.conversations.add()->topics.add();
    CHECK_FALSE(lets_go(creature));
    topic->action = static_cast<int>(core::Topic::Action::EndConversation);
    CHECK(lets_go(creature));
    topic->action = static_cast<int>(core::Topic::Action::RemoveTopic);
    CHECK_FALSE(lets_go(creature));
    creature.set(core::Creature::Aggressive, false);
    CHECK(lets_go(creature));
}

TEST_CASE("Another kind of a thing needs other fields") {
    Item item;
    const auto turn_into = [&](ItemFamily family) { set_family(item, static_cast<int>(family)); };
    turn_into(ItemFamily::Weapon);
    CHECK(item.wear_type() == Item::OneHand);
    CHECK(item.damage_type() == 1);
    item.set_wear_type(Item::TwoHands);
    item.set_range_type(2);
    item.set_damage_type(4);
    item.damage = 8;
    item.damage_bonus = item.attack_bonus = item.defense = 2;
    item.stored_action_points = 5;

    // Weapons have the same fields.
    turn_into(ItemFamily::Thrown);
    CHECK(item.wear_type() == Item::TwoHands);
    CHECK(item.range_type() == 2);
    CHECK(item.damage_type() == 4);
    CHECK(item.damage == 8);

    turn_into(ItemFamily::Armor);
    CHECK(item.wear_type() == Item::Body);
    CHECK(item.damage == 0);
    CHECK(item.damage_bonus == 0);
    CHECK(item.defense == 2);
    CHECK(item.stored_action_points == 5);
    item.resistance = 30;
    item.set_resistance_type(3);
    item.set_resistance_bonus(12);

    turn_into(ItemFamily::Weapon);
    CHECK(item.resistance == 0);
    CHECK(item.damage_type() == 1);

    turn_into(ItemFamily::Food);
    CHECK(item.wear_type() == Item::OneHand);
    CHECK(item.damage_type() == 1);
    CHECK(item.stored_action_points == 0);
    item.set_damage_type(6);
    set_shelf_life(item, 3);
    CHECK(item.triggers.size() == 2);

    turn_into(ItemFamily::Key);
    CHECK(item.triggers.empty());
    CHECK(item.resistance_types == 0);
    CHECK(item.damage_bonus == 0);
}

TEST_CASE("Every part of a picture becomes a tile") {
    core::Map map = small_map("Meadow", core::Map::Kind::Town);
    map.at(1, 1).encounter = 7;
    make_tiles(map, 3);
    REQUIRE(map.tiles.size() == 3);
    CHECK(map.tiles[2]->picture_index == 2);
    CHECK(map.at(1, 1).bottom == 0);
    CHECK(map.at(1, 1).encounter == 7);
}

TEST_CASE("Food goes bad by the rules of 2.6.4") {
    const CleanLog log;
    Camp camp;
    core::Game& game = camp.game;
    game.rules = core::community_rules();
    const auto today = [&](int day, int moon, int year) {
        game.tome.cycle = day;
        game.tome.moon = moon;
        game.tome.year = year;
    };
    const auto lay_down = [&](int days) {
        const auto food = add_thing(camp.encounter->items, ItemFamily::Food);
        food->set_damage_type(1);
        food->triggers.add()->name = "Crumbs";
        set_shelf_life(*food, 9);
        set_shelf_life(*food, days);  // only the last one counts
        CHECK(food->damage_bonus == days);
        return food;
    };
    const auto take = [&](const core::ItemPtr& food) {
        CHECK(run(core::move_item(game, {.item = food,
                                         .from = core::ItemList::Ground,
                                         .to = core::ItemList::Bag,
                                         .owner = camp.borak,
                                         .receiver = camp.borak,
                                         .searching = true})));
        return camp.borak->items[camp.borak->items.size() - 1];
    };
    const auto look_at = [&](const core::ItemPtr& food) {
        run(core::examine_item(game, food, false));
        return food->name;
    };

    SUBCASE("it is good until the last day") {
        today(48, 10, 1000);
        const auto food = lay_down(5);
        REQUIRE(food->triggers.size() == 3);
        CHECK(food->triggers[2]->name == "Best before 5 days");
        today(20, 10, 1001);  // it lay here for a year, nobody minds
        CHECK(look_at(food) == "Bread");
        const auto mine = take(food);
        CHECK(look_at(mine) == "Bread");
        today(24, 10, 1001);
        CHECK(look_at(mine) == "Bread");
        today(25, 10, 1001);
        CHECK(look_at(mine) == "Rotten Bread");
        CHECK(mine->damage_type() == 6);
        today(26, 10, 1001);
        CHECK(look_at(mine) == "Rotten Bread");
    }
    SUBCASE("a moon has 50 days") {
        today(49, 3, 17);
        const auto mine = take(lay_down(3));
        today(50, 3, 17);
        CHECK(look_at(mine) == "Bread");
        today(1, 4, 17);
        CHECK(look_at(mine) == "Bread");
        today(2, 4, 17);
        CHECK(look_at(mine) == "Rotten Bread");
    }
    SUBCASE("a year has 10 moons") {
        today(49, 10, 9999);
        const auto mine = take(lay_down(3));
        today(1, 1, 10000);
        CHECK(look_at(mine) == "Bread");
        today(2, 1, 10000);
        CHECK(look_at(mine) == "Rotten Bread");
    }
    SUBCASE("a moon and more") {
        today(10, 2, 5);
        const auto mine = take(lay_down(120));
        today(29, 4, 5);
        CHECK(look_at(mine) == "Bread");
        today(30, 4, 5);
        CHECK(look_at(mine) == "Rotten Bread");
    }
    SUBCASE("it may be good for ever") {
        const auto food = lay_down(0);
        CHECK(food->triggers.size() == 1);
        CHECK(food->triggers[0]->name == "Crumbs");
    }
    SUBCASE("one day") { CHECK(lay_down(1)->triggers[2]->name == "Best before 1 day"); }
}
