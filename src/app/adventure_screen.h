// The main screen of a tome: the map or the field of a battle, the frame around it and the party
// below.
#pragma once

#include <deque>
#include <optional>
#include <string>

#include "app/battle/battle_view.h"
#include "app/command.h"
#include "app/journal_panel.h"
#include "app/map/map_view.h"
#include "app/party_panel.h"
#include "app/ui/window.h"
#include "core/game/game.h"

namespace ors::app {

class AdventureScreen : public Window {
public:
    explicit AdventureScreen(core::Game& game)
        : game_(game), party_panel_(game), battle_view_(game), journal_(game) {}

    void frame(Ui& ui) override;

    /// The next thing to do. Nothing if the player just looks.
    std::optional<Command> take_command();
    bool has_command() const { return !commands_.empty(); }
    /// The party could not act. What the player wants from the program stays.
    void forget_commands();

    /// A line at the bottom, it disappears after a while.
    void show_line(std::string text);

    /// Shown in the next frame instead of the buttons, for example what is under the mouse.
    void show_hint(std::string text) { hint_ = std::move(text); }

    /// A rune on the border shines for a moment, one after another.
    /// Those of one call light up together, and the next ones after them.
    void light_runes(std::vector<int> runes) { lit_runes_.push_back(std::move(runes)); }
    bool has_lit_runes() const { return !lit_runes_.empty(); }

    MapView& map_view() { return map_view_; }
    PartyPanel& party_panel() { return party_panel_; }
    BattleView& battle_view() { return battle_view_; }

private:
    void draw_frame(Ui& ui);
    void draw_runes(Ui& ui);
    void draw_buttons(Ui& ui);
    void draw_side_buttons(Ui& ui);
    void press(Action action);
    void draw_message(Ui& ui);
    void read_map_input(Ui& ui);
    void read_keys(Ui& ui);
    void escape();
    void turn_journal();
    void scroll_at_border(Ui& ui);

    core::Game& game_;
    MapView map_view_;
    PartyPanel party_panel_;
    BattleView battle_view_;
    JournalPanel journal_;
    std::deque<Command> commands_;
    std::string line_;
    std::string hint_;
    double line_seconds_ = 0;
    double scroll_pause_ = 0;
    std::deque<std::vector<int>> lit_runes_;
    double rune_seconds_ = 0;
};

}  // namespace ors::app
