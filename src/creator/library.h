// Objects for all tomes, each one in a file of its own: the folder Library of the game, the one of
// 2.6.x and that of the author.
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "core/player_files.h"
#include "creator/objects.h"

namespace ors::creator {

struct LibraryFile {
    enum class Shelf { Own, Game, Community };

    Shelf shelf{};
    std::string folder{};  // on the shelf: "Basic Set/Creatures", may be empty
    std::string name{};    // "Hatchet Bird.rsc"
    Kind kind{};

    /// "Hatchet Bird"
    std::string_view title() const;
    /// Among the files of the game: "Community/Library/Items/Keys".
    std::string place() const;
    std::string path() const { return place() + "/" + name; }

    friend bool operator==(const LibraryFile&, const LibraryFile&) = default;
};

/// ".rsc" for a creature. Empty if the library does not have such objects: a tile, for example,
/// makes no sense without its map. Am_mdi.Frm:1847
std::string_view extension_of(Kind kind);

/// Where the files of the author are among those of the game.
inline constexpr std::string_view own_library = "Own/Library";

/// Files of the author get names of their own: the game may have an object with the same one.
void add_own_library(core::GameFiles& files, const core::PlayerFiles& own);

/// By shelves, folders and names. Whole tomes are there too.
std::vector<LibraryFile> list_library(const core::GameFiles& files);

/// Nothing if the file is damaged. An area gets its name from the file, and a tome comes without
/// its areas.
Object read_library(const core::GameFiles& files, const LibraryFile& file);

/// Where a file of the author is in the folder of the player: "Library/Wolves/Grey.rsc".
std::string own_path(const LibraryFile& file);
/// Puts a copy of the object there, a former file with this name is replaced.
bool write_library(core::PlayerFiles& own, const LibraryFile& file, const Object& object);

/// Folders in the words of an author, without signs that some system does not allow:
/// "Wolves\\Grey" -> "Wolves/Grey".
std::string folder_name_for(std::string_view text);

}  // namespace ors::creator
