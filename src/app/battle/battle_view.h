// The screen of a battle: the field instead of the map, two fighters instead of the party.
#pragma once

#include <optional>
#include <string_view>
#include <utility>
#include <vector>

#include "app/battle/field_view.h"
#include "app/battle/fight_panel.h"
#include "app/command.h"
#include "app/ui/ui.h"
#include "core/game/game.h"

namespace ors::app {

class BattleView {
public:
    explicit BattleView(const core::Game& game) : game_(game) {}

    void draw_field(Ui& ui);
    /// Below the field.
    void draw_panel(Ui& ui);
    /// What the player does with the mouse on the field.
    std::optional<Command> read_input(Ui& ui);

    /// Whom the mouse points at. Null if nobody, or if the choice does not fit.
    const core::CreaturePtr& target() const { return marks_.target; }
    /// The way to the place under the mouse.
    const std::vector<core::Point>& steps() const { return marks_.steps; }

    /// The player acts now. Otherwise it only looks at what the others do.
    void let_act(bool acts);
    /// Nothing happens until the player does something.
    bool is_waiting() const { return acts_ || (choice_ && !choice_->answer); }

    /// The player points at one of these creatures and nothing else happens until then.
    void begin_choice(std::vector<core::CreaturePtr> candidates);
    bool is_choosing() const { return choice_.has_value(); }
    /// Null: the player refuses.
    void choose(core::CreaturePtr creature);
    bool has_chosen() const { return choice_ && choice_->answer; }
    core::CreaturePtr end_choice() { return *std::exchange(choice_, std::nullopt)->answer; }

    // Animations, the rules wait until they are over.
    void roll(FightPanel::Rolling what) { panel_.roll(what); }
    void play(Ui& ui, const core::Effect& effect, double pace) { field_.play(ui, effect, pace); }
    void animate(Ui& ui, core::CreaturePtr creature, std::string_view film, int frames) {
        field_.animate(ui, std::move(creature), film, frames);
    }
    bool is_playing() const { return field_.is_playing(); }

private:
    struct Choice {
        std::vector<core::CreaturePtr> candidates;
        std::optional<core::CreaturePtr> answer;
    };
    /// A finger hides what it touches. So the first touch only shows what would happen, and the
    /// second one in the same place does it.
    struct Aim {
        SDL_FPoint at;
        core::CreaturePtr target{};      // null if it is just a place
        core::CreaturePtr old_target{};  // before this touch
        bool was_here = false;           // before this touch
    };

    void point(Ui& ui);
    /// The player may choose this one.
    bool fits(const core::CreaturePtr& creature) const;
    void show_fighters_to_gamepad(Ui& ui);
    std::optional<SDL_FPoint> pointed_at(Ui& ui);
    bool is_clicked(Ui& ui);
    std::vector<core::Point> steps_to(core::Point cell) const;

    const core::Game& game_;
    FieldView field_;
    FightPanel panel_;
    FieldView::Marks marks_;
    core::CreaturePtr active_;  // whose turn it was in the last frame
    std::optional<Aim> aim_;    // of a finger
    bool acts_ = false;
    std::optional<Choice> choice_;
};

}  // namespace ors::app
