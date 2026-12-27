// The Land Beyond: a murder in the house of the baron, the treasure of a lich, and the Eternal who
// waits in a volcano.
#include <algorithm>
#include <string>
#include <vector>

#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

const std::string potion = "Potion: an amber fluid";  // those of other colours do not heal
const std::vector<std::string> valuables{"Gold Piece", potion, "key"};

/// From the island and back. The first things that the party buys are the most important ones.
void visit_shop(Leader& leader) {
    const std::string trade = "Ask if he has anything to buy or sell.";
    leader.play([&] { leader.leave_through("Clothmakers"); });
    leader.play([&] {
        leader.travel("Cloth Merchant and Friends");
        leader.sell("Armor Merchant", trade,
                    {"Chain Mail Armor", "Leather Armor", "Buckler Shield", "Scale Armor"});
        leader.equip("Armor Merchant", trade, {"Large Shield", "Helm", "Leather Armor"});
        leader.equip("Weapon Merchant", trade, {"Battle Axe", "Long Sword"});
        for (int i = 0; i < 5; ++i) {  // the merchant has only four of them at once
            leader.buy("Potion Merchant", trade, {"Amber Potion of Healing"});
        }
        leader.leave_through("EntryPoint1");
    });
}

/// The friar brings the dead back to life if the party can pay for it.
void visit_temple(Leader& leader) {
    leader.play([&] {
        leader.leave_through("Temple of Tutor");
        leader.travel("Friar Chance");
        const CreaturePtr donor = leader.pool_money();
        if (donor && donor->money() >= 500 && leader.count_dead() > 0) {
            leader.talk("Friar Chance", {"We'll donate 500 GP for a raise dead incantation."});
        }
        leader.leave_through("The Temple");
    });
}

void visit_cutter(Leader& leader) {
    leader.play([&] {
        leader.leave_through("Thieve's Guild");
        leader.travel("Cutter");
        leader.talk("Cutter", {"Greetings"});
        leader.leave_through("EntryPoint1");
    });
}

void ask_mayor(Leader& leader, const std::vector<std::string>& topics) {
    leader.play([&] { leader.leave_through("Mayor's Home"); });
    leader.play([&] {
        leader.travel("The Mayor");
        leader.talk("Mayor", topics);
        leader.leave_through("EntryPoint1");
    });
}

/// In the version of 2.6.x the mayor tells strangers nothing about the murder.
void listen_to_gossip(Leader& leader) {
    ask_mayor(leader, {"Nice to meet you",
                       "As a matter of fact, we're looking for a ship to continue our travel.",
                       "Well then, where's the best place to live in the meantime?"});
    leader.play([&] { leader.leave_through("Clothmakers"); });
    leader.play([&] {
        leader.travel("Cloth Merchant and Friends");
        leader.talk("Cloth Merchant", {"We're looking for a place to spend a few days. Do you know "
                                       "who we should ask?"});
        leader.leave_through("EntryPoint1");
    });
}

/// The evidence lies four floors below the house of the baron.
void solve_murder(Leader& leader, bool is_new) {
    std::vector<std::string> topics{"Offer to investigate the murder",
                                    "Tell the mayor that you will investigate the murder"};
    if (is_new) {
        listen_to_gossip(leader);
        topics.insert(topics.begin(),
                      "We've talked to the merchants, and understood something serious happened.");
    }
    ask_mayor(leader, topics);
    leader.play([&] { leader.leave_through("Baron's House"); });
    leader.play([&] {
        leader.visit("Kingsmen");
        leader.talk("Kingsmen Captain", {"Show the Writ of Passage from the Mayor"});
        leader.leave_through("EntryPoint2");
    });
    leader.play([&] { leader.leave_through("tolev2"); });
    leader.play([&] {
        leader.travel("The snake");
        leader.find("Torch");
        leader.travel("Horrors 2");
        leader.find("Raw Eternium");
    });
    leader.play([&] { leader.leave_through("pitdownto4"); });
    leader.play([&] {
        leader.travel("Remains of Invention");
        leader.use("Raw Eternium");
        leader.use("Torch");
        leader.travel("Evidence");
        leader.find("Knife");
    });
    leader.play([&] { leader.travel("Baron Son and Company"); });
    leader.play([&] { leader.leave_through("up to 2"); });
    leader.play([&] { leader.leave_through("Nuros Stairs"); });
    leader.play([&] {
        leader.leave_through("Back up to first floor");
        leader.visit("Kingsmen");
        leader.leave_through("EntryPoint1");
    });
    ask_mayor(leader, {"Report on your findings"});
}

/// The orb opens the way into the volcano. Living fire guards it, but it is afraid of ice.
void fetch_orb_and_sword(Leader& leader) {
    leader.save_for("Fire Phase", "Globe of Ice");
    leader.strike_crowds_with("Dreamspell", 3);
    leader.play([&] { leader.leave_through("Cave of Wonder"); });
    leader.play([&] {
        leader.travel("Altar Call");
        leader.share("Globe of Ice");
        leader.go({10, 11});
        leader.answer({"nothing"});
        leader.go({11, 11}, {8, 8});
        leader.travel("Altar Call II");
        leader.share("Globe of Ice");
    });
    leader.play([&] {
        leader.travel("Fire Fire");
        leader.leave_through("Cave of Wonder");
        leader.travel("Magic Chest");
        leader.find("Amulet of Evermore");
        leader.find("Potion of Restoration");
        leader.find("Brass Key");
        leader.leave_through("Cave of Wonder Down");
    });
    leader.play([&] {
        leader.travel("Undead Realm");
        leader.find("Orb of Passage");
        leader.find("Holy Sword");
    });
    leader.play([&] {
        leader.travel("Altar Call III");
        leader.answer({"nothing"});
        leader.go({8, 2}, {7, 8});
        leader.leave_through("Cave of Wonder");
    });
    leader.strike_crowds_with("", 0);
}

/// There is no lich: his treasure is a trap for the greedy. The dungeon is a good school for the
/// party, and nothing in the volcano is as easy.
void see_through_trap(Leader& leader) {
    leader.play([&] { leader.leave_through("BH Pub"); });
    leader.play([&] {
        leader.visit("Half Bogan");
        leader.answer({"Yes, we'll accept the quest to kill the Lich"});
        leader.talk("Half-Bogan",
                    {"Ask what he wants", "Ask him to be clearer", "What do you want us to do?",
                     "How can we be sure of this?", "Indicate some interest in this quest"});
        leader.leave_through("Boar's Head Pub Front Door");
    });
    leader.play([&] { leader.leave_through("menagerie place"); });
    leader.play([&] { leader.leave_through("downtodemon"); });

    std::vector<std::string> booty = valuables;
    booty.push_back("Chain Mail Armor");
    leader.collect(booty);
    for (int i = 1; i <= 20; ++i) {
        leader.play([&] { leader.travel("Undead Fill #" + std::to_string(i)); });
    }
    leader.collect(valuables);

    leader.play([&] { leader.leave_through("EntryPoint2"); });
    leader.play([&] {
        leader.visit("The Golems");
        leader.answer({"neverwinter"});
        leader.talk("Iron Golem", {"Tell him you know the password"});
    });
    leader.play([&] {
        leader.travel("Fool's Gold");
        const bool is_wise = !leader.is_over() && !leader.has_quest("Kill the Lich");
        leader.insist(is_wise, "greed was stronger");
    });
    leader.play([&] { leader.leave_through("EntryPoint1"); });
    leader.play([&] { leader.leave_through("EntryPoint1"); });
    leader.play([&] { leader.leave_through("exit to island from menagerie"); });
}

/// Five things for the orb that holds the Eternal, and the recipe
void gather_ingredients(Leader& leader) {
    leader.play([&] {
        leader.travel("Magical Dweomer");
        leader.leave_through("enter volcan");
    });
    leader.play([&] {
        leader.travel("Sleepy Guard");
        leader.travel("Kyprissian Experiment");
        leader.find("Odd leaves");
    });
    leader.play([&] {
        leader.attack("Crazy Guy");
        leader.find("Scroll");
        leader.use("Scroll");
    });
    leader.play([&] {
        leader.travel("And another thing");
        leader.find("Bubbling Potion");
    });
    leader.play([&] {
        leader.travel("Remains3");
        leader.find("Eternium Crystal");
        leader.travel("Yet another thing");
        leader.find("Pulsating Rock");
    });
    leader.play([&] {
        leader.travel("Kyparissians");
        leader.find("Amulet of Warding");
    });
}

/// Three stones for three levers. They turn off a magic wall one floor below.
void turn_off_wall(Leader& leader) {
    const auto pull_lever = [&](const std::string& stone, const std::string& panel) {
        leader.bring(stone, panel,
                     {"Place " + stone + " in the indentation", "Pull lever down", "Leave"});
    };
    leader.play([&] {
        leader.travel("fire guys");
        leader.find("egg-shaped stone");
        pull_lever("egg-shaped stone", "Panel Box 1");
    });
    leader.play([&] {
        leader.travel("dragon dude");
        leader.find("circular stone");
        pull_lever("circular stone", "Panel Box 3");
    });
    leader.play([&] { leader.leave_through("Ladder Down"); });
    leader.play([&] {
        leader.travel("engine sound");
        leader.find("diamond-shaped stone");
        leader.leave_through("Closed Stair Up");
    });
    leader.play([&] { pull_lever("diamond-shaped stone", "Panel Box 2"); });
}

void go_to_lowest_floor(Leader& leader) {
    for (const char* const exit : {"enter volcan", "Ladder Down", "Stairs Down"}) {
        leader.play([&] { leader.leave_through(exit); });
    }
}
void return_from_lowest_floor(Leader& leader) {
    leader.play([&] { leader.leave_through("Far Stair Up"); });
    leader.play([&] {
        leader.leave_through("Stairs Up");
        leader.leave_through("Main Entrance");
    });
}

void finish(const char* tome) {
    const auto player = new_player(tome);
    Leader leader(*player);
    INFO(leader.story());
    leader.hurry();  // the heat of the volcano burns on every step
    leader.collect(valuables);
    leader.heal_with(
        {potion, "Amber Potion of Healing", "Amulet of Evermore", "Potion of Restoration"});
    leader.wear({"Chain Mail Armor", "Scale Armor", "Leather Armor", "Large Shield", "Shield",
                 "Iron Shield", "Buckler Shield", "Helm"});

    leader.play([&] {
        leader.travel("difficulty thing");  // half of the health for every enemy
        leader.talk("Lotharien Ruu", {"Player Control"});
        leader.talk("Durge", {"Player Control"});
    });
    visit_shop(leader);
    solve_murder(leader, is_community(tome));
    leader.learn({{"Perfect Hit"},
                  {"Healing Hands", 2},
                  {"Revive", 3},
                  {"Battle Armor", 2},
                  {"Dagger"},
                  {"Bow"},
                  {"Sword"},
                  {"Axe"},
                  {"Healing Hands"}});
    visit_shop(leader);

    visit_cutter(leader);  // he trusts the party only because there is a thief in it
    fetch_orb_and_sword(leader);
    see_through_trap(leader);
    visit_shop(leader);

    gather_ingredients(leader);
    leader.play([&] { leader.leave_through("Ladder Down"); });
    leader.play([&] {
        leader.travel("The Pods");
        leader.find("Slaver Orb");
    });
    turn_off_wall(leader);
    leader.play([&] {
        leader.leave_through("Stairs Up");
        leader.leave_through("Main Entrance");
    });
    visit_cutter(leader);  // the sword is for him, and the next enemy would break it
    visit_temple(leader);
    visit_shop(leader);

    go_to_lowest_floor(leader);
    leader.play([&] {
        leader.travel("Force Field");
        leader.travel("fire guys 2");
    });
    leader.play([&] { leader.travel("Nasties"); });
    leader.play([&] { leader.travel("Demonic Dragon"); });
    return_from_lowest_floor(leader);
    visit_shop(leader);  // the dragon has broken every weapon
    leader.play([&] {
        leader.leave_through("Temple of Tutor");
        leader.travel("Friar Chance");
        leader.rest_well();
        leader.leave_through("The Temple");
    });

    // The Eternal cannot die before his dragon.
    leader.strike_with("Slaver Orb", "Eternal");
    go_to_lowest_floor(leader);
    leader.play([&] { leader.travel("Lotsa Eternium"); });
    leader.play([&] { leader.travel("fire guys 3"); });
    leader.play([&] {
        leader.attack("The Eternal");
        leader.find("Helm of Drann");
    });
    return_from_lowest_floor(leader);
    visit_temple(leader);
    leader.play([&] { leader.leave_through("The Docks"); });
    CHECK(player->state() == Game::State::LeftTome);
}

}  // namespace

TEST_CASE("The Land Beyond can be finished") { finish("The Land Beyond"); }

TEST_CASE("The Land Beyond of 2.6.x can be finished" * doctest::test_suite("2.6.x")) {
    if (has_community_data()) {
        finish("Community/Tomes/Eternia/The Land Beyond");
    }
}
