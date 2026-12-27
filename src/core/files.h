// Files of the game: folders Data, Library, Roster and Tomes of the original.
//
// An installed 2.6.x, if the player has one, looks like one more folder beside them. It has the
// same folders inside, but tomes and characters are divided by worlds there:
//
//     Tomes/The Hunt/hunt.tom                        the release of 2004
//     Roster/rune.ini
//     Community/Tomes/Eternia/The Hunt/The Hunt.tom  2.6.x
//     Community/Roster/Eternia/Eternia.ini
//
// Files of the player are divided in the same way, so tomes and characters with equal names do
// not get in the way of each other.
#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace ors::core {

/// Read-only files. Names look like "Tomes/The Hunt/hunt.tom", letter case does not matter:
/// data of the game often have other letters than the files on disk.
///
/// This class only knows the names. How to read a file is told from outside, because a disk,
/// a browser and a package of Android do it differently.
class GameFiles {
public:
    using ReadFile = std::function<std::optional<std::string>(const std::string& name)>;

    GameFiles() = default;
    GameFiles(const std::vector<std::string>& names, ReadFile read) { add(names, std::move(read)); }

    /// More files, from another place. They hide former ones with the same names.
    void add(const std::vector<std::string>& names, ReadFile read);

    bool empty() const { return files_.empty(); }

    /// The name as it is on disk, empty if there is no such file.
    std::string find(std::string_view name) const;
    std::string find(std::string_view folder, std::string_view name) const;

    /// Nothing if there is no such file or it cannot be read.
    std::optional<std::string> read(std::string_view name) const;

    /// Names without the folder, sorted like Dir of VB6 does on Windows.
    std::vector<std::string> files_in(std::string_view folder) const;
    std::vector<std::string> folders_in(std::string_view folder) const;

private:
    struct File {
        std::string name;        // as on disk
        std::size_t reader = 0;  // knows the place where it is
    };
    struct Folder {
        std::map<std::string, std::string> files;  // lower case -> as on disk
        std::map<std::string, std::string> folders;
    };
    const Folder* folder(std::string_view name) const;

    std::map<std::string, File> files_;  // by full names in lower case
    std::map<std::string, Folder> folders_;
    std::vector<ReadFile> readers_;
};

/// Where 2.6.x is.
inline constexpr std::string_view community_folder = "Community";

/// Belongs to 2.6.x and not to the release of 2004.
bool is_community(std::string_view name);

/// The folder of this kind for the world of the tome. For "Roster" it is
/// "Roster" if the tome is "Tomes/The Hunt", and "Community/Roster/Eternia" if the tome is
/// "Community/Tomes/Eternia/The Hunt". A few tomes lie in the library, there the world is
/// one folder deeper: "Community/Library/Worlds/Eternia/Calm Village".
std::string folder_of_world(std::string_view kind, std::string_view tome_folder);

/// Kinds of files that data refer to by a short name.
enum class Asset { Creature, Item, Tiles, Wallpaper, Effect, CutScene, Sound, Music, Video };

/// Looks in the folder of the tome and in the common folders, in the order of the original. For a
/// tome of 2.6.x this is the order of 2.6.4, and the files of 2004 are the last ones. There a file
/// is also found if its name has spaces instead of "_".
/// Returns the full name, empty if there is no such file.
std::string find_asset(const GameFiles& files, Asset kind, std::string_view tome_folder,
                       std::string_view name);

/// Under which names find_asset() looks for a file, the best one comes first. The port reads
/// neither MIDI nor AVI, so a file in another format takes the place of such a file: "chest.mpg"
/// that of "chest.avi", "spring.mp3" that of "spring.mid".
std::vector<std::string> names_of_asset(Asset kind, std::string_view name);

/// How names of such files end: only these can be read. ".bmp", ".jpg".
std::span<const std::string_view> endings_of(Asset kind);
/// The file has one of these endings.
bool is_readable(Asset kind, std::string_view name);

/// Short names of files of this kind that a tome can use, for its author to choose from. First come
/// those of the tome itself. Each name leads to its file with find_asset().
std::vector<std::string> list_assets(const GameFiles& files, Asset kind,
                                     std::string_view tome_folder);

/// "Tomes/The Hunt/hunt.tom" -> "Tomes/The Hunt" and "hunt.tom".
std::string_view folder_of(std::string_view name);
std::string_view name_of(std::string_view name);

}  // namespace ors::core
