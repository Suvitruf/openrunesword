#include "app/fatal_error.h"

#include <SDL3/SDL.h>

#ifdef SDL_PLATFORM_EMSCRIPTEN
#include <emscripten/em_js.h>

// Defined by web/shell.html.
EM_JS(void, show_error_on_page, (const char* text), { Module.showError(UTF8ToString(text)); });
#endif

namespace ors::app {

void show_fatal_error(const std::string& text) {
#ifdef SDL_PLATFORM_EMSCRIPTEN
    show_error_on_page(text.c_str());
#else
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "OpenRuneSword", text.c_str(), nullptr);
#endif
}

}  // namespace ors::app
