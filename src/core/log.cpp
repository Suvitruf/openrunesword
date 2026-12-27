#include "core/log.h"

#include <cstdio>

namespace ors::core {
namespace {

const char* level_name(LogLevel level) {
    switch (level) {
        case LogLevel::Debug: return "debug";
        case LogLevel::Info: return "info";
        case LogLevel::Warning: return "warning";
        case LogLevel::Error: return "error";
    }
    return "?";
}

void write_to_stderr(LogLevel level, std::string_view text) {
    std::fprintf(stderr, "%s: %.*s\n", level_name(level), static_cast<int>(text.size()),
                 text.data());
}

LogSink current_sink = write_to_stderr;

}  // namespace

LogSink set_log_sink(LogSink sink) {
    return std::exchange(current_sink, sink != nullptr ? sink : write_to_stderr);
}

void write_log(LogLevel level, std::string_view text) { current_sink(level, text); }

}  // namespace ors::core
