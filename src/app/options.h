#pragma once

#include <SDL3/SDL_rect.h>

#include <cstdint>
#include <optional>
#include <span>
#include <string>

#include "l10n/language.h"

namespace ors::app {

struct Options {
    std::optional<l10n::Language> language;  // --lang en|ru, otherwise the system language
    std::string data_folder;                 // --data <folder>, otherwise the usual places
    std::string community_folder;            // --community <folder>: an installed 2.6.x as well
    std::string player_folder;               // --player <folder>, otherwise that of the system
    std::string tome;                        // --tome <folder or name>: begins without the menu
    bool trial = false;                      // --trial: only this tome, see core::TrialFiles
    std::optional<std::uint32_t> seed;       // --seed <number>: the same dice every time
    SDL_Point window_size{};                 // --window 915x412, otherwise it fits the display
    bool touch = false;                      // --touch: as on a phone before the first touch

    // The game plays by itself in a hidden window, see robot.h.
    bool smoke_test = false;  // --smoke-test: draws a few frames
    std::string screenshot;   // --screenshot <file.png>: the smoke test saves a frame
    std::string script;       // --script <file>: does what is written there
    bool robot = false;       // for tests: App::robot() gets the commands later

    bool plays_by_itself() const { return smoke_test || robot || !script.empty(); }
};

/// Reads the command line without the program name. Unknown arguments are logged and skipped.
/// In the browser the page builds the command line, see web/shell.html.
Options parse_options(std::span<char* const> arguments);

}  // namespace ors::app
