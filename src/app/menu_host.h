// What the menu of the program and the menu of a game have in common.
#pragma once

#include <optional>
#include <utility>
#include <vector>

#include "app/window_host.h"
#include "core/files.h"
#include "core/game/saves.h"
#include "core/game/tomes.h"

namespace ors::app {

class MenuHost : public WindowHost {
public:
    /// The tome that begins now, or goes on. Only once.
    std::optional<core::TomeFile> take_next_tome() {
        return std::exchange(next_tome_, std::nullopt);
    }

protected:
    MenuHost(const core::GameFiles& files, core::PlayerFiles& player_files, Ui& ui,
             Settings& settings)
        : WindowHost(ui, settings), files_(files), player_files_(player_files) {}

    /// The Game Master says something.
    core::Task<> say(core::Message text);
    core::Task<bool> confirm(core::Message question);
    virtual core::Task<> show_options();

    /// The player chooses a saved game, then it is the next tome. Or changes their mind.
    core::Task<> load_game();
    std::vector<core::SavedGame> list_saved_games() const;
    virtual bool offers(const core::SavedGame& /*game*/) const { return true; }
    /// If the player agrees.
    core::Task<> delete_saved_game(std::vector<core::SavedGame>& games, core::SavedGame game);

    const core::GameFiles& files_;
    core::PlayerFiles& player_files_;
    std::optional<core::TomeFile> next_tome_;
};

}  // namespace ors::app
