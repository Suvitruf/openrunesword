// A player with a gamepad: there is no mouse and no key.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <deque>
#include <format>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "app/ui/gamepad.h"
#include "app/windows/dialog_parts.h"
#include "engine/text.h"
#include "mouse_player.h"

namespace ors::tests {

/// Something that the cross can reach, and what to press first.
struct Way {
    const app::Ui::Target* target;
    std::string_view button;
};

/// The nearest things come first. A list that goes on after its last row is not turned here.
inline std::vector<Way> ways_with_cross(const std::vector<app::Ui::Target>& targets,
                                        SDL_FPoint from) {
    struct Direction {
        std::string_view button;
        SDL_FPoint way;
    };
    constexpr std::array directions{Direction{"dpdown", {0, 1}}, Direction{"dpup", {0, -1}},
                                    Direction{"dpright", {1, 0}}, Direction{"dpleft", {-1, 0}}};
    std::vector<Way> ways;
    const auto look_around = [&](SDL_FPoint at, std::string_view first) {
        for (const Direction& direction : directions) {
            const app::Ui::Target* const next = app::next_target(targets, at, direction.way);
            if (next != nullptr && next->lines == 0 &&
                std::none_of(ways.begin(), ways.end(),
                             [&](const Way& way) { return way.target == next; })) {
                ways.push_back({next, first.empty() ? direction.button : first});
            }
        }
    };
    look_around(from, {});
    for (std::size_t i = 0; i < ways.size(); ++i) {
        const Way way = ways[i];
        look_around(app::place_in(way.target->area), way.button);
    }
    return ways;
}

/// Names of everything where the cross cannot go from this place.
inline std::string out_of_reach(const std::vector<app::Ui::Target>& targets, SDL_FPoint from) {
    const std::vector<Way> ways = ways_with_cross(targets, from);
    std::string names;
    for (const app::Ui::Target& target : targets) {
        if (!target.name.empty() && !app::contains(target.area, from) &&
            std::none_of(ways.begin(), ways.end(),
                         [&](const Way& way) { return way.target == &target; })) {
            names += target.name + ", ";
        }
    }
    return names;
}

/// Presses the cross until the pointer stands on the same thing as this point. If nothing is there,
/// the pointer comes as near as it was.
inline void go_with_cross(RunningGame& running, SDL_FPoint point) {
    CHECK(out_of_reach(running.targets(), running.pointer()).empty());
    for (int i = 0; i < 100; ++i) {
        const auto& targets = running.targets();
        const bool is_there = std::any_of(targets.begin(), targets.end(), [&](const auto& target) {
            return !target.name.empty() && app::contains(target.area, point) &&
                   app::contains(target.area, running.pointer());
        });
        const std::vector<Way> ways = ways_with_cross(targets, running.pointer());
        const auto way = std::find_if(ways.begin(), ways.end(), [&](const Way& one) {
            return app::contains(one.target->area, point);
        });
        if (is_there || way == ways.end()) {
            return;
        }
        running.play(std::format("pad {}\nwait 1", way->button));
    }
    FAIL("the cross goes round and round");
}

class GamepadPlayer : public MousePlayer {
public:
    explicit GamepadPlayer(const char* tome, std::uint32_t seed = 1)
        : MousePlayer(tome, seed, window) {
        settle();
        choose_fast_battles();
    }
    explicit GamepadPlayer(const NewTome& order, std::uint32_t seed = 1)
        : MousePlayer("", seed, window, order.world) {
        begin_new_tome(order);
        choose_fast_battles();
    }
    /// Neither a mouse nor a key has helped.
    ~GamepadPlayer() override { check_commands({"pad", "stick", "wait"}); }
    GamepadPlayer(const GamepadPlayer&) = delete;
    GamepadPlayer& operator=(const GamepadPlayer&) = delete;

    void choose(core::CreaturePtr member) override {
        for (int i = 0; game().active != member; ++i) {
            REQUIRE(i < 10);
            push_button("rightshoulder");
            settle();
        }
    }

protected:
    void command(const char* /*key*/, const char* button) override {
        constexpr std::array<std::pair<std::string_view, const char*>, 6> buttons{
            {{"button.open", "y"},
             {"button.search", "x"},
             {"button.defend", "x"},
             {"button.talk", "leftstick"},
             {"button.equip", "lefttrigger"},
             {"button.skills", "righttrigger"}}};
        const auto found = std::find_if(buttons.begin(), buttons.end(),
                                        [&](const auto& one) { return one.first == button; });
        if (found != buttons.end()) {
            push_button(found->second);
        } else if (is_window_open()) {
            push_button("start");
        } else {
            push(button);  // below the map
        }
        settle();
    }
    void click(SDL_FPoint point) override {
        go_to(point);
        push_button("a");
    }
    void right_click(SDL_FPoint point) override {
        go_to(point);
        push_button("x");
    }
    void point(SDL_FPoint place) override { push_stick(place); }
    void drag(SDL_FPoint from, SDL_FPoint to) override {
        go_to(from);
        running_.play("pad a down");
        push_stick(to);
        running_.play("pad a up\nwait 1");
        settle();
    }
    void leave_window() override {
        push_button("b");
        settle();
    }
    void turn_page() override { push_button("a"); }
    /// The pointer goes to its place in a new window.
    void come_to_rest() override { running_.play("wait 1"); }

    void choose_row(int row, Column column) override {
        const std::string name = std::format("row {}", row);
        for (int i = 0; i < 200; ++i) {
            std::vector<app::Ui::Target> rows;
            for (const app::Ui::Target& target : running_.targets()) {
                const bool is_right = target.area.x > app::screen_width / 2;
                if (target.name.starts_with("row ") &&
                    (column == Column::Only || is_right == (column == Column::Right))) {
                    rows.push_back(target);
                }
            }
            REQUIRE_FALSE(rows.empty());
            const auto found = std::find_if(rows.begin(), rows.end(),
                                            [&](const auto& one) { return one.name == name; });
            if (found != rows.end()) {
                go_to(app::place_in(found->area));
                push_button("a");
                settle();
                return;
            }
            // The list goes on at its end.
            const bool is_below = std::stoi(rows.back().name.substr(4)) < row;
            const SDL_FRect& end = is_below ? rows.back().area : rows.front().area;
            go_to(app::place_in(end));
            push_button(is_below ? "dpdown" : "dpup");
        }
        FAIL("there is no such row");
    }

    void answer(const core::Dialog& dialog) override {
        const core::Answer answer = answer_to(dialog);
        if (dialog.kind == core::Dialog::Kind::Text && !answer.text.empty()) {
            type(answer.text);
        }
        const std::string name = dialog.kind == core::Dialog::Kind::Replies
                                     ? std::format("reply {}", answer.reply)
                                     : std::string(app::button_phrase(answer.button));
        CAPTURE(name);
        for (int i = 0; !running_.place_of(name); ++i) {
            REQUIRE(i < 500);
            running_.play("wait 1");  // dice have to stop first
        }
        running_.play("wait 1");
        push(name);
    }

private:
    /// So small that the windows of the game come closer.
    static constexpr SDL_Point window{800, 600};

    void push_button(std::string_view button) {
        running_.play(std::format("pad {}\nwait 1", button));
    }

    /// The menu of the game is one too.
    bool is_window_open() { return running_.lobby() != nullptr || running_.window_is_open(); }

    /// With the cross if it can be done, and with the stick on the map.
    void go_to(SDL_FPoint point) {
        if (is_window_open()) {
            go_with_cross(running_, point);
        }
        push_stick(point);
    }

    /// Nearer and nearer, as people do.
    void push_stick(SDL_FPoint to) {
        const float fastest =
            running_.view().visible().h * 1.1F * static_cast<float>(app::Robot::seconds_per_frame);
        for (int i = 0; i < 100; ++i) {
            const SDL_FPoint from = running_.pointer();
            const SDL_FPoint way{to.x - from.x, to.y - from.y};
            const float length = std::hypot(way.x, way.y);
            if (length < 2) {
                return;
            }
            const int frames = std::max(static_cast<int>(length / fastest), 1);
            const float speed = std::min(length / fastest / static_cast<float>(frames), 1.0F);
            const float push = (0.2F + 0.8F * std::sqrt(speed)) / length;
            running_.play(
                std::format("stick left {:.3f} {:.3f} {}", way.x * push, way.y * push, frames));
        }
        CAPTURE(to.x);
        CAPTURE(to.y);
        FAIL("the pointer does not come there");
    }

    void type(std::string_view text) {
        running_.play("wait 2");
        for (int i = 0; !running_.view().has_arrived(); ++i) {
            REQUIRE(i < 200);
            running_.play("wait 1");
        }
        REQUIRE(running_.keyboard().is_open());
        for (std::size_t end = 0; end < text.size();) {
            const std::size_t begin = end;
            engine::next_character(text, end);
            const std::string_view letter = text.substr(begin, end - begin);
            if (!running_.place_of(letter)) {
                push(running_.place_of("abc") ? "abc" : "ABC");
            }
            push(letter);
        }
        CHECK(running_.typed_text() == text);
    }
};

}  // namespace ors::tests
