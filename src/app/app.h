// The running program. SDL calls it once per frame and never waits inside.
#pragma once

#include <SDL3/SDL.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <string>

#include "app/adventure.h"
#include "app/catalogue.h"
#include "app/graphics/fonts.h"
#include "app/graphics/pictures.h"
#include "app/lobby.h"
#include "app/options.h"
#include "app/robot.h"
#include "app/settings.h"
#include "app/sounds.h"
#include "app/texts.h"
#include "app/ui/fingers.h"
#include "app/ui/gamepad.h"
#include "app/ui/keyboard.h"
#include "app/ui/ui.h"
#include "core/files.h"
#include "core/game/tomes.h"
#include "core/player_files.h"
#include "engine/file_dialog.h"
#include "engine/video.h"

namespace ors::app {

class App {
public:
    /// On failure tells the player about it and returns null.
    static std::unique_ptr<App> create(const Options& options);

    SDL_AppResult handle_event(SDL_Event& event);
    /// The program is not on the screen any more and may be closed at any moment.
    void put_aside();
    /// Draws the next frame. The robot draws as many as it can while the screen shows one: the
    /// browser does not call more often.
    SDL_AppResult go_on();
    SDL_AppResult draw_frame();

    /// Plays instead of a person, null if there is none. After its last command draw_frame()
    /// returns SDL_APP_SUCCESS.
    Robot* robot() { return robot_ ? &*robot_ : nullptr; }
    /// One of them is there: the game goes on, or the player is in the menu.
    Adventure* adventure() { return adventure_.get(); }
    Lobby* lobby() { return lobby_.get(); }
    core::PlayerFiles& player_files() { return *player_files_; }
    Settings& settings() { return settings_; }
    Sounds& sounds() { return sounds_; }
    engine::FileDialog& file_dialog() { return file_dialog_; }
    const Ui& ui() const { return ui_; }
    const ScreenKeyboard& keyboard() const { return keyboard_; }
    const Gamepad& gamepad() const { return gamepad_; }
    const engine::View& view() const { return video_.view(); }

private:
    App(Options options, std::unique_ptr<core::PlayerFiles> player_files, Settings settings,
        Texts texts, core::GameFiles files, engine::Video video);

    bool begin();
    /// What the player or the robot does in this frame.
    Input next_input(Robot::Frame* robot, double seconds);
    void open_menu();
    void begin_tome(core::TomeFile file);
    /// Translations for the menu, or for the tome that goes on.
    void load_dictionary();
    /// Whatever the player changes acts from the next frame on and is kept at once.
    void follow_settings();
    void apply_settings();
    void apply_language();
    /// The player has connected an installed 2.6.x, another one or none.
    void change_files();
    /// False if the player has left the program.
    bool play_frame();
    /// The keyboard comes and goes. A small display comes closer to what matters now.
    void lead_view();
    float points_per_unit() const;
    Ui::Display display() const;
    std::uint32_t new_seed() const;
    double seconds_since_last_frame();
    bool save_picture(const std::string& file);

    Options options_;
    std::unique_ptr<core::PlayerFiles> player_files_;
    Settings settings_;
    Settings applied_settings_;
    Texts texts_;
    Catalogue catalogue_;
    engine::Video video_;
    engine::FileDialog file_dialog_;
    Pictures pictures_;
    Fonts fonts_;
    Sounds sounds_;
    Ui ui_;
    InputQueue input_;
    Fingers fingers_;
    Gamepad gamepad_;
    ScreenKeyboard keyboard_;
    std::optional<SDL_FRect> looks_at_;  // what has come closer
    std::optional<Robot> robot_;
    std::string tome_file_;  // of the tome that goes on, empty in the menu
    std::unique_ptr<Lobby> lobby_;
    std::unique_ptr<Adventure> adventure_;
    std::uint32_t adventures_ = 0;  // begun or loaded so far
    Uint64 last_frame_ = 0;
    bool first_frame_ = true;
};

}  // namespace ors::app
