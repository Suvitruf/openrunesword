// A made-up world in the folders of 2.6.x. The files of the real one belong to other people, so
// the tests with them run only where somebody has put them, see community_data().
#pragma once

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/model/file_format.h"
#include "core/model/model.h"

namespace ors::tests {

/// Names of files and what is in them.
using Contents = std::map<std::string, std::string>;

inline core::GameFiles files_of(const Contents& contents) {
    std::vector<std::string> names;
    for (const auto& [name, bytes] : contents) {
        names.push_back(name);
    }
    return {names,
            [contents](const std::string& name) { return std::optional(contents.at(name)); }};
}

/// A picture of one colour with 24 bits for a point.
inline std::string bmp(int width, int height, std::string_view blue_green_red) {
    const auto number = [](int value, int bytes) {
        std::string result;
        for (int i = 0; i < bytes; ++i) {
            result += static_cast<char>((value >> (8 * i)) & 0xFF);
        }
        return result;
    };
    const int line = (width * 3 + 3) / 4 * 4;
    std::string result = "BM" + number(54 + line * height, 4) + number(0, 4) + number(54, 4) +
                         number(40, 4) + number(width, 4) + number(height, 4) + number(1, 2) +
                         number(24, 2) + number(0, 4) + number(line * height, 4) +
                         std::string(16, '\0');
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            result += blue_green_red;
        }
        result.append(static_cast<std::size_t>(line - width * 3), '\0');
    }
    return result;
}

inline void add_skill(core::Creature& creature, const char* name, int price) {
    const core::TriggerPtr skill = creature.triggers.add();
    skill->name = name;
    skill->turns = price;
    skill->set(core::Trigger::Skill, true);
}

/// Nothing but grass.
inline core::Map small_map(const std::string& name, core::Map::Kind kind) {
    core::Map map;
    map.name = name;
    map.picture = "floor.bmp";
    map.generate = static_cast<int>(kind) * 16;
    map.resize(5, 5);
    const int floor = map.tiles.add()->index;
    for (int x = 0; x <= 5; ++x) {
        for (int y = 0; y <= 5; ++y) {
            map.at(x, y).bottom = floor;
        }
    }
    return map;
}

inline core::EntryPoint& add_exit(core::Map& map, const std::string& name, core::Point cell) {
    const auto exit = map.entry_points.add();
    exit->name = name;
    exit->map_x = cell.x;
    exit->map_y = cell.y;
    return *exit;
}

/// The files of a tome with this map, the party begins at its first exit.
inline Contents tome_with(const core::Map& map, const std::string& folder,
                          const std::string& name) {
    core::Tome tome;
    tome.name = name;
    tome.party_size = 2;
    tome.party_average_level = 1;
    tome.area_index = 1;
    tome.map_index = 1;
    tome.entry_index = 1;
    tome.areas.add()->file_name = name + "1.rsa";
    core::Plot plot;
    plot.maps.append(std::make_shared<core::Map>(map));
    return {{folder + "/" + name + ".tom", core::to_bytes(tome)},
            {folder + "/" + name + "1.rsa", core::to_bytes(plot)}};
}

/// A tome with one map of grass and a way out.
inline Contents small_tome(const std::string& folder, const std::string& name) {
    core::Map map = small_map("Shaft", core::Map::Kind::Town);
    add_exit(map, "Main", {2, 3});
    return tome_with(map, folder, name);
}

/// "Ore": miners and pilots with their own names, a tome "Lost Mine", and a tome "The Hunt", which
/// the release of 2004 has too.
inline Contents small_world() {
    core::Tome people;
    for (const char* name : {"Miner", "Pilot"}) {
        const core::CreaturePtr creature = people.creatures.add();
        creature->name = name;
        creature->strength = creature->will = creature->agility = 12;
        creature->hp = creature->hp_max = 30;
        creature->skill_points = 50;
        creature->set(core::Creature::DmControlled, false);
        add_skill(*creature, "Digging", 30);
        add_skill(*creature, "Singing", 25);
        add_skill(*creature, "Luck", 15);
    }
    const std::string root = "Community/";
    const std::string roster = root + "Roster/Ore/";
    Contents contents{
        {roster + "Ore.ini",
         "[World]\r\nName=Ore\r\nKingdoms=3\r\nPictureFile=map.bmp\r\nTome=people.tom\r\n"
         "SkillPtsPerLevel=20\r\nHPPerLevel=7\r\n"
         "[Kingdom1]\r\nName=The Pits\r\nLocation=0,0,100,100\r\nTemplate=Miner\r\n"
         "PictureFilesMale=miner.bmp|1|2,digger.bmp|3|4,nobody.bmp|5|6\r\n"
         "PictureFilesFemale=woman.bmp|7|8\r\nNameSet=1\r\n"
         "[Kingdom2]\r\nName=The Port\r\nTemplate=Pilot\r\nPictureFiles=miner.bmp|0|0\r\n"
         "NameSet=2\r\n"
         "[Kingdom3]\r\nName=Nowhere\r\nTemplate=Ghost\r\n"},
        {roster + "Ore.txt",
         "[Runes]\r\nCount=1\r\n"
         "[NameSet1]\r\nTitle=Boss,Old,Last\r\nBor,Dug,Gim,Never\r\nAKA=the Deaf,the Wide,Last\r\n"
         "[NameSet2]\r\nTitle=<none>\r\nNames=Ann,Bob,Never\r\nAKA=<none>\r\n"},
        {roster + "people.tom", core::to_bytes(people)},
        {roster + "map.bmp", bmp(200, 200, "\x20\x60\x90")},
        // Without its people a world is not finished.
        {root + "Roster/Void/Void.ini",
         "[World]\r\nName=Void\r\nKingdoms=1\r\nTome=people.tom\r\n[Kingdom1]\r\nTemplate=Miner"},
        {root + "Roster/Void/people.tom", core::to_bytes(core::Tome())},
        {root + "Data/Graphics/Creatures/miner.bmp", bmp(96, 96, "\x10\x10\xC0")},
        {root + "Data/Graphics/Creatures/digger.bmp", bmp(96, 96, "\x10\xC0\x10")},
        {root + "Data/Graphics/Creatures/woman.bmp", bmp(96, 96, "\xC0\x10\x10")},
        {root + "Data/Graphics/Tiles/floor.bmp", bmp(96, 72, "\x30\x80\x30")},
    };
    contents.merge(small_tome(root + "Tomes/Ore/Lost Mine", "Lost Mine"));
    contents.merge(small_tome(root + "Tomes/Ore/The Hunt", "The Hunt"));
    return contents;
}

/// The library of "Ore". New tomes begin in a camp, and behind its two entrances is a cave or a
/// mine with rats or bats. Graves and ghosts lie where nobody should look for them.
inline Contents small_library() {
    using Kind = core::Map::Kind;
    enum Style { Exit = 0, Up = 1, Down = 2 };
    constexpr int anywhere = -1;
    const auto flags = [](Kind kind, Style style) { return static_cast<int>(kind) * 16 + style; };

    core::Map camp = small_map("Camp", Kind::Wilderness);
    add_exit(camp, "Road", {2, 3}).flags = flags(Kind::Wilderness, Exit);
    for (const core::Point cell : {core::Point{4, 1}, core::Point{5, 4}}) {
        core::EntryPoint& hole = add_exit(camp, "Hole", cell);
        hole.flags = flags(Kind::Dungeon, Down);
        hole.area_index = anywhere;
    }
    const auto draft = [&](const std::string& name) {
        core::Map map = small_map(name, Kind::Dungeon);
        core::EntryPoint& ladder = add_exit(map, "Ladder", {0, 0});
        ladder.flags = flags(Kind::Dungeon, Up);
        ladder.area_index = anywhere;
        const auto room = map.encounters.add();
        room->set(core::Encounter::GenerateUponEntry, true);
        for (int x = 2; x <= 5; ++x) {
            map.at(x, 4).encounter = room->index;
        }
        return core::to_bytes(map);
    };
    const auto theme = [](const std::string& name) {
        core::Theme result;
        result.name = name;
        const auto creature = result.creatures.add();
        creature->name = name;
        creature->level = 1;
        creature->hp = creature->hp_max = 5;
        creature->set_picture("miner.bmp");
        return core::to_bytes(result);
    };

    const std::string library = "Community/Library/";
    Contents contents{
        {library + "Worlds/Ore/Holes/Cave.rsm", draft("Cave")},
        {library + "Maps/Mine.rsm", draft("Mine")},
        {library + "Maps/Old/Grave.rsm", draft("Grave")},
        {library + "Worlds/Void/Grave.rsm", draft("Grave")},
        {library + "Worlds/Ore/Themes/Rats.rsr", theme("Rats")},
        {library + "Themes/Bats.rsr", theme("Bats")},
        {library + "Themes/Old/Ghosts.rsr", theme("Ghosts")},
        {library + "Worlds/Void/Ghosts.rsr", theme("Ghosts")},
    };
    contents.merge(tome_with(camp, library + "Worlds/Ore/Camp", "Camp"));
    contents.merge(small_tome(library + "Triggers/Old", "Ghost Town"));
    return contents;
}

}  // namespace ors::tests
