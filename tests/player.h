// What a person does with the game. One player calls the rules, another one has a mouse and looks
// at the windows. The class Leader thinks for all of them.
#pragma once

#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/game/game.h"
#include "core/game/host.h"
#include "core/game/talk.h"
#include "core/game/tome_wizard.h"
#include "core/game/trade.h"

namespace ors::tests {

/// A tome that should be made before the adventure.
struct NewTome {
    core::TomeWish wish{};
    std::string world = "Roster";  // its folder, at first the only one of 2004
    std::string story = "Calm Village";
};

/// A member of the party buys one thing or sells one.
struct Deal {
    core::CreaturePtr member{};
    core::ItemPtr buy{};
    core::ItemPtr sell{};
};
/// Nothing if the party needs nothing more there.
using Trader = std::function<std::optional<Deal>(const core::Shop&)>;

/// Everything that the tome tells is read and answered on the way.
class Player {
public:
    virtual ~Player() = default;

    /// What the party says to the next questions of the tome, every answer once. Without them it
    /// takes the first reply, and writes nothing.
    void prepare_answers(std::vector<std::string> answers) { answers_ = std::move(answers); }
    /// What the party does when it meets somebody and has the choice.
    void prefer(std::optional<core::Button> button) { preferred_ = button; }
    /// From now on the party leaves a map only at this cell. The game asks at others too, after a
    /// battle on the threshold of a house for example. At first the party goes through every exit.
    void leave_only_at(std::optional<core::Point> cell) {
        is_careful_ = true;
        exit_ = cell;
    }

    virtual core::Game::State state() = 0;
    /// Only while the party is in the tome. Another object after a saved game is loaded.
    virtual core::Game& game() = 0;

    /// Leads the party there until it stops for any reason.
    virtual void walk(core::Point cell) = 0;
    virtual void open_door() = 0;
    /// The active member takes these things into its bag if they are here, also out of chests.
    virtual void search(const std::vector<std::string>& wanted) = 0;
    /// The party says these topics one after another, and trades if a shop opens after them.
    virtual void talk(const std::string& partner, const std::vector<std::string>& topics,
                      const Trader& trader) = 0;
    virtual void choose(core::CreaturePtr member) = 0;

    // The active member and things in its bag

    /// The target is null if the thing asks for none.
    virtual void use(const std::string& thing, core::CreaturePtr target) = 0;
    virtual void combine(const std::string& thing, const std::string& onto) = 0;
    /// Tries to break the lock of a chest by force.
    virtual void bash(const std::string& chest) = 0;
    virtual void put_on(const std::string& thing) = 0;
    virtual void take_off(const std::string& thing) = 0;
    virtual void give(const std::string& thing, core::CreaturePtr receiver) = 0;
    /// The target is for a skill that asks for one.
    virtual void use_skill(const std::string& name, core::CreaturePtr target) = 0;
    /// Spends points on the next level.
    virtual void raise_skill(const std::string& name) = 0;

    /// The party sleeps where it is. Only in tomes of 2.6.x.
    virtual void camp() = 0;

    /// Turns on the option "Fast Move" until the end.
    virtual void hurry() = 0;

    // In a battle
    virtual void attack(core::CreaturePtr enemy) = 0;
    virtual void defend() = 0;

    virtual void save() = 0;
    /// The last saved game, also after the death of the party.
    virtual void load() = 0;

protected:
    Player() = default;
    Player(const Player&) = default;
    Player& operator=(const Player&) = default;

    core::Answer answer_to(const core::Dialog& dialog) {
        core::Answer answer{.button = dialog.buttons.front()};
        if (preferred_ &&
            std::count(dialog.buttons.begin(), dialog.buttons.end(), *preferred_) > 0) {
            answer.button = *preferred_;
        }
        if (is_careful_ && asks_about_exit(dialog) && game().position() != exit_) {
            answer.button = core::Button::No;
        }
        if (dialog.kind == core::Dialog::Kind::Text && !answers_.empty()) {
            answer.text = answers_.front();
            answers_.erase(answers_.begin());
        }
        const auto& replies = dialog.replies;
        for (auto wanted = answers_.begin(); wanted != answers_.end(); ++wanted) {
            const auto found = std::find_if(
                replies.begin(), replies.end(),
                [&](const core::Message& reply) { return reply.english() == *wanted; });
            if (found != replies.end()) {
                answer.reply = static_cast<int>(found - replies.begin());
                answers_.erase(wanted);
                break;
            }
        }
        return answer;
    }

private:
    /// Some exits have a question of their own.
    bool asks_about_exit(const core::Dialog& dialog) {
        const core::Message& question = dialog.text;
        if (question.kind == core::Message::Kind::Phrase) {
            return question.text == "exit.leave_tome" || question.text == "exit.leave_map";
        }
        const auto& exits = game().map->entry_points;
        return !question.empty() && std::any_of(exits.begin(), exits.end(), [&](const auto& exit) {
            return exit->description == question.text;
        });
    }

    std::vector<std::string> answers_;
    std::optional<core::Button> preferred_;
    bool is_careful_ = false;
    std::optional<core::Point> exit_;
};

/// Some potions differ only in their descriptions, so a part of it may follow the name: "Potion: an
/// amber fluid". Things that somebody has damaged together with the chest are good for the tome
/// too.
inline bool is_called(const core::Item& item, const std::string& name) {
    if (const std::size_t colon = name.find(": "); colon != std::string::npos) {
        return item.comments.find(name.substr(colon + 2)) != std::string::npos &&
               is_called(item, name.substr(0, colon));
    }
    const std::string damaged = "Damaged ";
    std::string real_name = item.name;
    while (real_name != name && real_name.starts_with(damaged)) {
        real_name.erase(0, damaged.size());
    }
    return real_name == name;
}

/// Null if there is no such thing. One that somebody wears comes last.
inline core::ItemPtr find_in_bag(const core::Collection<core::Item>& items,
                                 const std::string& name) {
    core::ItemPtr worn;
    for (const core::ItemPtr& item : items) {
        if (is_called(*item, name)) {
            if (!item->is_ready()) {
                return item;
            }
            worn = worn ? worn : item;
        }
    }
    return worn;
}

/// Looks into chests too.
inline core::ItemPtr find_thing(const core::Collection<core::Item>& items,
                                const std::string& name) {
    if (const core::ItemPtr item = find_in_bag(items, name)) {
        return item;
    }
    for (const core::ItemPtr& item : items) {
        if (const core::ItemPtr inside = find_thing(item->items, name)) {
            return inside;
        }
    }
    return nullptr;
}

/// One of those that the party can say now.
inline core::TopicPtr find_topic(const core::Talk& talk, const std::string& say) {
    std::string topics;
    for (const core::Talk::Choice& choice : talk.topics) {
        topics += "\n  " + choice.topic->say;
    }
    CAPTURE(say);
    CAPTURE(topics);
    const auto found =
        std::find_if(talk.topics.begin(), talk.topics.end(),
                     [&](const core::Talk::Choice& choice) { return choice.topic->say == say; });
    REQUIRE(found != talk.topics.end());
    return found->topic;
}

/// By the rules of 2.6.4 the party cannot just go away from an angry partner, it has to say this.
/// Null if there is no such topic yet.
inline core::TopicPtr find_farewell(const core::Talk& talk) {
    const auto found =
        std::find_if(talk.topics.begin(), talk.topics.end(), [](const core::Talk::Choice& choice) {
            using Action = core::Topic::Action;
            return choice.topic->action == static_cast<int>(Action::EndConversation);
        });
    return talk.insists && found != talk.topics.end() ? found->topic : nullptr;
}

inline core::TriggerPtr find_skill(const core::Creature& creature, const std::string& name) {
    const auto& skills = creature.triggers;
    const auto found = std::find_if(skills.begin(), skills.end(),
                                    [&](const core::TriggerPtr& t) { return t->name == name; });
    return found == skills.end() ? nullptr : *found;
}

}  // namespace ors::tests
