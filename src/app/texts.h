// Turns what the rules say into text in the language of the player.
#pragma once

#include <functional>
#include <initializer_list>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/game/message.h"
#include "core/model/model.h"
#include "l10n/dictionary.h"
#include "l10n/string_table.h"

namespace ors::app {

class Texts {
public:
    explicit Texts(l10n::StringTable strings) : strings_(std::move(strings)) {}

    l10n::Language language() const { return strings_.language(); }

    /// Translations of the texts of the tome. Without them the texts stay English.
    void set_dictionary(l10n::Dictionary dictionary) { dictionary_ = std::move(dictionary); }

    std::string phrase(std::string_view key,
                       std::initializer_list<l10n::Parameter> parameters = {}) const {
        return strings_.text(key, parameters);
    }
    bool has_phrase(std::string_view key) const { return strings_.contains(key); }
    std::string show(const core::Message& message) const;

    /// A text of the tome without places for values: a name, a title, a description.
    std::string name(std::string_view english, std::string_view grammar = "nom") const;
    /// The same with the number of things if there are several.
    std::string item(const core::Item& item) const;

    /// "Rats, orcs and trolls" of words in the language of the player.
    std::string list(const std::vector<std::string>& words) const;

    /// What a script waits for instead of the typed word.
    std::string answer(const std::string& typed) const;

    /// What the player has read in English, because the dictionary does not have it.
    const std::set<std::string, std::less<>>& untranslated() const { return untranslated_; }

private:
    std::string stay_english(std::string_view text) const;

    l10n::StringTable strings_;
    l10n::Dictionary dictionary_;
    mutable std::set<std::string, std::less<>> untranslated_;  // the log names each of them once
};

}  // namespace ors::app
