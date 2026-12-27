#include "core/game/message.h"

#include <algorithm>

namespace ors::core {

bool operator==(const Message& a, const Message& b) {
    return a.kind == b.kind && a.text == b.text && a.values == b.values;
}

bool operator==(const Message::Value& a, const Message::Value& b) {
    return a.name == b.name && a.value == b.value;
}

std::string Message::english() const {
    return fill_in(text, [&](std::string_view place) -> std::optional<std::string> {
        const auto found = std::find_if(values.begin(), values.end(),
                                        [&](const Value& value) { return value.name == place; });
        if (found == values.end()) {
            return std::nullopt;
        }
        if (const auto* number = std::get_if<std::int64_t>(&found->value)) {
            return std::to_string(*number);
        }
        const auto* name = std::get_if<std::string>(&found->value);
        return name ? std::optional(*name) : std::nullopt;  // scripts do not make lists
    });
}

std::string fill_in(std::string text,
                    const std::function<std::optional<std::string>(std::string_view)>& value_of) {
    // A value may contain a place too. The original never stopped if it contained itself.
    constexpr int most_places = 100;
    std::size_t start = 0;
    for (int count = 0; count < most_places; ++count) {
        start = text.find('[', start);
        const auto end = start == std::string::npos ? start : text.find(']', start);
        if (end == std::string::npos) {
            break;
        }
        const auto value = value_of(std::string_view(text).substr(start + 1, end - start - 1));
        if (value) {
            text.replace(start, end - start + 1, *value);
        } else {
            ++start;
        }
    }
    for (auto at = text.find('\\'); at != std::string::npos; at = text.find('\\', at)) {
        const bool line_end = text.compare(at, 2, "\\n") == 0;
        text.replace(at, line_end ? 2 : 1, line_end ? "\n" : "");
    }
    return text;
}

}  // namespace ors::core
