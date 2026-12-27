// A world: settings, kingdoms and templates of new characters. The release of 2004 has one,
// Eternia, in Roster/rune.ini and Roster/rune.tom. In 2.6.x every world has a folder, for example
// Community/Roster/Colony Prime with Colony Prime.ini, .txt and .tom.
#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "core/model/model.h"
#include "core/ruleset.h"

namespace ors::core {

struct Kingdom {
    /// A picture of a new character with the place of the face on it.
    struct Picture {
        std::string file;
        int face_left = 0;
        int face_top = 0;
        std::optional<bool> male{};  // nothing: for men and women, like all pictures of 2004
    };

    std::string name;
    int left = 0;  // the place on the map of the world
    int top = 0;
    int width = 0;
    int height = 0;
    CreaturePtr character;  // the template of a new character
    std::vector<Picture> pictures;
    int name_set = 0;

    std::vector<Picture> pictures_for(bool male) const;
};

/// Names of people from one part of a world of 2.6.x: "Baron Tarrid", "Tarrid the Wise".
struct NameSet {
    std::vector<std::string> titles;
    std::vector<std::string> names;
    std::vector<std::string> nicknames;
};

struct World {
    std::string folder;  // "Roster", "Community/Roster/Eternia": see folder_of_world()
    std::string name;
    std::string picture;  // the full name of the map
    std::vector<Kingdom> kingdoms;
    std::map<int, NameSet> name_sets;  // empty in the release of 2004, its names are in the code
    Ruleset rules;
};

/// Reads all worlds of the folder Roster, in the order of the names of their files, and after them
/// those of 2.6.x. A world without a readable tome with templates is skipped.
std::vector<World> load_worlds(const GameFiles& files);

/// The world of the tome. Null if it is not there.
const World* find_world(const std::vector<World>& worlds, std::string_view tome_folder);

/// The rules that the tome relies on.
Ruleset rules_for(const std::vector<World>& worlds, std::string_view tome_folder);

}  // namespace ors::core
