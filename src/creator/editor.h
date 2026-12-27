// The running editor: its window on the desktop, fonts, frames and the robot. What is in the
// window belongs to Workshop.
#pragma once

#include <SDL3/SDL.h>

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "app/options.h"
#include "core/files.h"
#include "core/player_files.h"
#include "creator/gui.h"
#include "creator/memory.h"
#include "creator/robot.h"
#include "creator/workshop.h"
#include "engine/file_dialog.h"
#include "engine/process.h"
#include "engine/sdl_ptr.h"
#include "l10n/string_table.h"

namespace ors::creator {

/// The command that begins this tome in the game. The options are those of the editor.
std::vector<std::string> trial_of(const std::string& tome_folder, const app::Options& options);

class Editor {
public:
    /// The options are those of the game: --lang, --data, --community, --tome, --seed, --window,
    /// --script, --smoke-test, --screenshot. On failure tells the author about it and returns null.
    static std::unique_ptr<Editor> create(const app::Options& options);
    ~Editor();
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;

    SDL_AppResult handle_event(const SDL_Event& event);
    /// Draws the next frame, a robot draws as many as it can.
    SDL_AppResult go_on();
    SDL_AppResult draw_frame();

    Workshop& workshop() { return *workshop_; }
    engine::FileDialog& file_dialog() { return *file_dialog_; }
    core::PlayerFiles& player_files() { return *player_files_; }
    const Memory& memory() const { return memory_; }
    /// Null if a person works here.
    Robot* robot() { return robot_ ? &*robot_ : nullptr; }

private:
    Editor(app::Options options, std::unique_ptr<core::PlayerFiles> player_files,
           l10n::StringTable strings);

    bool open_window();
    /// Returns the reason if it does not start.
    std::string start_game(const std::string& tome_folder);
    bool load_fonts();
    /// Sizes of widgets and letters for the display where the window is.
    void apply_scale();
    void follow_memory();
    void follow_title();
    bool save_picture(const std::string& file);
    /// Frames come only with events while nothing moves.
    void rest_or_work();

    app::Options options_;
    std::unique_ptr<core::PlayerFiles> player_files_;
    Memory memory_;
    Memory saved_memory_;
    l10n::StringTable strings_;
    std::optional<Robot> robot_;
    std::array<std::string, 2> fonts_;  // ImGui reads letters from them when they are needed
    engine::SdlPtr<SDL_Window> window_;
    engine::SdlPtr<SDL_Renderer> renderer_;
    std::optional<engine::FileDialog> file_dialog_;
    std::optional<Gui> gui_;
    std::unique_ptr<Workshop> workshop_;
    engine::Process game_;                   // where the author tries the tome
    std::vector<std::string> fallen_files_;  // into the window, more of them may follow
    std::string title_;
    Uint64 last_event_ = 0;
    bool rests_ = false;
};

}  // namespace ors::creator
