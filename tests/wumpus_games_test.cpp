// Wumpus Games: a beast in a maze that is different in every game. It runs from room to room, and
// it can swallow somebody, who comes out alive if the others win.
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

TEST_CASE("Wumpus Games can be finished") {
    const auto player = new_player("Wumpus Games");
    Leader leader(*player);
    INFO(leader.story());
    leader.play([&] { leader.chase("Wumpus"); });
    CHECK(player->game().tome.creatures.size() == 5);  // nobody has stayed in its stomach
    leader.play([&] { leader.attack("Mok Party"); });
    leader.play([&] { leader.leave_through("Up Staricase Out"); });
    CHECK(player->state() == Game::State::LeftTome);
}
