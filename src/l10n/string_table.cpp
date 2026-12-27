#include "l10n/string_table.h"

#include <cstddef>
#include <format>
#include <utility>

#include <nlohmann/json.hpp>

#include "core/log.h"

namespace ors::l10n {
namespace {

using Json = nlohmann::json;

std::size_t index_of(PluralForm form) { return static_cast<std::size_t>(form); }

/// The parameter between braces: "points", "points:," or "item:a".
struct Place {
    std::string_view name;
    bool grouped = false;
    bool with_article = false;
};
Place read_place(std::string_view text) {
    const auto colon = text.rfind(':');
    const auto format = colon == std::string_view::npos ? "" : text.substr(colon);
    Place place{.name = text, .grouped = format == ":,", .with_article = format == ":a"};
    if (place.grouped || place.with_article) {
        place.name = text.substr(0, colon);
    }
    return place;
}

// 2004:Bd.bas:1708
std::string_view article(std::string_view word) {
    return word.find_first_of("AEIOUYaeiouy") == 0 ? "an " : "a ";
}

/// Splits a phrase into plain text and names of parameters.
/// Returns false if a brace has no pair or a name is empty.
template <class OnText, class OnParameter>
bool split_phrase(std::string_view phrase, OnText on_text, OnParameter on_parameter) {
    while (true) {
        const auto brace = phrase.find_first_of("{}");
        on_text(phrase.substr(0, brace));
        if (brace == std::string_view::npos) {
            return true;
        }
        const char kind = phrase[brace];
        phrase.remove_prefix(brace + 1);
        if (phrase.starts_with(kind)) {  // {{ or }}
            on_text(phrase.substr(0, 1));
            phrase.remove_prefix(1);
            continue;
        }
        const auto end = phrase.find_first_of("{}");
        if (kind == '}' || end == 0 || end == std::string_view::npos || phrase[end] == '{') {
            return false;
        }
        on_parameter(phrase.substr(0, end));
        phrase.remove_prefix(end + 1);
    }
}

}  // namespace

std::optional<StringTable> StringTable::parse(Language language, std::string_view json,
                                              std::string& error) {
    // The library silently keeps the last of repeated keys, so they are looked for on the way.
    std::set<std::string> keys;
    std::string repeated_key;
    const auto on_event = [&](int depth, Json::parse_event_t event, Json& value) {
        if (event == Json::parse_event_t::key && depth == 1) {
            const auto& key = value.get_ref<const std::string&>();
            if (!keys.insert(key).second) {
                repeated_key = key;
            }
        }
        return true;
    };

    const Json root = Json::parse(json, on_event, /*allow_exceptions=*/false);
    if (!root.is_object()) {
        error = "this is not a JSON object";
        return std::nullopt;
    }
    if (!repeated_key.empty()) {
        error = std::format("{}: the key is repeated", repeated_key);
        return std::nullopt;
    }

    StringTable table(language);
    for (const auto& [key, value] : root.items()) {
        auto phrase = read_phrase(language, &value, error);
        if (!phrase) {
            error = std::format("{}: {}", key, error);
            return std::nullopt;
        }
        table.phrases_.emplace(key, std::move(*phrase));
    }
    return table;
}

std::optional<StringTable::Phrase> StringTable::read_phrase(Language language, const void* node,
                                                            std::string& error) {
    const Json& value = *static_cast<const Json*>(node);
    Phrase phrase;

    if (value.is_string()) {
        phrase.forms[index_of(PluralForm::Other)] = value.get<std::string>();
    } else if (value.is_object()) {
        const auto number = value.find("number");
        if (number == value.end() || !number->is_string()) {
            error = "\"number\" must name the parameter that chooses the form";
            return std::nullopt;
        }
        phrase.number = number->get<std::string>();
        phrase.parameters.insert(phrase.number);

        const auto forms = plural_forms(language);
        for (const PluralForm form : forms) {
            const auto found = value.find(plural_form_name(form));
            if (found == value.end() || !found->is_string()) {
                error = std::format("the form \"{}\" is missing", plural_form_name(form));
                return std::nullopt;
            }
            phrase.forms[index_of(form)] = found->get<std::string>();
        }
        if (value.size() != forms.size() + 1) {
            error =
                std::format("there are forms that \"{}\" does not have", language_code(language));
            return std::nullopt;
        }
    } else {
        error = "a phrase must be a string or an object";
        return std::nullopt;
    }

    for (const std::string& form : phrase.forms) {
        const bool valid = split_phrase(
            form, [](std::string_view) {},
            [&](std::string_view place) { phrase.parameters.emplace(read_place(place).name); });
        if (!valid) {
            error = "a brace has no pair or a parameter has no name";
            return std::nullopt;
        }
    }
    return phrase;
}

std::string StringTable::text(std::string_view key, std::span<const Parameter> parameters) const {
    const auto found = phrases_.find(key);
    if (found == phrases_.end()) {
        core::log_error("There is no phrase {} in the table \"{}\"", key, language_code(language_));
        return std::string(key);
    }
    const Phrase& phrase = found->second;

    const auto find_parameter = [&](std::string_view name) -> const Parameter* {
        for (const Parameter& parameter : parameters) {
            if (parameter.name == name) {
                return &parameter;
            }
        }
        core::log_error("The phrase {} needs the parameter {}", key, name);
        return nullptr;
    };

    auto form = PluralForm::Other;
    if (!phrase.number.empty()) {
        const Parameter* parameter = find_parameter(phrase.number);
        const auto* number =
            parameter != nullptr ? std::get_if<std::int64_t>(&parameter->value) : nullptr;
        form = number != nullptr ? plural_form(language_, *number) : plural_forms(language_).back();
    }

    std::string result;
    split_phrase(
        phrase.forms[index_of(form)], [&](std::string_view text) { result += text; },
        [&](std::string_view place) {
            const auto [name, grouped, with_article] = read_place(place);
            const Parameter* parameter = find_parameter(name);
            if (parameter == nullptr) {
                result += std::format("{{{}}}", name);
            } else if (const auto* number = std::get_if<std::int64_t>(&parameter->value)) {
                result += grouped ? group_digits(language_, *number) : std::to_string(*number);
            } else {
                const auto value = std::get<std::string_view>(parameter->value);
                result += with_article ? article(value) : "";
                result += value;
            }
        });
    return result;
}

std::vector<std::string> StringTable::find_differences(const StringTable& a, const StringTable& b) {
    std::vector<std::string> differences;
    const auto compare = [&](const StringTable& table, const StringTable& other) {
        const auto code = language_code(table.language_);
        for (const auto& [key, phrase] : table.phrases_) {
            const auto found = other.phrases_.find(key);
            if (found == other.phrases_.end()) {
                differences.push_back(std::format("{}: only \"{}\" has this phrase", key, code));
                continue;
            }
            for (const std::string& name : phrase.parameters) {
                if (!found->second.parameters.contains(name)) {
                    differences.push_back(
                        std::format("{}: only \"{}\" has the parameter {}", key, code, name));
                }
            }
        }
    };
    compare(a, b);
    compare(b, a);
    return differences;
}

}  // namespace ors::l10n
