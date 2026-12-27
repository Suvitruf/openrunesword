// Phrases of the interface in one language. Tomes are translated in a different way,
// see dictionary.h.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "l10n/language.h"

namespace ors::l10n {

/// A named value for a phrase, for example {"damage", 5}.
struct Parameter {
    std::string_view name;
    std::variant<std::int64_t, std::string_view> value;
};

class StringTable {
public:
    /// Reads a table from JSON. A phrase is a string, or an object if its form depends on a number:
    ///
    ///     "menu.exit": "Exit",
    ///     "turns_left": {"number": "count", "one": "{count} turn", "other": "{count} turns"}
    ///
    /// {points:,} splits a long number into groups of digits, {item:a} puts "a" or "an" before an
    /// English word. Double braces, {{ and }}, stand for ordinary ones.
    /// If anything is wrong, returns nothing and explains it in `error`.
    static std::optional<StringTable> parse(Language language, std::string_view json,
                                            std::string& error);

    Language language() const { return language_; }
    bool contains(std::string_view key) const { return phrases_.contains(key); }

    /// Fills a phrase in. A mistake never stops the game, it is logged and stays visible:
    /// an unknown phrase comes back as its key, a forgotten parameter as {name}.
    std::string text(std::string_view key, std::span<const Parameter> parameters) const;
    std::string text(std::string_view key, std::initializer_list<Parameter> parameters = {}) const {
        return text(key, std::span(parameters.begin(), parameters.size()));
    }

    /// Describes every key and parameter that only one of the tables has.
    static std::vector<std::string> find_differences(const StringTable& a, const StringTable& b);

private:
    struct Phrase {
        std::string number;                // the parameter that chooses the form, may be empty
        std::array<std::string, 4> forms;  // by PluralForm, a plain phrase is in Other
        std::set<std::string, std::less<>> parameters;
    };

    explicit StringTable(Language language) : language_(language) {}

    // `node` is a nlohmann::json value. The type stays out of the header, it is slow to compile.
    static std::optional<Phrase> read_phrase(Language language, const void* node,
                                             std::string& error);

    Language language_;
    std::map<std::string, Phrase, std::less<>> phrases_;
};

}  // namespace ors::l10n
