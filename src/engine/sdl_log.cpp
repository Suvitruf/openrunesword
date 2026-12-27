#include "engine/sdl_log.h"

#include <SDL3/SDL.h>

#include "core/log.h"

namespace ors::engine {
namespace {

SDL_LogPriority sdl_priority(core::LogLevel level) {
    switch (level) {
        case core::LogLevel::Debug: return SDL_LOG_PRIORITY_DEBUG;
        case core::LogLevel::Info: return SDL_LOG_PRIORITY_INFO;
        case core::LogLevel::Warning: return SDL_LOG_PRIORITY_WARN;
        case core::LogLevel::Error: return SDL_LOG_PRIORITY_ERROR;
    }
    return SDL_LOG_PRIORITY_INFO;
}

void write_to_sdl(core::LogLevel level, std::string_view text) {
    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, sdl_priority(level), "%.*s",
                   static_cast<int>(text.size()), text.data());
}

}  // namespace

void send_core_log_to_sdl() { core::set_log_sink(write_to_sdl); }

}  // namespace ors::engine
