// The party talks with creatures of The Land Beyond.
#include "app/windows/talk_window.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <string>
#include <string_view>

#include "core/game/talk.h"
#include "running_game.h"

using namespace ors;
using ors::tests::RunningGame;

namespace {

class Meeting : public RunningGame {
public:
    explicit Meeting(const std::string& encounter,
                     l10n::Language language = l10n::Language::English)
        : RunningGame("The Land Beyond", language) {
        skip_introduction();
        for (const auto& map : game().area->plot->maps) {
            for (const auto& place : map->encounters) {
                if (place->name == encounter) {
                    game().encounter = place;
                    return;
                }
            }
        }
        FAIL("There is no such place: " << encounter);
    }

    core::Creature& host() { return *game().encounter->creatures[0]; }
    core::Conversation& conversation() {
        return *host().conversations.find(host().current_conversation);
    }
    app::TalkWindow* window() {
        return dynamic_cast<app::TalkWindow*>(adventure().windows().top());
    }
    /// The pointer of the gamepad is there.
    bool is_at(std::string_view name) {
        return std::any_of(targets().begin(), targets().end(), [&](const auto& target) {
            return target.name == name && app::contains(target.area, pointer());
        });
    }
    void click(const core::TopicPtr& topic) {
        REQUIRE(window() != nullptr);
        const auto place = window()->place_of(topic);
        REQUIRE(place);
        play(std::format("click {} {}\nwait 2", place->x, place->y));
    }
};

constexpr SDL_FPoint done{174 + 395, 29 + 372};
constexpr SDL_FPoint person(int place) {
    return {174 + 18 + 33, 29 + 38 + 38 + 80.0F * static_cast<float>(place)};
}

}  // namespace

TEST_CASE("the party talks with the mouse and with the keys") {
    Meeting mayor("The Mayor");
    mayor.play("key t\nwait 2");
    REQUIRE(mayor.window() != nullptr);
    mayor.shot("talk");
    CHECK(mayor.conversation().is(core::Conversation::HaveTalked));

    // The mayor offers a quest: this topic leads to the next conversation.
    const int before = mayor.host().current_conversation;
    const auto& topics = mayor.conversation().topics;
    const auto offer = std::find_if(topics.begin(), topics.end(), [](const auto& topic) {
        return topic->action == static_cast<int>(core::Topic::Action::ChangeConversation);
    });
    REQUIRE(offer != topics.end());
    mayor.click(*offer);
    CHECK(mayor.host().current_conversation != before);
    mayor.shot("talk_reply");

    mayor.play(std::format("click {} {}\nwait 2", done.x, done.y));
    CHECK_FALSE(mayor.window_is_open());

    mayor.play("key t\nwait 2");
    REQUIRE(mayor.window() != nullptr);
    mayor.play("key Escape\nwait 2");
    CHECK_FALSE(mayor.window_is_open());
}

TEST_CASE("the party turns to another person and another member talks") {
    Meeting shop("Cloth Merchant and Friends", l10n::Language::Russian);
    const auto people = shop.game().encounter->creatures.snapshot();
    REQUIRE(people.size() == 4);
    shop.play("key t\nwait 2");
    shop.shot("talk_russian");
    CHECK(shop.game().globals.creature_target == people[0]);
    shop.play(std::format("click {} {}\nwait 2", person(2).x, person(2).y));
    CHECK(shop.game().globals.creature_target == people[2]);

    // The portrait of the second member of the party
    const auto first = shop.game().active;
    shop.play("click 270 540\nwait 2");
    CHECK(shop.game().active != first);
    REQUIRE(shop.window() != nullptr);
    shop.play(std::format("click {} {}\nwait 2", person(1).x, person(1).y));
    CHECK(shop.game().globals.creature_now == shop.game().active);
    CHECK(shop.game().globals.creature_target == people[1]);
    shop.play("key Escape\nwait 2");
    CHECK_FALSE(shop.window_is_open());
}

TEST_CASE("a long conversation can be scrolled") {
    Meeting mayor("The Mayor");
    core::Conversation& conversation = mayor.conversation();
    conversation.topics.clear();
    core::TopicPtr last;
    for (int i = 0; i < 10; ++i) {
        last = conversation.topics.add();
        last->say =
            "I have a very long story to tell you, and it goes on and on and on and on and on";
        last->reply = std::to_string(i);
    }
    mayor.play("key t\nwait 2");
    REQUIRE(mayor.window() != nullptr);
    CHECK_FALSE(mayor.window()->place_of(last));
    mayor.shot("talk_long");
    for (int i = 0; i < 20; ++i) {
        mayor.play("click 596 369");  // the lower arrow of the scroll bar
    }
    mayor.shot("talk_scrolled");
    CHECK(mayor.window()->place_of(last));
    mayor.play("key 0\nwait 2\nkey Escape\nwait 2");
    CHECK_FALSE(mayor.window_is_open());

    // The cross goes from one topic to the next one and takes the text with it.
    mayor.play("pad leftstick\nwait 2");
    REQUIRE(mayor.window() != nullptr);
    CHECK_FALSE(mayor.window()->place_of(last));
    for (const char* const goal : {"topic 9", "button.done"}) {
        for (int i = 0; i < 40 && !mayor.is_at(goal); ++i) {
            mayor.play("pad dpdown\nwait 1");
        }
        CHECK(mayor.is_at(goal));
        CHECK(mayor.window()->place_of(last));
    }
}

TEST_CASE("the party talks with a gamepad") {
    Meeting mayor("The Mayor");
    mayor.play("pad leftstick\nwait 2");
    REQUIRE(mayor.window() != nullptr);
    CHECK(mayor.is_at("topic 0"));
    mayor.play("pad dpdown\nwait 1");
    CHECK(mayor.is_at("topic 1"));
    mayor.shot("talk_gamepad");
    // After an answer it begins with the first topic again.
    mayor.play("pad a\nwait 2");
    REQUIRE(mayor.window() != nullptr);
    CHECK(mayor.is_at("topic 0"));
    mayor.play("pad b\nwait 2");
    CHECK_FALSE(mayor.window_is_open());
}

TEST_CASE("a partner of 2.6.x does not let the party go without an answer") {
    for (const auto language : {l10n::Language::English, l10n::Language::Russian}) {
        Meeting mayor("The Mayor", language);
        mayor.game().rules = core::community_rules();
        mayor.host().set(core::Creature::Aggressive, true);
        for (const auto& topic : mayor.conversation().topics) {
            topic->action = 0;  // none of them ends the conversation
        }
        mayor.play("key t\nwait 2");
        REQUIRE(mayor.window() != nullptr);
        mayor.shot(language == l10n::Language::English ? "talk_insists" : "talk_insists_russian");
        mayor.play(std::format("key Escape\nwait 2\nclick {} {}\nwait 2", done.x, done.y));
        REQUIRE(mayor.window() != nullptr);
        mayor.click(mayor.window()->talk().topics.back().topic);
        CHECK_FALSE(mayor.window_is_open());
    }
}

TEST_CASE("nobody wants to talk") {
    Meeting mayor("The Mayor");
    mayor.host().hp = 0;
    for (const auto& member : mayor.game().tome.creatures) {
        member->current_conversation = 0;
    }
    mayor.play("click 183 484\nwait 2");  // the button below the map
    CHECK(mayor.window() == nullptr);
    CHECK(mayor.window_is_open());
    mayor.play("key Return\nwait 2");
    CHECK_FALSE(mayor.window_is_open());
}
