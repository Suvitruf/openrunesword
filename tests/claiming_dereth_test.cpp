// Claiming Dereth, a tome of 2.6.x. The heroes escape from a mine of big insects. The author has
// come as far as the king of the last people.
#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

#include "data_files.h"
#include "leader.h"
#include "tome_player.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

bool has_member(const Game& game, const std::string& name) {
    const auto& party = game.tome.creatures;
    return std::any_of(party.begin(), party.end(), [&](const CreaturePtr& member) {
        return contains_ignoring_case(member->name, name);
    });
}

int money_of_party(const Game& game) {
    const auto& party = game.tome.creatures;
    return std::accumulate(party.begin(), party.end(), 0, [](int sum, const CreaturePtr& member) {
        return sum + member->money();
    });
}

}  // namespace

TEST_CASE("Claiming Dereth can be played as far as its author has come") {
    if (!has_community_data()) {
        return;
    }
    const char* const tome = "Community/Tomes/Colony Prime/Claiming Dereth";
    const auto player = new_player(tome);
    Leader leader(*player);
    INFO(leader.story());

    leader.play([&] {
        leader.travel("Elysa");
        leader.talk("Elysa", {"\"Well, I'm sick of being a slave. I'd rather die than stay here.\"",
                              "Talk to you later."});
        leader.travel("Tibri");
        leader.talk("Tibri", {"Elysa and I are planning an escape. You with us?",
                              "You've got to be kidding!", "Sleep well friend."});
        leader.travel("Elysa");
        leader.talk("Elysa", {"Tibri's with us.", "Talk to you later."});
        leader.travel("sleep", "Slave Cave (revolt)");
    });
    leader.wear({"Olthoi Hide Armor", "Olthoi Hide Helm", "Olthoi Hide Shield"});
    leader.collect({"Olthoi Claw Sword"});
    leader.play([&] { leader.travel("Elysa joins"); });
    leader.play([&] { leader.travel("Tibri joins"); });
    CHECK(player->game().tome.creatures.size() == 3);
    leader.play([&] { leader.leave_through("caves"); });
    leader.play([&] { leader.leave_through("exit"); });
    leader.play([&] { leader.leave_through("slave camp"); });
    leader.play([&] {
        leader.travel("supplies");
        leader.share("Healing Potion");
        leader.travel("Elysa's Bow");
    });
    leader.play([&] { leader.rest_well(); });
    leader.play([&] { leader.leave_through("EntryPoint1"); });
    // The enemies drive the party into a valley. The only way out leads through a horde.
    leader.play([&] {
        leader.travel("Olthoi Find Them", Point{32, 38});
        leader.travel("rescue", "Camp");
        leader.insist(has_member(player->game(), "Thorsten"), "Thorsten is dead");
    });
    leader.play([&] { leader.rest_well(); });
    leader.play([&] { leader.travel("olthoi attack", "Hidden City 1"); });

    leader.play([&] {
        leader.travel("journal");
        leader.find("Journal");
    });
    leader.play([&] { leader.leave_through("n room"); });
    leader.play([&] {
        leader.travel("asheron's notes");
        leader.find("Asheron's Notes");
    });
    leader.play([&] { leader.leave_through("n room"); });
    leader.play([&] { leader.travel("exit", "Derecho (olthoi)"); });
    CHECK_FALSE(has_member(player->game(), "Thorsten"));

    // Rebels have settled in the city.
    leader.play([&] { leader.leave_through("Shore entrance to undeground city"); });
    leader.play([&] { leader.leave_through("Hidden City"); });
    leader.play([&] { leader.leave_through("n room"); });
    leader.play([&] {
        leader.travel("Healers");
        const int money = money_of_party(player->game());
        leader.sell("Moan", "\"We have Olthoi body pieces if you're interested.\"",
                    {"Olthoi Claw Sword"});
        leader.insist(money_of_party(player->game()) > money, "nobody has sold anything");
        leader.talk("Moan",
                    {"We need healing healing.", "We'll donate 5 GP for some healing.", "Goodbye"});
    });
    leader.play([&] { leader.leave_through("n room"); });
    leader.play([&] { leader.leave_through("Surface"); });
    leader.play([&] { leader.leave_through("Shore to Shore"); });

    leader.play([&] {
        leader.travel("Duke Reilly");
        leader.talk("Duke Reilly", {"What's the problem?", "We'll take the quest."});
    });
    CHECK(leader.has_quest("Bug Quest"));
    leader.play([&] { leader.leave_through("Cave entrance South"); });
    // He is too strong for this party, but he listens to it.
    leader.play([&] {
        leader.visit("Traitor");
        leader.talk("Sarren Wino", {"You could come back to our side."});
    });
    leader.play([&] { leader.leave_through("Up Staircase North"); });
    leader.play([&] { leader.leave_through("Northern House"); });
    leader.play([&] {
        leader.travel("Northern Exile");
        leader.talk("Duke Reilly", {"We must go Duke.  By your leave..."});
        leader.rest_well();
    });
    leader.play([&] { leader.leave_through("Duke"); });
    leader.play([&] { leader.leave_through("Cave entrance North"); });
    leader.play([&] { leader.leave_through("Up Staircase South"); });
    leader.play([&] { leader.leave_through("Castle Nought"); });
    leader.play([&] {
        leader.travel("Encounter1");
        leader.talk("King Forner",
                    {"The country is overrun with Alien Bugs!!",
                     "Yes, my lord.  We will join your forces and protect Castle Nought."});
    });
    leader.play([&] { leader.leave_through("EntryPoint1"); });
    leader.play([&] { leader.leave_through("Exit"); });
    CHECK(player->state() == Game::State::LeftTome);

    // The tome has taken it away at the beginning.
    CHECK(has_brought(*player, tome, "Blast Pistol"));
}
