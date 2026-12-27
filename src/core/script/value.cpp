#include "core/script/value.h"

#include <algorithm>
#include <cmath>
#include <compare>
#include <cstdint>
#include <format>
#include <string_view>

#include "core/text.h"

namespace ors::core::script {
namespace {

bool take(std::string_view& text, char wanted) {
    const bool found = text.starts_with(wanted);
    text.remove_prefix(found ? 1 : 0);
    return found;
}

/// Adds the digits at the beginning of the text to the number and tells how many there were.
int take_digits(std::string_view& text, double& number) {
    int count = 0;
    for (; !text.empty() && text.front() >= '0' && text.front() <= '9'; ++count) {
        number = number * 10 + (text.front() - '0');
        text.remove_prefix(1);
    }
    return count;
}

/// Reads what the player types and what scripts keep in texts: "12", " -3 ", "2.5", "1e3".
/// The library of Android has no std::from_chars for such numbers.
std::optional<double> read_number(std::string_view text) {
    text = trim(text);
    const bool is_negative = take(text, '-');
    if (!is_negative) {
        take(text, '+');
    }
    double number = 0;
    int digits = take_digits(text, number);
    int decimals = 0;
    if (take(text, '.')) {
        decimals = take_digits(text, number);
        digits += decimals;
    }
    double exponent = 0;
    if (digits > 0 && (take(text, 'e') || take(text, 'E'))) {
        const bool is_small = take(text, '-');
        if (!is_small) {
            take(text, '+');
        }
        digits = take_digits(text, exponent);
        exponent = is_small ? -exponent : exponent;
    }
    constexpr double beyond_all_numbers = 700;
    const auto power =
        static_cast<int>(std::clamp(exponent - decimals, -beyond_all_numbers, beyond_all_numbers));
    double factor = 1;  // exact up to the power of 22, so ordinary numbers are read without errors
    for (int i = 0; i < std::abs(power); ++i) {
        factor *= 10;
    }
    number = power < 0 ? number / factor : number * factor;
    if (digits == 0 || !text.empty() || !std::isfinite(number)) {
        return std::nullopt;
    }
    return is_negative ? -number : number;
}

/// How VB6 compares two Variants: numbers with numbers, texts with texts, and any number is less
/// than any text, even less than "0".
std::partial_ordering compare(const Value& a, const Value& b) {
    if (a.is_text() && b.is_text()) {
        return a.text() <=> b.text();
    }
    if (a.is_text() || b.is_text()) {
        if (a.is_empty() || b.is_empty()) {
            return a.text() <=> b.text();
        }
        return a.is_text() ? std::partial_ordering::greater : std::partial_ordering::less;
    }
    return *a.number() <=> *b.number();
}

/// "=" between two values that are not both numbers. In 2.6.4 it also finds one of several texts
/// with bars between them, but then letter case matters.
bool are_same(const std::string& a, const std::string& b, const Ruleset& rules) {
    if (equal_ignoring_case(a, b)) {
        return true;
    }
    if (!rules.equals_any_part || a.empty()) {
        return false;
    }
    for (std::string_view rest = a;;) {
        const auto bar = rest.find('|');
        if (rest.substr(0, bar) == b) {
            return true;
        }
        if (bar == std::string_view::npos) {
            return false;
        }
        rest.remove_prefix(bar + 1);
    }
}

/// Whole numbers for the bitwise operations.
std::int64_t to_whole(double number) { return std::llrint(number); }

}  // namespace

std::optional<double> Value::number() const {
    if (const double* number = std::get_if<double>(&value_)) {
        return *number;
    }
    if (const std::string* text = std::get_if<std::string>(&value_)) {
        return read_number(*text);
    }
    return 0;
}

std::string Value::text() const {
    if (const double* number = std::get_if<double>(&value_)) {
        return std::format("{:.15g}", *number == 0 ? 0 : *number);  // without "-0"
    }
    const std::string* text = std::get_if<std::string>(&value_);
    return text ? *text : std::string();
}

std::optional<Value> calculate(Operation operation, const Value& a, const Value& b,
                               const Ruleset& rules) {
    const auto x = a.number();
    const auto y = b.number();
    const bool numeric = x && y;
    switch (operation) {
        case Operation::Equal:
            if (!numeric) {
                return are_same(a.text(), b.text(), rules);
            }
            return rules.negative_is_true && *x * *y == -1 && *x == -*y ? -1 : compare(a, b) == 0;
        case Operation::Add:
            if (!numeric) {
                return a.text() + " " + b.text();
            }
            if (a.is_text() && b.is_text()) {
                return a.text() + b.text();
            }
            return *x + *y;
        case Operation::Greater: return compare(a, b) > 0;
        case Operation::Less: return compare(a, b) < 0;
        case Operation::GreaterOrEqual: return compare(a, b) >= 0;
        case Operation::LessOrEqual: return compare(a, b) <= 0;
        case Operation::NotEqual: return compare(a, b) != 0;
        case Operation::Like: {
            const std::string first = a.text();
            const std::string second = b.text();
            return !first.empty() && !second.empty() &&
                   (contains_ignoring_case(first, second) || contains_ignoring_case(second, first));
        }
        case Operation::Subtract:
        case Operation::Multiply:
        case Operation::Divide:
        case Operation::Or:
        case Operation::And:
        case Operation::Xor: break;
        default: return 0;
    }
    if (!numeric) {
        return std::nullopt;
    }
    switch (operation) {
        case Operation::Subtract: return *x - *y;
        case Operation::Multiply: return *x * *y;
        case Operation::Divide: return *y == 0 ? 0 : *x / *y;
        case Operation::Or: return (to_whole(*x) | to_whole(*y)) > 0;
        case Operation::And: return (to_whole(*x) & to_whole(*y)) > 0;
        default: return (to_whole(*x) ^ to_whole(*y)) > 0;
    }
}

std::string_view name_of(Operation operation) {
    constexpr std::string_view names[]{"=",  "+",  "-",  "*",   "/",   ">",    "<",
                                       ">=", "<=", "Or", "And", "XOr", "Like", "<>"};
    const auto number = static_cast<std::size_t>(operation);
    return number < std::size(names) ? names[number] : "?";
}

}  // namespace ors::core::script
