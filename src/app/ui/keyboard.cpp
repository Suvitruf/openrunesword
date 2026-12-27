#include "app/ui/keyboard.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>
#include <utility>

#include "core/text.h"
#include "engine/text.h"
#include "l10n/language.h"

namespace ors::app {
namespace {

constexpr int columns = 12;
constexpr int rows = 5;

using Letters = std::array<std::string_view, 3>;
constexpr Letters latin{"qwertyuiop", "asdfghjkl", "zxcvbnm"};
constexpr Letters cyrillic{"йцукенгшщзхъ", "фывапролджэ", "ячсмитьбюё"};
constexpr Letters large_latin{"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};
constexpr Letters large_cyrillic{"ЙЦУКЕНГШЩЗХЪ", "ФЫВАПРОЛДЖЭ", "ЯЧСМИТЬБЮЁ"};

}  // namespace

float ScreenKeyboard::part_of(float window_height) {
    constexpr float best_row = 48;  // points
    constexpr float largest = 0.52F;
    return std::min(best_row * rows / window_height, largest);
}

/// The first letter of every word, unless the player wants something else.
bool ScreenKeyboard::has_capitals(const Ui& ui) const {
    const std::string_view text = ui.typed_text();
    return shift_ != (text.empty() || text.back() == ' ');
}

void ScreenKeyboard::arrange_keys(const Ui& ui) {
    keys_.clear();
    if (!open_) {
        return;
    }
    const SDL_FRect& screen = ui.canvas().area();
    const float height = std::floor(screen.h * part_of(screen.h / ui.units(1)));
    const float width = std::floor(std::min(screen.w, ui.units(75) * columns) / columns);
    const float row_height = std::floor(height / rows);
    const float left = screen.x + std::floor((screen.w - width * columns) / 2);
    const float top = screen.y + screen.h - row_height * rows;

    const auto add = [&](Action action, std::string label, int row, float column, float wide) {
        keys_.push_back({action,
                         std::move(label),
                         {left + column * width + 1, top + static_cast<float>(row) * row_height + 1,
                          wide * width - 2, row_height - 2}});
    };
    const auto add_letters = [&](std::string_view letters, int row, float column) {
        for (std::size_t end = 0; end < letters.size(); ++column) {
            const std::size_t begin = end;
            engine::next_character(letters, end);
            add(Action::Type, std::string(letters.substr(begin, end - begin)), row, column, 1);
        }
    };
    const auto middle = [](std::string_view letters) {
        return static_cast<float>(columns - static_cast<int>(core::length(letters))) / 2;
    };

    const bool knows_russian = ui.texts.language() == l10n::Language::Russian;
    const bool is_cyrillic = cyrillic_.value_or(knows_russian);
    const bool is_large = has_capitals(ui);
    const Letters& letters =
        is_cyrillic ? (is_large ? large_cyrillic : cyrillic) : (is_large ? large_latin : latin);
    add_letters("1234567890", 0, 0);
    add(Action::Erase, ui.texts.phrase("keyboard.erase"), 0, 10, 2);
    add_letters(letters[0], 1, middle(letters[0]));
    add_letters(letters[1], 2, middle(letters[1]));
    const float last_row = std::max(middle(letters[2]), 2.0F);
    add(Action::Shift, is_cyrillic ? (is_large ? "абв" : "АБВ") : (is_large ? "abc" : "ABC"), 3,
        last_row - 2, 2);
    add_letters(letters[2], 3, last_row);
    if (knows_russian) {
        add(Action::Language, is_cyrillic ? "EN" : "РУ", 4, 0, 1);
    }
    add_letters("-',", 4, 1);
    add(Action::Type, " ", 4, 4, 3);
    add_letters(".!?", 4, 7);
    add(Action::Done, ui.texts.phrase("button.done"), 4, 10, 2);
}

SDL_FRect ScreenKeyboard::panel(const Ui& ui) const {
    const SDL_FRect& screen = ui.canvas().area();
    const float top = keys_.front().area.y - 1;
    return {screen.x, top, screen.w, screen.y + screen.h - top};
}

void ScreenKeyboard::read_input(Ui& ui) {
    const Input& input = ui.input();
    if (input.by_gamepad() || input.pressed) {
        has_real_one_ = false;
    } else if (!input.keys.empty() || !input.text.empty()) {
        hide_until_touch();
    }
    pressed_seconds_ -= ui.seconds();
    arrange_keys(ui);
    if (!open_) {
        return;
    }
    // "Erase" goes on while the finger stays there.
    constexpr double pause = 0.5;
    constexpr double next_pause = 0.08;
    const bool repeats = input.held && !input.pressed && (repeat_ -= ui.seconds()) <= 0;
    for (const ScreenKey& key : keys_) {
        ui.add_target({.area = key.area, .name = key.label});
        const bool acts = input.pressed || (repeats && key.action == Action::Erase);
        if (acts && ui.points_at(key.area)) {
            repeat_ = input.pressed ? pause : next_pause;
            press(ui, key);
        }
    }
    const SDL_FRect covered = panel(ui);
    if (input.pressed && ui.points_at(covered)) {
        ui.forget_press();
    }
    // The view comes to its place first, and the keys stay below it.
    if (is_new_ && SDL_RectsEqualFloat(&covered, &place_)) {
        is_new_ = false;
        const SDL_FPoint middle{covered.x + covered.w / 2, covered.y + covered.h / 2};
        const auto key = std::find_if(keys_.begin(), keys_.end(), [&](const ScreenKey& one) {
            return contains(one.area, middle);
        });
        ui.call_pointer(key != keys_.end() ? key->area : covered);
    }
    place_ = covered;
    ui.cover(covered);
}

void ScreenKeyboard::press(Ui& ui, const ScreenKey& key) {
    pressed_ = key.label;
    pressed_seconds_ = 0.12;
    ui.sounds.click();
    const bool was_shift = std::exchange(shift_, false);
    switch (key.action) {
        case Action::Type: ui.type(key.label); break;
        case Action::Shift: shift_ = !was_shift; break;
        case Action::Language:
            cyrillic_ = !cyrillic_.value_or(ui.texts.language() == l10n::Language::Russian);
            break;
        case Action::Erase: ui.press_key(SDLK_BACKSPACE); break;
        case Action::Done: ui.press_key(SDLK_RETURN); break;
    }
}

void ScreenKeyboard::draw(Ui& ui) {
    arrange_keys(ui);  // the letters may be small now
    if (!open_) {
        return;
    }
    ui.canvas().fill(panel(ui), {0, 0, 0, 255});
    for (const ScreenKey& key : keys_) {
        ui.draw_large_button(key.area, key.label, pressed_seconds_ > 0 && key.label == pressed_);
    }
}

}  // namespace ors::app
