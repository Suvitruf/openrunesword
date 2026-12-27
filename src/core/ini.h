// Text files with sections, like GetPrivateProfileString of Windows reads them.
#pragma once

#include <map>
#include <string>
#include <string_view>

namespace ors::core {

class Ini {
public:
    Ini() = default;
    explicit Ini(std::string_view text);

    /// Letter case of sections and keys does not matter.
    std::string get(std::string_view section, std::string_view key,
                    std::string_view if_missing = {}) const;
    int get_int(std::string_view section, std::string_view key, int if_missing) const;

private:
    std::map<std::string, std::string> values_;  // "section\nkey" in lower case
};

/// The number at the beginning of a string like Val of VB6: "12 x" -> 12, "x" -> 0.
int leading_number(std::string_view text);

}  // namespace ors::core
