// The window of the library: the robot looks for objects and puts them into the tome, and back.
#include <doctest/doctest.h>

#include <filesystem>
#include <format>
#include <string>
#include <vector>

#include "core/model/file_format.h"
#include "core/model/model.h"
#include "creator/library.h"
#include "data_files.h"
#include "running_editor.h"
#include "small_world.h"
#include "temp_folder.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;

namespace {

/// The Hunt, the encounter "Den Monster" is chosen. One creature is in it.
struct Collector : RunningEditor {
    explicit Collector(const std::string& community = {},
                       ors::l10n::Language language = ors::l10n::Language::English)
        : RunningEditor("The Hunt", community, language) {
        const auto& area = tome().areas[0];
        for (const auto& candidate : area->plot->maps) {
            for (const auto& encounter : candidate->encounters) {
                if (encounter->name == "Den Monster") {
                    map = {{Area, area->index}, {Map, candidate->index}};
                    den = map / Step{Encounter, encounter->index};
                }
            }
        }
        REQUIRE(den.size() == 3);
        desk().show(den);
        play("wait 3");
    }

    auto& inhabitants() { return document().find(den).as<core::Encounter>()->creatures; }
    std::vector<std::string> creatures() {
        std::vector<std::string> names;
        for (const auto& creature : inhabitants()) {
            names.push_back(creature->name);
        }
        return names;
    }
    Path creature(std::size_t number) { return den / Step{Creature, inhabitants()[number]->index}; }

    Path map;
    Path den;
};

using Names = std::vector<std::string>;

}  // namespace

TEST_CASE("Objects of the library go into the chosen line") {
    Collector editor;
    editor.play(
        "key ctrl+l\nwait 3\nclick \"library filter\"\ntype hatchet\nclick \"library Hatchet "
        "Bird\"");
    editor.shot("library_creature");
    CHECK(editor.creatures() == Names{"Night Howler"});
    // One after another, the chosen line stays.
    editor.play("click library.insert\nwait 2\ndouble \"library Hatchet Bird\"");
    CHECK(editor.creatures() == Names{"Night Howler", "Hatchet Bird", "Hatchet Bird"});
    CHECK(editor.desk().chosen().place == editor.den);
    const auto bird = editor.inhabitants()[1];
    CHECK(core::Point{bird->map_x, bird->map_y} != core::Point{});  // it stands in the den
    editor.play("key ctrl+z\nwait 2");
    CHECK(editor.creatures() == Names{"Night Howler", "Hatchet Bird"});

    // A thing goes to the creature that is chosen, a map to the open area.
    editor.desk().show(editor.creature(1));
    editor.play(
        "click \"library filter\"\nkey ctrl+a\ntype egg\ndouble \"library Eagle Lizard Egg\"");
    CHECK(editor.inhabitants()[1]->items[1]->name == "Eagle Lizard Egg");
    const std::size_t maps = editor.tome().areas[0]->plot->maps.size();
    editor.play(
        "click \"library filter\"\nkey ctrl+a\ntype cavern\nclick \"library Regular Caverns I\"");
    editor.shot("library_map");
    editor.play("click library.insert");
    CHECK(editor.tome().areas[0]->plot->maps.size() == maps + 1);
    CHECK(editor.document().knows_everything());
}

TEST_CASE("The library shows what fits the chosen line") {
    Collector editor;
    editor.play("right \"line Den Monster\"\nclick command.insert_from_library\nwait 3");
    CHECK(editor.workshop().library().is_open());
    editor.play(
        "click \"folder Basic Set\"\nclick \"folder Items\"\nclick \"library Healing Potion\"");
    editor.shot("library_fitting");
    editor.play(
        "click \"library kind\"\nclick folder.trigger\nwait 2\nclick \"folder Triggers\"\n"
        "click \"library Camp Anytime\"");
    editor.shot("library_trigger");
    editor.play("click library.insert\nkey ctrl+l");
    CHECK_FALSE(editor.workshop().library().is_open());
    CHECK(editor.document().find(editor.den).as<core::Encounter>()->triggers.size() > 0);
}

TEST_CASE("The mouse carries objects from the library") {
    Collector editor;
    editor.desk().open_map(editor.map);
    editor.play("wait 6\nkey ctrl+l\nwait 3\nclick \"library filter\"\ntype hatchet");
    const auto& map = *editor.document().find(editor.map).as<core::Map>();
    const auto howler = editor.inhabitants()[0];
    const std::string cell = std::to_string(howler->map_x) + "," + std::to_string(howler->map_y);
    editor.play("drag \"library Hatchet Bird\" \"map " + cell + "\"");
    REQUIRE(editor.creatures() == Names{"Night Howler", "Hatchet Bird"});
    const auto bird = editor.inhabitants()[1];
    CHECK(core::Point{bird->map_x, bird->map_y} == core::Point{howler->map_x, howler->map_y});
    editor.shot("library_dragged");

    editor.play(
        "click \"library filter\"\nkey ctrl+a\ntype narrow pass\nclick \"library Narrow "
        "Pass\"\nwait "
        "3");
    editor.shot("library_pass");
    const std::size_t themes = map.themes.size();
    editor.play(
        "click \"library filter\"\nkey ctrl+a\ntype wumpus\n"
        "drag \"library Hunt the Wumpus\" \"line Den of Disease\"");
    CHECK(editor.document().find(editor.map).as<core::Map>()->themes.size() == themes + 1);
}

TEST_CASE("Objects go to the library of the author") {
    Collector editor;
    editor.desk().show(editor.creature(0));
    editor.play("right \"line Night Howler\"\nclick command.save_to_library\nwait 2");
    editor.shot("library_save");
    editor.play("set keep.folder Beasts/Night\nset keep.name Howler\nwait 3");
    CHECK(editor.player_files().list("Library") == Names{"Beasts/Night/Howler.rsc"});
    editor.play(
        "key ctrl+l\nwait 3\nclick \"folder Beasts\"\nclick \"folder Night\"\n"
        "click \"library Howler\"");
    editor.shot("library_own");
    editor.play("click \"line Den Monster\"\nclick library.insert\nwait 2");
    CHECK(editor.creatures() == Names{"Night Howler", "Night Howler"});

    // The same name again is a question.
    editor.play(
        "right \"line Night Howler\"\nclick command.save_to_library\nset keep.name Howler\n"
        "wait 2\nclick button.replace\nwait 3");
    CHECK(editor.player_files().list("Library").size() == 1);

    editor.play("click library.remove\nclick button.cancel\nwait 2");
    CHECK(editor.player_files().list("Library").size() == 1);
    editor.play("click library.remove\nclick button.delete\nwait 2");
    CHECK(editor.player_files().list("Library").empty());
}

TEST_CASE("Objects of other authors come into the library") {
    if (!has_tutorial_data()) {
        return;
    }
    const std::filesystem::path others = tutorial_data() / "Simple Tome - 9";
    const std::string trader = (others / "The Trader.rse").generic_string();
    const std::string archive = (others / "RSII Library.zip").generic_string();
    Collector editor;
    const auto library = [&] { return editor.player_files().list("Library"); };
    editor.play("key ctrl+l\nwait 3\nclick \"library filter\"\ntype hatchet\nclick library.add\n" +
                std::format("answer \"{}\"\nwait 4", trader));
    editor.shot("library_added");
    CHECK(library() == Names{"The Trader.rse"});
    // It is chosen already.
    const auto map = [&] { return editor.document().find(editor.map).as<core::Map>(); };
    const std::size_t encounters = map()->encounters.size();
    editor.play("click library.insert\nwait 3");
    REQUIRE(map()->encounters.size() == encounters + 1);
    CHECK(map()->encounters[encounters]->name == "The Trader");

    // The library window is closed, but it shows what has come.
    editor.play("key ctrl+l");
    REQUIRE_FALSE(editor.workshop().library().is_open());
    editor.drop({archive});
    CHECK(editor.workshop().library().is_open());
    CHECK(library().size() == 290);  // the trader and two texts among them
    editor.shot("library_of_others");
    editor.play(
        "wait 3\nclick \"folder Items\"\nclick \"folder Gems\"\nclick \"library Pure Diamond\"");
}

TEST_CASE("The library asks before it replaces an object of the author") {
    const TempFolder disk("library_window");
    core::Creature creature;
    creature.name = "Grey One";
    creature.set_picture("grey.bmp");
    const std::string wolf = disk.write("Wolf.rsc", core::to_bytes(creature));
    disk.write("grey.bmp", bmp(8, 8, "\x10\x10\xC0"));
    const std::string moon = disk.write("moon.bmp", bmp(8, 8, "\xC0\xC0\xC0"));

    Collector editor;
    core::PlayerFiles& own = editor.player_files();
    editor.drop({wolf, moon});
    // Its picture lies beside it. Nobody needs the other one here, so it is for the tome.
    CHECK(own.list("Library") == Names{"Wolf.rsc", "grey.bmp"});
    CHECK(editor.desk().added_files().size() == 1);
    CHECK(editor.desk().files().read("Tomes/The Hunt/moon.bmp"));

    editor.drop({wolf});  // the same again is no question
    creature.name = "Black One";
    const std::string first = own.read("Library/Wolf.rsc").value();
    disk.write("Wolf.rsc", core::to_bytes(creature));
    editor.drop({wolf});
    editor.shot("library_taken");
    editor.play("click button.keep\nwait 3");
    CHECK(own.read("Library/Wolf.rsc") == first);
    editor.drop({wolf});
    editor.play("click button.cancel\nwait 3");
    CHECK(own.read("Library/Wolf.rsc") == first);
    editor.drop({wolf});
    editor.play("click button.replace\nwait 3");
    CHECK(own.read("Library/Wolf.rsc") == core::to_bytes(creature));

    // Something is wrong with these.
    const std::string broken = disk.write("Broken.rsi", "nothing");
    editor.drop({broken, disk.path("Nobody.rsc")});
    editor.shot("library_damaged");
    editor.play("click button.ok\nwait 2\nclick button.ok\nwait 2");
    CHECK(own.list("Library").size() == 2);
}

TEST_CASE("Something new finds its place around the chosen line") {
    Collector editor;
    Desk& desk = editor.desk();
    const Path howler = editor.creature(0);
    const Path area{editor.map.front()};
    desk.choose({howler});
    CHECK(desk.place_for(Item) == howler);
    CHECK(desk.place_for(Creature) == editor.den);
    CHECK(desk.place_for(Encounter) == editor.map);
    CHECK(desk.place_for(Map) == area);
    CHECK(desk.place_for(Area) == Path{});
    // It would join the party.
    desk.choose({editor.map});
    CHECK_FALSE(desk.place_for(Creature));
    desk.choose({{}});
    CHECK(desk.place_for(Creature) == Path{});
    CHECK_FALSE(desk.place_for(Encounter));
    CHECK(desk.place_for(Map) == area);
}

TEST_CASE("A tome from the library opens like others") {
    RunningEditor editor;
    editor.play(
        "key ctrl+l\nwait 3\nclick \"library kind\"\nclick folder.tome\n"
        "click \"folder Calm Village\"\ndouble \"library Calm Village\"\nwait 3");
    CHECK(editor.document().folder() == "Library/Calm Village");
    CHECK(editor.tome().areas[0]->plot->maps.size() == 5);
    CHECK_FALSE(editor.desk().is_own());
}

TEST_CASE("Pictures of 2.6.x come along with an object" * doctest::skip(!has_community_data())) {
    Collector editor(community_data().string());
    editor.play(
        "key ctrl+l\nwait 3\nclick \"library filter\"\ntype giant spider\n"
        "click \"library Giant Spider\"\nwait 2");
    editor.shot("library_community");
    editor.play("click library.insert\nwait 3");
    REQUIRE(editor.creatures() == Names{"Night Howler", "Giant Spider"});
    // The author sees it at once, but the tome of the game stays as it is.
    const std::string picture = "Giant Spider.bmp";
    CHECK(editor.desk().files().read("Tomes/The Hunt/" + picture));
    CHECK(editor.desk().gallery().picture(core::Asset::Creature, picture));
    CHECK(editor.player_files().list("Tomes").empty());

    editor.play("key ctrl+s\nset save_as.name Spiders\nwait 3");
    const auto saved = editor.player_files().read("Tomes/Spiders/" + picture);
    CHECK(saved == editor.desk().files().read("Community/Data/Graphics/Creatures/" + picture));

    // A copy brings it to another tome.
    editor.desk().copy(editor.creature(1));
    REQUIRE(editor.workshop().open("Tomes/The Hunt"));
    editor.desk().show(editor.den);
    editor.play("wait 3\nclick \"line Den Monster\"\nkey ctrl+v\nwait 3");
    REQUIRE(editor.creatures() == Names{"Night Howler", "Giant Spider"});
    CHECK(editor.desk().files().read("Tomes/The Hunt/" + picture));
    // If it goes again before the tome is saved, nobody needs its picture.
    editor.play("key ctrl+z\nkey ctrl+s\nset save_as.name Howlers\nwait 3");
    CHECK_FALSE(editor.player_files().read("Tomes/Howlers/" + picture));

    // Into the library too: a tome of 2004 could not find it there.
    REQUIRE(editor.workshop().open("Tomes/Spiders"));
    editor.desk().show(editor.creature(1));
    editor.play(
        "wait 3\nright \"line Giant Spider\"\nclick command.save_to_library\n"
        "set keep.name Spider\nwait 3");
    CHECK(editor.player_files().list("Library") == Names{picture, "Spider.rsc"});
}

TEST_CASE("Encounters of 2.6.x come to a cell of a map" * doctest::skip(!has_community_data())) {
    Collector editor(community_data().string());
    editor.desk().open_map(editor.map);
    editor.desk().choose({editor.map});
    editor.play("wait 6\nkey ctrl+l\nwait 3");
    // A cell of nobody, not far from the den.
    const auto map = [&] { return editor.document().find(editor.map).as<core::Map>(); };
    const auto howler = editor.inhabitants()[0];
    core::Point cell{howler->map_x, howler->map_y};
    while (map()->at(cell.x, cell.y).encounter != 0) {
        ++cell.x;
    }
    const std::string place = std::format("\"map {},{}\"", cell.x, cell.y);
    const std::size_t encounters = map()->encounters.size();
    editor.play("click \"library filter\"\ntype fallen\ndrag \"library Fallen\" " + place);
    REQUIRE(map()->encounters.size() == encounters + 1);
    const auto fallen = map()->encounter_at(cell.x, cell.y);
    REQUIRE(fallen);
    CHECK(fallen->name == "Fallen");
    // The same in the menu of the cell.
    editor.play("key ctrl+z\nwait 2");
    REQUIRE_FALSE(map()->encounter_at(cell.x, cell.y));
    editor.play("right " + place + "\nclick command.insert_from_library\nwait 3\n" +
                "click \"library filter\"\ntype fallen\ndouble \"library Fallen\"");
    REQUIRE(map()->encounter_at(cell.x, cell.y));
    CHECK(map()->encounter_at(cell.x, cell.y)->name == "Fallen");
    // Another one does not take the cell away.
    editor.play("double \"library Fallen\"");
    CHECK(map()->encounters.size() == encounters + 2);
    CHECK(map()->encounter_at(cell.x, cell.y)->index == fallen->index);
}

TEST_CASE("The library speaks Russian") {
    Collector editor({}, ors::l10n::Language::Russian);
    editor.play("key ctrl+l\nwait 3");
    editor.play("click \"folder Basic Set\"\nclick \"folder Creatures\"\nwheel -40\nwait 3");
    editor.shot("library_ru");
    editor.play("click \"library filter\"\ntype potion\nclick \"library Healing Potion\"");
    editor.shot("library_item_ru");
}
