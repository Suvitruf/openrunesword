#include "app/options.h"

#include <charconv>
#include <cstddef>
#include <string_view>

#include "core/log.h"

namespace ors::app {

Options parse_options(std::span<char* const> arguments) {
    Options options;
    for (std::size_t i = 0; i < arguments.size(); ++i) {
        const std::string_view name = arguments[i];
        if (name == "--smoke-test") {
            options.smoke_test = true;
            continue;
        }
        if (name == "--touch") {
            options.touch = true;
            continue;
        }
        if (name == "--trial") {
            options.trial = true;
            continue;
        }
        const std::string_view value = i + 1 < arguments.size() ? arguments[i + 1] : "";
        ++i;
        if (name == "--lang" && !value.empty()) {
            options.language = l10n::find_language(value);
            if (!options.language) {
                core::log_warning("Unknown language: {}", value);
            }
        } else if (name == "--data" && !value.empty()) {
            options.data_folder = value;
        } else if (name == "--community" && !value.empty()) {
            options.community_folder = value;
        } else if (name == "--player" && !value.empty()) {
            options.player_folder = value;
        } else if (name == "--tome" && !value.empty()) {
            options.tome = value;
        } else if (name == "--seed" && !value.empty()) {
            std::uint32_t seed = 0;
            std::from_chars(value.data(), value.data() + value.size(), seed);
            options.seed = seed;
        } else if (name == "--window" && !value.empty()) {
            const char* const end = value.data() + value.size();
            const auto width = std::from_chars(value.data(), end, options.window_size.x);
            if (width.ptr != end) {
                std::from_chars(width.ptr + 1, end, options.window_size.y);
            }
        } else if (name == "--screenshot" && !value.empty()) {
            options.screenshot = value;
        } else if (name == "--script" && !value.empty()) {
            options.script = value;
        } else {
            core::log_warning("Unknown argument: {}", name);
            --i;
        }
    }
    return options;
}

}  // namespace ors::app
