// The wizard of the editor: the robot makes its choices, and then the game plays the new tome.
#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

#include "blind_player.h"
#include "core/files.h"
#include "core/game/tomes.h"
#include "core/model/model.h"
#include "data_files.h"
#include "explorer.h"
#include "leader.h"
#include "running_editor.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;

namespace {

using Names = std::vector<std::string>;

/// The names of all maps in the new tome.
Names maps_of(RunningEditor& editor) {
    Names names;
    for (const auto& map : editor.tome().areas[0]->plot->maps) {
        names.push_back(map->name);
    }
    return names;
}

}  // namespace

TEST_CASE("The game plays a tome from the wizard") {
    RunningEditor editor;
    editor.play("click menu.file\nclick menu.wizard\nwait 3");
    editor.shot("wizard_beginning");
    editor.play(
        "click \"beginning Regular Dungeon I\"\nclick wizard.tome\nset field.name Four Wands\n"
        "set tome.comments They were lost long ago.");
    editor.shot("wizard_tome");

    // Two small levels, each of them has beasts of its own.
    editor.play(
        "click wizard.maps\nclick wizard.map_size\nwait 2\nclick \"choice Small, 16–32 cells\"\n"
        "click wizard.rooms\nwait 2\nclick \"choice 5–9\"\nclick \"theme Spiders and Snakes\"\n"
        "click wizard.dice_choose_maps\nclick \"more Regular Dungeon I\"\n"
        "click wizard.map_size\nwait 2\nclick \"choice Small, 16–32 cells\"\n"
        "click wizard.rooms\nwait 2\nclick \"choice 5–9\"\nclick \"theme Undead Fill\"");
    editor.shot("wizard_maps");
    editor.play(
        "click wizard.stories\nclick wizard.dice_choose_stories\nclick \"story Wonder Wands\"");
    editor.shot("wizard_stories");
    editor.play("click button.create\nwait 5");
    editor.shot("wizard_done");

    CHECK(editor.tome().name == "Four Wands");
    CHECK(editor.tome().comments == "They were lost long ago.");
    REQUIRE(maps_of(editor) == Names{"Regular Dungeon I", "Regular Dungeon I"});
    const auto themes_of = [&](std::size_t map) {
        Names names;
        for (const auto& theme : editor.tome().areas[0]->plot->maps[map]->themes) {
            if (theme->name != "Wonder Wands") {
                names.push_back(theme->name);
            }
        }
        return names;
    };
    CHECK(themes_of(0) == Names{"Spiders and Snakes"});
    CHECK(themes_of(1) == Names{"Undead Fill"});
    for (const auto& map : editor.tome().areas[0]->plot->maps) {
        CHECK(map->default_width < 32);
        CHECK(map->default_height < 32);
        CHECK(map->encounters.size() < 10);
    }
    CHECK_FALSE(editor.document().is_saved());
    CHECK_FALSE(editor.document().can_undo());
    CHECK(editor.document().knows_everything());
    editor.play("key ctrl+s\nclick button.save\nwait 2");
    CHECK(editor.document().is_saved());
    REQUIRE(editor.document().folder() == "Tomes/Four Wands");

    core::GameFiles files = original_files();
    core::add_own_tomes(files, editor.player_files());
    BlindPlayer player(files, "Tomes/Four Wands");
    Leader leader(player);
    INFO(leader.story());
    leader.play([] {});  // somebody may live behind the first door
    leader.learn({{"Sword"}, {"Axe"}, {"Healing Hands", 3}, {"Battle Armor", 2}});
    leader.collect({"Bone Wand", "Iron Wand", "Brass Wand", "Wooden Wand"});
    const int first = player.game().map->index;
    const int way_out = player.game().tome.entry_index;
    visit_everything(leader);
    go_to(leader, first);
    leader.play([&] {
        leader.combine("Bone Wand", "Iron Wand");
        leader.combine("Brass Wand", "Wooden Wand");
        leader.combine("Bone Iron Wand", "Brass Wooden Wand");
    });
    CHECK(leader.owner_of("Nod Staff of Wonder"));
    leader.play([&] { leader.leave_through(way_out); });
    CHECK(player.state() == core::Game::State::LeftTome);
}

TEST_CASE("The wizard keeps the choices for another try") {
    RunningEditor editor;
    editor.play("click menu.file\nclick menu.wizard\nwait 3\nclick button.cancel\nwait 2");
    CHECK(editor.tome().name == "Untitled");
    CHECK(editor.document().is_saved());

    // The dice may decide everything.
    editor.play("click menu.file\nclick menu.wizard\nwait 3\nclick button.create\nwait 5");
    CHECK(editor.tome().name == "Calm Village");
    CHECK(maps_of(editor).size() > 5);

    // The maps of a story are always there. No other one is wanted, so the wands have no place.
    editor.play(
        "click menu.file\nclick menu.wizard\nwait 2\nclick button.forget\nwait 3\n"
        "click wizard.tome\nset field.name Quiet Village\nclick wizard.maps\n"
        "click wizard.dice_choose_maps\nclick wizard.stories\n"
        "click wizard.dice_choose_stories\nclick \"story Wonder Wands\"\n"
        "click button.create\nwait 5");
    editor.shot("wizard_left_out");
    editor.play("click button.ok\nwait 2");
    CHECK(editor.tome().name == "Quiet Village");
    const Names story = maps_of(editor);
    CHECK(story.size() == 5);
    CHECK(std::ranges::count(story, "Calm Village") == 1);

    editor.play(
        "click menu.file\nclick menu.wizard\nwait 2\nclick button.forget\nwait 3\n"
        "click wizard.maps\nclick \"more Regular Caverns I\"\nclick \"more Narrow Pass\"\n"
        "click \"more Narrow Pass\"\nclick \"less Narrow Pass\"\n"
        "click button.create\nwait 5");
    CHECK(editor.tome().name == "Quiet Village");
    CHECK(maps_of(editor).size() == 7);
    // Undo cannot bring back another tome.
    CHECK_FALSE(editor.document().can_undo());
}

TEST_CASE("The wizard knows the library of the author") {
    RunningEditor editor;
    editor.play("key ctrl+s\nset save_as.name Mine\nwait 2");
    // A theme with a picture that no other tome has
    const auto picture = editor.desk().files().read("Data/Graphics/Creatures/bear1.bmp");
    REQUIRE(picture);
    REQUIRE(editor.player_files().write("Tomes/Mine/My Bear.bmp", *picture));
    editor.desk().look_around();
    const auto& area = editor.tome().areas[0];
    const Path map{{Area, area->index}, {Map, area->plot->maps[0]->index}};
    Document& document = editor.document();
    const Path theme = *document.add(map, Theme);
    const Path bear = *document.add(theme, Creature);
    document.find(theme).as<core::Theme>()->name = "Undead Fill";
    document.find(bear).as<core::Creature>()->set_picture("My Bear.bmp");
    document.touch(theme);
    document.commit();
    editor.desk().show(theme);
    editor.play(
        "wait 3\nright \"line Undead Fill\"\nclick command.save_to_library\nwait 2\n"
        "set keep.name Bears\nwait 3\nkey ctrl+s");
    CHECK(editor.player_files().list("Library") == Names{"Bears.rsr", "My Bear.bmp"});

    editor.play(
        "click menu.file\nclick menu.wizard\nwait 3\nclick \"beginning Regular Caverns I\"\n"
        "click wizard.maps\nclick \"theme Undead Fill (My library/Bears)\"\nwait 2");
    editor.shot("wizard_own_library");
    editor.play("click button.create\nwait 5\nkey ctrl+s\nclick button.save\nwait 2");
    CHECK(editor.document().folder() == "Tomes/New Adventure");
    CHECK(editor.player_files().read("Tomes/New Adventure/My Bear.bmp") == picture);
}

TEST_CASE("The wizard makes a tome of 2.6.x" * doctest::skip(!has_community_data())) {
    RunningEditor editor({}, ORS_COMMUNITY_DATA, ors::l10n::Language::Russian);
    editor.play(
        "click menu.file\nclick menu.wizard\nwait 3\nclick wizard.world\nwait 2\n"
        "click \"choice RuneSword 2.6, мир Eternia\"\nwait 2\nclick \"beginning The Wild\"\n"
        "wait 2");
    editor.shot("wizard_community_ru");
    editor.play("click button.create\nwait 5");
    editor.shot("wizard_community_done_ru");
    CHECK(editor.document().is_community());
    CHECK(editor.desk().folder() == "Community/Tomes/Eternia/");
    CHECK(maps_of(editor).size() > 1);
    CHECK(editor.document().knows_everything());
}
