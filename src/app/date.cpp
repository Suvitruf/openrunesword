#include "app/date.h"

#include <SDL3/SDL.h>

#include <format>

namespace ors::app {

std::int64_t now() {
    SDL_Time time = 0;
    SDL_GetCurrentTime(&time);
    return time / SDL_NS_PER_SECOND;
}

std::string date_text(const Texts& texts, std::int64_t seconds) {
    SDL_DateTime date{};
    if (!SDL_TimeToDateTime(seconds * SDL_NS_PER_SECOND, &date, true)) {
        return {};
    }
    const std::string weekday = texts.phrase("weekday." + std::to_string(date.day_of_week));
    const std::string month = texts.phrase("month." + std::to_string(date.month));
    const std::string time = std::format("{:02}:{:02}", date.hour, date.minute);
    return texts.phrase("saves.date", {{"weekday", weekday},
                                       {"day", date.day},
                                       {"month", month},
                                       {"year", date.year},
                                       {"time", time}});
}

}  // namespace ors::app
