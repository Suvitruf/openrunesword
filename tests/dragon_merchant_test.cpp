// The Dragon Merchant from the village to the cave of the dragon and back.
#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

void finish(const char* tome) {
    const auto player = new_player(tome);
    Leader leader(*player);
    INFO(leader.story());

    REQUIRE(leader.position() == Point{20, 13});
    leader.play([&] {
        leader.go({21, 7}, {10, 18});
        leader.go({10, 17});
        leader.talk("Dragon Merchant", {"Ask about his wares", "Offer to hunt for a dragon"});
        leader.go({10, 18}, {21, 7});
        leader.go({23, 7}, {13, 16});
        leader.go({14, 17});
        leader.buy("Johan the Merchant", "Do you have any additional supplies?",
                   {"Healing Potion"});
        leader.go({13, 16}, {23, 7});
    });

    // Eyes and lizards guard the cave.
    leader.play([&] {
        leader.go({11, 15}, {51, 23});
        leader.go({41, 35});
    });
    leader.play([&] { leader.go({51, 5}); });
    leader.play([&] { leader.hunt({55, 5}, "Emerald Dragon", "Binding Lamp"); });

    leader.play([&] {
        for (const Point cell : {Point{45, 3}, Point{38, 3}, Point{40, 16}, Point{41, 35}}) {
            leader.go(cell);
        }
        leader.go({51, 23}, {11, 15});
        leader.go({21, 7}, {10, 18});
        leader.go({10, 17});
        leader.talk("Dragon Merchant", {"Offer the captured dragon as a prize"});
        leader.go({10, 18}, {21, 7});
        // Now the party has enough money for the temple.
        leader.go({19, 7}, {11, 20});
        leader.go({11, 19});
        leader.talk("Friar Crick", {"We'll donate 200 GP for 100% healing.", "Leave"});
        leader.go({11, 20}, {19, 7});
        leader.go({20, 13});
    });

    REQUIRE(player->state() == Game::State::LeftTome);
    CHECK(has_brought(*player, tome, "Amulet of the Dragon"));
}

}  // namespace

TEST_CASE("The Dragon Merchant can be finished") { finish("The Dragon Merchant"); }

TEST_CASE("The Dragon Merchant of 2.6.x can be finished" * doctest::test_suite("2.6.x")) {
    if (has_community_data()) {
        finish("Community/Tomes/Eternia/Dragon Merchant");
    }
}
