#include "core/log.h"

#include <doctest/doctest.h>

#include <string>
#include <utility>
#include <vector>

using namespace ors::core;

namespace {

std::vector<std::pair<LogLevel, std::string>> messages;

void remember(LogLevel level, std::string_view text) { messages.emplace_back(level, text); }

}  // namespace

TEST_CASE("log messages reach the sink with their level") {
    messages.clear();
    const LogSink previous = set_log_sink(remember);

    log_info("{} of {}", 3, "Goran");
    log_error("no {}", "map");
    CHECK(set_log_sink(previous) == remember);

    REQUIRE(messages.size() == 2);
    CHECK(messages[0] == std::pair(LogLevel::Info, std::string("3 of Goran")));
    CHECK(messages[1] == std::pair(LogLevel::Error, std::string("no map")));
}
