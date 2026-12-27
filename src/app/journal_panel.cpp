#include "app/journal_panel.h"

#include <algorithm>
#include <array>
#include <string_view>

#include "app/map/geometry.h"
#include "app/map/map_view.h"
#include "app/map/small_map.h"
#include "app/ui/list_box.h"

namespace ors::app {
namespace {

using engine::Align;

constexpr float width = 370;
constexpr float height = 380;
constexpr SDL_FRect map_area = MapView::area;

}  // namespace

void JournalPanel::open() {
    open_ = true;
    entry_ = 0;
    map_shift_ = {};
    corner_ = {map_area.x + (map_area.w - width) / 2, map_area.y + (map_area.h - height) / 2};
}

// 2004:Dt_Main.frm:7485
void JournalPanel::frame(Ui& ui) {
    if (!open_) {
        return;
    }
    read_drag(ui);
    ui.picture("DialogJournal", corner_.x, corner_.y);
    ui.focus(at(0, 0, width, height));
    ui.phrase(styles::title, "journal.title", at(0, 12, width, 14), Align::Centre);
    draw_tabs(ui);
    switch (page_) {
        case Page::Entries: draw_entries(ui, core::journal_entries(game_.tome)); break;
        case Page::Quests: draw_entries(ui, core::quests(game_.tome)); break;
        case Page::Map: draw_map(ui); break;
    }
    if (ui.button(corner_.x + 268, corner_.y + 350, "button.done")) {
        close();
    }
    ui.cover(at(0, 0, width, height));
}

void JournalPanel::draw_tabs(Ui& ui) {
    constexpr std::array<std::string_view, 3> names{"journal.entries", "journal.quests",
                                                    "journal.map"};
    for (std::size_t i = 0; i < names.size(); ++i) {
        const auto page = static_cast<Page>(i);
        const float left = 48 + 102 * static_cast<float>(i);
        ui.picture("Misc", {page == page_ ? 18.0F : 0.0F, 18, 18, 18}, corner_.x + left,
                   corner_.y + 42);
        ui.phrase(styles::text_black, names[i], at(left + 24, 45, 78, 14));
        if (ui.clicks(at(left - 12, 42, 102, 18), names[i])) {
            ui.sounds.click();
            page_ = page;
            entry_ = 0;
        }
    }
}

void JournalPanel::draw_entries(Ui& ui, const std::vector<core::JournalEntry>& entries) {
    const bool has_titles = page_ == Page::Quests;
    if (entries.empty()) {
        ui.phrase(has_titles ? styles::title_black : styles::text_black,
                  has_titles ? "journal.no_quests" : "journal.no_entries", at(36, 81, 276, 28));
        return;
    }
    const auto count = static_cast<int>(entries.size());
    constexpr float finger_step = 90;
    const int turned = ui.scrolled_lines(at(36, 81, 276, 236), finger_step);
    entry_ -= turned != 0 ? turned : ui.wheel(at(0, 0, width, height));
    for (const Key& key : ui.input().keys) {
        entry_ += key.code == SDLK_PAGEUP ? -1 : key.code == SDLK_PAGEDOWN ? 1 : 0;
    }
    scroll_bar(ui, at(317, 81, 18, 218), count, 1, entry_);

    const core::JournalEntry& entry = entries[static_cast<std::size_t>(entry_)];
    if (has_titles) {
        ui.text(styles::title_black, ui.texts.show(entry.title), at(36, 81, 276, 32));
        ui.text(styles::text_black, ui.texts.show(entry.text), at(36, 118, 276, 202));
    } else {
        ui.text(styles::text_black, ui.texts.show(entry.text), at(36, 81, 276, 236));
    }
    ui.phrase(styles::text_black, has_titles ? "journal.quest_number" : "journal.entry_number",
              {{"number", entry_ + 1}, {"count", count}}, at(0, 318, width, 18), Align::Centre);
}

void JournalPanel::draw_map(Ui& ui) {
    const SDL_FRect area = at(32, 76, 306, 229);
    const SDL_FPoint mouse = ui.input().mouse;
    if (ui.input().pressed && ui.points_at(area)) {
        map_grip_ = {mouse.x + map_shift_.x * small_map::scale,
                     mouse.y + map_shift_.y * small_map::scale};
    } else if (!ui.input().held) {
        map_grip_.reset();
    }
    if (map_grip_) {
        map_shift_ = {(map_grip_->x - mouse.x) / small_map::scale,
                      (map_grip_->y - mouse.y) / small_map::scale};
    }
    // The middle never leaves the map.
    const SDL_FPoint party = floor_position(game_.position());
    const core::Map& map = *game_.map;
    const float right = floor_position({map.last_x(), map.last_y()}).x;
    const float top = floor_position({map.last_x(), 0}).y;
    const float bottom = floor_position({0, map.last_y()}).y;
    map_shift_.x = std::clamp(map_shift_.x, -party.x, right - party.x);
    map_shift_.y = std::clamp(map_shift_.y, top - party.y, bottom - party.y);
    small_map::draw(
        ui, game_, area,
        {party.x + map_shift_.x + cell_width / 2, party.y + map_shift_.y + cell_height / 2});
}

/// The panel goes after the mouse if the player holds its upper edge. 2004:Dt_Main.frm:13764
void JournalPanel::read_drag(Ui& ui) {
    const SDL_FPoint mouse = ui.input().mouse;
    if (ui.input().pressed && ui.points_at(at(0, 0, width, 24))) {
        grip_ = {mouse.x - corner_.x, mouse.y - corner_.y};
    } else if (!ui.input().held) {
        grip_.reset();
    }
    if (grip_) {
        corner_ = {std::clamp(mouse.x - grip_->x, map_area.x, map_area.x + map_area.w - width),
                   std::clamp(mouse.y - grip_->y, map_area.y, map_area.y + map_area.h - height)};
    }
}

}  // namespace ors::app
