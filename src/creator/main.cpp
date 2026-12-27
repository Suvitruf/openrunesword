// Entry points of the editor of tomes. SDL owns the main loop like in the game.
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cstddef>
#include <span>

#include "app/options.h"
#include "core/log.h"
#include "creator/editor.h"
#include "engine/sdl_log.h"

using ors::creator::Editor;

SDL_AppResult SDL_AppInit(void** state, int argc, char* argv[]) {
    ors::engine::send_core_log_to_sdl();
    ors::core::log_info("OpenRuneSword Creator {}", ORS_VERSION);
    SDL_SetAppMetadata("OpenRuneSword Creator", ORS_VERSION, "openrunesword-creator");

    const std::span all_arguments(argv, static_cast<std::size_t>(argc));
    const auto arguments = all_arguments.subspan(all_arguments.empty() ? 0 : 1);
    auto editor = Editor::create(ors::app::parse_options(arguments));
    if (!editor) {
        return SDL_APP_FAILURE;
    }
    *state = editor.release();  // SDL_AppQuit takes it back
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* state, SDL_Event* event) {
    return static_cast<Editor*>(state)->handle_event(*event);
}

SDL_AppResult SDL_AppIterate(void* state) { return static_cast<Editor*>(state)->go_on(); }

void SDL_AppQuit(void* state, SDL_AppResult /*result*/) { delete static_cast<Editor*>(state); }
