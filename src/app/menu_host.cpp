#include "app/menu_host.h"

#include "app/windows/options_window.h"
#include "app/windows/saves_window.h"
#include "core/game/tome_package.h"

namespace ors::app {

core::Task<> MenuHost::say(core::Message text) {
    core::Dialog dialog;
    dialog.text = std::move(text);
    co_await show(std::move(dialog));
}

core::Task<bool> MenuHost::confirm(core::Message question) {
    core::Dialog dialog;
    dialog.text = std::move(question);
    dialog.buttons = {core::Button::Yes, core::Button::No};
    co_return (co_await show(std::move(dialog))).button == core::Button::Yes;
}

core::Task<> MenuHost::show_options() {
    OptionsWindow window(settings_);
    co_await windows_.show(window);
}

std::vector<core::SavedGame> MenuHost::list_saved_games() const {
    std::vector<core::SavedGame> games = core::list_saved_games(player_files_);
    std::erase_if(games, [this](const core::SavedGame& game) { return !offers(game); });
    return games;
}

core::Task<> MenuHost::load_game() {
    std::vector<core::SavedGame> games = list_saved_games();
    SavesWindow window(player_files_, games);
    co_await windows_.run(window, [&](SavesWindow::Request request) -> core::Task<> {
        if (request.kind == SavesWindow::Request::Kind::Delete) {
            co_await delete_saved_game(games, std::move(request.game));
            co_return;
        }
        const core::SavedGame& game = request.game;
        if (!core::is_at_hand(files_, {.folder = game.tome_folder, .file = game.tome_file})) {
            const bool has_world = core::has_world(files_, game.tome_folder);
            co_await say(core::Message::phrase(has_world ? "saves.tome_has_gone" : "saves.no_tome",
                                               {{"tome", game.tome}}));
            co_return;
        }
        next_tome_ = core::load_game(player_files_, game);
        if (next_tome_) {
            window.close();
        } else {
            co_await say(core::Message::phrase("saves.damaged"));
        }
    });
}

// 2004:Dt_Main.frm:5629
core::Task<> MenuHost::delete_saved_game(std::vector<core::SavedGame>& games,
                                         core::SavedGame game) {
    if (co_await confirm(core::Message::phrase("saves.delete", {{"name", game.name}}))) {
        core::delete_saved_game(player_files_, game);
        games = list_saved_games();
    }
}

}  // namespace ors::app
