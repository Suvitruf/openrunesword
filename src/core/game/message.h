// What the rules tell the player. They never make phrases, the screen chooses the words.
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace ors::core {

struct Message {
    enum class Kind {
        Phrase,  // `text` is a key of the string table
        Tome,    // `text` is an English text from the files, with places like [CreatureNow.Name]
    };
    struct Value {
        std::string name;  // of the place in the text
        /// A number, or an English text: the name of a creature or an item, a text of a script. Or
        /// a list like "2 Rats, 1 Orc and 1 Troll", one message is enough too.
        std::variant<std::int64_t, std::string, std::vector<Message>> value;
    };

    Kind kind = Kind::Tome;
    std::string text;
    std::vector<Value> values;

    static Message phrase(std::string key, std::vector<Value> values = {}) {
        return {Kind::Phrase, std::move(key), std::move(values)};
    }
    static Message from_tome(std::string text, std::vector<Value> values = {}) {
        return {Kind::Tome, std::move(text), std::move(values)};
    }

    bool empty() const { return text.empty(); }
    /// The English text of a message from a tome, for tests and journals.
    std::string english() const;
};

bool operator==(const Message& a, const Message& b);
bool operator==(const Message::Value& a, const Message::Value& b);

/// Replaces places like [CreatureNow.Name] by their values, "\n" by the end of a line and removes
/// other backslashes. value_of gets what stands in the brackets. A place without a value stays.
/// 2004:Events.bas:1023
std::string fill_in(std::string text,
                    const std::function<std::optional<std::string>(std::string_view)>& value_of);

}  // namespace ors::core
