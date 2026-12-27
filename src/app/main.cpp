// Entry points of the program. SDL owns the main loop, there is no loop of our own.
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cstddef>
#include <memory>
#include <span>

#include "app/app.h"
#include "app/options.h"
#include "core/log.h"
#include "engine/sdl_log.h"

using ors::app::App;

namespace {

struct Program {
    ors::app::Options options;
    std::unique_ptr<App> app;
};

Program& program_of(void* state) { return *static_cast<Program*>(state); }

/// A page of a browser that nobody sees gets no frames, and the usual events come with a frame.
bool SDLCALL watch_page(void* state, SDL_Event* event) {
    Program& program = program_of(state);
    if (event->type == SDL_EVENT_WINDOW_HIDDEN && program.app) {
        program.app->put_aside();
    }
    return true;
}

}  // namespace

SDL_AppResult SDL_AppInit(void** state, int argc, char* argv[]) {
    ors::engine::send_core_log_to_sdl();
    ors::core::log_info("OpenRuneSword {}", ORS_VERSION);
    SDL_SetAppMetadata("OpenRuneSword", ORS_VERSION, "openrunesword");

    const std::span all_arguments(argv, static_cast<std::size_t>(argc));
    const auto arguments = all_arguments.subspan(all_arguments.empty() ? 0 : 1);
    const auto options = ors::app::parse_options(arguments);
    auto app = App::create(options);
    if (!app) {
        return SDL_APP_FAILURE;
    }
    *state = new Program{options, std::move(app)};  // SDL_AppQuit takes it back
    SDL_AddEventWatch(watch_page, *state);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* state, SDL_Event* event) {
    Program& program = program_of(state);
    if (event->type != SDL_EVENT_RENDER_DEVICE_RESET) {
        return program.app->handle_event(*event);
    }
    // The graphics chip has lost all pictures. That is rare, so the program just begins anew and
    // goes on from the same place.
    program.app->put_aside();
    program.app.reset();
    program.app = App::create(program.options);
    return program.app ? SDL_APP_CONTINUE : SDL_APP_FAILURE;
}

SDL_AppResult SDL_AppIterate(void* state) { return program_of(state).app->go_on(); }

void SDL_AppQuit(void* state, SDL_AppResult /*result*/) {
    SDL_RemoveEventWatch(watch_page, state);
    delete static_cast<Program*>(state);
}
