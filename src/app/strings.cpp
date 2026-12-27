#include "app/strings.h"

#include <SDL3/SDL.h>

#include <format>

#include "core/log.h"
#include "engine/storage.h"

namespace ors::app {

l10n::Language system_language() {
    auto language = l10n::Language::English;
    if (SDL_Locale** locales = SDL_GetPreferredLocales(nullptr)) {
        for (SDL_Locale** locale = locales; *locale != nullptr; ++locale) {
            if (const auto known = l10n::find_language((*locale)->language)) {
                language = *known;
                break;
            }
        }
        SDL_free(locales);
    }
    return language;
}

std::optional<l10n::StringTable> load_strings(l10n::Language language, const std::string& folder) {
    const std::string name = std::format("{}/{}.json", folder, l10n::language_code(language));
    const auto json = engine::read_asset(name);
    if (!json) {
        core::log_error("Cannot read {}: {}", name, SDL_GetError());
        return std::nullopt;
    }
    std::string error;
    auto strings = l10n::StringTable::parse(language, *json, error);
    if (!strings) {
        core::log_error("Mistake in {}: {}", name, error);
    }
    return strings;
}

}  // namespace ors::app
