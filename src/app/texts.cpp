#include "app/texts.h"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include "core/log.h"
#include "core/text.h"

namespace ors::app {

std::string Texts::show(const core::Message& message) const {
    if (message.kind == core::Message::Kind::Phrase) {
        std::vector<std::string> words;
        words.reserve(message.values.size());  // so that nothing moves
        std::vector<l10n::Parameter> parameters;
        for (const auto& [name_of_value, value] : message.values) {
            if (const auto* number = std::get_if<std::int64_t>(&value)) {
                parameters.push_back({name_of_value, *number});
                continue;
            }
            if (const auto* messages = std::get_if<std::vector<core::Message>>(&value)) {
                std::vector<std::string> parts;
                for (const core::Message& one : *messages) {
                    parts.push_back(show(one));
                }
                words.push_back(list(parts));
            } else {
                words.push_back(name(std::get<std::string>(value)));
            }
            parameters.push_back({name_of_value, words.back()});
        }
        return strings_.text(message.text, parameters);
    }

    auto translation = dictionary_.text(message.text);
    std::string text = translation ? std::move(*translation) : stay_english(message.text);
    // The place may name a grammatical case: [CreatureTarget.Name:acc].
    return core::fill_in(std::move(text), [&](std::string_view place) {
        const auto colon = place.find(':');
        const std::string_view grammar =
            colon == std::string_view::npos ? "nom" : place.substr(colon + 1);
        place = place.substr(0, colon);
        const auto found =
            std::find_if(message.values.begin(), message.values.end(),
                         [&](const core::Message::Value& value) { return value.name == place; });
        if (found == message.values.end()) {
            return std::optional<std::string>();
        }
        const auto* number = std::get_if<std::int64_t>(&found->value);
        return std::optional(number ? std::to_string(*number)
                                    : name(std::get<std::string>(found->value), grammar));
    });
}

std::string Texts::list(const std::vector<std::string>& words) const {
    std::string text;
    for (std::size_t i = 0; i < words.size(); ++i) {
        if (i == 0) {
            text = words[i];
        } else {
            text = phrase(i + 1 < words.size() ? "list.next" : "list.last",
                          {{"list", text}, {"item", words[i]}});
        }
    }
    return text;
}

std::string Texts::name(std::string_view english, std::string_view grammar) const {
    if (auto translation = dictionary_.name(english, grammar)) {
        return std::move(*translation);
    }
    // The rules speak of several things: "3 Torchs".
    const auto digits = std::min(english.find_first_not_of("0123456789"), english.size());
    if (digits > 0 && english.substr(digits).starts_with(' ') && english.ends_with('s')) {
        std::int64_t count = 0;
        const auto number = std::from_chars(english.data(), english.data() + digits, count);
        if (number.ec == std::errc()) {
            const std::string one =
                name(english.substr(digits + 1, english.size() - digits - 2), grammar);
            return phrase("item.several", {{"name", one}, {"count", count}});
        }
    }
    return stay_english(english);
}

std::string Texts::stay_english(std::string_view text) const {
    if (language() != l10n::Language::English && core::has_latin_letters(text) &&
        untranslated_.emplace(text).second) {
        core::log_debug("No translation: {}", text);
    }
    return std::string(text);
}

std::string Texts::item(const core::Item& item) const {
    const std::string one = name(item.name);
    return item.count > 1 ? phrase("item.several", {{"name", one}, {"count", item.count}}) : one;
}

std::string Texts::answer(const std::string& typed) const {
    return dictionary_.answer(typed).value_or(typed);
}

}  // namespace ors::app
