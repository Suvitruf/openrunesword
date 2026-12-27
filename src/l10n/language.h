// Languages the game can show, and how they count.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace ors::l10n {

enum class Language { English, Russian };

inline constexpr std::array all_languages{Language::English, Language::Russian};

/// "en" or "ru". Table files have the same names: assets/l10n/en.json.
std::string_view language_code(Language language);

/// Understands "ru", "ru-RU" and "ru_RU.UTF-8" in any letter case.
std::optional<Language> find_language(std::string_view locale);

/// Plural categories, named as in Unicode CLDR.
enum class PluralForm { One, Few, Many, Other };

std::string_view plural_form_name(PluralForm form);

/// The forms every phrase with a number needs in this language.
std::span<const PluralForm> plural_forms(Language language);

/// Russian: 1 ход, 2 хода, 5 ходов, 11 ходов, 21 ход.
PluralForm plural_form(Language language, std::int64_t number);

/// Splits a long number into groups: 12,345 in English and 12 345 in Russian, where a number of
/// four digits stays whole.
std::string group_digits(Language language, std::int64_t number);

}  // namespace ors::l10n
