#include "core/ini.h"

#include <charconv>

#include "core/text.h"

namespace ors::core {
namespace {

std::string_view strip(std::string_view text) {
    const auto first = text.find_first_not_of(" \t\r");
    if (first == std::string_view::npos) {
        return {};
    }
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

std::string key_of(std::string_view section, std::string_view key) {
    return to_lower(section) + '\n' + to_lower(key);
}

}  // namespace

Ini::Ini(std::string_view text) {
    std::string section;
    while (!text.empty()) {
        const auto end = text.find('\n');
        const std::string_view line = strip(text.substr(0, end));
        text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
        if (line.starts_with(';')) {
            continue;
        }
        if (line.starts_with('[')) {
            section = std::string(strip(line.substr(1, line.find(']') - 1)));
        } else if (const auto equals = line.find('='); equals != std::string_view::npos) {
            // The first of two equal keys wins, as in Windows.
            values_.emplace(key_of(section, strip(line.substr(0, equals))),
                            strip(line.substr(equals + 1)));
        }
    }
}

std::string Ini::get(std::string_view section, std::string_view key,
                     std::string_view if_missing) const {
    const auto found = values_.find(key_of(section, key));
    return found == values_.end() ? std::string(if_missing) : found->second;
}

int Ini::get_int(std::string_view section, std::string_view key, int if_missing) const {
    const auto found = values_.find(key_of(section, key));
    return found == values_.end() ? if_missing : leading_number(found->second);
}

int leading_number(std::string_view text) {
    text = strip(text);
    if (text.starts_with('+')) {
        text.remove_prefix(1);
    }
    int number = 0;
    std::from_chars(text.data(), text.data() + text.size(), number);
    return number;
}

}  // namespace ors::core
