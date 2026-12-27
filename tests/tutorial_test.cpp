// The tutorial that came with RuneSword II: the robot makes its little tome step by step. The
// authors have left the tome after every step in a folder of its own, so each step can be compared
// with theirs. In the end the game plays the new tome.
// The text is Tome Tutorial.PDF, see original/README.md.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <filesystem>
#include <format>
#include <map>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

#include "blind_player.h"
#include "core/files.h"
#include "core/game/tomes.h"
#include "core/model/file_format.h"
#include "core/model/model.h"
#include "creator/brush.h"
#include "data_files.h"
#include "leader.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using core::Point;

namespace {

std::filesystem::path folder_of(int step) {
    return tutorial_data() / std::format("Simple Tome - {}", step);
}

struct Result {
    core::Tome tome;
    core::Plot plot;

    core::Map& map(const std::string& name) {
        const auto found =
            std::ranges::find(plot.maps, name, [](const auto& m) { return m->name; });
        REQUIRE(found != plot.maps.end());
        return **found;
    }
};

Result read_result(const std::string& tome, const std::string& area) {
    const auto read_tome = core::from_bytes<core::Tome>(tome).object;
    const auto read_plot = core::from_bytes<core::Plot>(area).object;
    REQUIRE(read_tome);
    REQUIRE(read_plot);
    return {*read_tome, *read_plot};
}

/// What the lesson does not tell because it does not matter.
void forget_trifles(Result& result) {
    result.tome.full_path.clear();
    for (const auto& map : result.plot.maps) {
        map->left = map->top = 0;  // what the author was looking at
        for (const auto& tile : map->tiles) {
            tile->key = tile->keys();  // without the side to which it was turned the last time
        }
        for (const auto& encounter : map->encounters) {
            for (const auto& creature : encounter->creatures) {
                creature->tile_spot = 0;
                creature->set_picture(creature->picture());
            }
            for (const auto& item : encounter->items) {
                item->tile_spot = 0;
            }
        }
    }
}

/// The tome of the authors after this step, with what they have forgotten.
Result theirs(int step) {
    const std::filesystem::path folder = folder_of(step);
    Result result =
        read_result(read_file(folder / "Simple.tom"), read_file(folder / "Simple1.rsa"));
    forget_trifles(result);
    if (step >= 7) {
        core::Encounter& tomb = *result.map("Dungeon").encounters[2];
        tomb.creatures[0]->level = 3;  // the lesson says so
        tomb.creatures[0]->experience = 300;
        tomb.items[0]->wear_types = 1;  // they had another library
    }
    return result;
}

/// Lines of at most six cells. The author sees both ends, so the map does not have to move.
std::string strokes(Cells cells) {
    std::ranges::sort(cells, {}, [](Point cell) { return std::pair(cell.y, cell.x); });
    std::string script;
    for (std::size_t begin = 0; begin < cells.size();) {
        std::size_t end = begin + 1;
        while (end < cells.size() && end - begin < 6 && cells[end].y == cells[begin].y &&
               cells[end].x == cells[end - 1].x + 1) {
            ++end;
        }
        const Point from = cells[begin];
        const Point to = cells[end - 1];
        script += from == to ? std::format("click \"map {},{}\"\n", from.x, from.y)
                             : std::format(
                                   "point \"map {2},{3}\"\n"
                                   "drag \"map {0},{1}\" \"map {2},{3}\"\n",
                                   from.x, from.y, to.x, to.y);
        begin = end;
    }
    return script;
}

class Lesson : public RunningEditor {
public:
    /// Saves the tome and reads what is in its files then.
    Result save() {
        play("key ctrl+s\nwait 3");
        const auto tome = player_files().read("Tomes/Simple/Simple.tom");
        const auto area = player_files().read("Tomes/Simple/Simple1.rsa");
        REQUIRE(tome);
        REQUIRE(area);
        Result result = read_result(*tome, *area);
        forget_trifles(result);
        return result;
    }
    void compare(int step) { compare(step, save(), theirs(step)); }
    void compare(int step, const Result& mine, const Result& wanted) {
        CAPTURE(step);
        CHECK(is_same(mine.tome, wanted.tome));
        REQUIRE(mine.plot.maps.size() == wanted.plot.maps.size());
        for (std::size_t i = 0; i < mine.plot.maps.size(); ++i) {
            const core::Map& map = *mine.plot.maps[i];
            const core::Map& other = *wanted.plot.maps[i];
            CAPTURE(map.name);
            CHECK(map.name == other.name);
            CHECK(map.index == other.index);
            REQUIRE(map.encounters.size() == other.encounters.size());
            for (std::size_t j = 0; j < map.encounters.size(); ++j) {
                CAPTURE(map.encounters[j]->name);
                CHECK(is_same(*map.encounters[j], *other.encounters[j]));
            }
            CHECK(is_same(map, other));
        }
        CHECK(is_same(mine.plot, wanted.plot));
    }

    /// Out of a list that opens.
    void choose(const std::string& field, const std::string& choice) {
        play(std::format("click {}\nwait 2\nclick \"choice {}\"", field, choice));
    }
    void open(const std::string& line) { play(std::format("double \"line {}\"\nwait 6", line)); }
    void unfold(const std::string& line) {
        play(std::format("click \"line {}\"\nkey RightArrow", line));
    }
    void fold(const std::string& line) {
        play(std::format("click \"line {}\"\nkey LeftArrow", line));
    }
    /// Takes it out of the library so many times. It goes into the chosen object.
    void insert(const std::string& name, int count = 1) {
        play(std::format("click \"library filter\"\nkey ctrl+a\ntype {}", name));
        for (int i = 0; i < count; ++i) {
            play(std::format("double \"library {}\"\nwait 2", name));
        }
    }

    /// Draws what the authors have drawn up to this step.
    void paint(int step) {
        const Result wanted = theirs(step);
        const core::Map& goal = *wanted.plot.maps[0];
        const core::Map& map = *tome().areas[0]->plot->maps[0];
        std::string script = "click tool.brush\nclick \"width 1\"\n";
        constexpr std::array names{"bottom", "middle", "top"};
        for (const Layer layer : all_layers) {
            std::map<std::pair<int, bool>, Cells> pieces;
            for (int y = 0; y <= goal.last_y(); ++y) {
                for (int x = 0; x <= goal.last_x(); ++x) {
                    const Piece piece = piece_at(goal.at(x, y), layer);
                    if (piece != piece_at(map.at(x, y), layer)) {
                        pieces[{piece.tile, piece.flipped}].push_back({x, y});
                    }
                }
            }
            if (!pieces.empty()) {
                script += std::format("click layer.{}\n", names[static_cast<std::size_t>(layer)]);
            }
            for (const auto& [piece, cells] : pieces) {
                const auto [tile, is_turned] = piece;
                script += std::format("click \"tile {}\"\n", tile);
                bool& turned =
                    turned_.try_emplace(tile, core::has_bit(map.tiles.find(tile)->key, 1))
                        .first->second;
                if (std::exchange(turned, is_turned) != is_turned) {
                    script += "key F\n";
                }
                script += strokes(cells);
            }
        }
        play(script);
    }

private:
    template <class T>
    static bool is_same(const T& one, const T& other) {
        return core::to_bytes(one) == core::to_bytes(other);
    }

    std::map<int, bool> turned_;  // tiles as the author has left them
};

/// The game plays the tome: the party buys potions, clears the dungeon and leaves.
void go_through(const core::GameFiles& files, const std::string& folder) {
    BlindPlayer player(files, folder);
    Leader leader(player);
    INFO(leader.story());
    leader.learn({{"Sword"}, {"Axe"}, {"Healing Hands", 3}, {"Battle Armor", 2}});
    leader.heal_with({"Healing Potion"});
    leader.collect({"Gold Piece"});
    CHECK(leader.game().map->name == "Village surroundings");
    leader.play([&] {
        leader.leave_through("Outpost");
        leader.travel("The Trader");
        leader.buy("Trader", "Do you have any additional supplies?", {"Healing Potion"});
        leader.leave_through("Outside");
    });
    CHECK(leader.owner_of("Healing Potion"));
    const auto count_money = [&] {
        const auto& party = leader.game().tome.creatures;
        return std::accumulate(party.begin(), party.end(), 0,
                               [](int sum, const auto& member) { return sum + member->money(); });
    };
    const int money = count_money();
    leader.play([&] {
        leader.leave_through("Dungeon");
        leader.travel("Encounter1");
    });
    leader.play([&] { leader.travel("Encounter2"); });
    leader.play([&] { leader.travel("Encounter3"); });
    CHECK(count_money() == money + 100);
    leader.play([&] { leader.leave_through("Dungeon"); });
    CHECK(leader.game().map->name == "Village surroundings");
    leader.play([&] { leader.leave_through("Main"); });
    CHECK(player.state() == core::Game::State::LeftTome);
}

}  // namespace

TEST_CASE("The tutorial of RuneSword II can be done with the editor") {
    if (!has_tutorial_data()) {
        return;
    }
    Lesson lesson;

    // A map of another tome becomes the dungeon of a new one.
    lesson.play(
        "key ctrl+o\nwait 3\ndouble \"tome The Land Beyond\"\nwait 6\n"
        "right \"line Underground1\"\nclick command.save_to_library\nwait 2\n"
        "set keep.name Dungeon\nwait 3\nkey ctrl+n\nwait 5\n"
        "right \"line Regular Dungeon I\"\nclick command.insert_from_library\nwait 4");
    lesson.insert("Dungeon");
    lesson.play("click \"line Regular Dungeon I\"\nkey ctrl+x");
    lesson.open("Underground1");
    lesson.play(
        "set field.name Dungeon\nclick field.comments\nkey ctrl+a\nkey Delete\n"
        "set map.width 32\nset map.height 11");
    lesson.open("Untitled");
    lesson.play("set field.name Simple\nkey ctrl+shift+s\nwait 3\nset save_as.name Simple\nwait 4");
    lesson.shot("lesson_new_tome");

    // Nothing of the old map stays but its tiles.
    lesson.unfold("Dungeon");
    lesson.unfold("Entry Points");
    lesson.play("click \"line Back up to first floor (20,6)\"\nkey Delete\nkey Delete\nkey Delete");
    lesson.unfold("Encounters");
    lesson.play("click \"line Descrip of Caverns\"");
    for (int i = 0; i < 16; ++i) {
        lesson.play("key Delete");
    }
    lesson.open("Graphic");
    lesson.play(
        "click \"zoom out\"\nclick \"zoom out\"\nclick tool.eraser\n"
        "hold ctrl\nclick \"map 16,5\"\nrelease ctrl");
    lesson.compare(1);

    // The floor of three rooms, the corridors between them, the walls, and what stands there.
    lesson.paint(2);
    lesson.compare(2);
    lesson.paint(3);
    lesson.compare(3);
    lesson.paint(4);
    lesson.unfold("Tiles");
    lesson.open("Tile50");
    lesson.choose("tile.style", "Left Door");
    lesson.compare(4);

    // The party can come in and go out, so the tome could be tried already.
    lesson.play("right \"line Entry Points\"\nclick new.entry_point\nwait 5");
    lesson.play(
        "set field.name Dungeon\n"
        "set entry.description This is the entrance to the dungeon. Do you wish to exit?\n"
        "set entry.x 1\nset entry.y 8");
    lesson.choose("entry.kind", "Wilderness");
    lesson.open("Simple");
    lesson.play("set tome.comments Tutorial on building tomes");
    lesson.choose("way.map", "Dungeon");
    lesson.compare(5);

    // Those who live there come from the library.
    const auto add_encounter = [&](const std::string& name) {
        lesson.play(
            std::format("right \"line Encounters\"\nclick new.encounter\nwait 5\n"
                        "right \"line {}\"\nclick command.insert_from_library\nwait 3",
                        name));
    };
    add_encounter("Encounter1");
    lesson.insert("Skeleton Swordsman");
    lesson.insert("Skeleton Warrior");
    add_encounter("Encounter2");
    lesson.insert("Giant Scorpion");
    add_encounter("Encounter3");
    lesson.insert("Mummy");
    lesson.compare(6);

    // The mummy is weaker than others, and fears heat and energy. It has a treasure.
    lesson.open("Mummy");
    lesson.play("click page.abilities\nset creature.level 3\nset creature.points 300");
    lesson.play("click page.armor");
    lesson.choose("damage.4", "Double damage");
    lesson.choose("damage.7", "Double damage");
    lesson.shot("lesson_mummy");
    lesson.play("right \"line Encounter3\"\nclick command.insert_from_library\nwait 3");
    lesson.insert("50 Gold Pieces");
    lesson.open("Gold Piece");
    lesson.play("set item.count 100\nset item.value 100");
    lesson.compare(7);

    // Two more maps. The authors tell to take the whole tome from the folder of the next step, but
    // they can be copied too.
    for (const char* const file : {"Simple.tom", "Simple1.rsa"}) {
        REQUIRE(lesson.player_files().write(std::format("Tomes/Simple Tome - 8/{}", file),
                                            read_file(folder_of(8) / file)));
    }
    const auto open_tome = [&](const std::string& folder) {
        lesson.play(
            std::format("key ctrl+o\nwait 4\nset open.filter {}\nwait 2\n"
                        "double \"tome Simple\"\nwait 6",
                        folder));
    };
    for (const std::string& map : {"Trading Outpost", "Village surroundings"}) {
        open_tome("Tome - 8");
        lesson.play(std::format("click \"line {}\"\nkey ctrl+c", map));
        open_tome("Simple/");
        lesson.play("click \"line Dungeon\"\nkey ctrl+v\nwait 3\nkey ctrl+s\nwait 3");
    }
    lesson.compare(8);

    // Entry points are the ways from one map to another.
    const auto lead = [&](const std::string& map, const std::string& entry) {
        lesson.choose("way.area", "Area1");
        lesson.choose("way.map", map);
        lesson.choose("way.entry", entry);
    };
    const auto add_entry = [&](Point cell, const std::string& name, const std::string& text) {
        lesson.play(
            std::format("right \"map {},{}\"\nclick new.entry_point\nwait 5\n"
                        "set field.name {}\nset entry.description {}",
                        cell.x, cell.y, name, text));
    };
    lesson.fold("Dungeon");
    lesson.unfold("Village surroundings");
    lesson.open("Graphic");
    add_entry({0, 9}, "Main", "Exit to the Menu?");
    lesson.open("Graphic");
    add_entry({11, 8}, "Dungeon", "Enter the Dungeon?");
    lead("Dungeon", "Dungeon (1,8)");
    lesson.open("Graphic");
    add_entry({2, 8}, "Outpost", "Enter the Trading Outpost?");
    lead("Trading Outpost", "EntryPoint1 (7,10)");
    lesson.open("Graphic");
    lesson.shot("lesson_village");
    lesson.fold("Village surroundings");
    lesson.unfold("Dungeon");
    lesson.unfold("Entry Points");
    lesson.open("Dungeon (1,8)");
    lead("Village surroundings", "Dungeon (11,8)");
    lesson.fold("Dungeon");
    lesson.unfold("Trading Outpost");
    lesson.unfold("Entry Points");
    lesson.open("EntryPoint1 (7,10)");
    lesson.play("set field.name Outside\nset entry.description Do you want to get outside?");
    lead("Village surroundings", "Outpost (2,8)");
    lesson.open("Simple");
    lesson.choose("way.map", "Village surroundings");
    lesson.choose("way.entry", "Main (0,9)");
    lesson.compare(9);

    // The trader and his goods have come with the lesson.
    lesson.play("right \"line Encounters\"\nclick command.insert_from_library\nwait 3");
    lesson.play(std::format("click library.add\nanswer \"{}\"\nwait 5\nclick library.insert",
                            (folder_of(9) / "The Trader.rse").generic_string()));
    lesson.open("The Trader");
    const auto open_part = [&](const std::string& page, const std::string& part) {
        lesson.play(std::format("click {}\nwait 2\ndouble \"part {}\"\nwait 5", page, part));
    };
    open_part("folder.creature", "The Trader");
    lesson.play("set creature.name Trader");
    open_part("folder.conversation", "Introduction");
    open_part("folder.topic", "Do you have any additional supplies?");
    open_part("folder.trigger", "Pre-Topic Replenish stocks");
    open_part("folder.trigger", "<None> Stocks");
    lesson.play(std::format("click library.add\nanswer \"{}\"\nwait 8",
                            (folder_of(9) / "RSII Library.zip").generic_string()));
    lesson.insert("Helm", 2);
    lesson.insert("Leather Armor", 2);
    lesson.insert("25 Long Arrows", 3);
    lesson.insert("Long Bow", 2);
    lesson.insert("Short Sword", 2);
    lesson.play("click page.script\nwait 3\nclick \"script 5\"\nwait 2\nset text.words Trader");
    lesson.play(
        "click \"script 21\"\nkey End\n"
        "key Enter\ntype CopyItem \"Long Arrow\"#16 Into CreatureA\n"
        "key Enter\ntype CopyItem \"Long Arrow\"#17 Into CreatureA\n"
        "key Enter\ntype CopyItem \"Long Bow\" Into CreatureA\n"
        "key Enter\ntype CopyItem \"Long Bow\"#19 Into CreatureA\n"
        "key Enter\ntype CopyItem \"Short Sword\" Into CreatureA\n"
        "key Enter\ntype CopyItem \"Short Sword\"#21 Into CreatureA");
    lesson.shot("lesson_stocks");
    lesson.open("Post-Topic BuySell");
    lesson.play("click \"script 6\"\nwait 2");
    lesson.choose("\"part 1\"", "Arrow");
    lesson.play("click \"script 12\"\nwait 2");
    lesson.choose("\"part 1\"", "Long Bow");
    lesson.shot("lesson_trade");

    // Where the party meets them all.
    const auto settle = [&](const std::string& map) {
        const Result wanted = theirs(11);
        const auto found =
            std::ranges::find(wanted.plot.maps, map, [](const auto& m) { return m->name; });
        REQUIRE(found != wanted.plot.maps.end());
        lesson.open("Graphic");
        lesson.play("click \"zoom out\"\nclick \"zoom out\"\nclick layer.encounters");
        for (const auto& encounter : (*found)->encounters) {
            lesson.play(std::format("click \"encounter {}\"\nclick tool.brush\n{}", encounter->name,
                                    strokes(cells_of_encounter(**found, encounter->index))));
        }
    };
    const auto carry = [&](const std::string& name, Point cell) {
        lesson.play(std::format("drag \"line {}\" \"map {},{}\"\nwait 2", name, cell.x, cell.y));
    };
    settle("Trading Outpost");
    carry("Trader", {8, 5});
    lesson.shot("lesson_outpost");
    lesson.fold("Trading Outpost");
    lesson.unfold("Dungeon");
    settle("Dungeon");
    lesson.unfold("Encounter1");
    carry("Skeleton Swordsman", {10, 5});
    carry("Skeleton Warrior", {10, 5});
    lesson.unfold("Encounter3");
    carry("Mummy", {27, 6});
    carry("Gold Piece", {27, 6});
    lesson.shot("lesson_dungeon");

    // The authors have forgotten the scorpion: it stands nowhere, and nobody sees it before the
    // battle. They put the bow into the bag of the trader, but he sells what lies in the encounter.
    // The other goods are up to everyone who does the lesson.
    Result mine = lesson.save();
    Result wanted = theirs(11);
    const core::Map& dungeon = mine.map("Dungeon");
    CHECK(is_on_map(dungeon, *dungeon.encounters[1], *dungeon.encounters[1]->creatures[0]));
    for (Result* const result : {&mine, &wanted}) {
        core::Creature& scorpion = *result->map("Dungeon").encounters[1]->creatures[0];
        scorpion.map_x = scorpion.map_y = 0;
        const core::Creature& trader = *result->map("Trading Outpost").encounters[0]->creatures[0];
        const core::Topic& topic = *trader.conversations[0]->topics[0];
        topic.triggers[0]->statements[11].b[1] = 0;
        core::Trigger& stocks = *topic.triggers[1]->triggers[0];
        CHECK(stocks.items.size() == 21);
        stocks.items.clear();
        stocks.statements.clear();
    }
    lesson.compare(11, mine, wanted);

    core::GameFiles files = original_files();
    core::add_own_tomes(files, lesson.player_files());
    go_through(files, "Tomes/Simple");
}

TEST_CASE("The tome of the tutorial can be played") {
    if (!has_tutorial_data()) {
        return;
    }
    core::FilesInMemory own;
    for (const char* const file : {"Simple.tom", "Simple1.rsa"}) {
        own.write(std::format("Tomes/Simple/{}", file), read_file(folder_of(11) / file));
    }
    core::GameFiles files = original_files();
    core::add_own_tomes(files, own);
    go_through(files, "Tomes/Simple");
}
