// DovanTorr Act 1, a tome of 2.6.x. Its author calls it a beta: many quests, but no end yet.
#include <string>
#include <vector>

#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

TEST_CASE("Dovan Torr can be played as far as its author has come") {
    if (!has_community_data()) {
        return;
    }
    const auto player = new_player("Community/Tomes/Eternia/Dovan Torr");
    Leader leader(*player);
    INFO(leader.story());

    leader.play([&] { leader.leave_through("Job Hut"); });
    leader.play([&] {
        leader.travel("Job Service");
        leader.answer(
            {"You notice a picture hanging on the wall.", "I see nothing else of interest"});
        leader.talk("Santi", {"I need to make some cash quick.  Whatda you got?"});
        leader.leave_through("Entry");
    });
    leader.play([&] { leader.leave_through("Maylor's Shack"); });
    leader.play([&] {
        leader.travel("Old Woman Maylor's house");
        leader.talk("Old Woman Maylor", {"What's the matter?", "Where did she go?"});
        leader.leave_through("Entry");
    });
    CHECK(leader.has_quest("Find Maylor Girl"));
    leader.play([&] { leader.leave_through("Water Temple"); });
    leader.play([&] {
        leader.travel("Temple");
        leader.talk("Lady WinterBrand",
                    {"Nice town you have here?", "Very wrong you say, can I help?",
                     "I will travel into the dark woods to see what I can find!"});
        leader.leave_through("Exit");
    });
    CHECK(leader.has_quest("Dark Wood"));
    leader.play([&] {
        leader.travel("Thiefs guild");
        leader.talk("Dark Tribes Leader",
                    {"Are you a thief?", "Can I join the guild?", "Guild Services",
                     "Do you have any jobs you need done?"});
    });
    CHECK(leader.has_quest("Find Max"));

    leader.play([&] { leader.travel("Mill", "NDovan"); });
    leader.play([&] { leader.leave_through("Foremans cabin"); });
    leader.play([&] {
        leader.travel("Foreman's cabin");
        leader.talk("Foreman Dor", {"\"Reporting for duty SIR!!\"", "\"YES SIR!\""});
        leader.leave_through("Entry");
    });
    CHECK(leader.has_quest("Supplies"));
    leader.play([&] {
        leader.travel("Storage hut");
        leader.talk("Boogrot", {"I come for supplies", "Ya Foreman Dor sent me."});
    });
    CHECK_FALSE(leader.has_quest("Supplies"));
    leader.play([&] {
        leader.travel("Max");
        leader.talk("logger",
                    {"Would your name be Max by any chance?", "Give me the coin and I will go!",
                     "Don't play with me, I know you got it!", "What information do you have?",
                     "OK then I will pay your debt."});
        leader.travel("Bunkhouse");
    });
    leader.play([&] { leader.leave_through("Cave entrance"); });
    leader.play([&] {
        leader.travel("Jasper");
        leader.talk("Jasper",
                    {"Who are you?", "Who are upon us?", "I will take you to my camp, come."});
    });
    leader.play([&] { leader.leave_through("cave start"); });
    leader.play([&] { leader.leave_through("Foremans cabin"); });
    leader.play([&] {
        leader.travel("Foreman's cabin");
        leader.talk("Foreman Dor", {});
        leader.travel("Storeroom");
        leader.leave_through("Entry");
    });
    leader.play([&] { leader.travel("Dovan link", "DovanTorr"); });
    leader.play([&] {
        leader.travel("Lost Girl");
        leader.talk("Nalla", {"Hello, I mean you no harm.", "Where is your mother?",
                              "It's OK. Sure thing, lets go."});
    });
    leader.play([&] {
        leader.travel("Clearing sighted");
        leader.leave_through("Water Temple");
    });
    CHECK_FALSE(leader.has_quest("Dark Wood"));
    leader.play([&] {
        leader.travel("Temple");
        leader.talk("Lady WinterBrand",
                    {"I saw something in the woods...",
                     "A large tree, looked evil. There were some remains among its roots as well.",
                     "I need aid."});
        leader.leave_through("Exit");
    });
    CHECK(leader.has_quest("Kill Tree"));
    leader.play([&] {
        leader.travel("killer tree");
        leader.find("Ring of Regeneration");
    });
    CHECK_FALSE(leader.has_quest("Kill Tree"));
    leader.play([&] { leader.leave_through("Maylor's Shack"); });
    leader.play([&] {
        leader.travel("Old Woman Maylor's house");
        leader.talk("Old Woman Maylor", {"I found her.."});
        leader.leave_through("Entry");
    });
    CHECK_FALSE(leader.has_quest("Find Maylor Girl"));
    leader.play([&] {
        leader.travel("Thiefs guild");
        leader.talk("Dark Tribes Leader", {"I found him!", "OK, See ya."});
    });
    leader.play([&] { leader.leave_through("Overseer"); });
    leader.play([&] {
        leader.travel("Guard");
        leader.talk("Guard", {"I come to see the Overseer."});
        leader.travel("Overseer");
        leader.talk("Overseer",
                    {"\"Hello, I bring word from the North.\"", "*tell stories of the cave*",
                     "\"What should I do?\"",
                     "If I had a ship I would destroy them pirates for ya!", "It shall be done!"});
        leader.leave_through("Entry");
    });
    CHECK(leader.has_quest("Hunt Pirates"));
    leader.play([&] {
        leader.travel("Dovan shipyard");
        leader.talk("Shipwright", {"I come to pick up a ship."});
    });
    // The party has become a ship. Pirates come to it by themselves.
    leader.play([&] {
        leader.wait_for_loot("Pirate flag");
        leader.go({14, 76}, {12, 76});
    });
    // The Overseer would pay only if the deed were the first thing in the bag: the old engine loses
    // its way in his script. So the voyage is the end.
    leader.play([&] { leader.leave_through("Harbor Fortress"); });
    CHECK(player->state() == Game::State::LeftTome);
}
