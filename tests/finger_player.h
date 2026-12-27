// A player with a phone: there is no mouse and no key, and the fingers are not exact.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <format>
#include <string>
#include <string_view>
#include <vector>

#include "app/windows/dialog_parts.h"
#include "core/vb.h"
#include "engine/text.h"
#include "mouse_player.h"

namespace ors::tests {

class FingerPlayer : public MousePlayer {
public:
    explicit FingerPlayer(const char* tome, std::uint32_t seed = 1)
        : MousePlayer(tome, seed, window), trembling_(seed) {
        settle();
        choose_fast_battles();
    }
    explicit FingerPlayer(const NewTome& order, std::uint32_t seed = 1)
        : MousePlayer("", seed, window, order.world), trembling_(seed) {
        begin_new_tome(order);
        choose_fast_battles();
    }
    /// Neither a mouse nor a key has helped.
    ~FingerPlayer() override { check_commands({"tap", "hold", "swipe", "wait"}); }
    FingerPlayer(const FingerPlayer&) = delete;
    FingerPlayer& operator=(const FingerPlayer&) = delete;

protected:
    void command(const char* /*key*/, const char* button) override {
        if (const auto place = running_.place_of(button)) {
            click(*place);
        }
        settle();
    }
    void click(SDL_FPoint point) override { touch("tap", point); }
    void right_click(SDL_FPoint point) override { touch("hold", point); }
    /// In a battle the first touch only shows what the second one will do, but the second one has
    /// to be near. So the finger slides there from far away.
    void point(SDL_FPoint place) override {
        const float side = place.x > app::screen_width / 2 ? -60 : 60;
        slide({place.x + side, place.y}, place);
    }
    void drag(SDL_FPoint from, SDL_FPoint to) override {
        slide(near(from), near(to));
        settle();
    }

    void choose_row(int row, Column column) override {
        const auto rows = [&] {
            std::vector<app::Ui::Target> found;
            for (const app::Ui::Target& target : running_.targets()) {
                const bool is_right = target.area.x > app::screen_width / 2;
                if (target.name.starts_with("row ") &&
                    (column == Column::Only || is_right == (column == Column::Right))) {
                    found.push_back(target);
                }
            }
            return found;
        };
        for (int i = 0; i < 100; ++i) {
            const auto now = rows();
            REQUIRE_FALSE(now.empty());
            const std::string name = std::format("row {}", row);
            const auto found = std::find_if(now.begin(), now.end(),
                                            [&](const auto& one) { return one.name == name; });
            if (found != now.end()) {
                const SDL_FRect& area = found->area;
                click({area.x + area.w / 2, area.y + area.h / 2});
                settle();
                return;
            }
            // The list goes after the finger.
            const bool is_below = std::stoi(now.back().name.substr(4)) < row;
            const SDL_FRect& top = now.front().area;
            const SDL_FRect& bottom = now.back().area;
            const SDL_FPoint high{top.x + top.w / 2, top.y + top.h / 2};
            const SDL_FPoint low{bottom.x + bottom.w / 2, bottom.y + bottom.h / 2};
            slide(is_below ? low : high, is_below ? high : low);
        }
        FAIL("there is no such row");
    }

    void leave_window() override {
        const auto& targets = running_.targets();
        for (const char* const name :
             {"button.done", "button.cancel", "button.no", "menu.resume"}) {
            // A chest lies over the other things, it is drawn later.
            const auto button = std::find_if(targets.rbegin(), targets.rend(),
                                             [&](const auto& one) { return one.name == name; });
            if (button != targets.rend()) {
                const SDL_FRect& area = button->area;
                click({area.x + area.w / 2, area.y + area.h / 2});
                settle();
                return;
            }
        }
        FAIL("the window has no button to close it");
    }

    void turn_page() override { click({400, 300}); }
    /// The view goes to its place, and the buttons come out from under the keyboard.
    void come_to_rest() override {
        for (int i = 0; !running_.view().has_arrived(); ++i) {
            REQUIRE(i < 200);
            running_.play("wait 1");
        }
        running_.play("wait 1");
    }

    void answer(const core::Dialog& dialog) override {
        const core::Answer answer = answer_to(dialog);
        if (dialog.kind == core::Dialog::Kind::Replies) {
            wait_for(std::format("reply {}", answer.reply));
            return;
        }
        if (dialog.kind == core::Dialog::Kind::Text && !answer.text.empty()) {
            type(answer.text);
        }
        wait_for(app::button_phrase(answer.button));
    }

private:
    /// Dice have to stop first.
    void wait_for(std::string_view name) {
        CAPTURE(name);
        come_to_rest();
        for (int i = 0; !running_.place_of(name); ++i) {
            REQUIRE(i < 500);
            running_.play("wait 1");
        }
        push(name);
    }

    void type(std::string_view text) {
        running_.play("wait 2");
        come_to_rest();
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

    void look_at(SDL_FPoint point) {
        come_to_rest();
        CAPTURE(point.x);
        CAPTURE(point.y);
        REQUIRE(app::contains(running_.view().visible(), point));
    }
    void touch(const char* command, SDL_FPoint point) {
        look_at(point);
        const SDL_FPoint place = near(point);
        running_.play(std::format("{} {} {}\nwait 1", command, place.x, place.y));
    }
    void slide(SDL_FPoint from, SDL_FPoint to) {
        look_at(from);
        look_at(to);
        running_.play(std::format("swipe {} {} {} {}\nwait 1", from.x, from.y, to.x, to.y));
    }
    /// Up to five points to any side.
    SDL_FPoint near(SDL_FPoint point) {
        const float error = 5 / running_.view().scale();
        const auto part = [&] { return static_cast<float>(trembling_.next() * 2 - 1); };
        return {point.x + part() * error, point.y + part() * error};
    }

    static constexpr SDL_Point window{915, 412};  // as large as many phones, in points

    core::vb::Random trembling_;
};

}  // namespace ors::tests
