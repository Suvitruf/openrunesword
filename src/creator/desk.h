// What all windows of the editor share: the tome that lies on the desk, the object that the author
// has chosen and the last copies.
#pragma once

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "core/files.h"
#include "core/player_files.h"
#include "core/ruleset.h"
#include "creator/document.h"
#include "creator/gallery.h"
#include "creator/gui.h"
#include "creator/library.h"
#include "creator/memory.h"
#include "creator/objects.h"
#include "creator/unsaved.h"

namespace ors::creator {

/// A line of the trees: an object, a folder with the parts of one kind, or the picture of a map.
struct Line {
    Path place{};                  // of the object, or of the owner of the folder
    std::optional<Kind> folder{};  // which parts of the owner are in it
    bool is_picture = false;

    friend bool operator==(const Line&, const Line&) = default;
};

/// An object that is not from this tome, and the folder where its pictures were found.
struct Guest {
    Object object{};
    std::string folder{};
};

/// The author wants to take a file from somewhere on the computer into the tome.
struct FileRequest {
    std::optional<core::Asset> kind{};  // any if there is none
    std::string name{};                 // the tome calls it so. Empty: it keeps its own name
    // The field that gets the name of the file, see Fields::file().
    Path place{};
    std::string key{};
};

/// What the mouse carries: an object of the tome, or a guest.
struct Cargo {
    Kind kind{};
    Path place{};
    std::optional<Guest> guest{};
};

class Desk {
public:
    /// The files of the game are only read, all that the author makes goes to `own`.
    Desk(const Gui& gui, core::GameFiles game, core::PlayerFiles& own, Memory& memory,
         Gallery::Settings settings);

    const Gui& gui;
    Memory& memory;
    std::string filter;  // what the author looks for in the list of files that is open

    /// Of the game and of the author together.
    const core::GameFiles& files() const { return files_; }
    core::PlayerFiles& own_files() { return own_; }
    /// The author has put new files into the folder of a tome or into the library.
    void look_around();
    const std::vector<LibraryFile>& library() const { return library_; }
    /// Another number means: some files may have changed.
    int files_version() const { return files_version_; }
    /// Pictures and sounds of the tome.
    Gallery& gallery() { return gallery_; }

    // ---------------------------------------------------------------------- The tome

    Document& document() { return *document_; }
    const Document& document() const { return *document_; }
    /// The shelf is the folder where the tome will be: "Tomes", "Community/Tomes/Eternia".
    void put(std::unique_ptr<Document> document, std::string shelf);
    /// Goes on with a tome that another editor has left. False if it is damaged.
    bool put(const UnsavedTome& tome);
    const std::string& shelf() const { return shelf_; }
    /// For pictures and sounds. A new tome has no folder, but its world is already known.
    std::string folder() const;
    /// The tomes of the game are only read.
    bool is_own() const;
    /// The tome will be in this folder: new files of the tome go there too.
    void write_files(const std::string& folder);
    /// Guests have brought this file along, or the author has added it, and it is not written yet.
    bool is_brought(const std::string& name) const { return brought_.contains(name); }
    /// A new file for the folder of the tome. If the tome is not the author's yet, it waits until
    /// the tome is saved. False if it cannot be written.
    bool add_file(const std::string& name, std::string bytes);
    void remove_file(const std::string& name);
    /// Those that wait, nothing in the tome has to need them.
    const std::set<std::string>& added_files() const { return added_; }
    /// Another value means: there is something else in the tome, or it is another tome.
    std::pair<int, int> state() const { return {tomes_, document_->version()}; }

    /// Everything that the author has made is on the disk.
    bool is_saved() const {
        return document_->is_saved() && document_->is_finished() && added_.empty();
    }
    /// As it is now, also in the middle of a change.
    UnsavedTome unsaved_tome() const;
    /// Another value means: unsaved_tome() is different.
    struct Moment {
        int tome = 0;
        int document = 0;
        int files = 0;
        friend bool operator==(const Moment&, const Moment&) = default;
    };
    Moment moment() const { return {tomes_, document_->moment(), brought_version_}; }

    /// The name under which the tome has come here. It stays if the author saves it as another one.
    const std::string& origin() const { return origin_; }
    /// By which the game plays this tome.
    const core::Ruleset& rules() const { return rules_; }

    /// Every tome on the desk has dice of its own, and the wizard throws some too.
    void set_seed(std::uint32_t seed);
    std::uint32_t new_seed() { return seed_++; }

    // ------------------------------------------------------------- What the author sees

    /// Changes of whole objects wait until all windows are drawn, or a window would lose the list
    /// that it goes through.
    void later(std::function<void()> work) { work_.push_back(std::move(work)); }
    void do_work();

    /// Undo, or redo. The author sees what has changed.
    void go_through_history(bool forward);

    const Line& chosen() const { return chosen_; }
    void choose(Line line) { chosen_ = std::move(line); }

    /// Every object can have a window with its properties. The windows take what is to be opened.
    /// The line is one of a script, from 0. Without it the script stays where it is.
    struct Opening {
        Path place{};
        int line = -1;
    };
    void open(const Path& place, int line = -1) { opened_.push_back({place, line}); }
    std::vector<Opening> take_opened() { return std::exchange(opened_, {}); }
    /// The same for the windows where maps are drawn.
    void open_map(const Path& place) { opened_maps_.push_back(place); }
    std::vector<Path> take_opened_maps() { return std::exchange(opened_maps_, {}); }

    /// The trees open down to this object, and it becomes the chosen one.
    void show(const Path& place);
    /// The same, but the chosen line stays: more objects may come there.
    void reveal(const Path& place);
    const std::optional<Path>& shown() const { return shown_; }
    void forget_shown() { shown_.reset(); }

    /// Where something new of this kind would go: into the chosen object, or into the nearest one
    /// around it that can have such parts. Maps go to the open area.
    std::optional<Path> place_for(Kind kind) const;

    /// The area whose maps are in the lower tree.
    int area() const { return area_; }
    void open_area(int index) { area_ = index; }

    /// The mouse carries this from the trees or from the library to somewhere else.
    std::optional<Cargo> carried;

    /// The library opens and shows what fits the chosen line. The cell is for what stands on a map.
    struct LibraryRequest {
        std::optional<core::Point> cell{};
    };
    void open_library(const LibraryRequest& request) { library_request_ = request; }
    std::optional<LibraryRequest> take_library_request() {
        return std::exchange(library_request_, {});
    }
    /// The author wants this object in the library.
    void keep(const Path& place) { kept_ = place; }
    std::optional<Path> take_kept() { return std::exchange(kept_, {}); }

    void ask_for_file(FileRequest request) { file_request_ = std::move(request); }
    std::optional<FileRequest> take_file_request() { return std::exchange(file_request_, {}); }
    /// The file is in the tome now, and the field takes its name when it is drawn again.
    void deliver(FileRequest request) { delivery_ = std::move(request); }
    std::optional<std::string> take_delivery(const Path& place, std::string_view key);

    // ------------------------------------------------------------ Copies and other guests

    /// The original keeps eight of them: the search can replace what it finds with any of them.
    /// Am_mdi.Frm:697
    void copy(const Path& place);
    const std::deque<Guest>& copies() const { return copies_; }
    /// How many there have been, the last one is the first in the list.
    int copies_made() const { return copies_made_; }
    std::optional<Kind> copied_kind() const;

    // The files that a guest needs and that the tome cannot find come along with it. They are in
    // the folder of the tome at once, but only for the editor until the tome is saved.
    std::optional<Path> paste(const Path& owner, const Guest& guest,
                              const std::optional<core::Point>& cell = {});
    std::optional<Path> insert(const Path& owner, const Guest& guest,
                               const std::optional<core::Point>& cell = {},
                               std::optional<int> next = std::nullopt);

    /// Only the files, for something that is in the tome already.
    void bring_files(const Guest& guest);

private:
    void show_brought_files();

    core::GameFiles game_;
    core::PlayerFiles& own_;
    core::GameFiles files_;
    std::vector<LibraryFile> library_;
    int files_version_ = 0;
    std::map<std::string, std::string> brought_;  // by guests or by the author, not written yet
    std::set<std::string> added_;                 // the names of those by the author
    int brought_version_ = 0;                     // another number means: there are other ones
    Gallery gallery_;
    std::unique_ptr<Document> document_;
    int tomes_ = 0;  // that have been on the desk
    std::string origin_;
    std::string shelf_ = "Tomes";
    core::Ruleset rules_;
    std::uint32_t seed_ = 1;
    std::vector<std::function<void()>> work_;
    std::vector<Opening> opened_;
    std::vector<Path> opened_maps_;
    Line chosen_;
    std::optional<Path> shown_;
    std::optional<LibraryRequest> library_request_;
    std::optional<Path> kept_;
    std::optional<FileRequest> file_request_;
    std::optional<FileRequest> delivery_;
    int area_ = 0;
    std::deque<Guest> copies_;
    int copies_made_ = 0;
};

}  // namespace ors::creator
