// Values of scripts and what can be done with two of them.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <variant>

#include "core/ruleset.h"

namespace ors::core::script {

/// Nothing, a number or a text, like Variant of VB6. A text that looks like a number still is a
/// text: it is less than no number, and two of them are joined instead of being added.
class Value {
public:
    Value() = default;
    Value(int number) : value_(static_cast<double>(number)) {}
    Value(double number) : value_(number) {}
    Value(std::string text) : value_(std::move(text)) {}
    Value(const char* text) : value_(std::string(text)) {}

    bool is_empty() const { return std::holds_alternative<std::monostate>(value_); }
    bool is_text() const { return std::holds_alternative<std::string>(value_); }

    /// IsNumeric: a number, nothing, or a text that can be read as a number.
    bool is_numeric() const { return number().has_value(); }
    /// The number, also from a text. Nothing is zero.
    std::optional<double> number() const;
    /// Format: 2.5 is "2.5", nothing is an empty text.
    std::string text() const;

private:
    std::variant<std::monostate, double, std::string> value_;
};

/// Operations of the statements If, While and Put.
enum class Operation {
    Equal,
    Add,
    Subtract,
    Multiply,
    Divide,
    Greater,
    Less,
    GreaterOrEqual,
    LessOrEqual,
    Or,
    And,
    Xor,
    Like,
    NotEqual,
};

/// Comparisons give 1 or 0, an unknown operation gives 0. No result means that the types do not
/// fit, "abc" - 1: such a script stopped the original game. 2004:Events.bas:1075
std::optional<Value> calculate(Operation operation, const Value& a, const Value& b,
                               const Ruleset& rules = {});

/// "=", "Like". 2004:Bd.bas:437
std::string_view name_of(Operation operation);

}  // namespace ors::core::script
