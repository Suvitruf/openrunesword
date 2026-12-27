#include "l10n/language.h"

#include <cstddef>
#include <string>
#include <string_view>

namespace ors::l10n {
namespace {

constexpr std::array english_forms{PluralForm::One, PluralForm::Other};
constexpr std::array russian_forms{PluralForm::One, PluralForm::Few, PluralForm::Many};

// Locale names are ASCII. std::tolower would depend on the system locale.
char to_lower(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; }

}  // namespace

std::string_view language_code(Language language) {
    return language == Language::Russian ? "ru" : "en";
}

std::optional<Language> find_language(std::string_view locale) {
    const auto name = locale.substr(0, locale.find_first_of("-_."));
    for (const Language language : all_languages) {
        const auto code = language_code(language);
        if (name.size() == code.size() && to_lower(name[0]) == code[0] &&
            to_lower(name[1]) == code[1]) {
            return language;
        }
    }
    return std::nullopt;
}

std::string_view plural_form_name(PluralForm form) {
    switch (form) {
        case PluralForm::One: return "one";
        case PluralForm::Few: return "few";
        case PluralForm::Many: return "many";
        case PluralForm::Other: return "other";
    }
    return "other";
}

std::span<const PluralForm> plural_forms(Language language) {
    if (language == Language::Russian) {
        return russian_forms;
    }
    return english_forms;
}

PluralForm plural_form(Language language, std::int64_t number) {
    // The sign does not matter. Negating as unsigned is safe even for the smallest number.
    const auto unsigned_number = static_cast<std::uint64_t>(number);
    const std::uint64_t n = number < 0 ? 0 - unsigned_number : unsigned_number;

    if (language == Language::English) {
        return n == 1 ? PluralForm::One : PluralForm::Other;
    }
    const auto last = n % 10;
    const auto last_two = n % 100;
    if (last == 1 && last_two != 11) {
        return PluralForm::One;
    }
    if (last >= 2 && last <= 4 && (last_two < 12 || last_two > 14)) {
        return PluralForm::Few;
    }
    return PluralForm::Many;
}

std::string group_digits(Language language, std::int64_t number) {
    std::string text = std::to_string(number);
    const std::size_t sign = number < 0 ? 1 : 0;
    constexpr std::size_t group = 3;
    const bool russian = language == Language::Russian;
    if (russian && text.size() - sign <= group + 1) {
        return text;
    }
    const std::string_view separator = russian ? "\u00A0" : ",";  // a line does not break there
    for (std::size_t place = text.size(); place > sign + group;) {
        place -= group;
        text.insert(place, separator);
    }
    return text;
}

}  // namespace ors::l10n
