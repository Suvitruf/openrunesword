// Objects from other authors: single files, or an archive with a whole library. They go into the
// library of this author.
#pragma once

#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "core/archive.h"
#include "creator/library.h"

namespace ors::creator {

struct Parcel {
    /// In the order of the library. They can be read, and the shelf is that of the author.
    std::vector<LibraryFile> objects{};
    /// The files of the objects with the pictures, sounds and films that they need, as they will be
    /// in the folder of the player: "Library/RSII Library/Items/Gems/Ruby.rsi". Texts too.
    std::map<std::string, std::string> files{};
    /// Short names of objects that nobody can read.
    std::vector<std::string> damaged{};
    /// Names of files that no object needs.
    std::vector<std::string> others{};
    /// Names of files that the objects need and that have not come along.
    std::set<std::string> missing{};
};

/// "Ruby.rsi" can be an object for the library, and "Ruby.bmp" cannot. A tome is not an object: it
/// is worth nothing without its areas.
bool is_library_object(std::string_view name);

/// Folders stay as they are, but what is above a folder "Library" falls away. Files without folders
/// come into this one: it is the name of an archive, or it is empty for single files.
Parcel parcel_of(const std::vector<core::ArchivedFile>& files, std::string_view folder);

}  // namespace ors::creator
