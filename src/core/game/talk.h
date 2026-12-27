// Conversations with creatures.
#pragma once

#include <cstddef>
#include <vector>

#include "core/game/game.h"

namespace ors::core {

/// A conversation that goes on: what the partner has just said and what the party can answer.
struct Talk {
    static constexpr std::size_t most_topics = 10;

    struct Choice {
        TopicPtr topic{};
        Message text{};  // the party says it
    };

    std::vector<CreaturePtr> people;  // whom the party can speak to
    CreaturePtr partner{};            // one of them
    std::vector<Message> words{};     // each of them in a line of its own
    std::vector<Choice> topics{};
    /// The party cannot just go away, only one of the topics ends the conversation.
    bool insists = false;
    bool over = false;
};

/// The party talks with somebody around, if there is anybody. 2004:Dt_Main.frm:11524
Task<> talk(Game& game);

/// The party turns to one of the people. 2004:Dt_Main.frm:11325
Task<> speak_to(Game& game, Talk& talk, CreaturePtr partner);

/// The active member says this, and the partner answers. The conversation may be over after that.
Task<> say(Game& game, Talk& talk, TopicPtr topic);

}  // namespace ors::core
