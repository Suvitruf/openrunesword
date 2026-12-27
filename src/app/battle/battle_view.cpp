#include "app/battle/battle_view.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <string>

#include "core/game/battle_moves.h"

namespace ors::app {

void BattleView::let_act(bool acts) {
    acts_ = acts;
    marks_.teller = nullptr;
    marks_.steps.clear();
}

void BattleView::begin_choice(std::vector<core::CreaturePtr> candidates) {
    choice_ = Choice{std::move(candidates), std::nullopt};
    marks_ = {};
    aim_.reset();
}

void BattleView::choose(core::CreaturePtr creature) { choice_->answer = std::move(creature); }

void BattleView::draw_field(Ui& ui) {
    point(ui);
    FieldView::Marks marks = marks_;
    if (!acts_ && !choice_) {
        marks.target = game_.battle->target;  // of a monster
    }
    field_.draw(ui, game_, marks);
    if (aim_ && !ui.input().held && (acts_ || choice_)) {
        constexpr float height = 16;
        constexpr SDL_FRect area = FieldView::area;
        ui.phrase(styles::title, "battle.tap_again",
                  {area.x, area.y + area.h - height, area.w, height}, engine::Align::Centre);
    }
}

/// Finds out what is under the mouse. While others act nobody looks at it, and later the same
/// creature is not a new one. 2004:Dt_Main.frm:4584
void BattleView::point(Ui& ui) {
    if (std::exchange(active_, game_.active) != game_.active) {
        marks_ = {};
        aim_.reset();
    }
    if (!acts_ && !choice_) {
        return;
    }
    marks_.steps.clear();
    core::CreaturePtr pointed;
    if (const std::optional<SDL_FPoint> point = pointed_at(ui)) {
        pointed = FieldView::fighter_at(
            ui, *game_.battle, *point,
            [this](const core::CreaturePtr& creature) { return fits(creature); });
        if (!choice_ && (!pointed || core::combat_range(*game_.active, *pointed) >
                                         game_.active->item_in_hand()->max_range(game_.rules))) {
            marks_.steps = steps_to(pointed ? core::cell_of(*pointed) : FieldView::cell_at(*point));
        }
    }
    if (aim_ && (ui.input().held || ui.input().released)) {
        aim_->target = pointed;
    } else if (aim_ && aim_->target != pointed) {  // it has died, the next touch must not go there
        aim_.reset();
        marks_.steps.clear();
        pointed = nullptr;
    }
    if (!pointed) {
        marks_.teller = nullptr;
    } else if (pointed != marks_.target) {
        ui.sounds.signal("pass");
        marks_.teller = pointed;
    }
    marks_.target = std::move(pointed);
}

bool BattleView::fits(const core::CreaturePtr& creature) const {
    if (!choice_) {
        return creature->is_alive();
    }
    const auto& candidates = choice_->candidates;
    return std::find(candidates.begin(), candidates.end(), creature) != candidates.end();
}

/// Its cross jumps from one to another. In a crowd they hide each other.
void BattleView::show_fighters_to_gamepad(Ui& ui) {
    const auto& fighters = game_.battle->fighters;
    for (std::size_t i = 0; i < fighters.size(); ++i) {
        const core::CreaturePtr& creature = fighters[i].creature;
        if (!fits(creature) || (!choice_ && creature == game_.active)) {
            continue;
        }
        const SDL_FRect cell = FieldView::cell_area(core::cell_of(*creature));
        for (const float up : {12.0F, 24.0F, 36.0F, 48.0F, 60.0F, 72.0F}) {
            const SDL_FPoint place{cell.x + cell.w / 2, cell.y + cell.h - up};
            const core::CreaturePtr seen = FieldView::fighter_at(
                ui, *game_.battle, place,
                [this](const core::CreaturePtr& other) { return fits(other); });
            if (seen == creature) {
                ui.add_target({.area = {place.x - 1, place.y - 1, 2, 2},
                               .name = "fighter " + std::to_string(i),
                               .attracts = false});
                break;
            }
        }
    }
}

/// The mouse points at something while it is there. A finger leaves its aim behind.
std::optional<SDL_FPoint> BattleView::pointed_at(Ui& ui) {
    const Input& input = ui.input();
    const bool is_here = ui.points_at(FieldView::area);
    if (!input.by_finger()) {
        aim_.reset();
        return is_here ? std::optional(input.mouse) : std::nullopt;
    }
    if (input.pressed && is_here) {
        constexpr float near = 14;
        const bool same = aim_ && std::hypot(aim_->at.x - input.mouse.x,
                                             aim_->at.y - input.mouse.y) < ui.units(near);
        aim_ = Aim{.at = same ? aim_->at : input.mouse,
                   .old_target = aim_ ? aim_->target : nullptr,
                   .was_here = same};
    } else if (aim_ && is_here && ui.has_dragged()) {
        aim_ = Aim{.at = input.mouse};
    }
    return aim_ ? std::optional(aim_->at) : std::nullopt;
}

bool BattleView::is_clicked(Ui& ui) {
    const bool clicked = ui.clicks(FieldView::area);
    if (!ui.input().by_finger()) {
        return clicked;
    }
    const bool same_target = aim_ && aim_->target && aim_->target == aim_->old_target;
    return clicked && aim_ && !ui.has_dragged() && (aim_->was_here || same_target);
}

/// The cells that the active creature can reach in this turn.
std::vector<core::Point> BattleView::steps_to(core::Point cell) const {
    const core::Creature& active = *game_.active;
    std::vector<core::Point> way =
        core::find_way(core::field_around(game_, game_.active), core::cell_of(active), cell);
    const auto most =
        static_cast<std::size_t>(std::max(core::possible_steps(active, game_.rules), 0));
    way.resize(std::min(way.size(), most));
    return way;
}

void BattleView::draw_panel(Ui& ui) {
    const core::Battle& battle = *game_.battle;
    const bool points = (acts_ || choice_) && marks_.target;
    const core::CreaturePtr& opponent = points ? marks_.target : battle.opponent;
    panel_.draw(ui, game_, opponent, opponent == battle.opponent ? &battle.dice : nullptr);
}

// 2004:Dt_Main.frm:14090
std::optional<Command> BattleView::read_input(Ui& ui) {
    if (ui.by_gamepad() && (acts_ || choice_)) {
        show_fighters_to_gamepad(ui);
    }
    const bool clicked = is_clicked(ui);
    if (choice_) {
        if (clicked && marks_.target) {
            choose(marks_.target);
            aim_.reset();
        }
        return std::nullopt;
    }
    if (!acts_) {
        return std::nullopt;
    }
    if (ui.right_clicks(FieldView::area)) {
        return Command{.action = Action::QuickSkill, .member = marks_.target};
    }
    if (!clicked) {
        return std::nullopt;
    }
    if (marks_.target) {
        return Command{.member = marks_.target};
    }
    const SDL_FPoint place = aim_ ? aim_->at : ui.input().mouse;
    aim_.reset();
    return Command{.cell = FieldView::cell_at(place)};
}

}  // namespace ors::app
