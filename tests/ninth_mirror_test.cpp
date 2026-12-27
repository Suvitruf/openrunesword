// The Ninth Mirror from the entrance of the crypt to the vampire and back.
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

TEST_CASE("The Ninth Mirror can be finished") {
    const auto player = new_player("The Ninth Mirror");
    Leader leader(*player);
    INFO(leader.story());
    const auto ring = [&](const char* times) {
        leader.answer({times});
        leader.use("Bell");
    };
    const char* const once = "One time only.";
    const char* const twice = "Two rings, please.";
    const char* const three_times = "Three rings, but no more.";

    REQUIRE(leader.position() == Point{4, 62});
    leader.play([&] {
        // Crystal burns brighter than wood, and its light shows a hint on the wall.
        leader.go({1, 62});
        leader.find("Tinder Box");
        leader.go({5, 61});
        leader.use("Crystal Flint");
        leader.go({5, 59});
        leader.find("Iron Key");

        // Three rooms behind three doors
        leader.go({1, 57});
        leader.open_door("Iron Key");
        leader.go({5, 58});
        leader.find("Golden Chalice");
        leader.go({1, 55});
        leader.open_door("Iron Key");
        leader.go({6, 55});
        leader.find("Bell");
        for (const char* const weapon : {"Holy Dagger", "Mace", "Hammer", "Rod"}) {
            leader.take_weapon(weapon);  // swords do not hurt the dead
        }
        leader.go({1, 53});
        leader.open_door("Iron Key");
        leader.go({5, 53});
        leader.find("Brass Key");
    });

    // Voices guard the tombs of two brothers, and the bell calms them.
    leader.play([&] {
        leader.go({14, 47});
        ring(once);
        leader.go({14, 48});
        ring(twice);
        leader.go({14, 49});
        ring(three_times);
        leader.go({14, 53});
        leader.find("Sha'greth Skull");
    });
    leader.play([&] {
        leader.go({8, 39});
        ring(three_times);
        leader.open_door("Iron Key");
        leader.go({9, 39});
        ring(once);
        leader.go({10, 39});
        ring(twice);
        leader.go({11, 39});
        leader.open_door("Iron Key");
        leader.go({13, 38});
        leader.find("Mor'greth Skull");
    });

    // The skulls open the stair to the second half of the crypt.
    leader.play([&] {
        leader.go({2, 22});
        leader.use("Sha'greth Skull");
        leader.use("Mor'greth Skull");
        leader.go({2, 21}, {6, 22});
        leader.go({8, 25});
        leader.open_door("Brass Key");
        leader.go({7, 27});
        leader.find("Rusted Key");
        leader.go({10, 26});
        leader.use("Bell");  // the wall turns, and opens the way to the east instead of the north
        leader.go({12, 27});
        leader.find("Raw Crystal");
        leader.go({15, 22});
        leader.take_weapon("Dagger of the Stake", /*is_main=*/true);

        // Five crystals open the pool.
        leader.go({15, 21}, {10, 20});
        leader.go({13, 15});
        leader.find("Mortar and Pestle");
        leader.find("Crystal Shard");
        for (const char* const crystal :
             {"Raw Crystal", "Crystal Shard", "Crystal Flint", "Crystal Flint", "Crystal Flint"}) {
            leader.combine(crystal, "Mortar and Pestle");
        }
        leader.go({13, 14});
        leader.open_door("Rusted Key");
        leader.go({13, 6});
        leader.use("Full Stone Bowl");
    });

    // Only the stake can kill the vampire.
    REQUIRE(leader.position() == Point{3, 7});
    leader.play([&] {
        leader.go({8, 5});
        leader.find("Deck of Wonder");
    });
    leader.play([&] {
        leader.go({3, 7});
        leader.use("Full Stone Bowl");
        leader.go({11, 20}, {15, 22});
        leader.go({12, 27});
        leader.go({10, 26});
        leader.use("Bell");
        leader.go({8, 25});
        leader.go({6, 21}, {2, 22});
        leader.go({4, 62});
    });

    REQUIRE(player->state() == Game::State::LeftTome);
    CHECK(has_brought(*player, "The Ninth Mirror", "Deck of Wonder"));
}
