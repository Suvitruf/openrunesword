#include "app/windows/gather_window.h"

#include <algorithm>
#include <cstddef>
#include <string>

#include "app/windows/tome_menu.h"
#include "core/text.h"

namespace ors::app {
namespace {

using engine::Align;
using tome_menu::at;

constexpr float face_width = 66;
constexpr float face_height = 76;

// Three rows of three. 2004:Dt_Main.frm:5848
constexpr std::size_t columns = 3;
SDL_FRect place_of(std::size_t number) {
    return at(331 + 74 * static_cast<float>(number % columns),
              79 + 84 * static_cast<float>(number / columns), face_width, face_height);
}

const engine::Texture& portrait(Ui& ui, const core::Creature& creature) {
    return ui.pictures
        .creature(creature.picture(), creature.portrait(), creature.face_left, creature.face_top)
        .portrait;
}

}  // namespace

core::CreaturePtr GatherWindow::chosen() const {
    const auto row = static_cast<std::size_t>(list_.chosen());
    return row < available_.size() ? available_[row] : nullptr;
}

void GatherWindow::choose(std::string_view name) {
    const auto all = gathering_.available();
    const auto found = std::find_if(all.begin(), all.end(), [&](const auto& character) {
        return core::equal_ignoring_case(character->name, name);
    });
    if (found != all.end()) {
        list_.choose(static_cast<int>(found - all.begin()));
    }
}

// 2004:Dt_Main.frm:5835
void GatherWindow::frame(Ui& ui) {
    if (is_busy()) {
        ui.set_active(false);
    }
    available_ = gathering_.available();
    tome_menu::draw(ui, ui.texts.phrase("gather.title"), ui.texts.phrase("gather.available"));
    draw_available(ui);
    draw_party(ui);
    draw_buttons(ui);
    read_drag(ui);
}

void GatherWindow::draw_available(Ui& ui) {
    list_.frame(ui,
                {.rows = at(24, 69, 245, 258),
                 .row_height = 86,
                 .bar = tome_menu::rows(86).bar,
                 .can_slide = !drag_},
                static_cast<int>(available_.size()),
                [&](int row, const SDL_FRect& area, bool chosen) {
                    draw_character(ui, available_[static_cast<std::size_t>(row)], area, chosen);
                });
    if ((ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER)) && chosen()) {
        if (gathering_.join(chosen())) {
            ui.sounds.click(Sounds::Click::Drop);
        } else {
            ui.sounds.signal("pass");
        }
    }
}

void GatherWindow::draw_character(Ui& ui, const core::CreaturePtr& character, const SDL_FRect& area,
                                  bool chosen) {
    const core::Creature& creature = *character;
    const SDL_FRect face{area.x + 4, area.y + 4, face_width, face_height};
    ui.picture("Misc", {0, 36, 74, 84}, area.x, area.y);
    if (!drag_ || !drag_->moved || drag_->creature != character) {
        ui.canvas().draw(portrait(ui, creature), face.x, face.y);
    }
    if (chosen) {
        ui.canvas().draw(ui.pictures.selection(), face.x, face.y);
    }
    if (creature.on_adventure()) {
        ui.canvas().draw(ui.pictures.hatch(), face.x, face.y);
        ui.phrase(styles::small, "gather.in_tome", {}, {face.x, face.y + 63, face.w, 14},
                  Align::Centre);
    }

    const auto line = [&](TextStyle style, const std::string& text, int number) {
        ui.text(style, text, {area.x + 78, area.y + 1 + 16 * static_cast<float>(number), 166, 14},
                Align::Centre);
    };
    line(styles::title, ui.texts.name(creature.name), 0);
    line(styles::text,
         creature.is_alive() ? ui.texts.phrase("gather.creature", {{"level", creature.level},
                                                                   {"health", creature.hp},
                                                                   {"health_max", creature.hp_max}})
                             : ui.texts.phrase("gather.dead_creature", {{"level", creature.level}}),
         1);
    constexpr int last_line = 4;
    int number = 2;
    for (const auto& trigger : creature.triggers) {
        if (trigger->is(core::Trigger::Skill) && number <= last_line) {
            line(styles::text, ui.texts.name(trigger->name), number++);
        }
    }
    if (number == 2) {
        line(styles::text, ui.texts.phrase("choice.no_skills"), number);
    }

    if (ui.double_clicks(area) && gathering_.join(character)) {
        ui.sounds.click(Sounds::Click::Drop);
    } else {
        take(ui, character, face, false);
    }
}

void GatherWindow::draw_party(Ui& ui) {
    const std::vector<core::CreaturePtr> party = gathering_.party().snapshot();
    std::string title = ui.texts.phrase("gather.chosen");
    for (std::size_t i = 0; i < static_cast<std::size_t>(gathering_.places()); ++i) {
        const SDL_FRect face = place_of(i);
        const bool is_free = i >= party.size();
        if (!is_free) {
            ui.picture("Misc", {0, 36, 74, 84}, face.x - 4, face.y - 4);
        }
        if (is_free || (drag_ && drag_->moved && drag_->creature == party[i])) {
            ui.picture("DialogFace", {264, 0, face.w, face.h}, face.x, face.y);
            continue;
        }
        const core::CreaturePtr& member = party[i];
        ui.canvas().draw(portrait(ui, *member), face.x, face.y);
        if (ui.points_at(face)) {
            title = ui.texts.name(member->name);
        }
        if (ui.double_clicks(face, "place " + std::to_string(i)) && gathering_.leave(member)) {
            ui.sounds.click(Sounds::Click::Drop);
        } else if (!member->is(core::Creature::RequiredInTome)) {
            take(ui, member, face, true);
        }
    }
    tome_menu::draw_paper_title(ui, title);
}

void GatherWindow::draw_buttons(Ui& ui) {
    if (const core::CreaturePtr character = chosen()) {
        // 2.6.4 lets go of a character in a tome, Dt_Main.frm:7548
        const bool is_away = character->on_adventure();
        if (tome_menu::button(ui, 62, 331, is_away ? "button.release" : "button.delete")) {
            ask({.kind = Request::Kind::Dismiss, .character = character});
        }
    }
    if (tome_menu::button(ui, 158, 331, "button.create")) {
        ask({.kind = Request::Kind::Create});
    }
    if (tome_menu::button(ui, 110, 364, "button.add_ready")) {
        ask({.kind = Request::Kind::AddReady});
    }
    if (tome_menu::button(ui, 380, 364, "button.cancel") || ui.key(SDLK_ESCAPE)) {
        close();
    }
    if (tome_menu::button(ui, 476, 364, "button.play")) {
        ask({.kind = Request::Kind::Play});
    }
}

/// The mouse takes a portrait if it goes down here.
void GatherWindow::take(Ui& ui, const core::CreaturePtr& creature, const SDL_FRect& face,
                        bool from_party) {
    const SDL_FPoint mouse = ui.input().mouse;
    if (ui.input().pressed && ui.points_at(face) && !creature->on_adventure()) {
        drag_ = Drag{.creature = creature,
                     .from_party = from_party,
                     .grip = {mouse.x - face.x, mouse.y - face.y}};
    }
}

void GatherWindow::read_drag(Ui& ui) {
    if (!drag_) {
        return;
    }
    const Input& input = ui.input();
    drag_->moved = ui.has_dragged();
    if (drag_->moved && input.held) {
        ui.canvas().draw(portrait(ui, *drag_->creature), input.mouse.x - drag_->grip.x,
                         input.mouse.y - drag_->grip.y);
    }
    if (drag_->moved && input.released) {
        drop(ui, input.mouse);
    }
    if (!input.held) {
        drag_.reset();
    }
}

// 2004:Dt_Main.frm:6161
void GatherWindow::drop(Ui& ui, SDL_FPoint point) {
    bool done = false;
    if (drag_->from_party) {
        done = contains(at(20, 63, 254, 266), point) && gathering_.leave(drag_->creature);
    } else {
        for (std::size_t i = 0; i < static_cast<std::size_t>(gathering_.places()); ++i) {
            if (contains(place_of(i), point)) {
                done = gathering_.join(drag_->creature, i);
            }
        }
    }
    if (done) {
        ui.sounds.click(Sounds::Click::Drop);
    }
}

}  // namespace ors::app
