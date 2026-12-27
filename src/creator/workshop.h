// All windows of the editor and what its main menu does.
#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/player_files.h"
#include "core/task.h"
#include "creator/desk.h"
#include "creator/dialogs.h"
#include "creator/files_window.h"
#include "creator/library_window.h"
#include "creator/memory.h"
#include "creator/parcel.h"
#include "creator/search_window.h"
#include "creator/sheets.h"
#include "creator/trees.h"
#include "creator/unsaved.h"
#include "creator/wizard_dialog.h"
#include "engine/file_dialog.h"

namespace ors::creator {

class Workshop {
public:
    /// The dialog belongs to the caller, it opens the windows of the system.
    Workshop(const Gui& gui, core::GameFiles game, core::PlayerFiles& own, Memory& memory,
             Gallery::Settings settings, engine::FileDialog& file_dialog);

    /// Draws everything, once per frame.
    void frame();

    /// The author wants to leave, a question about unsaved changes may follow.
    void leave();
    bool is_over() const { return is_over_; }

    /// "The Hunt*" if there is something to save.
    std::string title() const;

    /// Opens a tome without questions: "The Hunt", "Tomes/The Hunt" or the full name of the file.
    /// False if there is no such tome or it is damaged.
    bool open(const std::string& name);

    /// The author has let these files fall into the window: a package opens, objects go into the
    /// library, the others into the tome.
    void take_files(std::vector<std::string> paths);

    /// If an editor has fallen, the author can go on with its tome.
    void offer_copies();
    /// Something is not saved yet, and there is no copy of it. Frames must not stop until then.
    bool needs_copy() const { return seconds_without_copy_ > 0; }

    /// Where the folder of the author is on the disk, with "/" at the end.
    void set_own_folder(std::string path) { own_folder_ = std::move(path); }
    /// Shows a folder on the disk. Without it the menu does not offer that.
    void set_folder_viewer(std::function<void(const std::string& path)> viewer) {
        view_folder_ = std::move(viewer);
    }

    /// Begins the tome from this folder in the game. Returns the reason if the game cannot start.
    /// Without it the menu does not offer that.
    void set_game(std::function<std::string(const std::string& folder)> start) {
        start_game_ = std::move(start);
    }

    Desk& desk() { return desk_; }
    Trees& trees() { return trees_; }
    Sheets& sheets() { return sheets_; }
    LibraryWindow& library() { return library_; }
    SearchWindow& search() { return search_; }
    FilesWindow& files() { return files_; }

private:
    void draw_menu_bar();
    void draw_file_menu();
    void draw_edit_menu();
    void draw_search_menu();
    void draw_options_menu();
    void take_global_keys();
    /// What windows want and only a rule can do.
    void fulfil_wishes();
    /// Returns the place for tabs in the middle.
    ImGuiID arrange_windows();

    /// The editor can fall at any time, so changes that are not saved go into a copy.
    void follow_changes();
    void write_copy();

    /// Only one at a time: the author has to answer all its questions first.
    void run(core::Task<> rule);
    bool open_file(const std::string& folder, const std::string& file);

    // Rules of the main menu.
    core::Task<> make_tome();
    core::Task<> make_tome_with_wizard();
    core::Task<> choose_tome();
    core::Task<> open_known(std::string name);
    core::Task<> save_tome(bool as_new);
    core::Task<> play_tome();
    core::Task<> save_to_library(Path place);
    core::Task<> remove_from_library(LibraryFile file);
    /// Objects of other authors and archives with them. Without paths the author chooses the files
    /// first.
    core::Task<> fill_library(std::vector<std::string> paths);
    core::Task<> put_into_library(Parcel parcel);
    /// Without paths the author chooses the files first.
    core::Task<> add_files(FileRequest request, std::vector<std::string> paths);
    /// The author has a film that the game cannot show, and it can be changed into one that it can.
    core::Task<> explain_films(std::string path);
    core::Task<> remove_file(FileOfTome file);
    core::Task<> pack_tome();
    core::Task<> open_package(std::string path);
    /// Shows what fallen editors have left.
    core::Task<> open_copy();
    core::Task<> show_about();
    core::Task<> finish();
    /// Asks about unsaved changes. False if the author has changed their mind.
    core::Task<bool> may_leave();
    core::Task<bool> save(bool as_new);
    /// Saves only what has changed. False if the author has changed their mind.
    core::Task<bool> put_on_disk();
    core::Task<> say(std::string text);
    /// Full names of files on the computer. None if the author has changed their mind.
    core::Task<std::vector<std::string>> choose_files(std::string title,
                                                      engine::FileDialog::Filter filter, bool many);
    /// The name that the file gets in the tome, empty if it must not come there.
    core::Task<std::string> choose_name(core::Asset kind, std::string name, std::string bytes);
    /// Writes a package where the author wants it. Empty if that has not happened.
    core::Task<std::string> write_package(std::string name, std::string bytes);

    const Gui& gui_;
    Memory& memory_;
    const Gallery::Settings settings_;
    Desk desk_;
    Trees trees_;
    Sheets sheets_;
    LibraryWindow library_;
    SearchWindow search_;
    FilesWindow files_;
    engine::FileDialog& file_dialog_;
    std::string library_folder_;  // where the author has put the last object
    // It keeps what the author has chosen: the next tome may turn out better.
    std::unique_ptr<WizardDialog> wizard_;
    std::vector<LibraryFile> wizard_library_;  // that it knows
    std::vector<std::string> shelves_;         // where a new tome can be
    std::string own_folder_;
    std::function<void(const std::string& path)> view_folder_;
    std::function<std::string(const std::string& folder)> start_game_;
    bool is_over_ = false;
    bool forgets_layout_ = false;

    UnsavedCopies copies_;
    Desk::Moment copied_;             // the last moment that is in the copy
    float seconds_without_copy_ = 0;  // since something else has changed
    std::uint32_t tome_on_disk_ = 0;  // when the changes began, see UnsavedTome::on_disk
    bool has_found_copies_ = false;

    core::Scheduler scheduler_;
    Dialogs dialogs_;
    core::Task<> rule_;  // the last member: it uses the others until its end
};

}  // namespace ors::creator
