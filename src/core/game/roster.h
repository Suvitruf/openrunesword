// Characters of the player. Each of them is a file in the folder Roster. Every world of 2.6.x has
// its own characters, see folder_of_world().
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "core/model/model.h"
#include "core/player_files.h"

namespace ors::core {

/// Characters are known by their names, letter case does not matter.
class Roster {
public:
    /// Reads all of them. Damaged files are skipped. The folder is that of the world.
    explicit Roster(PlayerFiles& files, std::string folder = "Roster");

    /// Sorted by name.
    std::vector<CreaturePtr> characters() const;
    /// Null if there is nobody with this name.
    CreaturePtr find(std::string_view name) const;

    /// Writes a copy of the character instead of the old one with the same name. False if it
    /// cannot be written.
    bool save(const Creature& character);
    bool remove(std::string_view name);

private:
    struct Entry {
        std::string file;
        CreaturePtr character;
    };
    std::vector<Entry>::const_iterator entry(std::string_view name) const;
    std::string new_file(std::string_view name) const;
    std::string path_of(std::string_view file) const;

    PlayerFiles& files_;
    std::string folder_;
    std::vector<Entry> entries_;
};

/// The party goes into the tome, or goes on there. Until it comes back, the roster keeps its
/// members as they were, and nobody else can take them. 2004:Dt_Main.frm:11765
void send_out(Roster& roster, Tome& tome);

/// The party leaves the tome with everything that it has got, and so do those who have joined it.
/// False if somebody could not be saved. 2004:Dt_Main.frm:11832
bool bring_back(Roster& roster, Tome& tome);

/// Whatever happens to the character in the tome, the one from the roster is free again.
/// From 2.6.4, Dt_Main.frm:6645
bool release(Roster& roster, std::string_view name);

}  // namespace ors::core
