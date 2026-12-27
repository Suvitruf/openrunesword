// Time in the world: 200 turns are a day, 50 days a moon and 10 moons a year.
#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "core/model/model.h"

namespace ors::core {

void advance_clock(Tome& tome);

/// How dark it is outside, in percent: 0 in the day, up to 80 at midnight.
int darkness(int turn);

/// Turns that the player is told about.
enum class TimeOfDay { Ordinary, Dawn, Dusk, Midnight };
TimeOfDay time_of_day(int turn);

struct Date {
    int day = 1;
    int moon = 1;
    int year = 1;
};

/// Today as 2.6.4 writes it into files: "1st day of the 2nd moon of the year 1000".
/// Dt_Main.frm:1325
std::string date_text(const Tome& tome);
/// Nothing if this is not such a text.
std::optional<Date> read_date(std::string_view text);

}  // namespace ors::core
