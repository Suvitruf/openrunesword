// Mines of Mintor, a tome of 2.6.x about space. Nobody has written the base of the pirates, so the
// search for the artifact has no end.
#include <string>
#include <vector>

#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

TEST_CASE("Mines of Mintor can be played as far as its author has come") {
    if (!has_community_data()) {
        return;
    }
    const auto player = new_player("Community/Tomes/Colony Prime/Mines of Mintor");
    Leader leader(*player);
    INFO(leader.story());
    leader.strike_crowds_with("Laser Cannon", 1);  // the ship has nothing else

    leader.play([&] {
        leader.travel("UMC Station Chief");
        leader.talk("Branch Chief",
                    {"We are looking for some work, do you have anything right now?"});
    });
    CHECK(leader.has_quest("Artifact Recovery"));
    leader.play([&] {
        leader.travel("Store room theft");
        leader.find("Remote pieces");
        leader.travel("Security");
        leader.talk("Security Chief", {"We want to report a theft attempt.",
                                       "We brought the pieces of the remote with us."});
    });

    leader.play([&] { leader.travel("Port Manager", Point{33, 3}); });
    leader.play([&] { leader.leave_through("To Space"); });
    leader.play([&] { leader.leave_through("ToAsteroidBelt"); });
    leader.play([&] { leader.leave_through("Station"); });
    leader.play([&] { leader.travel("Post Load", Point{8, 18}); });
    leader.play([&] {
        leader.travel("Operations Room");
        leader.talk("Operations Chief",
                    {"We were hired by your main office to look for a stolen item.",
                     "What can you tell us about the mines?", "Why were they abandoned?",
                     "Really?  A group of mutants you say?", "Goodbye Chief"});
        leader.travel("Post Commander");
        leader.talk("Post Commander", {"What can you tell us about this artifact?",
                                       "Where was the artifact last seen?",
                                       "Any idea of where the best place to look for it is?",
                                       "Thanks for your help Hyster."});
    });
    leader.play([&] { leader.travel("Port Manager", Point{12, 17}); });
    leader.play([&] { leader.leave_through("EntryPoint1"); });
    leader.play([&] { leader.leave_through("Mine4"); });
    leader.play([&] { leader.travel("Fourth Load", Point{21, 23}); });
    leader.play([&] { leader.travel("Mutant Boss"); });
    leader.play([&] {
        leader.travel("Reward");
        leader.find("Mineral nodule 6");
    });
    leader.play([&] { leader.travel("Port Manager", Point{24, 23}); });
    leader.play([&] { leader.leave_through("EntryPoint1"); });
    leader.play([&] { leader.leave_through("wormhole"); });
    leader.play([&] { leader.leave_through("Wormhole"); });
    leader.play([&] { leader.leave_through("ToQuadrant"); });
    leader.play([&] { leader.leave_through("TraderBay"); });
    leader.play([&] { leader.travel("Trader Load", Point{33, 5}); });
    leader.play([&] { leader.leave_through("Main"); });
    CHECK(player->state() == Game::State::LeftTome);
}
