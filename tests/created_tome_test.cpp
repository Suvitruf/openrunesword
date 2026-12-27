// A tome that the wizard has made: a village, and caves and dungeons that nobody has seen before.
#include "explorer.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

TEST_CASE("A created tome can be finished") {
    // Three dungeons around the village, and both quests
    const auto player = new_player(NewTome{.wish = {.size = 0}}, /*seed=*/27);
    Leader leader(*player);
    INFO(leader.story());
    leader.learn({{"Sword"}, {"Axe"}, {"Healing Hands", 3}, {"Battle Armor", 2}});
    leader.collect({"Gold Piece", "Mallet Handle", "Mallet Head", "Bone Wand", "Iron Wand",
                    "Brass Wand", "Wooden Wand"});

    const int village = player->game().map->index;
    visit_everything(leader);

    // All parts of both quests are there.
    go_to(leader, map_with(player->game(), "Gong Room"));
    leader.play([&] {
        leader.travel("Gong Room");
        leader.combine("Bone Wand", "Iron Wand");
        leader.combine("Brass Wand", "Wooden Wand");
        leader.combine("Bone Iron Wand", "Brass Wooden Wand");
        leader.combine("Mallet Handle", "Mallet Head");
        leader.use("Mallet of Light and Darkness");
    });
    CHECK(leader.owner_of("Nod Staff of Wonder"));
    CHECK(player->game().tome.creatures[0]->level > 2);
    CHECK(player->game().tome.creatures.size() == 9);  // nobody has stayed in the Wumpus

    go_to(leader, village);
    leader.play([&] { leader.leave_through("Exit to Main Menu"); });
    CHECK(player->state() == Game::State::LeftTome);
}

TEST_CASE("A created tome of 2.6.x can be finished" * doctest::test_suite("2.6.x")) {
    if (!has_community_data()) {
        return;
    }
    // Shops and a ruin, and something behind each of the four caves around the village
    const auto player = new_player(NewTome{.wish = {.party = 2, .size = 0},
                                           .world = "Community/Roster/Eternia",
                                           .story = "The Wild"},
                                   /*seed=*/17);
    CHECK(player->game().area->plot->maps.size() == 10);
    Leader leader(*player);
    INFO(leader.story());
    leader.learn({{"Sword"}, {"Axe"}, {"Healing Hands", 3}, {"Battle Armor", 2}});
    const int village = player->game().map->index;
    visit_everything(leader);
    go_to(leader, village);
    leader.play([&] { leader.leave_through("Exit to Main Menu"); });
    CHECK(player->state() == Game::State::LeftTome);
}
