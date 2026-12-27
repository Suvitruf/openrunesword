#include "app/windows/licences_window.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <string_view>
#include <utility>

#include "app/windows/dialog_parts.h"

namespace ors::app {
namespace {

/// "1. ", "(a) ", "* " and "o " begin a new part of a list.
bool begins_part(std::string_view line) {
    line.remove_prefix(std::min(line.find_first_not_of(' '), line.size()));
    return !line.empty() &&
           (std::isdigit(static_cast<unsigned char>(line.front())) != 0 || line.front() == '*' ||
            line.starts_with("o ") || (line.front() == '(' && line.find(')') == 2));
}

/// Some lines begin with spaces or have several of them between words.
std::string joined(std::string text, std::string_view line) {
    text += ' ';
    for (const char letter : line) {
        if (letter != ' ' || !text.ends_with(' ')) {
            text += letter;
        }
    }
    text.erase(0, text.starts_with(' ') ? 1 : 0);
    return text;
}

}  // namespace

void LicencesWindow::arrange(engine::Font& font, float width) {
    std::vector<std::string_view> lines;
    for (std::string_view rest = text_; !rest.empty();) {
        const std::size_t end = std::min(rest.find('\n'), rest.size());
        lines.push_back(rest.substr(0, end));
        rest.remove_prefix(std::min(end + 1, rest.size()));
    }
    // "====" above and below a title, "----" below a heading of the same length
    const auto is_rule = [&](std::size_t i) {
        return i < lines.size() && lines[i].size() > 2 &&
               (lines[i].front() == '=' || lines[i].front() == '-') &&
               lines[i].find_first_not_of(lines[i].front()) == std::string_view::npos;
    };
    // What does not fit goes on together with the next line: a paragraph stays a paragraph.
    std::string rest;
    const auto end_paragraph = [&] {
        if (!rest.empty()) {
            rows_.push_back({std::exchange(rest, {})});
        }
    };
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const std::string_view line = lines[i];
        const bool is_heading = !line.empty() && is_rule(i + 1) &&
                                (lines[i + 1].size() == line.size() || is_rule(i - 1));
        if (line.empty() || is_heading || is_rule(i) || begins_part(line)) {
            end_paragraph();
        }
        if (is_rule(i)) {
            continue;
        }
        if (is_heading || (rest.empty() && engine::text_width(font, line) <= width)) {
            rows_.push_back({std::string(line), is_heading});
            continue;
        }
        const std::string text = joined(std::move(rest), line);
        for (const engine::TextLine& part : engine::break_lines(font, text, width)) {
            rows_.push_back({std::string(part.text)});
        }
        rest = std::move(rows_.back().text);
        rows_.pop_back();
    }
    end_paragraph();
}

void LicencesWindow::frame(Ui& ui) {
    constexpr float height = 498;
    constexpr float bar_width = 18;
    const DialogFrame frame = draw_dialog(ui, height, ui.texts.phrase("licences.title"));
    // The old letters are wide, and they have no signs of copyright.
    engine::Font& font = ui.fonts.font(styles::text, "©");
    engine::Font& gold = ui.fonts.font(styles::text_gold, "©");
    const float line = font.line_step();
    const SDL_FRect field{frame.x + 16, frame.y + 34, dialog_width - 38 - bar_width, 430};
    const SDL_FRect bar{field.x + field.w + 6, field.y, bar_width, field.h};
    if (rows_.empty()) {
        arrange(font, field.w);
    }
    const auto count = static_cast<int>(rows_.size());
    const auto visible = static_cast<int>(field.h / line);
    for (const Key& key : ui.input().keys) {
        switch (key.code) {
            case SDLK_UP: --first_; break;
            case SDLK_DOWN: ++first_; break;
            case SDLK_PAGEUP: first_ -= visible; break;
            case SDLK_PAGEDOWN: first_ += visible; break;
            case SDLK_HOME: first_ = 0; break;
            case SDLK_END: first_ = count; break;
            default: break;
        }
    }
    first_ -= ui.scrolled_lines(field, line) + ui.wheel(bar);
    scroll_bar(ui, bar, count, visible, first_);
    let_cross_scroll(ui, field, count, visible, first_);
    for (int i = 0; i < visible && first_ + i < count; ++i) {
        const Row& row = rows_[static_cast<std::size_t>(first_ + i)];
        engine::draw_text(ui.canvas(), row.is_heading ? gold : font, row.text,
                          {field.x, field.y + static_cast<float>(i) * line, field.w, line});
    }
    if (ui.button(frame.x + dialog_width - 102, frame.y + frame.height - 30, "button.done") ||
        ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER) || ui.key(SDLK_ESCAPE)) {
        close();
    }
}

}  // namespace ors::app
