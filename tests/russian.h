// The Russian dictionaries that come with the game.
#pragma once

#include <doctest/doctest.h>

#include <filesystem>
#include <initializer_list>
#include <string>
#include <utility>

#include "data_files.h"
#include "l10n/dictionary.h"

namespace ors::tests {

/// `names` are those of the files: "common", "The Hunt". What the first of them says counts.
inline l10n::Dictionary russian(std::initializer_list<std::string> names) {
    const auto folder = std::filesystem::path(ORS_SOURCE_DIR) / "assets" / "l10n" / "ru";
    l10n::Dictionary result;
    for (const std::string& name : names) {
        std::string error;
        auto dictionary = l10n::Dictionary::parse(read_file(folder / (name + ".json")), error);
        REQUIRE_MESSAGE(dictionary, error);
        result.add(std::move(*dictionary));
    }
    return result;
}

}  // namespace ors::tests
