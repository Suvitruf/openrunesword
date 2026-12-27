// Files of a tome in the editor: what is missing, new files from the disk, and packages for other
// computers.
#include <SDL3/SDL.h>
#include <doctest/doctest.h>
#include <imgui.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "app/game_folder.h"
#include "core/game/tome_package.h"
#include "core/model/model.h"
#include "creator/library.h"
#include "creator/objects.h"
#include "creator/tome_files.h"
#include "data_files.h"
#include "engine/storage.h"
#include "running_editor.h"
#include "small_world.h"
#include "temp_folder.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using enum Kind;
using Names = std::vector<std::string>;

namespace {

Path first_map(RunningEditor& editor) {
    const auto& area = editor.tome().areas[0];
    return {{Area, area->index}, {Map, area->plot->maps[0]->index}};
}

/// A new tome with one encounter and one thing in it, its window is open.
struct Keeper : RunningEditor {
    explicit Keeper(ors::l10n::Language language = ors::l10n::Language::English)
        : RunningEditor({}, {}, language) {
        thing = *document().add(*document().add(first_map(*this), Encounter), Item);
        document().commit();
        desk().open(thing);
        play("wait 3");
    }

    std::shared_ptr<core::Item> item() { return document().find(thing).as<core::Item>(); }
    /// How the tome sees this file, empty if it does not.
    std::string find(core::Asset kind, const std::string& name) {
        return core::find_asset(desk().files(), kind, desk().folder(), name);
    }
    void save_as(const std::string& name) {
        play("key ctrl+shift+s\nwait 2\nset save_as.name " + name);
    }

    Path thing;
};

std::string in_quotes(const std::string& text) { return '"' + text + '"'; }

/// One second of a picture, a half more of a tone. See movie_test.cpp.
std::string film_with_sound() { return std::string(ORS_SOURCE_DIR) + "/tests/films/tone.mpg"; }

Names missing_files(Desk& desk) {
    Names names;
    for (const FileOfTome& file : files_of_tome(desk.files(), desk.document(), desk.folder())) {
        if (file.is_missing()) {
            names.push_back(file.name);
        }
    }
    return names;
}

}  // namespace

TEST_CASE("A field takes a file from the disk") {
    const TempFolder disk("files_window");
    const std::string picture = bmp(32, 32, "\x10\x10\xC0");
    const std::string path = disk.write("Red Stone.bmp", picture);
    Keeper editor;
    editor.play("click item.picture\nwait 2");
    editor.shot("files_chooser");
    editor.play("click file.add\nanswer " + in_quotes(path) + "\nwait 4");
    CHECK(editor.item()->picture == "Red Stone.bmp");
    CHECK(editor.document().can_undo());
    CHECK(editor.memory().folder == path.substr(0, path.rfind('/')));

    // The tome is new, so the file waits for it.
    CHECK_FALSE(editor.find(core::Asset::Item, "red stone.bmp").empty());
    CHECK(editor.player_files().list("Tomes").empty());
    editor.save_as("Stones");
    CHECK(editor.player_files().read("Tomes/Stones/Red Stone.bmp") == picture);
    CHECK(editor.find(core::Asset::Item, "red stone.bmp") == "Tomes/Stones/Red Stone.bmp");

    // Nothing happens if the author changes their mind.
    editor.play("click item.picture\nwait 2\nclick file.add\nanswer \"\"\nwait 3");
    CHECK(editor.item()->picture == "Red Stone.bmp");
}

TEST_CASE("New files are written at once if the tome is the author's own") {
    const TempFolder disk("files_window");
    const std::string first = disk.write("Stone.bmp", bmp(32, 32, "\x10\x10\xC0"));
    Keeper editor(ors::l10n::Language::Russian);
    editor.save_as("Stones");
    editor.drop({first});
    editor.play("wait 4\nclick \"row Stone.bmp\"\nwait 2");
    editor.shot("files_added");
    CHECK(editor.workshop().files().is_open());
    CHECK(editor.player_files().read("Tomes/Stones/Stone.bmp") == disk.read("Stone.bmp"));

    // Another file with this name comes only after a question.
    const std::string other = bmp(16, 16, "\x10\xC0\x10");
    disk.write("Stone.bmp", other);
    editor.drop({first});
    editor.play("wait 3");
    editor.shot("files_replace");
    editor.play("click button.cancel\nwait 2");
    CHECK(editor.player_files().read("Tomes/Stones/Stone.bmp") != other);
    editor.drop({first});
    editor.play("wait 3\nclick button.replace\nwait 2");
    CHECK(editor.player_files().read("Tomes/Stones/Stone.bmp") == other);

    editor.play("click \"row Stone.bmp\"\nclick files.remove\nwait 3");
    editor.shot("files_remove");
    editor.play("click button.delete\nwait 2");
    CHECK(editor.player_files().list("Tomes/Stones") == Names{"Stones.tom", "Stones1.rsa"});
}

TEST_CASE("The game must find the new file, not its own one with the same name") {
    const TempFolder disk("files_window");
    Keeper editor;
    const auto sounds = core::list_assets(editor.desk().files(), core::Asset::Sound, "Tomes/");
    REQUIRE_FALSE(sounds.empty());
    const std::string& known = sounds[0];
    const std::string stem = known.substr(0, known.rfind('.'));
    // The game looks for sounds in its own folder first.
    const auto other = editor.desk().files().read(editor.find(core::Asset::Sound, sounds[1]));
    const std::string path = disk.write(known, *other);
    editor.drop({path});
    editor.play("wait 3");
    CHECK(editor.desk().added_files() ==
          std::set<std::string>{stem + " 2" + known.substr(stem.size())});
    editor.drop({path});
    editor.play("wait 3");
    CHECK(editor.desk().added_files().size() == 1);

    // The same sound is not needed twice.
    const auto bytes = editor.desk().files().read(editor.find(core::Asset::Sound, known));
    editor.drop({disk.write(known, *bytes)});
    editor.play("wait 3");
    CHECK(editor.desk().added_files().size() == 1);
}

TEST_CASE("The game cannot read all files") {
    const TempFolder disk("files_window");
    Keeper editor;
    editor.drop({disk.write("Stone.png", "png")});
    editor.play("wait 3");
    editor.shot("files_wrong");
    editor.play("click button.ok");
    CHECK(editor.desk().added_files().empty());
    editor.drop({disk.path("No such file.bmp")});
    editor.play("wait 3\nclick button.ok");
    CHECK(editor.desk().added_files().empty());
    // What is inside matters too.
    editor.drop({disk.write("Stone.bmp", "png"), disk.write("Stone.wav", "RIFF"),
                 disk.write("Song.mp3", "mp3"), disk.write("Song.mid", "MThd")});
    editor.play("wait 3\nclick button.ok");
    CHECK(editor.desk().added_files().empty());
    editor.drop({disk.write("Read me.txt", "A tome about stones")});
    editor.play("wait 3");
    CHECK(editor.desk().added_files() == std::set<std::string>{"Read me.txt"});
}

TEST_CASE("The author hears how to make a film for the game") {
    const TempFolder disk("files_window");
    Keeper editor(ors::l10n::Language::Russian);
    std::string later = read_file(film_with_sound());
    later[4] = '\x44';  // so MPEG-2 begins
    const std::string path = disk.write("Waves.mpg", later);
    editor.drop({disk.write("Beach.mp4", "ftyp"), path});
    editor.play("wait 3");
    editor.shot("files_wrong_film");
    editor.play("click button.copy_command\nwait 2");
    const std::string command = ImGui::GetClipboardText();
    CHECK(command.starts_with("ffmpeg -i \"" + disk.path("Beach.mp4") + "\" "));
    CHECK(command.ends_with(" \"" + disk.path("Beach.mpg") + "\""));
    editor.play("click button.ok\nwait 2");  // the other one has only a line
    editor.drop({path});
    editor.play("wait 3\nclick button.copy_command\nwait 2");
    CHECK(
        std::string(ImGui::GetClipboardText()).ends_with(" \"" + disk.path("Waves 2.mpg") + "\""));
    // A name must not become a command.
    editor.drop({disk.write("$(reboot).mp4", "ftyp")});
    editor.play("wait 3\nclick button.copy_command\nwait 2");
    const std::string harmless = ImGui::GetClipboardText();
    CHECK(harmless.starts_with("ffmpeg -i \"film.mp4\" "));
    CHECK(harmless.ends_with(" \"film.mpg\""));
    CHECK(editor.desk().added_files().empty());
}

TEST_CASE("Films and music play in the list") {
    const TempFolder disk("files_window");
    Keeper editor;
    editor.drop(
        {disk.write("Waves.mpg", read_file(film_with_sound())),
         disk.write("Song.ogg", *ors::engine::read_asset("music/map/Temple of the Manes.ogg"))});
    editor.play("wait 3\nclick \"row Waves.mpg\"\nwait 3");
    editor.shot("files_film");
    const auto plays = [&](core::Asset kind, const char* name) {
        return editor.desk().gallery().is_playing(kind, name);
    };
    CHECK_FALSE(plays(core::Asset::Video, "Waves.mpg"));
    editor.play("click files.play\nwait 45");
    CHECK(plays(core::Asset::Video, "waves.mpg"));
    editor.shot("files_film_plays");
    editor.play("wait 60");  // a second and a half in all
    CHECK_FALSE(plays(core::Asset::Video, "Waves.mpg"));

    editor.play("click \"row Song.ogg\"\nwait 2\nclick files.play\nwait 200");
    CHECK(plays(core::Asset::Music, "Song.ogg"));
    editor.shot("files_music_plays");
    editor.play("click files.stop\nwait 2");
    CHECK_FALSE(plays(core::Asset::Music, "Song.ogg"));
}

TEST_CASE("The original has films that the game replaces") {
    RunningEditor editor("The Hunt");
    std::map<std::string, FileOfTome> files;
    for (const FileOfTome& file :
         files_of_tome(editor.desk().files(), editor.document(), editor.desk().folder())) {
        files[file.name] = file;
    }
    REQUIRE(files.contains("chest.avi"));
    CHECK(files["chest.avi"].path == "Tomes/The Hunt/chest.avi");
    CHECK(files["chest.avi"].instead == "Data/Video/chest.mpg");
    CHECK_FALSE(files["chest.avi"].is_trouble());
    REQUIRE(files.contains("chest.mpg"));
    CHECK(files["chest.mpg"].path == "Data/Video/chest.mpg");
    CHECK(files["chest.mpg"].uses.size() == files["chest.avi"].uses.size());
    editor.play(
        "key ctrl+shift+f\nwait 4\nclick \"files filter\"\ntype chest\nwait 2\n"
        "click \"row chest.avi\"\nwait 2");
    editor.shot("files_replaced");
    editor.play("click \"row chest.mpg\"\nwait 2");
    editor.shot("files_our_film");
}

TEST_CASE("The game can read every file that the editor offers") {
    const core::GameFiles files = ors::app::open_game_folder({}, community_data().generic_string());
    for (const std::string folder : {"Tomes/The Hunt", "Community/Tomes/Eternia/The Hunt"}) {
        for (const core::Asset kind :
             {core::Asset::Creature, core::Asset::Item, core::Asset::Tiles, core::Asset::Wallpaper,
              core::Asset::Effect, core::Asset::CutScene, core::Asset::Sound, core::Asset::Music,
              core::Asset::Video}) {
            for (const std::string& name : core::list_assets(files, kind, folder)) {
                const auto bytes = files.read(core::find_asset(files, kind, folder, name));
                CAPTURE(folder);
                CAPTURE(name);
                REQUIRE(bytes);
                CHECK(is_good_file(kind, *bytes));
            }
        }
    }
}

TEST_CASE("The list shows what is missing, and the author can show it") {
    const TempFolder disk("files_window");
    const std::string music =
        disk.write("Vivaldi.ogg", *ors::engine::read_asset("music/map/Temple of the Manes.ogg"));
    RunningEditor editor("The Hunt");
    editor.play("key ctrl+shift+f\nwait 4");
    editor.shot("files_all");
    editor.play("click files.show\nclick files.troubles\nwait 2\nclick \"row spring.mid\"\nwait 2");
    editor.shot("files_missing");
    REQUIRE(missing_files(editor.desk()) == Names{"spring.mid"});
    // Double click opens the script that needs it.
    editor.play("double \"use 1\"\nwait 4");
    CHECK(editor.document().find(editor.desk().chosen().place).as<core::Trigger>());
    CHECK(editor.workshop().sheets().count() == 1);
    editor.play("key ctrl+w\nwait 2\nclick \"row spring.mid\"\nclick files.find\nanswer " +
                in_quotes(music) + "\nwait 4");
    // The script still says "spring.mid", and the game finds the new file.
    CHECK(missing_files(editor.desk()).empty());
    CHECK(editor.desk().is_brought("spring.ogg"));
    CHECK(core::find_asset(editor.desk().files(), core::Asset::Music, editor.desk().folder(),
                           "spring.mid")
              .ends_with("/spring.ogg"));
    CHECK(editor.document().is_saved());  // the tome itself is the same
    editor.play("key ctrl+shift+s\nwait 2\nset save_as.name Spring");
    CHECK(editor.player_files().read("Tomes/Spring/spring.ogg") == disk.read("Vivaldi.ogg"));
}

TEST_CASE("A package goes to another computer") {
    const TempFolder disk("files_window");
    const std::string package = disk.path("Stones for you.zip");
    const std::string picture = bmp(32, 32, "\x10\x10\xC0");
    {
        Keeper editor;
        editor.play("click item.picture\nwait 2\nclick file.add\nanswer " +
                    in_quotes(disk.write("Red Stone.bmp", picture)) + "\nwait 4");
        // A tome that is not saved asks for its name first.
        editor.play(
            "click menu.file\nclick menu.pack\nwait 3\nset save_as.name Stones\n"
            "answer " +
            in_quotes(disk.path("Stones for you")) + "\nwait 4");
        editor.shot("pack_done");
        editor.play("click button.ok");
        REQUIRE(disk.has("Stones for you.zip"));
    }
    {
        RunningEditor editor;
        editor.play("click menu.file\nclick menu.open_package\nanswer " + in_quotes(package) +
                    "\nwait 4");
        CHECK(editor.document().folder() == "Tomes/Stones");
        CHECK(editor.player_files().list("Tomes") ==
              Names{"Stones/Red Stone.bmp", "Stones/Stones.tom", "Stones/Stones1.rsa"});
        CHECK(missing_files(editor.desk()).empty());
        CHECK(editor.player_files().read("Tomes/Stones/Red Stone.bmp") == picture);

        // Once more: the tome is there already.
        editor.player_files().write("Tomes/Stones/Old2.rsa", "x");
        editor.play("click menu.file\nclick menu.open_package\nanswer " + in_quotes(package) +
                    "\nwait 4");
        editor.shot("package_taken");
        editor.play("click button.replace\nwait 3");
        CHECK(editor.player_files().list("Tomes").size() == 3);
        CHECK(editor.document().folder() == "Tomes/Stones");
    }
}

TEST_CASE("Something is wrong with a package") {
    const TempFolder disk("files_window");
    Keeper editor;
    editor.play("key ctrl+shift+s\nwait 2\nset save_as.name Mine");
    editor.drop({disk.write("Broken.zip", "PK, but nothing more")});
    editor.play("wait 3");
    editor.shot("package_damaged");
    editor.play("click button.ok");
    CHECK(editor.document().folder() == "Tomes/Mine");
    // Its world is not here.
    const core::TomePackage foreign{.folder = "Community/Tomes/Eternia/Far",
                                    .file = "Far.tom",
                                    .files = {{"Far.tom", core::to_bytes(editor.tome())}}};
    editor.drop({disk.write("Far.zip", core::write_package(foreign))});
    editor.play("wait 3");
    editor.shot("package_no_world");
    editor.play("click button.ok");
    CHECK(editor.document().folder() == "Tomes/Mine");
}

TEST_CASE("The author hears about files that the package cannot have") {
    const TempFolder disk("files_window");
    RunningEditor editor("The Hunt");
    // It is a tome of the game, and nothing is different: no reason to save it.
    editor.play("click menu.file\nclick menu.pack\nwait 3");
    editor.shot("pack_missing");
    editor.play("click button.show_files\nwait 3\nclick \"row spring.mid\"");
    CHECK(editor.workshop().files().is_open());
    editor.play("click menu.pack\nwait 3\nclick button.pack\nanswer " +
                in_quotes(disk.path("Hunt.zip")) + "\nwait 4\nclick button.ok");
    const auto package = core::read_package(disk.read("Hunt.zip"), editor.desk().files());
    REQUIRE(package);
    CHECK(package->folder == "Tomes/The Hunt");
    CHECK(package->files.contains("chest.avi"));
    CHECK(editor.player_files().list("Tomes").empty());
}

TEST_CASE("A tome of 2.6.x goes to a computer without it" * doctest::skip(!has_community_data())) {
    const TempFolder disk("files_window");
    const std::string package = disk.path("Guest.zip");
    Names brought;
    {
        RunningEditor editor({}, community_data().generic_string());
        const Path den = *editor.document().add(first_map(editor), Encounter);
        for (const LibraryFile& file : editor.desk().library()) {
            if (file.kind == Creature && file.shelf == LibraryFile::Shelf::Community &&
                editor.desk().added_files().empty()) {
                const Object guest = read_library(editor.desk().files(), file);
                if (files_to_take(editor.desk().files(), needs_of(guest), file.place(), "Tomes/")
                        .size() > 1) {
                    editor.desk().insert(den, {guest, file.place()});
                    break;
                }
            }
        }
        editor.play(
            "click menu.file\nclick menu.pack\nwait 3\nset save_as.name "
            "Guest\nanswer " +
            in_quotes(package) + "\nwait 4\nclick button.ok");
        brought = editor.player_files().list("Tomes/Guest");
        REQUIRE(brought.size() > 3);
    }
    RunningEditor editor;
    editor.drop({package});
    CHECK(editor.document().folder() == "Tomes/Guest");
    CHECK(editor.player_files().list("Tomes/Guest") == brought);
    CHECK(missing_files(editor.desk()).empty());
}
