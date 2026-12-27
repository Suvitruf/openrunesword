#include "app/windows/choice_window.h"

#include <cstddef>

#include "app/windows/dialog_parts.h"

namespace ors::app {
namespace {

const std::vector<core::Button> buttons{core::Button::Cancel, core::Button::Done};

/// Enter means Done here, though it is on the right.
std::optional<core::Button> choice_buttons(Ui& ui, const DialogFrame& frame) {
    if (ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER)) {
        return core::Button::Done;
    }
    return dialog_buttons(ui, frame, buttons);
}

void draw_creature(Ui& ui, const core::Creature& creature, const SDL_FRect& area, bool chosen) {
    draw_face(ui, &creature, area.x, area.y);
    if (chosen) {
        ui.canvas().draw(ui.pictures.selection(), area.x + 4, area.y + 4);
    }
    const auto line = [&](TextStyle style, const std::string& text, float y) {
        ui.text(style, text, {area.x + 74, area.y + y, 244, 14}, engine::Align::Centre);
    };
    line(styles::title, ui.texts.name(creature.name), 4);
    line(styles::text,
         creature.is_alive() ? ui.texts.phrase("choice.creature", {{"level", creature.level},
                                                                   {"health", creature.hp},
                                                                   {"health_max", creature.hp_max}})
                             : ui.texts.phrase("choice.dead_creature", {{"level", creature.level}}),
         20);
    constexpr int most_skills = 3;
    int skills = 0;
    for (const auto& trigger : creature.triggers) {
        if (trigger->is(core::Trigger::Skill) && skills < most_skills) {
            line(styles::text, ui.texts.name(trigger->name), 36 + 16 * static_cast<float>(skills));
            ++skills;
        }
    }
    if (skills == 0) {
        line(styles::text, ui.texts.phrase("choice.no_skills"), 36);
    }
}

}  // namespace

core::CreaturePtr CreatureChoice::chosen() const {
    return list_.chosen() >= 0 ? creatures_[static_cast<std::size_t>(list_.chosen())] : nullptr;
}

// 2004:Dt_Main.frm:2838
void CreatureChoice::frame(Ui& ui) {
    const DialogFrame frame =
        draw_dialog(ui, list_dialog_height, ui.texts.phrase("choice.creature_title"));
    draw_face(ui, nullptr, frame.x + 10, frame.y + 33);
    list_.frame(ui, draw_list_field(ui, frame, 87), static_cast<int>(creatures_.size()),
                [&](int row, const SDL_FRect& area, bool chosen) {
                    draw_creature(ui, *creatures_[static_cast<std::size_t>(row)], area, chosen);
                });
    if (const auto button = choice_buttons(ui, frame)) {
        if (*button == core::Button::Done) {
            answer_ = chosen();
        }
        close();
    }
}

// 2004:Dt_Main.frm:3072
void ItemChoice::frame(Ui& ui) {
    const DialogFrame frame =
        draw_dialog(ui, list_dialog_height, ui.texts.phrase("choice.item_title"));
    draw_face(ui, nullptr, frame.x + 10, frame.y + 33);
    list_.frame(ui, draw_list_field(ui, frame, 37), static_cast<int>(items_.size()),
                [&](int row, const SDL_FRect& area, bool chosen) {
                    const core::Item& item = *items_[static_cast<std::size_t>(row)];
                    ui.canvas().draw(ui.pictures.item(item.picture).on_map, area.x + 4, area.y + 1);
                    ui.text(chosen ? styles::text_gold : styles::text, ui.texts.name(item.name),
                            {area.x + 45, area.y + 12, 275, 14});
                });
    if (const auto button = choice_buttons(ui, frame)) {
        if (*button == core::Button::Done && list_.chosen() >= 0) {
            answer_ = items_[static_cast<std::size_t>(list_.chosen())];
        }
        close();
    }
}

}  // namespace ors::app
