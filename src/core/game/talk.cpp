#include "core/game/talk.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/dialog.h"
#include "core/script/interpreter.h"

namespace ors::core {
namespace {

std::shared_ptr<Conversation> current_conversation(const Creature& creature) {
    return creature.conversations.find(creature.current_conversation);
}

/// Those of the encounter are here even if they keep silent, those of the party only if they have
/// something to say.
std::vector<CreaturePtr> people_around(const Game& game) {
    std::vector<CreaturePtr> people;
    for (const CreaturePtr& creature : game.encounter->creatures) {
        if (!creature->conversations.empty() && creature->hp > 0) {
            people.push_back(creature);
        }
    }
    for (const CreaturePtr& member : game.tome.creatures) {
        if (member->current_conversation > 0 && member->hp > 0 && member != game.active) {
            people.push_back(member);
        }
    }
    return people;
}

void remember(Game& game, const Talk& talk) {
    game.globals.creature_target = talk.partner;
    game.globals.creature_now = game.active;
}

/// Some topics are only for those who have learned something.
bool knows_enough(const Tome& tome, const Topic& topic) {
    return std::all_of(topic.factoids.begin(), topic.factoids.end(), [&](const auto& factoid) {
        return std::any_of(tome.factoids.begin(), tome.factoids.end(),
                           [&](const auto& known) { return known->text == factoid->text; });
    });
}

/// The original put these names in place of anything that belongs to the two creatures.
/// Dt_Main.frm:12698
Message with_names(const Game& game, const Talk& talk, const std::string& text) {
    if (!game.rules.partners_go_on) {
        return Message::from_tome(text);
    }
    std::vector<Message::Value> names;
    fill_in(text, [&](std::string_view place) -> std::optional<std::string> {
        if (place.starts_with("CreatureTarget")) {
            names.push_back({std::string(place), talk.partner->name});
        } else if (place.starts_with("CreatureNow")) {
            names.push_back({std::string(place), game.active->name});
        }
        return std::nullopt;
    });
    return Message::from_tome(text, std::move(names));
}

bool ends_talk(const Topic& topic) {
    return topic.action == static_cast<int>(Topic::Action::EndConversation);
}

/// Whether some conversation of the partner has an end for everybody.
bool has_farewell(const Creature& partner) {
    return std::any_of(
        partner.conversations.begin(), partner.conversations.end(), [](const auto& conversation) {
            return std::any_of(conversation->topics.begin(), conversation->topics.end(),
                               [](const TopicPtr& topic) {
                                   return ends_talk(*topic) && topic->enabled != 0 &&
                                          topic->factoids.empty();
                               });
        });
}

/// Whether the party can come to the end of the talk with the topics that it sees now and those
/// that appear after them. Scripts can hide any topic, so whatever has them does not count.
bool has_way_out(const Game& game, const Creature& partner,
                 const std::vector<Talk::Choice>& topics) {
    struct Step {
        TopicPtr topic;
        std::shared_ptr<Conversation> conversation;
    };
    std::vector<Step> steps;
    for (const Talk::Choice& choice : topics) {
        steps.push_back({choice.topic, current_conversation(partner)});
    }
    const auto add = [&](const std::shared_ptr<Conversation>& conversation, const auto& appears) {
        // Nobody sees the end of a long list.
        const std::size_t seen = std::min(conversation->topics.size(), Talk::most_topics);
        for (std::size_t i = 0; i < seen; ++i) {
            const TopicPtr& topic = conversation->topics[i];
            const bool has_scripts = std::any_of(
                topic->triggers.begin(), topic->triggers.end(), [](const TriggerPtr& trigger) {
                    return trigger->type == static_cast<int>(Event::PreTopic);
                });
            const bool is_new = std::none_of(steps.begin(), steps.end(),
                                             [&](const Step& step) { return step.topic == topic; });
            if (is_new && !has_scripts && knows_enough(game.tome, *topic) && appears(*topic)) {
                steps.push_back({topic, conversation});
            }
        }
    };
    for (std::size_t i = 0; i < steps.size(); ++i) {
        const Step step = steps[i];
        const int number = step.topic->action_ref;
        switch (static_cast<Topic::Action>(step.topic->action)) {
            case Topic::Action::EndConversation: return true;
            case Topic::Action::ChangeConversation:
                if (const auto next = partner.conversations.find(number)) {
                    add(next, [](const Topic& topic) { return topic.enabled != 0; });
                }
                break;
            case Topic::Action::AddTopic:
            case Topic::Action::ReplaceTopic:
                add(step.conversation, [&](const Topic& topic) { return topic.index == number; });
                break;
            default: break;
        }
    }
    return false;
}

/// The scripts of all topics run, even of those that the party does not see.
Task<> list_topics(Game& game, Talk& talk, std::shared_ptr<Conversation> conversation) {
    std::vector<Talk::Choice> topics;
    if (conversation) {
        for (const TopicPtr& topic : conversation->topics) {
            const bool known = knows_enough(game.tome, *topic);
            const bool allowed = co_await fire(game, topic, Event::PreTopic);
            if (known && allowed && topic->enabled != 0 && topics.size() < Talk::most_topics) {
                topics.push_back({topic, with_names(game, talk, topic->say)});
            }
        }
    }
    talk.insists =
        game.rules.partners_insist && conversation && talk.partner->is(Creature::Aggressive);
    const bool can_end = std::any_of(topics.begin(), topics.end(), [](const Talk::Choice& choice) {
        return ends_talk(*choice.topic);
    });
    // The original looked for a farewell only in the conversations of the last one of the people,
    // and did not ask whether the party can come to it. Dt_Main.frm:12806
    if (talk.insists && !can_end &&
        !(has_farewell(*talk.partner) && has_way_out(game, *talk.partner, topics))) {
        const auto farewell = std::make_shared<Topic>();
        farewell->action = static_cast<int>(Topic::Action::EndConversation);
        topics.push_back({farewell, Message::phrase("talk.end")});
    }
    talk.topics = std::move(topics);
}

}  // namespace

Task<> talk(Game& game) {
    Talk talk{.people = people_around(game)};
    if (talk.people.empty()) {
        co_await tell(game, Message::phrase("talk.nobody"));
        co_return;
    }
    co_await speak_to(game, talk, talk.people.front());
    co_await game.host.show_talk(talk);
}

Task<> speak_to(Game& game, Talk& talk, CreaturePtr partner) {
    talk.partner = std::move(partner);
    remember(game, talk);
    const auto conversation = current_conversation(*talk.partner);
    if (!conversation) {
        // Of a creature without a conversation. If only its number was wrong, the original showed
        // an empty window or stopped.
        talk.words = {Message::phrase("talk.silent", {{"name", talk.partner->name}})};
    } else if (conversation->is(Conversation::HaveTalked) && !conversation->second_talk.empty()) {
        talk.words = {Message::from_tome(conversation->second_talk)};
    } else {
        conversation->set(Conversation::HaveTalked, true);
        talk.words = {Message::from_tome(conversation->first_talk)};
    }
    co_await list_topics(game, talk, conversation);
}

Task<> say(Game& game, Talk& talk, TopicPtr topic) {
    const auto battle = game.battle;
    remember(game, talk);
    const Message reply = with_names(game, talk, topic->reply);
    talk.words = {reply};
    auto conversation = current_conversation(*talk.partner);
    const auto enable = [&](int index) {
        if (const auto other = conversation ? conversation->topics.find(index) : nullptr) {
            other->enabled = -1;
        }
    };
    switch (static_cast<Topic::Action>(topic->action)) {
        case Topic::Action::None: break;
        case Topic::Action::ChangeConversation:
            talk.partner->current_conversation = topic->action_ref;
            conversation = current_conversation(*talk.partner);
            if (game.rules.partners_go_on && conversation && !conversation->first_talk.empty()) {
                talk.words.push_back(Message::from_tome(conversation->first_talk));
            }
            break;
        case Topic::Action::RemoveTopic: topic->enabled = 0; break;
        case Topic::Action::AddTopic: enable(topic->action_ref); break;
        case Topic::Action::ReplaceTopic:
            topic->enabled = 0;
            enable(topic->action_ref);
            break;
        case Topic::Action::EndConversation:
            // The original closed the window before anybody could read the answer.
            if (!topic->reply.empty() && topic->reply != Topic{}.reply) {
                game.host.show_brief(talk.partner, reply);
            }
            talk.over = true;
            break;
    }
    const bool goes_on = co_await fire(game, topic, Event::PostTopic);
    if (!goes_on || game.battle != battle || game.state != Game::State::Playing) {
        talk.over = true;
    }
    if (!talk.over) {
        co_await list_topics(game, talk, conversation);
    }
}

}  // namespace ors::core
