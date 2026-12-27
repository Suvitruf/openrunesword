// Files that objects of a tome name: pictures, sounds, music and films.
#pragma once

#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "creator/objects.h"

namespace ors::creator {

/// A file in the words of a tome, core::find_asset() knows where it is.
struct Need {
    core::Asset kind{};
    std::string name;

    friend auto operator<=>(const Need&, const Need&) = default;
};

/// How a file with this ending must be called so that it is what the tome needs: "chest.mpg" for
/// "chest.avi", "growl.wav" for "growl". Empty if the tome does not find files with this ending.
std::string name_for(const Need& need, std::string_view ending);

/// Where an object names a file: in a field, known by the key of its phrase, or in a line of a
/// script, they count from 0.
struct FileUse {
    Need need{};
    std::string_view key{};
    int line = -1;
};
/// Only what the object names itself, its parts are not asked. Am_mdi.Frm:4620
std::vector<FileUse> files_of(const Object& object);

/// What the object and everything inside of it needs.
std::set<Need> needs_of(const Object& object);

/// The objects come from one folder to another: the files that can be found from there and not from
/// here. Short names, and the full names of the files.
std::map<std::string, std::string> files_to_take(const core::GameFiles& files,
                                                 const std::set<Need>& needs, std::string_view from,
                                                 std::string_view to);

}  // namespace ors::creator
