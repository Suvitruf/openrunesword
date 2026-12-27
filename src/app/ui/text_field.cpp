#include "app/ui/text_field.h"

#include <algorithm>
#include <cmath>
#include <string_view>

#include "core/text.h"
#include "engine/text.h"

namespace ors::app {
namespace {

bool is_allowed(char32_t letter) {
    const auto between = [&](char32_t first, char32_t last) {
        return letter >= first && letter <= last;
    };
    constexpr std::u32string_view signs = U" '-.,!?";
    return between(U'0', U'9') || between(U'A', U'Z') || between(U'a', U'z') ||
           between(U'А', U'я') || letter == U'Ё' || letter == U'ё' ||
           signs.find(letter) != std::u32string_view::npos;
}

void remove_last_letter(std::string& text) {
    while (!text.empty()) {
        const bool inside_letter = (static_cast<unsigned char>(text.back()) & 0xC0) == 0x80;
        text.pop_back();
        if (!inside_letter) {
            break;
        }
    }
}

}  // namespace

/// The cursor is always at the end.
void TextField::read_keys(Ui& ui) {
    for (const Key& key : ui.input().keys) {
        switch (key.code) {
            case SDLK_BACKSPACE:
                if (selected_) {
                    text_.clear();
                }
                remove_last_letter(text_);
                selected_ = false;
                seconds_ = 0;
                break;
            case SDLK_LEFT:
            case SDLK_RIGHT:
            case SDLK_HOME:
            case SDLK_END: selected_ = false; break;
            default: break;
        }
    }
}

void TextField::add_letters(Ui& ui) {
    const std::string_view typed = ui.input().text;
    for (std::size_t end = 0; end < typed.size();) {
        const std::size_t begin = end;
        const char32_t letter = engine::next_character(typed, end);
        if (!is_allowed(letter)) {
            continue;
        }
        if (selected_) {
            text_.clear();
            selected_ = false;
        }
        if (core::length(text_) < limit_) {
            text_ += typed.substr(begin, end - begin);
            seconds_ = 0;
        }
    }
}

void TextField::frame(Ui& ui, const SDL_FRect& area) {
    read_keys(ui);
    add_letters(ui);
    const bool is_clicked = ui.clicks(area);
    selected_ = selected_ && !is_clicked;
    ui.want_text(area, selected_ ? std::string_view{} : text_, is_clicked);

    constexpr float edge = 6;
    const float y = area.y + 7;
    const float width = ui.text_width(styles::text, text_);
    // Of a long text the player sees the end.
    const float x = area.x + edge - std::max(std::ceil(width) + 2 * edge - area.w, 0.0F);
    const auto clip = ui.canvas().clip({area.x + 4, area.y, area.w - 8, area.h});
    if (selected_) {
        ui.canvas().fill({x - 2, y - 2, width + 4, 16}, {64, 96, 160, 255});
    }
    ui.text(styles::text, text_, {x, y, width + 1, 14});
    seconds_ += ui.seconds();
    if (!selected_ && std::fmod(seconds_, 1.0) < 0.6) {
        ui.canvas().fill({x + width + 1, y, 1, 11}, {255, 255, 255, 255});
    }
}

}  // namespace ors::app
