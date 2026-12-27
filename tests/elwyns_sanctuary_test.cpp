// Elwyn's Sanctuary, a tome of 2.6.x: a cleric has stolen the bell of a temple.
#include <string>
#include <vector>

#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

TEST_CASE("Elwyn's Sanctuary can be finished") {
    if (!has_community_data()) {
        return;
    }
    const auto player = new_player("Community/Tomes/Eternia/Elwyns Sactuary");
    Leader leader(*player);
    INFO(leader.story());
    const std::string trade = "Ask if he has anything to buy or sell.";
    leader.collect({"Gold Piece", "Gold piece", "Amberheal Potion", "Major Healing Potion"});
    leader.heal_with({"Major Healing Potion", "Potion"});
    leader.wear({"Chain Mail Armor", "Leather Armor", "Large Shield", "Buckler Shield", "Helm"});

    leader.play([&] { leader.leave_through("Temple"); });
    leader.play([&] {
        leader.travel("Elder Lehi");
        leader.leave_through("EntryPoint1");
    });
    CHECK(leader.has_quest("Bell"));
    leader.play([&] { leader.leave_through("Armour Merchant"); });
    leader.play([&] {
        leader.travel("Armour Merchant");
        leader.equip("Armour Merchant", trade, {"Large Shield", "Helm", "Leather Armor"});
        leader.travel("Potion Merchant");
        leader.buy("Potion Merchant", trade, {"Major Healing Potion", "Amberheal Potion"});
        leader.leave_through("Armour Merchant Entry/leave");
    });

    leader.play([&] { leader.leave_through("To Forest Path"); });
    leader.play([&] { leader.leave_through("To the Fortress"); });
    leader.play([&] { leader.leave_through("Fortress Entrance"); });
    leader.play([&] {
        leader.travel("Sacred Bell");
        leader.find("Sacred Bell");
    });
    leader.play([&] { leader.leave_through("Secret Exit"); });
    leader.play([&] { leader.leave_through("Town Portal"); });
    leader.play([&] { leader.leave_through("To town"); });
    leader.play([&] { leader.leave_through("Temple"); });
    leader.play([&] {
        leader.travel("Elder Lehi");
        CHECK_FALSE(leader.has_quest("Bell"));
        leader.leave_through("EntryPoint1");
    });
    leader.play([&] { leader.leave_through("Main Menu"); });
    CHECK(player->state() == Game::State::LeftTome);
}
