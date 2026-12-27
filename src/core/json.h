// Values of JSON that may be missing or wrong: the file may be damaged or come from another
// version of the port. Then the old values stay.
#pragma once

#include <algorithm>
#include <array>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <nlohmann/json.hpp>
#include <string>
#include <string_view>
#include <vector>

namespace ors::core {

/// Keeps the order of the fields.
using Json = nlohmann::ordered_json;

/// Not an object if the text is damaged.
inline Json parse_json(std::string_view text) { return Json::parse(text, nullptr, false); }

/// Never fails: bytes that are not UTF-8 are replaced.
inline std::string to_text(const Json& json) {
    return json.dump(4, ' ', false, Json::error_handler_t::replace) + "\n";
}

inline void take(const Json& json, bool& value) {
    if (json.is_boolean()) {
        value = json.get<bool>();
    }
}
inline void take(const Json& json, std::int64_t& value) {
    if (json.is_number_integer()) {
        value = json.get<std::int64_t>();
    }
}
inline void take(const Json& json, int& value) {
    if (json.is_number_integer()) {
        value =
            static_cast<int>(std::clamp<std::int64_t>(json.get<std::int64_t>(), INT_MIN, INT_MAX));
    }
}
inline void take(const Json& json, std::string& value) {
    if (json.is_string()) {
        value = json.get<std::string>();
    }
}
inline void take(const Json& json, std::vector<int>& values) {
    if (json.is_array()) {
        values.assign(json.size(), 0);
        for (std::size_t i = 0; i < values.size(); ++i) {
            take(json[i], values[i]);
        }
    }
}
template <class T, std::size_t size>
void take(const Json& json, std::array<T, size>& values) {
    if (json.is_array()) {
        for (std::size_t i = 0; i < std::min(size, json.size()); ++i) {
            take(json[i], values[i]);
        }
    }
}

template <class T>
void read(const Json& json, const char* name, T& value) {
    if (const auto found = json.find(name); found != json.end()) {
        take(*found, value);
    }
}

}  // namespace ors::core
