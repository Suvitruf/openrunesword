// Texts of a tome in another language. The tome itself always stays English, because its scripts
// compare these texts. The files are in assets/l10n.
#pragma once

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ors::l10n {

class Dictionary {
public:
    /// If anything is wrong, returns nothing and explains it in `error`.
    static std::optional<Dictionary> parse(std::string_view json, std::string& error);

    /// Learns everything from the other one that it does not know yet.
    void add(Dictionary other);

    /// Nothing if there is no translation yet. Places like [CreatureNow.Name] stay in the text.
    std::optional<std::string> text(std::string_view english) const;

    /// The name of a creature, an item, a skill or a place, or a text that a script uses as one.
    /// The case is "nom", "gen", "dat", "acc", "ins" or "pre", a case that the dictionary does not
    /// have is replaced by "nom".
    std::optional<std::string> name(std::string_view english, std::string_view grammar) const;

    /// The word that a script waits for, if one of its translations is in what the player has
    /// typed.
    std::optional<std::string> answer(std::string_view typed) const;

private:
    using Forms = std::map<std::string, std::string, std::less<>>;  // by grammatical case

    /// A key with gaps: the name "Damaged *" or the text "There are [Local.IntegerA] cards.". The
    /// game may ask for a text where a script has already filled them, so what stands in a gap is
    /// translated by itself.
    struct Pattern {
        std::vector<std::string> pieces;  // what stands around the gaps, one more than them
        std::vector<std::string> gaps;    // "*" or "Local.IntegerA"
        std::size_t length = 0;           // of all pieces
        Forms forms;
    };
    enum class Gap { Star, Place };
    static Pattern make_pattern(std::string_view key, Gap gap, Forms forms);

    std::optional<std::string> by_pattern(std::string_view english, std::string_view grammar) const;
    /// A name that the game has put together from words, for example "Baron Atethra". Nothing if
    /// one of the words is not known.
    std::optional<std::string> person(std::string_view english) const;
    std::string fill(std::string_view translation, const Pattern& pattern,
                     const std::vector<std::string_view>& values, std::string_view grammar) const;

    std::map<std::string, std::string, std::less<>> texts_;
    std::map<std::string, Forms, std::less<>> names_;
    std::map<std::string, std::string, std::less<>> words_;    // that names of people consist of
    std::map<std::string, std::string, std::less<>> answers_;  // in lower case
    std::vector<Pattern> patterns_;                            // the longest ones first
};

}  // namespace ors::l10n
