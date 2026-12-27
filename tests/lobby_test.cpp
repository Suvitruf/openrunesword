// The way from the menu to a tome, and back.
#include <doctest/doctest.h>

#include <algorithm>
#include <format>
#include <string>
#include <vector>

#include "app/windows/tome_menu.h"
#include "core/game/roster.h"
#include "core/game/saves.h"
#include "core/game/travel.h"
#include "engine/storage.h"
#include "running_game.h"
#include "small_community.h"

using namespace ors;
using namespace ors::tests;

namespace {

/// The middle of a button or of something else with this corner in the large window of the menu.
std::string place(float x, float y) {
    const SDL_FRect area = app::tome_menu::at(x + 20, y + 8, 0, 0);
    return std::format("{} {}", area.x, area.y);
}
std::string click(float x, float y) { return "click " + place(x, y) + "\nwait 3\n"; }

const std::string right_button = click(476, 364);  // Play, Next, Save
const std::string left_button = click(380, 364);   // Cancel, Back
const std::string remove_button = click(62, 331);  // Delete, Release
const std::string create_button = click(158, 331);
const std::string recruit_button = click(110, 364);

std::string first_place(std::string_view command) {
    return std::format("{} {}\nwait 3\n", command, place(331, 79));
}
std::string row(std::string_view command, int number) {
    return std::format("{} {}\nwait 3\n", command, place(28, 73 + 86 * static_cast<float>(number)));
}

/// The check box of a skill.
std::string box(int number) { return click(14, 73 + 25 * static_cast<float>(number)); }

/// The tomes are sorted by name.
enum TomeRow { NewTome, DragonMerchant, TheHunt, TheLandBeyond, TheNinthMirror, WumpusGames };
std::string open_tome(TomeRow tome) {
    std::string script = "key Return\nwait 3\n";
    for (int i = 0; i < tome; ++i) {
        script += "key Down\n";
    }
    return script + right_button;
}

void add_character(RunningGame& running, const std::string& name, bool on_adventure = false) {
    core::Creature character;
    character.name = name;
    character.hp = character.hp_max = 20;
    character.set(core::Creature::DmControlled, false);
    character.set_picture("thief2.bmp");
    character.set_on_adventure(on_adventure);
    core::Roster roster(running.player_files());
    REQUIRE(roster.save(character));
}

std::vector<std::string> characters(RunningGame& running) {
    return running.player_files().list("Roster");
}
using Names = std::vector<std::string>;

std::size_t windows(RunningGame& running) {
    REQUIRE(running.lobby() != nullptr);
    return running.lobby()->windows().size();
}

const std::string world_button = click(110, 364);

}  // namespace

TEST_CASE("a character with a Russian name goes into a tome") {
    RunningGame running("", l10n::Language::Russian);
    running.shot("menu_ru");
    running.play(open_tome(TheNinthMirror));
    running.shot("gather_empty_ru");

    running.play(create_button);
    running.shot("create_where_ru");
    // To the previous kingdom and three times to the next one
    running.play(click(62, 331) + click(158, 331) + click(158, 331) + click(158, 331));
    running.shot("create_where_isles_ru");
    // 4 + 5 + 25 + 25 of 60 points, there are not enough for one more skill.
    running.play(right_button + box(0) + box(1) + box(2) + box(7) + box(4) + click(80, 98));
    running.shot("create_skills_ru");
    running.play(right_button + click(28 + 84, 73) + click(166, 331));
    running.shot("create_look_ru");
    running.play(right_button);
    running.shot("create_name_ru");
    // The first letter replaces the name that the window suggests.
    running.play("type нира из лесов\nkey Backspace\nkey Backspace\ntype а\nwait 2");
    running.shot("create_name_typed_ru");
    running.play(right_button);
    running.shot("gather_one_ru");
    CHECK(characters(running) == Names{"Нира Из Леса.rsc"});

    running.play("key Return\nwait 2\n" + recruit_button);
    running.shot("gather_party_ru");
    running.play(right_button);
    const core::Tome& tome = running.game().tome;
    CHECK(tome.name == "The Ninth Mirror");
    REQUIRE(tome.creatures.size() == 7);
    const core::Creature& nira = *tome.creatures[0];
    CHECK(nira.name == "Нира Из Леса");
    CHECK_FALSE(nira.is(core::Creature::Male));
    CHECK(nira.picture() == "giant5.bmp");
    CHECK(nira.on_adventure());
    CHECK(core::Roster(running.player_files()).find("Нира Из Леса")->on_adventure());
    Names skills;
    for (const core::TriggerPtr& trigger : nira.triggers) {
        if (trigger->is(core::Trigger::Skill)) {
            skills.push_back(trigger->name);
        }
    }
    CHECK(skills == Names{"Appraise", "Arcane Lore", "Axe", "Club"});
}

TEST_CASE("windows of the menu in English") {
    RunningGame running("");
    CHECK(windows(running) == 1);
    running.shot("menu_en");
    running.play("key Down\nkey Down\nkey Return\nwait 3");
    CHECK(windows(running) == 2);
    running.shot("create_where_en");
    running.play(right_button);
    running.shot("create_skills_en");
    running.play(right_button);
    running.shot("create_look_en");
    running.play(right_button);
    running.shot("create_name_en");
    running.play("key Escape\nkey Escape\nkey Escape\nwait 2");
    CHECK(windows(running) == 2);
    running.play("key Escape\nwait 2\nkey Up\nkey Up\nkey Return\nwait 3");
    running.shot("wizard_en");
    running.play("key Down\nwait 2");
    running.shot("tomes_en");

    SUBCASE("a tome says where its files are") {
        running.play(click(158, 331));
        CHECK(windows(running) == 3);
        running.shot("tome_info_en");
        running.play("key Return\nwait 3");
        CHECK(windows(running) == 2);
    }
    SUBCASE("the player leaves the program") {
        running.play(left_button + "key Up\nkey Return\nwait 3");
        CHECK(windows(running) == 1);  // who has made the game
        running.shot("credits_original_en");
        running.play("key Return\nwait 3");
        running.shot("credits_port_en");
        CHECK_FALSE(running.lobby()->is_over());

        running.play("click 230 477\nwait 3");
        CHECK(windows(running) == 2);
        CHECK(engine::read_asset("LICENSES.txt"));
        running.shot("licences_en");
        running.play("key PageDown\nkey PageDown\nkey Down\nwait 3");
        running.shot("licences_later_en");
        running.play("key End\nkey PageUp\nkey Down\nwait 3");
        running.shot("licences_last_en");
        running.play("key Escape\nwait 3");
        CHECK(windows(running) == 1);
        running.play("key Return\nwait 3");
        CHECK(running.lobby()->is_over());
    }
}

TEST_CASE("the player makes a new tome") {
    RunningGame running("", l10n::Language::Russian);
    add_character(running, "Nira");
    const auto files = [&] { return running.player_files().list("Tomes").size(); };

    // Three marks of the paper are changed, the story puts two of them back.
    const std::string solo = click(327, 98);
    const std::string veterans = click(437, 164);
    const std::string story = click(400, 230);
    const std::string small = click(327, 278);
    running.play("key Return\nwait 3\n" + solo + veterans + small);
    running.shot("wizard_ru");
    running.play(story);
    running.shot("wizard_story_ru");
    running.play(right_button);
    CHECK(windows(running) == 3);
    CHECK(files() == 2);
    running.play(left_button);
    CHECK(windows(running) == 2);
    running.shot("wizard_done_ru");
    running.play(click(158, 331));
    running.shot("wizard_info_ru");
    running.play("key Return\nwait 3");

    SUBCASE("and plays it") {
        running.play("key Return\nwait 3\nkey Return\nwait 2\n" + right_button);
        const core::Game& game = running.game();
        CHECK(game.tome.name == "Calm Village");
        CHECK(game.map->name == "Calm Village");
        REQUIRE(game.tome.creatures.size() == 1);
        CHECK(game.tome.creatures[0]->name == "Nira");
        running.play("wait 5");
        running.shot("wizard_village_ru");
    }
    SUBCASE("and deletes it") {
        running.play(remove_button);
        running.shot("wizard_delete_ru");
        running.play("key Escape\nwait 3");
        CHECK(files() == 2);
        running.play(remove_button + "key Return\nwait 3");
        CHECK(files() == 0);
        CHECK(windows(running) == 2);
    }
}

TEST_CASE("a party is gathered with the mouse") {
    RunningGame running("");
    add_character(running, "Argos");
    add_character(running, "Nira");
    add_character(running, "Tom", true);
    running.play(open_tome(DragonMerchant));
    CHECK(windows(running) == 3);

    SUBCASE("portraits are dragged, and a double click does the same") {
        running.play("drag " + place(28, 159) + " " + place(331, 79) + "\nwait 3");
        running.shot("gather_mouse_en");
        running.play(first_place("double") + row("double", 0) + right_button);
        REQUIRE(running.game().tome.creatures.size() == 1);
        CHECK(running.game().tome.creatures[0]->name == "Argos");
    }
    SUBCASE("somebody has to obey the player") {
        running.play(right_button);
        CHECK(windows(running) == 4);
        running.shot("gather_nobody_en");
        running.play("key Return\nwait 3");
        CHECK(windows(running) == 3);
    }
    SUBCASE("a character is deleted only after a question") {
        running.play(remove_button);
        running.shot("gather_delete_en");
        running.play("key Escape\nwait 3");
        CHECK(characters(running) == Names{"Argos.rsc", "Nira.rsc", "Tom.rsc"});
        running.play(remove_button + "key Return\nwait 3");
        CHECK(characters(running) == Names{"Nira.rsc", "Tom.rsc"});
    }
    SUBCASE("a character in a tome is let go") {
        running.play(row("double", 2));  // cannot join yet
        running.play(row("click", 2) + remove_button);
        running.shot("gather_release_en");
        running.play("key Return\nwait 3\n" + row("double", 2) + right_button);
        REQUIRE(running.game().tome.creatures.size() == 1);
        CHECK(running.game().tome.creatures[0]->name == "Tom");
    }
}

TEST_CASE("a new character does not replace an old one") {
    RunningGame running("");
    // The seed is always the same, and so is the first name that the window suggests.
    const std::string create =
        "key Down\nkey Down\nkey Return\nwait 3\n" + right_button + right_button + right_button;
    running.play(create + right_button);
    CHECK(windows(running) == 1);
    const Names names = characters(running);
    REQUIRE(names.size() == 1);

    std::string name = names.front().substr(0, names.front().size() - 4);
    running.play("key Return\nwait 3\n" + right_button + right_button + right_button);
    std::string erase;
    for (int i = 0; i < 40; ++i) {
        erase += "key Backspace\n";
    }
    running.play(erase + "type " + name + "\n" + right_button);
    CHECK(windows(running) == 3);
    running.shot("create_taken_en");
    running.play("key Return\nwait 3\ntype X\n" + right_button);
    CHECK(windows(running) == 1);
    CHECK(characters(running).size() == 2);
}

TEST_CASE("the player goes to a world of 2.6.x") {
    const SmallCommunity community("lobby");
    RunningGame running("", l10n::Language::Russian, 1, {}, community.folder());

    SUBCASE("and makes a character there for a tome") {
        running.play("key Return\nwait 3\n");
        running.shot("worlds_first_ru");
        CHECK(running.settings().world == "Roster");
        running.play(world_button);
        running.shot("worlds_second_ru");
        CHECK(running.settings().world == "Community/Roster/Ore");
        // "Lost Mine" is the first, nobody makes new tomes here.
        running.play(right_button + create_button);
        running.shot("worlds_create_ru");
        running.play(right_button + box(1) + right_button + click(166, 331));
        running.shot("worlds_look_ru");
        running.play(right_button + "type Ида\n" + right_button);
        CHECK(characters(running).empty());
        CHECK(running.player_files().list("Community/Roster/Ore") == Names{"Ида.rsc"});
        running.play("key Return\nwait 2\n" + recruit_button);
        running.shot("worlds_gather_ru");
        running.play(right_button);

        const core::Game& game = running.game();
        CHECK(game.tome_folder == "Community/Tomes/Ore/Lost Mine");
        REQUIRE(game.tome.creatures.size() == 2);
        const auto ida = std::find_if(game.tome.creatures.begin(), game.tome.creatures.end(),
                                      [](const auto& member) { return member->name == "Ида"; });
        REQUIRE(ida != game.tome.creatures.end());
        CHECK((*ida)->picture() == "woman.bmp");
        CHECK((*ida)->hp_max == 30);
        CHECK(core::Roster(running.player_files(), "Community/Roster/Ore")
                  .find("Ида")
                  ->on_adventure());
        running.play("wait 5");
        running.shot("worlds_map_ru");
    }
    SUBCASE("and comes back") {
        running.play("key Return\nwait 3\n" + world_button + world_button);
        CHECK(running.settings().world == "Roster");
        // The same row is another tome now.
        running.play("key Down\nkey Down\n" + right_button + recruit_button + right_button);
        CHECK(running.game().tome_folder == "Tomes/The Hunt");
    }
    SUBCASE("and makes a character for later") {
        running.play("key Down\nkey Down\nkey Return\nwait 3\n" + world_button);
        running.shot("worlds_characters_ru");
        running.play(right_button + right_button + right_button + "type Ида\n" + right_button);
        CHECK(running.player_files().list("Community/Roster/Ore") == Names{"Ида.rsc"});
        CHECK(windows(running) == 1);
        CHECK(running.settings().world == "Community/Roster/Ore");
    }
    SUBCASE("and does not find a saved game without its files") {
        core::Game game{core::GameFiles(), *running.lobby(), 1};
        game.player_files = &running.player_files();
        game.tome.name = "Far Away";
        game.tome_folder = "Community/Tomes/Ore/Far Away";
        game.tome_file = "Far Away.tom";
        REQUIRE(core::save_game(game, "Old", 1, ""));
        running.play("key Down\nkey Return\nwait 3\n" + right_button);
        running.shot("worlds_no_tome_ru");
        CHECK(windows(running) == 3);
        running.play("key Return\nwait 3");
        CHECK(windows(running) == 2);
    }
}

TEST_CASE("the player makes a new tome in a world of 2.6.x") {
    Contents contents = small_world();
    contents.merge(small_library());
    const SmallCommunity community("lobby", contents);
    RunningGame running("", l10n::Language::Russian, 1, {}, community.folder());
    const std::string solo = click(327, 98);
    running.play("key Return\nwait 3\n" + world_button + solo);
    running.shot("worlds_wizard_ru");
    running.play(right_button);
    CHECK(windows(running) == 3);
    CHECK(running.player_files().list("Tomes").empty());
    const Names files = running.player_files().list("Community/Tomes/Ore");
    REQUIRE(files.size() == 2);

    SUBCASE("and one hero plays it") {
        running.play(recruit_button);
        running.shot("worlds_wizard_party_ru");
        running.play(right_button + "wait 5");
        running.shot("worlds_camp_ru");
        const core::Game& game = running.game();
        CHECK(game.tome.name == "Camp");
        CHECK(game.tome_folder == "Community/Tomes/Ore/" + files[0].substr(0, files[0].find('/')));
        CHECK(game.map->name == "Camp");
        CHECK(game.tome.creatures.size() == 1);
        CHECK(game.rules.hp_per_level == 7);
    }
    SUBCASE("which is not in other worlds") {
        running.play(left_button);
        CHECK(windows(running) == 2);
        running.shot("worlds_tomes_ru");
        running.play(remove_button + "key Return\nwait 3");
        CHECK(running.player_files().list("Community/Tomes/Ore").empty());
        running.play(world_button + right_button);  // the wizard of 2004 has the story of 2004
        CHECK(running.settings().world == "Roster");
        CHECK(running.player_files().list("Tomes").size() == 2);
        running.play(recruit_button + right_button);
        CHECK(running.game().tome.name == "Calm Village");
    }
}

TEST_CASE("a tome of 2.6.x begins from the command line by its folder") {
    const SmallCommunity community("lobby");
    {
        RunningGame running("The Hunt", l10n::Language::English, 1, {}, community.folder());
        CHECK(running.game().tome_folder == "Tomes/The Hunt");
    }
    RunningGame running("Community/Tomes/Ore/The Hunt", l10n::Language::English, 1, {},
                        community.folder());
    CHECK(running.game().tome_folder == "Community/Tomes/Ore/The Hunt");
    CHECK(running.game().tome.creatures.size() == 2);
}

TEST_CASE("the menu opens again after a tome") {
    RunningGame running("");
    add_character(running, "Nira");
    running.play(open_tome(DragonMerchant) + "key Return\nwait 2\n" + right_button);
    core::Game& game = running.game();
    game.tome.creatures[0]->experience = 77;
    running.skip_introduction();
    core::Task<> leave = core::go_to_map(game, {});
    leave.start();
    running.play("wait 3");
    REQUIRE(running.lobby() != nullptr);
    CHECK(windows(running) == 1);
    const core::CreaturePtr nira = core::Roster(running.player_files()).find("Nira");
    REQUIRE(nira);
    CHECK(nira->experience == 77);
    CHECK_FALSE(nira->on_adventure());
}
