#include "core/game/party.h"

#include <algorithm>
#include <utility>

namespace ors::core {
namespace {

bool can_lead(const CreaturePtr& creature) {
    return creature->is_alive() && !creature->is(Creature::DmControlled);
}

}  // namespace

void appoint_leader(Game& game) {
    const auto& party = game.tome.creatures;
    if (party.contains(game.active) && can_lead(game.active)) {
        return;
    }
    const auto found = std::find_if(party.begin(), party.end(), can_lead);
    if (found != party.end()) {
        game.active = *found;
    } else if (!party.empty()) {
        game.active = party[0];
    }
}

Task<> check_party(Game& game) {
    const auto& party = game.tome.creatures;
    if (std::any_of(party.begin(), party.end(), can_lead)) {
        co_return;
    }
    co_await game.host.play_sound("partydead", false);
    Dialog dialog;
    dialog.text = Message::phrase("battle.party_died");
    dialog.buttons = {Button::Ok};
    co_await game.host.show(std::move(dialog));
    game.state = Game::State::PartyDied;
}

}  // namespace ors::core
