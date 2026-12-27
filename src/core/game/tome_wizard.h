// Makes new tomes out of the folder Library: a story begins in a village, and around it lie
// dungeons that are different every time. In 2.6.x every world has its own library.
// 2004:Dt_Main.frm:5917
#pragma once

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "core/game/tomes.h"
#include "core/vb.h"
#include "core/world.h"

namespace ors::core {

/// What the player wants. The numbers are those of the marks in the window, from 0 to 3.
struct TomeWish {
    int party = 2;  // one hero, 2-3, 4-6, 7-9
    int level = 0;  // 1-3, 4-6, 7-10, higher
    int size = 1;   // small, medium, large, huge
};

/// Tomes that a new one can begin with, sorted by name. All their maps are already in memory.
/// The author of tomes has a library of their own, that is another folder.
std::vector<TomeFile> list_stories(const GameFiles& files, const World& world,
                                   std::string_view own_library = {});

/// The marks for the party that the author of the story had in mind. 2004:Dt_Main.frm:6398
TomeWish usual_wish(const Tome& story);

/// All maps of the new tome are in its only area, in memory. Every map that has been added to the
/// story can be reached.
std::shared_ptr<Tome> make_tome(const GameFiles& files, const World& world, vb::Random& random,
                                const Tome& story, const TomeWish& wish);

// ------------------------------------------------------- For the author of a tome
// The player only makes a wish, everything else is up to the dice. An author can decide more.
// Uber Wizard.frm

/// An object of the library and its file.
template <class T>
struct FromLibrary {
    std::string file;
    std::shared_ptr<const T> object;
};

/// What the library of a world has for new tomes besides the stories.
struct Materials {
    std::vector<FromLibrary<Map>> maps;
    std::vector<FromLibrary<Theme>> themes;
};
Materials list_materials(const GameFiles& files, const World& world,
                         std::string_view own_library = {});

/// Whether the generator lays out this map.
bool is_made_up(const Map& map);
/// Whether nobody has decided yet who lives here. 2004:Random.bas:628
bool needs_theme(const Map& map);
/// A great theme or a quest: its encounters are scattered all over the tome.
bool is_story_theme(const Theme& theme);

/// The least and the largest side of a map, and how many rooms it may have. Uber Wizard.frm:480
struct Limits {
    int least;
    int most;
};
inline constexpr std::array sides_of_maps{Limits{16, 31}, Limits{32, 63}, Limits{48, 111},
                                          Limits{64, 159}};
inline constexpr std::array rooms_of_maps{Limits{5, 9}, Limits{10, 17}, Limits{16, 31},
                                          Limits{32, 47}, Limits{48, 63}};

/// How the generator makes a map and who will live there. What is not said is up to the dice.
struct MapWish {
    std::optional<int> size{};   // one of sides_of_maps
    std::optional<int> rooms{};  // one of rooms_of_maps
    std::vector<std::shared_ptr<const Theme>> themes{};
};
struct WantedMap {
    std::shared_ptr<const Map> map;
    MapWish wish{};
};

struct TomePlan {
    TomeWish wish{};
    MapWish first{};  // for the map where the party begins
    std::optional<std::vector<WantedMap>> maps{};
    std::optional<std::vector<std::shared_ptr<const Theme>>> story_themes{};
};

/// The map of a story where the party begins.
std::shared_ptr<const Map> first_map_of(const Tome& story);

/// A story that has nothing but this map. Null if the party cannot begin there: that needs an exit
/// out of the tome that is not under the ground.
std::shared_ptr<Tome> story_of(const Map& map);

struct MadeTome {
    std::shared_ptr<Tome> tome;
    /// Names of maps and themes that the author wanted. No exit was left for such a map, and the
    /// themes of a story need maps that the generator makes.
    std::vector<std::string> left_out;
};
MadeTome make_tome(const Materials& materials, const World& world, vb::Random& random,
                   const Tome& story, const TomePlan& plan);

}  // namespace ors::core
