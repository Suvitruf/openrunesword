// The window of skills and the right button of the mouse.
#include "app/windows/skills_window.h"

#include <doctest/doctest.h>

#include <format>
#include <string>

#include "running_game.h"

using namespace ors;
using ors::tests::RunningGame;

namespace {

// The left upper corner of the window is at 191, 73.
constexpr SDL_FPoint raise_button{191 + 156 + 45, 73 + 331 + 9};
constexpr SDL_FPoint lower_button{191 + 60 + 45, 73 + 331 + 9};
constexpr SDL_FPoint use_button{191 + 379 + 45, 73 + 364 + 9};
constexpr SDL_FPoint check_box{191 + 509, 73 + 334};
constexpr SDL_FPoint row(int number) {
    return {191 + 100, 73 + 85 + 25 * static_cast<float>(number)};
}
constexpr SDL_FPoint portrait(int place) {
    return {79 + 36 + 33 + 122 * static_cast<float>(place), 540};
}

class Skills : public RunningGame {
public:
    explicit Skills(l10n::Language language = l10n::Language::English)
        : RunningGame("The Ninth Mirror", language) {
        skip_introduction();
        for (const auto& member : game().tome.creatures) {
            member->triggers.clear();
        }
        add(0, "Hide", core::Event::OnSkillUse);
        add(0, "Swimming", core::Event::None);
        add(1, "Healing", core::Event::OnSkillTarget);
    }
    core::Creature& member(std::size_t number) { return *game().tome.creatures[number]; }

    /// Costs 5 points a level and does nothing.
    void add(std::size_t number, const char* name, core::Event event) {
        const auto skill = member(number).triggers.add();
        skill->name = name;
        skill->comments = "A test.";
        skill->type = static_cast<int>(event);
        skill->set(core::Trigger::Skill, true);
        skill->turns = 5;
        skill->skill_points = 5;
        member(number).skill_points = 12;
    }
    core::Trigger& skill(std::size_t number, std::size_t place) {
        return *member(number).triggers[place];
    }
    void click(SDL_FPoint point) { play(std::format("click {} {}\nwait 3", point.x, point.y)); }
    void right_click(SDL_FPoint point) {
        play(std::format("right {} {}\nwait 3", point.x, point.y));
    }
    void press(const char* key) { play(std::format("key {}\nwait 3", key)); }
};

}  // namespace

TEST_CASE("skills are raised, lowered and stay raised") {
    Skills running;
    running.press("k");
    REQUIRE(running.window_is_open());
    running.click(raise_button);
    running.click(raise_button);
    running.click(raise_button);  // no points for the third one, the button is gone
    CHECK(running.skill(0, 0).skill_points == 15);
    CHECK(running.member(0).skill_points == 2);
    running.click(lower_button);
    CHECK(running.skill(0, 0).skill_points == 10);
    running.shot("skills");
    running.press("Down");
    running.click(raise_button);
    CHECK(running.skill(0, 1).skill_points == 10);

    // The other member begins with his own points, and nothing can be taken back any more.
    running.click(portrait(1));
    CHECK(running.game().active == running.game().tome.creatures[1]);
    running.click(raise_button);
    CHECK(running.skill(1, 0).skill_points == 10);
    running.click(portrait(0));
    running.click(lower_button);
    CHECK(running.skill(0, 0).skill_points == 10);
    running.press("Escape");
    CHECK_FALSE(running.window_is_open());
}

TEST_CASE("a skill is used from the window") {
    Skills running(l10n::Language::Russian);
    running.click(portrait(1));
    running.press("k");
    running.click(use_button);
    REQUIRE(running.window_is_open());  // whom to heal?
    running.shot("skill_target");
    running.press("Down");
    running.press("Return");
    CHECK_FALSE(running.window_is_open());
    CHECK(running.game().globals.creature_target);

    // Swimming works all the time, there is nothing to use.
    running.click(portrait(0));
    running.press("k");
    running.click(row(1));
    running.shot("skills_ru");
    running.press("Return");
    CHECK(running.window_is_open());
}

TEST_CASE("the right button uses the chosen skill") {
    Skills running;
    running.click(portrait(1));
    running.right_click({400, 250});
    REQUIRE(running.window_is_open());  // no skill is chosen
    running.press("Return");

    running.press("k");
    running.click(check_box);
    CHECK(core::quick_skill(running.member(1)));
    running.press("Escape");
    running.right_click(portrait(3));
    CHECK_FALSE(running.window_is_open());
    CHECK(running.game().active == running.game().tome.creatures[1]);
    CHECK(running.game().globals.creature_target == running.game().tome.creatures[3]);

    running.right_click({400, 250});  // on the map the player has to choose the target
    CHECK(running.window_is_open());
    running.press("Escape");

    running.settings().skills_on_right_click = false;
    running.right_click({400, 250});
    CHECK_FALSE(running.window_is_open());

    running.press("k");
    running.click(check_box);
    CHECK_FALSE(core::quick_skill(running.member(1)));
}

TEST_CASE("the dead have no use of skills") {
    Skills running;
    running.member(0).hp = 0;
    running.press("k");
    REQUIRE(running.window_is_open());
    running.shot("skills_dead");
    running.press("Return");
    CHECK_FALSE(running.window_is_open());
}
