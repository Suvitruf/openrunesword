// The editor falls, and the author goes on with a copy of what was not saved.
#include <SDL3/SDL.h>
#include <doctest/doctest.h>
#include <imgui_internal.h>

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "app/player_folder.h"
#include "core/files.h"
#include "core/model/model.h"
#include "creator/objects.h"
#include "creator/unsaved.h"
#include "data_files.h"
#include "running_editor.h"
#include "small_world.h"
#include "temp_folder.h"

namespace core = ors::core;
using namespace ors::creator;
using namespace ors::tests;

using Names = std::vector<std::string>;

namespace {

/// So long that there is a copy of every change.
constexpr const char* a_while = "\nwait 610";

/// Editors one after another, with the same folder of the author. None of them is closed as it
/// should be, unless a test does it.
class Author {
public:
    explicit Author(ors::l10n::Language language = ors::l10n::Language::English)
        : disk("recovery") {
        options_.language = language;
        options_.player_folder = disk.path("player");
    }

    RunningEditor& start(const std::string& tome = {}) {
        editor_.reset();
        options_.tome = tome;
        return editor_.emplace(options_);
    }
    /// The window is closed, and this is the answer to the question that comes then.
    void close(const std::string& answer = {}) {
        SDL_Event event{};
        event.type = SDL_EVENT_QUIT;
        editor_->send(event);
        editor_->play(answer.empty() ? "wait 2" : "wait 3\nclick " + answer);
        CHECK(editor_->workshop().is_over());
        editor_.reset();
    }

    ors::app::PlayerFolder files() const {
        return ors::app::PlayerFolder(options_.player_folder + "/");
    }
    /// Without the files that show which editors run.
    std::size_t copies() const {
        Names names = files().list("Unsaved");
        std::erase_if(names, [](const std::string& name) { return !name.ends_with(".zip"); });
        return names.size();
    }

    const TempFolder disk;

private:
    ors::app::Options options_;
    std::optional<RunningEditor> editor_;
};

bool is_asked() { return ImGui::GetTopMostPopupModal() != nullptr; }

/// A change that the author has made with a window.
void describe(RunningEditor& editor, const std::string& words) {
    editor.tome().comments = words;
    editor.document().touch({});
    editor.play("wait 1");
}

std::map<std::string, std::string> contents(RunningEditor& editor) {
    return editor.document().files_as("a.tom");
}

}  // namespace

TEST_CASE("The author goes on where the editor has fallen") {
    Author author;
    RunningEditor* editor = &author.start("The Hunt");
    CHECK_FALSE(is_asked());
    editor->desk().open({});
    editor->play("wait 3\nset field.name The Long Hunt");
    const auto copy = editor->tome().areas[0]->plot->maps[0];
    copy->name = "A longer way";
    editor->document().touch({{Kind::Area, editor->tome().areas[0]->index}});
    editor->play("wait 300");
    CHECK(author.copies() == 0);  // the author would not notice that so much is lost
    editor->play("wait 310");
    CHECK(author.copies() == 1);
    const auto before = contents(*editor);

    editor = &author.start();
    CHECK(is_asked());
    editor->shot("unsaved");
    editor->play("click button.open\nwait 3");
    CHECK_FALSE(is_asked());
    CHECK(contents(*editor) == before);
    CHECK(editor->tome().name == "The Long Hunt");
    CHECK(editor->document().folder() == "Tomes/The Hunt");
    CHECK(editor->workshop().title() == "The Long Hunt*");
    CHECK(author.copies() == 1);  // this editor may fall too

    // The tome of the game stays as it is, so the author has to find another name.
    editor->play("key ctrl+s\nwait 3\nset save_as.name Long Hunt");
    CHECK(editor->workshop().title() == "The Long Hunt");
    CHECK(author.files().read("Tomes/Long Hunt/Long Hunt.tom"));
    CHECK(author.copies() == 0);
    author.close();
    CHECK(author.files().list("Unsaved").empty());
    author.start();
    CHECK_FALSE(is_asked());
}

TEST_CASE("A tome that nobody has saved comes back with its new files") {
    Author author(ors::l10n::Language::Russian);
    RunningEditor* editor = &author.start();
    const std::string picture = bmp(32, 32, "\x10\x10\xC0");
    editor->drop({author.disk.write("Miller.bmp", picture)});
    CHECK(editor->desk().is_brought("Miller.bmp"));
    CHECK(editor->workshop().title().ends_with("*"));
    editor->play(a_while);
    CHECK(author.copies() == 1);
    editor->tome().name = "Мельница";
    editor->document().touch({});
    editor->play(a_while);
    const auto before = contents(*editor);

    editor = &author.start();
    editor->shot("unsaved_ru");
    editor->play("click button.open\nwait 3");
    CHECK(contents(*editor) == before);
    CHECK(editor->document().folder().empty());
    CHECK(editor->desk().added_files() == std::set<std::string>{"Miller.bmp"});
    const std::string found = core::find_asset(editor->desk().files(), core::Asset::Creature,
                                               editor->desk().folder(), "Miller.bmp");
    CHECK(editor->desk().files().read(found) == picture);
    editor->play("key ctrl+s\nwait 3\nset save_as.name Mill");
    CHECK(author.files().list("Tomes") ==
          Names{"Mill/Mill.tom", "Mill/Mill1.rsa", "Mill/Miller.bmp"});
    CHECK(author.files().read("Tomes/Mill/Miller.bmp") == picture);
    CHECK(author.copies() == 0);
}

TEST_CASE("A long text is not lost while the author still writes it") {
    Author author;
    RunningEditor* editor = &author.start();
    editor->desk().open({});
    editor->play("wait 3\nclick tome.comments\ntype Once upon a time" + std::string(a_while));
    CHECK_FALSE(editor->document().is_finished());
    CHECK(author.copies() == 1);
    editor = &author.start();
    editor->play("click button.open\nwait 3");
    CHECK(editor->tome().comments == "Once upon a time");
}

TEST_CASE("There is no copy if there is nothing to save") {
    Author author;
    RunningEditor* editor = &author.start();
    editor->play(a_while);
    CHECK(author.copies() == 0);
    describe(*editor, "A mill at the river.");
    editor->play(a_while);
    CHECK(author.copies() == 1);
    editor->play("key ctrl+z\nwait 2");
    CHECK(author.copies() == 0);  // as it was
    editor->play("key ctrl+y" + std::string(a_while));
    CHECK(author.copies() == 1);

    // The author does not want these changes.
    editor->play("key ctrl+n\nwait 3\nclick button.forget\nwait 2");
    CHECK(author.copies() == 0);
    describe(*editor, "A mill in the hills.");
    editor->play(a_while);
    author.close("button.forget");
    CHECK(author.files().list("Unsaved").empty());

    // The system closes the window and may not wait for the answer.
    editor = &author.start();
    CHECK_FALSE(is_asked());
    describe(*editor, "A mill at the lake.");
    CHECK(author.copies() == 0);
    SDL_Event event{};
    event.type = SDL_EVENT_QUIT;
    editor->send(event);
    CHECK(author.copies() == 1);
    editor = &author.start();
    editor->play("click button.open\nwait 3");
    CHECK(editor->tome().comments == "A mill at the lake.");
}

TEST_CASE("The author decides later") {
    Author author;
    RunningEditor* editor = &author.start();
    describe(*editor, "A mill at the river.");
    editor->play(a_while);
    editor = &author.start("The Hunt");
    CHECK(is_asked());
    editor->play("click button.later\nwait 2");
    CHECK_FALSE(is_asked());
    CHECK(editor->tome().name == "The Hunt");
    CHECK(author.copies() == 1);

    // The menu shows it again.
    editor->play(
        "click menu.file\nwait 2\nclick menu.unsaved\nwait 3\nclick button.delete\nwait 3");
    editor->shot("unsaved_delete");
    editor->play("click button.cancel\nwait 3");
    CHECK(is_asked());
    editor->play("click button.delete\nwait 3\nclick button.delete\nwait 3");
    CHECK_FALSE(is_asked());
    CHECK(author.files().list("Unsaved").empty());
    CHECK(editor->tome().name == "The Hunt");

    // Damaged copies are good for nothing.
    author.files().write("Unsaved/1800000000.zip", "PK");
    editor = &author.start();
    CHECK(is_asked());
    editor->shot("unsaved_damaged");
    editor->play("click button.delete\nwait 3");
    CHECK_FALSE(is_asked());
    CHECK(author.files().list("Unsaved").empty());
}

TEST_CASE("The author hears that the tome has been saved after the copy") {
    Author author;
    RunningEditor* editor = &author.start();
    editor->tome().name = "Mill";
    describe(*editor, "A mill at the river.");
    editor->play("key ctrl+s\nwait 3\nset save_as.name Mill");
    describe(*editor, "A mill in the hills.");
    editor->play(a_while);

    editor = &author.start("Mill");
    const float height = ImGui::GetTopMostPopupModal()->Size.y;
    editor->play("click button.later\nwait 2");
    CHECK(editor->tome().comments == "A mill at the river.");
    describe(*editor, "A mill at the lake.");
    editor->play("key ctrl+s\nwait 2");
    author.close();

    editor = &author.start("Mill");
    editor->play("point unsaved.is_outdated");
    CHECK(ImGui::GetTopMostPopupModal()->Size.y > height);  // there were no such words before
    editor->shot("unsaved_outdated");
    editor->play("click button.open\nwait 3");
    CHECK(editor->tome().comments == "A mill in the hills.");
    editor->play("key ctrl+s\nwait 2");
    CHECK(author.copies() == 0);
}

TEST_CASE("Two editors do not disturb each other") {
    Author author;
    ors::app::PlayerFolder folder = author.files();
    UnsavedCopies other(folder);
    REQUIRE(other.write({.name = "Mill",
                         .shelf = "Tomes",
                         .file = "Mill.tom",
                         .files = {{"Mill.tom", "a tome"}},
                         .time = 1'800'000'000}));
    RunningEditor& editor = author.start();
    CHECK_FALSE(is_asked());
    describe(editor, "A lighthouse.");
    editor.play(a_while);
    CHECK(author.copies() == 2);
    editor.play("key ctrl+n\nwait 3\nclick button.forget\nwait 2");
    CHECK(author.copies() == 1);
    CHECK(folder.read("Unsaved/1800000000.zip"));
}

TEST_CASE("A copy for a world that is not connected waits") {
    Author author;
    {
        ors::app::PlayerFolder folder = author.files();
        REQUIRE(UnsavedCopies(folder).write({.name = "Mill",
                                             .shelf = "Community/Tomes/Eternia",
                                             .file = "Mill.tom",
                                             .files = {{"Mill.tom", "a tome"}},
                                             .time = 1'800'000'000}));
    }
    RunningEditor& editor = author.start();
    editor.play("click button.open\nwait 3");
    editor.shot("unsaved_no_world");
    editor.play("click button.ok\nwait 3");
    CHECK_FALSE(is_asked());
    CHECK(author.copies() == 1);
}
