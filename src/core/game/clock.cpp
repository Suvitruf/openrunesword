#include "core/game/clock.h"

#include <format>

#include "core/ini.h"

namespace ors::core {

// 2004:Dt_Main.frm:8682
void advance_clock(Tome& tome) {
    constexpr int turns_in_day = 200;
    constexpr int days_in_moon = 50;
    constexpr int moons_in_year = 10;
    constexpr int last_year = 10000;

    if (++tome.turn > turns_in_day) {
        tome.turn = 1;
        if (++tome.cycle > days_in_moon) {
            tome.cycle = 1;
            if (++tome.moon > moons_in_year) {
                tome.moon = 1;
                if (++tome.year > last_year) {
                    tome.year = 1;
                }
            }
        }
    }
}

// 2004:Dt_Main.frm:8699
int darkness(int turn) {
    if (turn >= 200 || turn < 10) {
        return 80;
    }
    if (turn >= 186 || turn < 18) {
        return 60;
    }
    if (turn >= 177 || turn < 23) {
        return 40;
    }
    if (turn >= 170 || turn < 30) {
        return 20;
    }
    return 0;
}

std::string date_text(const Tome& tome) {
    const auto ordinal = [](int number) {
        const int ten = number % 100 / 10;
        const int last = ten == 1 ? 0 : number % 10;
        return std::format("{}{}", number,
                           last == 1   ? "st"
                           : last == 2 ? "nd"
                           : last == 3 ? "rd"
                                       : "th");
    };
    return std::format("{} day of the {} moon of the year {}", ordinal(tome.cycle),
                       ordinal(tome.moon), tome.year);
}

std::optional<Date> read_date(std::string_view text) {
    const auto number_after = [&](std::string_view words) {
        const auto place = text.find(words);
        return place == std::string_view::npos ? 0
                                               : leading_number(text.substr(place + words.size()));
    };
    const Date date{leading_number(text), number_after("day of the "), number_after("year ")};
    return date.day > 0 && date.moon > 0 && date.year > 0 ? std::optional(date) : std::nullopt;
}

TimeOfDay time_of_day(int turn) {
    switch (turn) {
        case 23: return TimeOfDay::Dawn;
        case 170: return TimeOfDay::Dusk;
        case 200: return TimeOfDay::Midnight;
        default: return TimeOfDay::Ordinary;
    }
}

}  // namespace ors::core
