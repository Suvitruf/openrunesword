// A player without a screen for tests: answers at once and remembers what was shown.
#pragma once

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#include "core/game/game.h"
#include "core/game/host.h"
#include "core/game/talk.h"
#include "core/game/trade.h"
#include "data_files.h"

namespace ors::tests {

class TestHost : public core::Host {
public:
    /// The button to press when it is there, otherwise the first one is pressed.
    core::Button answer = core::Button::Yes;
    int reply = 0;     // counts from 0, or the last one if there are fewer
    std::string text;  // typed into every text field
    /// Instead of all three
    std::function<core::Answer(const core::Dialog&)> decide;
    /// Which creature or item to choose. The default takes the first one.
    std::function<core::CreaturePtr(const std::vector<core::CreaturePtr>&)> creature;
    std::function<core::ItemPtr(const std::vector<core::ItemPtr>&)> item;
    /// What to do with the things that lie around. The default leaves them there.
    std::function<core::Task<>()> ground;
    /// What to say in a conversation, null to end it. The default says nothing.
    std::function<core::TopicPtr(const core::Talk&)> topic;
    std::string partner;         // whom to speak to first, if this is somebody else
    core::Game* game = nullptr;  // it is necessary for conversations
    /// What to buy and to sell. The default goes away at once.
    std::function<core::Task<>(const core::Shop&)> shop;

    // What was shown
    std::vector<core::Dialog> dialogs;
    std::vector<core::Message> lines;
    std::vector<std::pair<core::CreaturePtr, core::Message>> brief;
    std::vector<core::Scene> scenes;
    std::vector<std::vector<core::CreaturePtr>> creature_choices;
    std::vector<std::vector<core::ItemPtr>> item_choices;
    std::vector<int> runes;
    std::vector<std::string> sounds;
    std::vector<std::string> music;
    std::vector<std::string> videos;
    std::vector<std::pair<std::string, std::vector<std::string>>> traces;
    int refusals = 0;
    int returns_to_map = 0;
    int looks_at_ground = 0;
    std::vector<core::Talk> talks;  // every state of every conversation
    std::vector<core::Shop> shops;
    std::vector<core::Moment> moments;
    std::vector<core::Effect> effects;
    struct Animation {
        core::CreaturePtr creature;
        std::string film;
        int frames = 0;
    };
    std::vector<Animation> animations;

    void clear() {
        dialogs.clear();
        lines.clear();
        brief.clear();
        scenes.clear();
        creature_choices.clear();
        item_choices.clear();
        runes.clear();
        sounds.clear();
        music.clear();
        videos.clear();
        traces.clear();
        refusals = 0;
        returns_to_map = 0;
        looks_at_ground = 0;
        talks.clear();
        shops.clear();
        moments.clear();
        effects.clear();
        animations.clear();
    }

    core::Task<core::Answer> show(core::Dialog dialog) override {
        core::Answer result{.button = answer, .reply = reply, .text = text};
        if (decide) {
            result = decide(dialog);
        }
        if (std::count(dialog.buttons.begin(), dialog.buttons.end(), result.button) == 0) {
            result.button = dialog.buttons.front();
        }
        const int replies = static_cast<int>(dialog.replies.size());
        result.reply = std::clamp(result.reply, 0, std::max(replies - 1, 0));
        dialogs.push_back(std::move(dialog));
        co_return result;
    }
    core::Task<> show_scene(core::Scene scene) override {
        scenes.push_back(std::move(scene));
        co_return;
    }
    core::Task<core::CreaturePtr> choose_creature(std::vector<core::CreaturePtr> list) override {
        creature_choices.push_back(list);
        co_return creature ? creature(list) : list.empty() ? nullptr : list.front();
    }
    core::Task<core::ItemPtr> choose_item(std::vector<core::ItemPtr> list) override {
        item_choices.push_back(list);
        co_return item ? item(list) : list.empty() ? nullptr : list.front();
    }
    void show_map() override { ++returns_to_map; }
    core::Task<> show_ground() override {
        ++looks_at_ground;
        if (ground) {
            co_await ground();
        }
    }
    core::Task<> show_talk(core::Talk& talk) override {
        talks.push_back(talk);
        for (const core::CreaturePtr& person : std::vector(talk.people)) {
            if (person->name == partner && person != talk.partner) {
                co_await core::speak_to(*game, talk, person);
                talks.push_back(talk);
                break;
            }
        }
        while (topic && !talk.over) {
            const core::TopicPtr chosen = topic(talk);
            if (!chosen) {
                co_return;
            }
            co_await core::say(*game, talk, chosen);
            talks.push_back(talk);
        }
    }
    core::Task<> show_shop(const core::Shop& opened) override {
        shops.push_back(opened);
        if (shop) {
            co_await shop(opened);
        }
    }
    core::Task<> show_moment(core::Moment moment) override {
        moments.push_back(moment);
        REQUIRE_MESSAGE(moments.size() < 100'000, "this battle never ends");
        co_return;
    }
    core::Task<> play_effect(core::Effect effect) override {
        effects.push_back(std::move(effect));
        co_return;
    }
    core::Task<> animate(core::CreaturePtr figure, std::string film, int frames) override {
        animations.push_back({std::move(figure), std::move(film), frames});
        co_return;
    }
    void show_line(const core::Message& message) override { lines.push_back(message); }
    void show_brief(core::CreaturePtr speaker, core::Message message) override {
        brief.emplace_back(std::move(speaker), std::move(message));
    }
    void light_runes(std::vector<int> lit) override {
        runes.insert(runes.end(), lit.begin(), lit.end());
    }
    void refuse() override { ++refusals; }
    core::Task<> play_sound(std::string name, bool) override {
        sounds.push_back(std::move(name));
        co_return;
    }
    void play_music(std::string name) override { music.push_back(std::move(name)); }
    core::Task<> play_video(std::string name) override {
        videos.push_back(std::move(name));
        co_return;
    }
    core::Task<bool> show_trace(std::string title, std::vector<std::string> steps) override {
        traces.push_back({std::move(title), std::move(steps)});
        co_return true;
    }
};

/// A script that plays a sound: the list of sounds shows what has run and in which order.
inline core::TriggerPtr add_sound(core::Collection<core::Trigger>& triggers, core::Event event,
                                  std::string sound) {
    const auto trigger = triggers.add();
    trigger->name = sound;
    trigger->type = static_cast<int>(event);
    core::Statement statement;
    statement.kind = static_cast<int>(core::Op::PlaySound);
    statement.text = std::move(sound);
    trigger->statements.push_back(std::move(statement));
    return trigger;
}

/// One statement of a script, for example statement(Op::CombatMove, {0, 5}).
inline core::Statement statement(core::Op op, std::initializer_list<int> parameters = {},
                                 std::string text = {}) {
    core::Statement result;
    result.kind = static_cast<int>(op);
    std::copy(parameters.begin(), parameters.end(), result.b.begin());
    result.text = std::move(text);
    return result;
}

inline core::TriggerPtr add_script(core::Collection<core::Trigger>& triggers, core::Event event,
                                   std::vector<core::Statement> statements) {
    const auto trigger = triggers.add();
    trigger->name = "Script";
    trigger->type = static_cast<int>(event);
    trigger->statements = std::move(statements);
    return trigger;
}

/// Adds the statement "Let Local.Fail = 1".
inline void make_fail(core::Trigger& trigger) {
    constexpr int fail = 4;
    core::Statement statement;
    statement.kind = static_cast<int>(core::Op::Let);
    statement.b = {27, fail, 0, 29, 1};
    trigger.statements.push_back(std::move(statement));
}

/// Runs a rule that never has to wait, because TestHost answers at once.
template <class T>
T run(core::Task<T> task) {
    task.start();
    REQUIRE(task.done());
    return task.result();
}

/// A party member that can walk.
inline core::CreaturePtr add_hero(core::Tome& tome, const std::string& name = "Hero") {
    const auto hero = tome.creatures.add();
    hero->name = name;
    hero->set(core::Creature::DmControlled, false);
    return hero;
}

}  // namespace ors::tests
