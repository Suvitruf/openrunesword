// Looks for a text in a whole tome: in names, descriptions, scripts and names of files. The
// original knew only names and files, and only in the tree that was open. Am_mdi.Frm:1366
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "creator/document.h"
#include "creator/objects.h"

namespace ors::creator {

/// What an object says about itself, and the key of the phrase over that field.
struct ObjectText {
    std::string_view key{};
    std::string_view text{};
};
/// The name, if there is one, comes first. Scripts and files are not here.
std::vector<ObjectText> texts_of(const Object& object);

struct Query {
    enum class Where { Everywhere, Names, Texts, Scripts, Files };

    std::string text{};
    Where where = Where::Everywhere;
    std::optional<Kind> kind{};  // only such objects
    bool matches_case = false;
    bool whole_words = false;

    friend bool operator==(const Query&, const Query&) = default;
};

struct Found {
    Path place{};
    std::string_view key{};  // of the phrase over the field
    int line = -1;           // of a script, from 0
    std::string text{};      // in one line, only what is around the place if there is much of it
    std::size_t from = 0;    // where it is there
    std::size_t to = 0;
};

/// In the order of the trees, each field and each line of a script once. The area is the one that
/// the author looks at, see scope_of(). Nothing is found if there is nothing to look for.
std::vector<Found> search(const Document& document, int area_shown, const Query& query);

}  // namespace ors::creator
