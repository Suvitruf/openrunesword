// The window of the library: objects for all tomes, what they are like and the way into the tome.
// It does also what the explorers of creatures and things did in the original.
// frmMonsExplorer.frm, frmItemExplorer.frm
#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "creator/desk.h"
#include "creator/gallery.h"
#include "creator/library.h"
#include "creator/preview.h"

namespace ors::creator {

class LibraryWindow {
public:
    /// Its name for the layout.
    static constexpr const char* window = "###library";

    LibraryWindow(Desk& desk, Gallery::Settings settings)
        : desk_(desk), gallery_(desk.files(), settings), preview_(desk.gui, gallery_) {}

    /// Before the first window of a frame.
    void begin_frame();
    void frame();

    bool is_open() const { return desk_.memory.library; }
    void open(bool on);
    /// Chooses this object and opens its folders.
    void show(const LibraryFile& file);

    /// Only the workshop can do it: the author has to answer a question first.
    struct Wish {
        enum class Kind { OpenTome, Remove, Add };
        Kind kind{};
        LibraryFile file{};
    };
    std::optional<Wish> take_wish() { return std::exchange(wish_, {}); }

private:
    using Shelf = LibraryFile::Shelf;
    using Files = std::vector<const LibraryFile*>;  // from the list of the desk, for one frame

    /// A folder with what the author wants to see of it.
    struct Branch {
        std::string name{};
        std::vector<Branch> branches{};
        Files files{};
    };

    void draw_filter();
    void draw_files();
    void draw_branch(const Branch& branch, const std::string& folder);
    void draw_file(const LibraryFile& file, bool with_folder);
    void draw_way();
    void draw_object();

    Files wanted_files() const;
    /// Into the tome. A whole tome opens instead.
    void take();
    void read(const LibraryFile& file);
    void look_at_luggage();

    Desk& desk_;
    Gallery gallery_;  // finds pictures from the folder of the object
    Preview preview_;
    bool comes_forward_ = false;

    std::string filter_;         // a part of the name
    std::optional<Kind> kind_;   // only these objects
    bool only_fitting_ = false;  // only those that can go into the chosen line

    std::optional<LibraryFile> chosen_;
    std::optional<LibraryFile> next_;   // becomes the chosen one before the next frame
    std::optional<LibraryFile> shown_;  // its folders open now
    std::vector<std::string> luggage_;  // files that would come along with it
    std::string folder_{};              // of the tome, for the luggage
    int version_ = 0;                   // of the files

    // The author has opened the library in the menu of a cell. While the same line is chosen, new
    // objects go there.
    std::optional<core::Point> cell_;
    Line line_;
    std::optional<Wish> wish_;
};

}  // namespace ors::creator
