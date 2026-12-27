#include "app/ui/ui.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>

namespace ors::app {
namespace {

float distance(SDL_FPoint a, SDL_FPoint b) { return std::hypot(a.x - b.x, a.y - b.y); }

}  // namespace

void Ui::begin_frame(engine::Canvas& canvas, Input input, double seconds, const Display& display) {
    canvas_ = &canvas;
    seconds_ = seconds;
    display_ = display;
    forget_focus();
    old_targets_ = std::exchange(targets_, {});

    const SDL_FPoint mouse = input_.mouse;
    input_ = std::move(input);
    follow_touch();
    mouse_moved_ = input_.mouse.x != mouse.x || input_.mouse.y != mouse.y;
    if (!text_field_) {
        typed_text_.clear();
    }
    text_field_.reset();
    covered_.clear();
    can_scroll_ = false;
    pointer_call_.reset();
    no_input_ = {};
    active_ = true;
}

void Ui::follow_touch() {
    if (input_.by_finger() && (input_.held || input_.released)) {
        if (input_.pressed) {
            finger_shift_ = way_to_target(input_.mouse);
        }
        input_.mouse.x += finger_shift_.x;
        input_.mouse.y += finger_shift_.y;
    }
    if (input_.pressed) {
        press_ = input_.mouse;
        touch_ = {};
    } else if (!input_.held && !input_.released) {
        press_ = nowhere;
        return;
    }
    touch_.seconds += seconds_;
    const float smallest_way = input_.by_finger() ? units(8) : input_.by_gamepad() ? 12 : 3;
    if (!touch_.has_moved && distance(input_.mouse, press_) > smallest_way) {
        touch_.has_moved = true;
        touch_.slide_start = input_.mouse;
    }
    if (input_.device != Device::Mouse && !touch_.has_moved) {
        input_.mouse = press_;  // it trembles
    }
}

/// Nobody can hit a button of two millimetres with a finger.
SDL_FPoint Ui::way_to_target(SDL_FPoint finger) const {
    const float large = units(40);
    float shortest = units(12);
    SDL_FPoint way{};
    for (const Target& one : old_targets_) {
        const SDL_FRect& target = one.area;
        if (!one.attracts || std::min(target.w, target.h) > large) {
            continue;
        }
        const SDL_FPoint nearest{std::clamp(finger.x, target.x + 1, target.x + target.w - 1),
                                 std::clamp(finger.y, target.y + 1, target.y + target.h - 1)};
        if (distance(nearest, finger) < shortest) {
            shortest = distance(nearest, finger);
            way = {nearest.x - finger.x, nearest.y - finger.y};
        }
    }
    return way;
}

void Ui::focus(const SDL_FRect& area) {
    SDL_FRect both = area;
    if (focus_) {
        SDL_GetRectUnionFloat(&*focus_, &area, &both);
    } else {
        window_area_ = area;
    }
    focus_ = both;
}

void Ui::forget_focus() {
    focus_.reset();
    window_area_.reset();
}

void Ui::add_target(Target target) {
    const SDL_FRect& area = target.area;
    if (active_ && sees(area, {area.x + area.w / 2, area.y + area.h / 2})) {
        targets_.push_back(std::move(target));
    }
}

engine::Picture Ui::picture_of(const SDL_FRect& area, const std::function<void()>& draw) {
    return engine::picture_of(canvas(), area, [&](engine::Canvas& own) {
        engine::Canvas* const before = std::exchange(canvas_, &own);
        const bool was_active = std::exchange(active_, false);
        draw();
        canvas_ = before;
        active_ = was_active;
    });
}

bool Ui::points_at(const SDL_FRect& area) const { return sees(area, input().mouse); }

bool Ui::holds(const SDL_FRect& area) const {
    return input().held && !touch_.is_taken && sees(area, press_) && points_at(area);
}

bool Ui::clicks(const SDL_FRect& area, std::string_view name) {
    add_target({.area = area, .name = std::string(name)});
    return input().released && !touch_.is_taken && sees(area, press_) && points_at(area);
}

bool Ui::double_clicks(const SDL_FRect& area, std::string_view name) {
    return clicks(area, name) && input().double_click;
}

bool Ui::right_clicks(const SDL_FRect& area) {
    if (input().right_pressed) {
        return points_at(area);
    }
    constexpr double long_touch = 0.5;
    const bool stays = input().by_finger() && input().held && !touch_.is_taken &&
                       !touch_.has_moved && touch_.seconds >= long_touch && sees(area, press_);
    touch_.is_taken = touch_.is_taken || stays;
    return stays;
}

std::optional<SDL_FPoint> Ui::slide(const SDL_FRect& area) {
    if (!input().by_finger() || !input().held || !touch_.has_moved || !sees(area, press_)) {
        return std::nullopt;
    }
    touch_.is_taken = true;
    return SDL_FPoint{input_.mouse.x - touch_.slide_start.x, input_.mouse.y - touch_.slide_start.y};
}

int Ui::wheel(const SDL_FRect& area) {
    if (!points_at(area)) {
        return 0;
    }
    can_scroll_ = true;
    return static_cast<int>(std::lround(input().wheel));
}

int Ui::scrolled_lines(const SDL_FRect& area, float line_height) {
    if (const auto way = slide(area)) {
        const int lines = static_cast<int>(std::lround(way->y / line_height));
        return lines - std::exchange(touch_.lines, lines);
    }
    return wheel(area);
}

bool Ui::key(SDL_Keycode code) const {
    return std::any_of(input().keys.begin(), input().keys.end(),
                       [&](const Key& key) { return key.code == code && !key.repeat; });
}

// 2004:Dt_Main.frm:6441
bool Ui::button(float x, float y, std::string_view key) {
    const SDL_FRect area{x, y, button_width, button_height};
    const std::string label = texts.phrase(key);
    if (holds(area)) {
        picture("Misc", {90, 0, area.w, area.h}, x, y);
        text(styles::title, label, {x + 2, y + 4, area.w, area.h}, engine::Align::Centre);
    } else {
        picture("Misc", {0, 0, area.w, area.h}, x, y);
        text(styles::title, label, {x, y + 2, area.w, area.h}, engine::Align::Centre);
    }
    if (!clicks(area, key)) {
        return false;
    }
    sounds.click();
    return true;
}

// Dt_Main.frm:7783
void Ui::idle_button(float x, float y, std::string_view key) {
    picture("Misc", {0, 0, button_width, button_height}, x, y);
    phrase(styles::title_grey, key, {x, y + 2, button_width, button_height}, engine::Align::Centre);
}

/// The edges of the usual button and stone from its middle.
void Ui::draw_button(const SDL_FRect& area, bool is_pressed) {
    constexpr float edge = 3;
    const float left = is_pressed ? 90 : 0;
    // Pieces of one side: where they begin in the picture and on the screen, and how long they are
    struct Piece {
        float from;
        float to;
        float length;
    };
    const auto cut = [](float from, float whole, float to, float wanted) {
        std::vector<Piece> pieces{{from, to, edge}};
        const float middle = whole - 2 * edge;
        for (float done = 0; done < wanted - 2 * edge; done += middle) {
            pieces.push_back(
                {from + edge, to + edge + done, std::min(middle, wanted - 2 * edge - done)});
        }
        pieces.push_back({from + whole - edge, to + wanted - edge, edge});
        return pieces;
    };
    const engine::Texture& sheet = pictures.window("Misc");
    for (const Piece& row : cut(0, button_height, area.y, area.h)) {
        for (const Piece& column : cut(left, button_width, area.x, area.w)) {
            canvas().draw(sheet, {column.from, row.from, column.length, row.length}, column.to,
                          row.to);
        }
    }
}

void Ui::draw_large_button(const SDL_FRect& area, std::string_view label, bool is_pressed) {
    draw_button(area, is_pressed);
    // On a small display that has come close there is little room for large letters.
    constexpr float line = 22;
    const TextStyle style = area.h > line ? styles::touch : styles::title;
    const float shift = is_pressed ? 1 : 0;
    const float height = text_height(style, label, area.w);
    text(style, label,
         {area.x + shift, area.y + shift + std::floor((area.h - height) / 2), area.w, area.h},
         engine::Align::Centre);
}

bool Ui::large_button(const SDL_FRect& area, std::string_view label) {
    draw_large_button(area, label, holds(area));
    if (!clicks(area, label)) {
        return false;
    }
    sounds.click();
    return true;
}

float Ui::text(TextStyle style, std::string_view string, const SDL_FRect& area,
               engine::Align align) {
    return fonts.draw(canvas(), style, string, area, align);
}

float Ui::phrase(TextStyle style, std::string_view key, const SDL_FRect& area,
                 engine::Align align) {
    return text(style, texts.phrase(key), area, align);
}

float Ui::phrase(TextStyle style, std::string_view key,
                 std::initializer_list<l10n::Parameter> parameters, const SDL_FRect& area,
                 engine::Align align) {
    return text(style, texts.phrase(key, parameters), area, align);
}

void Ui::picture(std::string_view name, float x, float y) {
    canvas().draw(pictures.window(name), x, y);
}

void Ui::picture(std::string_view name, const SDL_FRect& part, float x, float y) {
    canvas().draw(pictures.window(name), part, x, y);
}

void Ui::fitted_picture(const engine::Texture& picture, const SDL_FRect& area) {
    if (!picture) {
        return;
    }
    const float scale = std::min({1.0F, area.w / picture.width(), area.h / picture.height()});
    const float width = std::floor(picture.width() * scale);
    const float height = std::floor(picture.height() * scale);
    canvas().draw(picture, {0, 0, picture.width(), picture.height()},
                  {area.x + std::floor((area.w - width) / 2),
                   area.y + std::floor((area.h - height) / 2), width, height});
}

}  // namespace ors::app
