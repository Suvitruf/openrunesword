// Logging for code that knows nothing about SDL. The engine decides where messages go.
#pragma once

#include <format>
#include <string_view>
#include <utility>

namespace ors::core {

enum class LogLevel { Debug, Info, Warning, Error };

/// Receives UTF-8 text without a trailing newline. The text is valid only during the call.
using LogSink = void (*)(LogLevel level, std::string_view text);

/// Sets where messages go and returns the previous sink. Null restores the default, stderr.
LogSink set_log_sink(LogSink sink);

void write_log(LogLevel level, std::string_view text);

template <class... Args>
void log_debug(std::format_string<Args...> format, Args&&... args) {
    write_log(LogLevel::Debug, std::format(format, std::forward<Args>(args)...));
}

template <class... Args>
void log_info(std::format_string<Args...> format, Args&&... args) {
    write_log(LogLevel::Info, std::format(format, std::forward<Args>(args)...));
}

template <class... Args>
void log_warning(std::format_string<Args...> format, Args&&... args) {
    write_log(LogLevel::Warning, std::format(format, std::forward<Args>(args)...));
}

template <class... Args>
void log_error(std::format_string<Args...> format, Args&&... args) {
    write_log(LogLevel::Error, std::format(format, std::forward<Args>(args)...));
}

}  // namespace ors::core
