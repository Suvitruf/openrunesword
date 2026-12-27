#include "l10n/dictionary.h"

#include <algorithm>
#include <cstddef>
#include <format>
#include <functional>
#include <iterator>
#include <utility>

#include <nlohmann/json.hpp>

#include "core/text.h"

namespace ors::l10n {
namespace {

using Json = nlohmann::json;

constexpr std::string_view nominative = "nom";
constexpr std::string_view cases[]{nominative, "gen", "dat", "acc", "ins", "pre"};

const std::string* find_form(const std::map<std::string, std::string, std::less<>>& forms,
                             std::string_view grammar) {
    auto found = forms.find(grammar);
    if (found == forms.end()) {
        found = forms.find(nominative);
    }
    return found == forms.end() ? nullptr : &found->second;
}

/// Some texts of the tomes end with empty lines, they are not in the dictionary.
std::string_view strip(std::string_view text) {
    constexpr std::string_view spaces = " \t\r\n";
    const auto first = text.find_first_not_of(spaces);
    if (first == std::string_view::npos) {
        return {};
    }
    return text.substr(first, text.find_last_not_of(spaces) - first + 1);
}

/// Finds what stands in the gaps. False if the text is different.
bool match(std::string_view text, const std::vector<std::string>& pieces,
           std::vector<std::string_view>& values) {
    values.clear();
    if (!text.starts_with(pieces.front())) {
        return false;
    }
    std::size_t position = pieces.front().size();
    for (std::size_t i = 1; i < pieces.size(); ++i) {
        std::size_t end = text.find(pieces[i], position);
        if (i + 1 == pieces.size()) {
            if (text.size() < position + pieces[i].size() || !text.ends_with(pieces[i])) {
                return false;
            }
            end = text.size() - pieces[i].size();
        }
        if (end == std::string_view::npos) {
            return false;
        }
        values.push_back(text.substr(position, end - position));
        position = end + pieces[i].size();
    }
    return position == text.size();
}

/// Only a number can stand in the place of [Local.IntegerA].
bool can_hold(std::string_view gap, std::string_view value) {
    const auto has = [&](std::string_view word) {
        return gap.find(word) != std::string_view::npos;
    };
    return gap == "*" || has("Name") || has("Text") || has("Pronoun") ||
           (!value.empty() && value.find_first_not_of("-0123456789") == std::string_view::npos);
}

}  // namespace

std::optional<Dictionary> Dictionary::parse(std::string_view json, std::string& error) {
    const Json root = Json::parse(json, nullptr, /*allow_exceptions=*/false);
    if (!root.is_object()) {
        error = "this is not a JSON object";
        return std::nullopt;
    }
    Dictionary dictionary;
    const auto add_forms = [&](const std::string& key, Forms forms) {
        if (key.find('*') == std::string::npos) {
            dictionary.names_.emplace(key, std::move(forms));
        } else {
            dictionary.patterns_.push_back(make_pattern(key, Gap::Star, std::move(forms)));
        }
    };
    const auto is_empty = [](const Json& value) {
        return value.is_string() && value.get_ref<const std::string&>().empty();
    };
    for (const auto& [section, entries] : root.items()) {
        if (!entries.is_object()) {
            error = std::format("\"{}\" is not a JSON object", section);
            return std::nullopt;
        }
        for (const auto& [key, value] : entries.items()) {
            if (is_empty(value) && section != "words") {
                continue;  // not translated yet
            }
            if (section == "text" && value.is_string()) {
                const auto translation = value.get<std::string>();
                dictionary.texts_.emplace(key, translation);
                Pattern pattern =
                    make_pattern(key, Gap::Place, {{std::string(nominative), translation}});
                // A text of gaps only would be found everywhere.
                if (!pattern.gaps.empty() &&
                    std::ranges::any_of(pattern.pieces,
                                        [](const auto& piece) { return piece.size() > 3; })) {
                    dictionary.patterns_.push_back(std::move(pattern));
                }
            } else if (section == "names" && value.is_string()) {
                add_forms(key, {{std::string(nominative), value.get<std::string>()}});
            } else if (section == "names" && value.is_object()) {
                Forms forms;
                for (const auto& [grammar, form] : value.items()) {
                    if (!form.is_string()) {
                        error = std::format("{}: \"{}\" is not a string", key, grammar);
                        return std::nullopt;
                    }
                    if (std::ranges::find(cases, grammar) == std::end(cases)) {
                        error = std::format("{}: \"{}\" is not a case", key, grammar);
                        return std::nullopt;
                    }
                    if (!is_empty(form)) {
                        forms.emplace(grammar, form.get<std::string>());
                    }
                }
                if (!forms.empty()) {
                    add_forms(key, std::move(forms));
                }
            } else if (section == "words" && value.is_string()) {
                dictionary.words_.emplace(key, value.get<std::string>());
            } else if (section == "answers" && value.is_array()) {
                for (const Json& word : value) {
                    if (word.is_string()) {
                        dictionary.answers_.emplace(core::to_lower(word.get<std::string>()), key);
                    }
                }
            } else {
                error = std::format("{}, {}: a wrong section or type", section, key);
                return std::nullopt;
            }
        }
    }
    Dictionary result;
    result.add(std::move(dictionary));
    return result;
}

void Dictionary::add(Dictionary other) {
    texts_.merge(other.texts_);
    names_.merge(other.names_);
    words_.merge(other.words_);
    answers_.merge(other.answers_);
    std::ranges::move(other.patterns_, std::back_inserter(patterns_));
    // "* and *" suits many texts, and one of the others is usually meant.
    std::ranges::stable_sort(patterns_, std::ranges::greater(), &Pattern::length);
}

std::optional<std::string> Dictionary::text(std::string_view english) const {
    const auto found = texts_.find(strip(english));
    return found != texts_.end() ? found->second : by_pattern(english, nominative);
}

std::optional<std::string> Dictionary::name(std::string_view english,
                                            std::string_view grammar) const {
    const auto found = names_.find(core::trim(english));
    if (found != names_.end()) {
        if (const std::string* form = find_form(found->second, grammar)) {
            return *form;
        }
    }
    const auto same_text = texts_.find(strip(english));
    if (same_text != texts_.end()) {
        return same_text->second;
    }
    auto result = by_pattern(english, grammar);
    return result ? result : person(english);
}

std::optional<std::string> Dictionary::person(std::string_view english) const {
    std::string result;
    while (!english.empty()) {
        const auto end = std::min(english.find(' '), english.size());
        const std::string_view word = english.substr(0, end);
        const bool is_number =
            word.find_first_not_of("0123456789") == std::string_view::npos && !word.empty();
        const auto found = words_.find(word);
        if (found == words_.end() && !is_number) {
            return std::nullopt;
        }
        const std::string_view translation = is_number ? word : found->second;
        if (!result.empty() && !translation.empty()) {
            result += ' ';
        }
        result += translation;  // an article has none
        english.remove_prefix(std::min(end + 1, english.size()));
    }
    return result.empty() ? std::nullopt : std::optional(result);
}

Dictionary::Pattern Dictionary::make_pattern(std::string_view key, Gap gap, Forms forms) {
    Pattern pattern;
    pattern.forms = std::move(forms);
    pattern.pieces.emplace_back();
    while (!key.empty()) {
        std::size_t length = 1;
        if (gap == Gap::Star && key.front() == '*' && pattern.gaps.empty()) {
            pattern.gaps.emplace_back("*");
            pattern.pieces.emplace_back();
        } else if (gap == Gap::Place && key.front() == '[' &&
                   key.find(']') != std::string_view::npos) {
            length = key.find(']') + 1;
            pattern.gaps.emplace_back(key.substr(1, length - 2));
            pattern.pieces.emplace_back();
        } else {
            pattern.pieces.back() += key.front();
        }
        key.remove_prefix(length);
    }
    for (const std::string& piece : pattern.pieces) {
        pattern.length += piece.size();
    }
    return pattern;
}

std::optional<std::string> Dictionary::by_pattern(std::string_view english,
                                                  std::string_view grammar) const {
    std::vector<std::string_view> values;
    for (const Pattern& pattern : patterns_) {
        const std::string* form = find_form(pattern.forms, grammar);
        if (form != nullptr && match(english, pattern.pieces, values) &&
            std::ranges::equal(pattern.gaps, values, can_hold)) {
            return fill(*form, pattern, values, grammar);
        }
    }
    return std::nullopt;
}

/// Puts the values into the translation. [CreatureNow.Name:acc] asks for a grammatical case.
std::string Dictionary::fill(std::string_view translation, const Pattern& pattern,
                             const std::vector<std::string_view>& values,
                             std::string_view grammar) const {
    std::string result;
    while (!translation.empty()) {
        std::string_view gap = translation.substr(0, 1);
        std::string_view wanted = grammar;
        std::size_t length = 1;
        if (gap == "[" && translation.find(']') != std::string_view::npos) {
            length = translation.find(']') + 1;
            gap = translation.substr(1, length - 2);
            const auto colon = gap.find(':');
            wanted = colon == std::string_view::npos ? nominative : gap.substr(colon + 1);
            gap = gap.substr(0, colon);
        }
        const auto found = std::ranges::find(pattern.gaps, gap);
        if (found == pattern.gaps.end()) {
            result += translation.substr(0, length);
        } else {
            const std::string_view value =
                values[static_cast<std::size_t>(found - pattern.gaps.begin())];
            result += name(value, wanted).value_or(std::string(value));
        }
        translation.remove_prefix(length);
    }
    return result;
}

std::optional<std::string> Dictionary::answer(std::string_view typed) const {
    // The scripts look for the word anywhere in what the player says.
    const std::string words = core::to_lower(typed);
    std::string_view known;
    std::optional<std::string> result;
    for (const auto& [word, english] : answers_) {
        if (word.size() > known.size() && words.find(word) != std::string::npos) {
            known = word;
            result = english;
        }
    }
    return result;
}

}  // namespace ors::l10n
