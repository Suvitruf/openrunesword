// The menu, and everything that the player does before a tome begins.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "app/catalogue.h"
#include "app/menu_host.h"
#include "app/windows/character_window.h"
#include "app/windows/menu_window.h"
#include "app/windows/tomes_window.h"
#include "core/game/game.h"
#include "core/game/gathering.h"
#include "core/game/tome_wizard.h"
#include "core/game/tomes.h"
#include "core/world.h"
#include "engine/file_dialog.h"

namespace ors::app {

class Lobby : public MenuHost {
public:
    Lobby(Catalogue& catalogue, core::PlayerFiles& player_files, Ui& ui,
          engine::FileDialog& file_dialog, Settings& settings, std::uint32_t seed);

    /// Goes on with the rules and draws everything. Call it once per frame.
    void frame() { draw_frame(); }

    /// Another program may have changed the tomes of the player.
    void look_around();
    /// The player has let this file fall into the window. The menu and the list of tomes open it if
    /// it is a package.
    void take_file(std::string path);

    /// The player has left the program.
    bool is_over() const { return run_.done(); }

private:
    class Background : public Window {
    public:
        void frame(Ui& ui) override;
    };

    core::Task<> run();
    core::Task<> show_menu();
    core::Task<> obey(MenuItem item);
    core::Task<> show_options() override;
    /// Where RuneSword 2.6 is.
    core::Task<> choose_community();
    core::Task<> choose_tome();
    /// Where its files are, and when the player has made it.
    core::Task<> tell_about(core::TomeFile file);
    /// If the player agrees.
    core::Task<> delete_tome(core::TomeFile file);
    /// Without a path the player chooses the file first. Returns the place of the tome that is in
    /// the package, or nothing if it has not come to the others.
    core::Task<std::optional<core::TomeFile>> open_package(std::string path);
    /// Null if it cannot be written, then the player knows.
    core::Task<std::optional<core::TomeFile>> create_tome(core::TomeFile story,
                                                          core::TomeWish wish);
    core::Task<> gather(core::TomeFile file);
    /// From the main menu, where the player may go to another world first.
    core::Task<> create_character();
    /// For this party. Null if the player has changed their mind.
    core::Task<core::CreaturePtr> create_character(core::Roster& roster, const core::World& world);
    /// Null if this name is taken or the character cannot be written.
    core::Task<core::CreaturePtr> keep_character(core::Roster& roster,
                                                 CharacterWindow::Request request);
    core::Task<> dismiss(core::Gathering& gathering, core::Roster& roster,
                         core::CreaturePtr character);

    /// Where the player looks for tomes. Null if there is none.
    const core::World* world() const;
    void open_next_world();
    /// Pictures of this tome or of this world are shown now.
    void show_pictures_of(std::string folder);

    Catalogue& catalogue_;
    const std::vector<core::World>& worlds_;
    engine::FileDialog& file_dialog_;
    core::Game game_;  // only for scripts that new characters bring with them
    Background background_;
    MenuWindow menu_{MenuWindow::Kind::Program};
    TomesWindow* tomes_window_ = nullptr;  // while it is open
    std::string package_;                  // has fallen into the menu
    core::Task<> run_;                     // the last one: it uses everything above
};

}  // namespace ors::app
