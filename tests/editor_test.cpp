// The program of the editor: its trees, menus, keys and files.
#include <doctest/doctest.h>
#include <imgui_internal.h>

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/game/tomes.h"
#include "core/model/children.h"
#include "core/model/file_format.h"
#include "creator/labels.h"
#include "creator/tome_dialogs.h"
#include "creator/trees.h"
#include "data_files.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;

namespace {

/// "Trapper Jungle" is the first one in The Hunt.
Path first_map(RunningEditor& editor) {
    const auto area = editor.tome().areas[0];
    return {{Area, area->index}, {Map, area->plot->maps[0]->index}};
}

int count_objects(auto& owner) {
    int count = 0;
    core::visit_all(owner, [&](auto&) { ++count; });
    return count;
}

/// Lines that the trees need if everything is open.
int expected_lines(core::Tome& tome, const core::Area& area) {
    int lines = 6 + static_cast<int>(tome.areas.size());  // the tome, its folders and areas
    for (const auto& creature : tome.creatures) {
        lines += count_objects(*creature);
    }
    for (const auto& trigger : tome.triggers) {
        lines += count_objects(*trigger);
    }
    lines += static_cast<int>(tome.journals.size() + tome.factoids.size());
    for (const auto& map : area.plot->maps) {
        const int folders = area.file_name.empty() ? 0 : 5;
        constexpr int picture = 1;
        lines += count_objects(*map) + picture + folders;
    }
    return lines;
}

std::vector<std::string> names_of(const auto& list) {
    std::vector<std::string> names;
    for (const auto& element : list) {
        names.push_back(element->name);
    }
    return names;
}

/// Opens everything and compares the trees with the tome.
void check_trees(RunningEditor& editor, int more_folders) {
    editor.workshop().trees().open_all(true);
    for (const auto& area : std::vector(editor.tome().areas.begin(), editor.tome().areas.end())) {
        REQUIRE(area->plot);
        editor.desk().open_area(area->index);
        editor.play("wait 1");
        const int maps = static_cast<int>(area->plot->maps.size());
        CHECK(editor.workshop().trees().lines() ==
              expected_lines(editor.tome(), *area) + more_folders * maps);
    }
    editor.workshop().trees().open_all(false);
    CHECK(editor.document().is_saved());
}

void check_all_tomes(RunningEditor& editor, bool community) {
    int count = 0;
    for (const TomeOnShelf& tome :
         list_tomes_on_shelves(editor.desk().files(), editor.player_files())) {
        if (core::is_community(tome.shelf) != community || tome.is_own) {
            continue;
        }
        INFO(tome.folder << "/" << tome.file);
        REQUIRE(editor.workshop().open(tome.folder + "/" + tome.file));
        check_trees(editor, community ? 1 : 0);  // wandering creatures

        // The same bytes under another name.
        const std::string before = core::to_bytes(*editor.tome().areas[0]->plot);
        editor.play("key ctrl+shift+s\nclick button.save");
        CHECK(editor.document().folder() != tome.folder);
        CHECK(core::folder_of(editor.document().folder()) == tome.shelf);
        CHECK(editor.document().is_saved());
        const std::string& file = editor.document().file();
        const auto area = editor.player_files().read(
            editor.document().folder() + "/" + file.substr(0, file.rfind('.')) +
            std::to_string(editor.tome().areas[0]->index) + ".rsa");
        CHECK(area == before);
        ++count;
    }
    CHECK(count > 5);
}

}  // namespace

TEST_CASE("Every tome of 2004 is shown and saved") {
    RunningEditor editor;
    check_all_tomes(editor, false);
}

TEST_CASE("Every tome of 2.6.x is shown and saved" * doctest::skip(!has_community_data())) {
    RunningEditor editor({}, ORS_COMMUNITY_DATA);
    check_all_tomes(editor, true);
}

TEST_CASE("The menu Edit follows the chosen line") {
    RunningEditor editor("The Hunt");
    const Path place = first_map(editor);
    auto map = editor.document().find(place).as<core::Map>();
    const std::size_t encounters = map->encounters.size();
    editor.play("click \"line Trapper Jungle\"\nkey RightArrow\nright \"line Encounters\"");
    editor.shot("menu_of_folder");
    editor.play("click new.encounter");
    REQUIRE(map->encounters.size() == encounters + 1);
    const auto encounter = map->encounters[encounters];
    CHECK(editor.desk().chosen().place == place / Step{Encounter, encounter->index});
    CHECK_FALSE(editor.document().is_saved());
    CHECK(editor.workshop().title() == "The Hunt*");

    // The new object is chosen, so its parts can be made at once.
    editor.play("click menu.edit\nclick new.creature");
    editor.play("click \"line " + encounter->name + "\"\nclick menu.edit\nclick new.trigger");
    CHECK(encounter->creatures.size() == 1);
    CHECK(encounter->triggers.size() == 1);
    editor.shot("new_objects");

    // Keys do the same.
    editor.play("click \"line " + encounter->creatures[0]->name + "\"\nkey ctrl+c\nkey ctrl+v");
    REQUIRE(encounter->creatures.size() == 2);
    CHECK(encounter->creatures[1]->name == encounter->creatures[0]->name + " 1");
    editor.play("key Delete");
    CHECK(encounter->creatures.size() == 1);
    editor.play("click \"line " + encounter->creatures[0]->name + "\"\nkey ctrl+x");
    CHECK(encounter->creatures.empty());
    editor.play("key ctrl+v");
    CHECK(encounter->creatures.size() == 1);

    // One step for every change: a new encounter, two new parts, paste, delete, cut, paste.
    for (int i = 0; i < 7; ++i) {
        REQUIRE(editor.document().can_undo());
        editor.play("key ctrl+z");
    }
    CHECK_FALSE(editor.document().can_undo());
    CHECK(editor.document().is_saved());
    map = editor.document().find(place).as<core::Map>();
    CHECK(map->encounters.size() == encounters);
    editor.play("key ctrl+y\nkey ctrl+shift+z\nclick menu.edit\nclick menu.redo");
    map = editor.document().find(place).as<core::Map>();
    REQUIRE(map->encounters.size() == encounters + 1);
    CHECK(map->encounters[encounters]->creatures.size() == 1);
    CHECK(map->encounters[encounters]->triggers.size() == 1);
}

TEST_CASE("One key takes away one object after another") {
    RunningEditor editor("The Hunt");
    const auto names = [&] {
        return names_of(editor.document().find(first_map(editor)).as<core::Map>()->encounters);
    };
    const auto chosen = [&] {
        return label_of(editor.document().find(editor.desk().chosen().place));
    };
    std::vector<std::string> left = names();
    REQUIRE(left.size() > 4);
    bool sorted = false;
    SUBCASE("as they are in the tome") {}
    SUBCASE("in the order of the alphabet") {
        sorted = true;
        editor.play("click menu.options\nclick menu.sorted");
        std::ranges::stable_sort(left, {}, core::to_lower);
    }
    editor.play(
        "click \"line Trapper Jungle\"\nkey RightArrow\nclick \"line Encounters\"\n"
        "key RightArrow\nclick \"line " +
        left[1] + "\"\nkey Delete");
    CHECK(chosen() == left[2]);
    editor.play("key Delete");
    CHECK(chosen() == left[3]);
    left.erase(left.begin() + 1, left.begin() + 3);
    editor.play("click \"line " + left.back() + "\"\nkey Delete");
    left.pop_back();
    CHECK(chosen() == left.back());
    std::vector<std::string> now = names();
    if (sorted) {
        std::ranges::stable_sort(now, {}, core::to_lower);
    }
    CHECK(now == left);
    editor.play("key ctrl+z\nkey ctrl+z\nkey ctrl+z");
    CHECK(editor.document().is_saved());
}

TEST_CASE("The mouse carries objects over the trees") {
    RunningEditor editor;
    editor.play("click \"line Regular Dungeon I\"\nkey RightArrow\nclick \"line Encounters\"");
    editor.play("click menu.edit\nclick new.encounter");
    editor.play("click \"line Encounters\"\nclick menu.edit\nclick new.encounter");
    const Path map = first_map(editor);
    const auto encounters = [&]() -> const auto& {
        return editor.document().find(map).as<core::Map>()->encounters;
    };
    REQUIRE(encounters().size() >= 2);
    const auto last = encounters()[encounters().size() - 1];
    const auto one_before = encounters()[encounters().size() - 2];
    editor.play("click \"line " + last->name + "\"\nclick menu.edit\nclick new.creature");
    REQUIRE(last->creatures.size() == 1);
    const std::string creature = last->creatures[0]->name;

    SUBCASE("into another encounter") {
        editor.play("drag \"line " + creature + "\" \"line " + one_before->name + "\"");
        CHECK(last->creatures.empty());
        CHECK(one_before->creatures.size() == 1);
    }
    SUBCASE("or a copy of it with Shift") {
        editor.play("hold shift\ndrag \"line " + creature + "\" \"line " + one_before->name +
                    "\"\nrelease shift");
        CHECK(last->creatures.size() == 1);
        CHECK(one_before->creatures.size() == 1);
    }
    SUBCASE("to the party in the other tree") {
        editor.play("drag \"line " + creature + "\" \"line Party\"");
        CHECK(last->creatures.empty());
        CHECK(editor.tome().creatures.size() == 1);
    }
    SUBCASE("in front of another encounter") {
        editor.play("drag \"line " + last->name + "\" \"line " + one_before->name + "\"");
        CHECK(encounters()[encounters().size() - 2] == last);
        CHECK(encounters()[encounters().size() - 1] == one_before);
    }
    SUBCASE("nowhere: a map does not take creatures") {
        editor.play("drag \"line " + creature + "\" \"line Entry Points\"");
        CHECK(last->creatures.size() == 1);
    }
}

TEST_CASE("A map moves to another area") {
    RunningEditor editor;
    editor.play("right \"line Areas\"\nclick new.area");
    REQUIRE(editor.tome().areas.size() == 2);
    CHECK(editor.desk().area() == 2);
    editor.play("click \"line Areas\"\nkey RightArrow\ndouble \"line Area1\"");
    CHECK(editor.desk().area() == 1);
    editor.play(
        "right \"line Regular Dungeon I\"\nclick command.move_to_area\nwait 20\n"
        "click \"area Area2\"");
    CHECK(editor.desk().area() == 2);
    CHECK(names_of(editor.tome().areas.find(2)->plot->maps) ==
          std::vector<std::string>{"Map1", "Regular Dungeon I"});
    CHECK(editor.tome().area_index == 2);  // the tome begins there
    editor.shot("moved_map");
}

TEST_CASE("Alphabetical order is only for the eyes") {
    RunningEditor editor("The Hunt");
    const Path place = first_map(editor);
    const auto names = names_of(editor.document().find(place).as<core::Map>()->encounters);
    REQUIRE_FALSE(std::ranges::is_sorted(names));
    editor.play("click menu.options\nclick menu.sorted");
    CHECK(editor.memory().sorted);
    CHECK(Memory::from_json(editor.memory().to_json()) == editor.memory());
    editor.play(
        "click \"line Trapper Jungle\"\nkey RightArrow\nclick \"line Encounters\"\n"
        "key RightArrow");
    editor.shot("sorted");
    CHECK(names_of(editor.document().find(place).as<core::Map>()->encounters) == names);
    CHECK(editor.document().is_saved());
}

TEST_CASE("The trees show what the author has opened") {
    RunningEditor editor("The Hunt");
    const auto scroll = [] { return ImGui::FindWindowByName(Trees::area_window)->Scroll.y; };
    editor.play(
        "click \"line Trapper Jungle\"\nkey RightArrow\nclick \"line Tiles\"\nkey RightArrow\n"
        "click \"line Twisted Speare Pub\"");
    const float before = scroll();
    editor.play("key RightArrow");
    const float after = scroll();
    CHECK(after > before);
    editor.play("click \"line Encounters\"");  // the last one can be clicked at once
    CHECK(scroll() == after);

    // Another tome has the same numbers, but its lines are as they were.
    const int lines = editor.workshop().trees().lines();
    REQUIRE(editor.workshop().open("The Land Beyond"));
    editor.play("wait 2");
    const auto& maps = editor.tome().areas.find(editor.desk().area())->plot->maps;
    constexpr int tome_and_folders = 6;
    CHECK(editor.workshop().trees().lines() == tome_and_folders + static_cast<int>(maps.size()));
    REQUIRE(editor.workshop().open("The Hunt"));
    editor.play("wait 2");
    CHECK(editor.workshop().trees().lines() == lines);
    editor.play("key ctrl+shift+s\nwait 2\nset save_as.name Another Hunt\nwait 2");
    REQUIRE(editor.document().folder() == "Tomes/Another Hunt");
    CHECK(editor.workshop().trees().lines() == lines);
}

TEST_CASE("Unsaved changes are not lost") {
    RunningEditor editor;
    const auto change = [&] { editor.play("right \"line Journal\"\nclick new.journal"); };
    change();

    // The author changes their mind.
    editor.play("key ctrl+o");
    editor.shot("unsaved");
    editor.play("click button.cancel");
    CHECK(editor.tome().journals.size() == 1);

    SUBCASE("They are saved") {
        editor.play("key ctrl+o\nclick button.save");
        editor.play("set save_as.name My Tome");  // and Enter
        CHECK(editor.player_files().read("Tomes/My Tome/My Tome.tom"));
        editor.play("click \"tome The Ninth Mirror\"\nclick button.open");
        CHECK(editor.tome().name == "The Ninth Mirror");

        // The menu knows both of them.
        CHECK(editor.memory().recent ==
              std::vector<std::string>{"Tomes/The Ninth Mirror/The Ninth Mirror.tom",
                                       "Tomes/My Tome/My Tome.tom"});
        editor.play(
            "click menu.file\nclick menu.recent\nwait 20\n"
            "click \"recent Tomes/My Tome/My Tome.tom\"");
        CHECK(editor.tome().journals.size() == 1);
        CHECK(editor.desk().is_own());

        // It has a place now, so nothing is asked.
        change();
        editor.play("key ctrl+s");
        CHECK(editor.document().is_saved());
        CHECK(editor.document().file() == "My Tome.tom");
    }
    SUBCASE("They are not needed") {
        editor.play("key ctrl+n\nclick button.forget");
        CHECK(editor.tome().journals.empty());
        CHECK(editor.document().is_saved());
    }
    SUBCASE("The program waits for the answer") {
        editor.workshop().leave();
        editor.play("wait 3");
        CHECK_FALSE(editor.workshop().is_over());
        editor.play("click button.forget");
        CHECK(editor.workshop().is_over());
    }
}

TEST_CASE("Tomes of the game are only read") {
    RunningEditor editor("The Hunt");
    CHECK_FALSE(editor.desk().is_own());
    editor.play("key ctrl+s");
    editor.shot("save_as");
    editor.play("set save_as.name The Hunt");
    editor.shot("save_as_taken");
    editor.play("click button.save");  // the button does nothing
    CHECK(editor.document().folder() == "Tomes/The Hunt");
    editor.play("set save_as.name What: is it?");
    CHECK(editor.document().folder() == "Tomes/What_ is it_");
    CHECK(editor.desk().is_own());

    // Pictures of the tome come along.
    const auto files = editor.player_files().list("Tomes/What_ is it_");
    CHECK(std::ranges::find(files, "What_ is it_1.rsa") != files.end());
    CHECK(std::ranges::find(files, "What_ is it_.tom") != files.end());
    CHECK(files.size() > 5);
}

TEST_CASE("A new tome for a world of 2.6.x" * doctest::skip(!has_community_data())) {
    RunningEditor editor({}, ORS_COMMUNITY_DATA);
    editor.play("key ctrl+n");
    editor.shot("new_tome");
    editor.play("click \"shelf Community/Tomes/Eternia\"\nclick button.create");
    CHECK(editor.document().is_community());
    CHECK(editor.desk().folder() == "Community/Tomes/Eternia/");
    editor.play("key ctrl+s\nset save_as.name Test");
    CHECK(editor.document().folder() == "Community/Tomes/Eternia/Test");
    CHECK(editor.player_files().read("Community/Tomes/Eternia/Test/Test.tom"));
}

TEST_CASE("The language changes at once") {
    RunningEditor editor;
    editor.play("click menu.options\nclick menu.language\nwait 20\nclick \"language ru\"");
    CHECK(editor.desk().gui.language() == ors::l10n::Language::Russian);
    editor.play("right \"line Области\"\nclick new.area");
    CHECK(editor.tome().areas.size() == 2);
    editor.shot("russian");
}
