// The Hunt: the rod, the parchment and the coin.
#include <algorithm>
#include <string>
#include <vector>

#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

const std::string trade = "Ask if he has anything to buy or sell.";

/// From the place where every quest begins to the south of the jungle and into the caves.
void go_to_caves(Leader& leader) {
    leader.play([&] {
        leader.leave_through("Secret Passage #1");
        leader.leave_through("Up Staircase #2");
    });
    leader.play([&] {
        leader.leave_through("Delver's Hole");
        leader.leave_through("Hole Down");
    });
    leader.play([&] { leader.leave_through("Hole Down"); });
}

void finish(const char* tome) {
    const bool is_new = is_community(tome);  // the version of 2.6.x
    const auto player = new_player(tome);
    Leader leader(*player);
    INFO(leader.story());
    const auto has_won = [&](const std::string& quest) {
        const auto& facts = player->game().tome.factoids;
        return std::any_of(facts.begin(), facts.end(),
                           [&](const auto& fact) { return fact->text == quest; });
    };
    leader.collect({"Gold Piece", "Night Howler Pelt", "Glistening Gem", "Sylvan Leather"});
    leader.wear({"Plate Mail Armor", "Large Shield", "Helm"});

    REQUIRE(leader.position() == Point{30, 5});
    leader.play([&] {
        leader.leave_through("Traders Shop");
        leader.travel("difficulty thing");  // half of the health for every enemy
        leader.travel("Cloth Merchant and Friends");
        leader.equip("Armor Merchant", trade, {"Helm", "Large Shield"});
        leader.buy("Potion Merchant", trade, {"Amberheal Potion"});
        leader.leave_through("FrontDoor");
    });

    // The first quest. The key and the horn of the witch are at the other end of the jungle.
    leader.play([&] {
        leader.leave_through("Secret Passage #1");
        leader.leave_through("Up Staircase #2");
    });
    leader.play([&] {
        leader.travel("WitchHeadKeythree");
        leader.find("Key");
        leader.travel("Horn");
        leader.find("Horn");
    });
    leader.play([&] {
        leader.leave_through("Secret Passage #2");
        leader.leave_through("Up Staircase #1");
    });
    leader.play([&] {
        leader.leave_through("Den of Disease");
        leader.travel("Interesting Chest");
        leader.find("Scroll");
        leader.leave_through("Up Staircase");
    });
    leader.play([&] {
        leader.leave_through("Secret Passage #1");
        leader.travel("Bubbling Acid Pool");
        leader.use("Scroll");
        leader.wait_for("Trapper Jungle");
    });
    CHECK(has_won("part 1 success"));

    // The second quest. Only poison kills the trolls.
    leader.play([&] {
        leader.leave_through("Traders Shop");
        leader.travel("Cloth Merchant and Friends");
        leader.sell("Weapon Merchant", trade,
                    {"Rod of Rulership", "Night Howler Pelt", "Glistening Gem", "Sylvan Leather"});
        leader.buy("Weapon Merchant", trade, {"Bane Dagger"});
        leader.poison_with("Bane Dagger");
        leader.learn({{"Battle Armor"}, {"Healing Hands"}, {"Critical Strike"}});
        leader.buy("Potion Merchant", trade, {"Amberheal Potion"});
        leader.leave_through("FrontDoor");
    });
    leader.fight_with({"Bane Dagger"}, "Darkover Troll");
    go_to_caves(leader);
    if (is_new) {
        leader.play([&] { leader.leave_through("Hole Down"); });  // they have moved
    }
    leader.play([&] {
        leader.travel("Darkover Trolls");
        leader.find("Bone Key");
        leader.find("Aquan Orb");
        leader.use("Aquan Orb");
        leader.find("St. Zyrix Parchment");
        if (!is_new) {
            leader.wait_for("Trapper Jungle");
        }
    });
    if (is_new) {
        leader.play([&] { leader.leave_through("Hole Down"); });
        leader.play([&] {
            leader.travel("Zyrix Shrine");
            leader.use("St. Zyrix Parchment");
        });
        leader.play([&] { leader.wait_for("Trapper Jungle"); });
    }
    CHECK(has_won(is_new ? "success part 2" : "part 2 success"));

    // The third quest. The hag knows where the coin is, but she wants the seer dead.
    if (!is_new) {
        leader.play([&] { leader.leave_through("Morga's Crypt Entrance"); });
        leader.play([&] {
            leader.travel("Seer Quest");
            leader.use("Horn");
        });
        leader.play([&] { leader.leave_through("Exit Out"); });
    }
    go_to_caves(leader);
    for (int level = 3; level < 5; ++level) {
        leader.play([&] { leader.leave_through("Hole Down"); });
    }
    leader.play([&] {
        leader.travel("Hag");
        if (is_new) {  // the script does not find the seer, but the horn works on the hag too
            leader.use("Horn");
            leader.come_again("Hag");
        }
        leader.find("Small Box");
        leader.break_open("Small Box");
    });
    for (int level = 5; level > 1; --level) {
        leader.play([&] { leader.leave_through("Hole Up"); });
    }
    leader.play([&] {
        leader.travel("Gold Room");
        leader.use("Oceania Crystal Ball");
        leader.wait_for("Twisted Speare Pub");
    });
    CHECK(has_won("part 3 success") == !is_new);  // a mistake of the tome, see corrections.cpp

    leader.play([&] {
        leader.travel("game master farewell");
        leader.leave_through(2);
    });
    REQUIRE(player->state() == Game::State::LeftTome);
    CHECK(has_brought(*player, tome, "Glowing Coin"));
}

}  // namespace

TEST_CASE("The Hunt can be finished") { finish("The Hunt"); }

TEST_CASE("The Hunt of 2.6.x can be finished" * doctest::test_suite("2.6.x")) {
    if (has_community_data()) {
        finish("Community/Tomes/Eternia/The Hunt");
    }
}
