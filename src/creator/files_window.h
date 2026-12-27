// The window with all pictures, sounds, music and films of a tome: where they are, who needs them,
// and which of them are missing. Am_List.frm
#pragma once

#include <imgui.h>

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "creator/desk.h"
#include "creator/tome_files.h"

namespace ors::creator {

class FilesWindow {
public:
    /// Its name for the layout.
    static constexpr const char* window = "###files";

    /// Troubles are files that are missing or that the game cannot read.
    enum class Show { All, Troubles, Own, Unused };

    explicit FilesWindow(Desk& desk) : desk_(desk) {}

    /// New windows become tabs of this part of the main window.
    void frame(ImGuiID middle);

    bool is_open() const { return is_open_; }
    void open(bool on);
    void open(Show show);

    /// Only the workshop can do it.
    struct Wish {
        enum class Kind { Pack, Remove };
        Kind kind{};
        FileOfTome file{};
    };
    std::optional<Wish> take_wish() { return std::exchange(wish_, {}); }

private:
    void look();
    void draw_tools();
    void draw_table();
    void draw_file(const FileOfTome& file);
    void draw_contents(core::Asset kind, const std::string& name);
    void draw_uses(const FileOfTome& file);
    bool is_wanted(const FileOfTome& file) const;
    /// In the folder of the tome, or it will be there.
    bool is_in_tome(const FileOfTome& file) const;
    std::string place_of(const FileOfTome& file) const;

    Desk& desk_;
    bool is_open_ = false;
    bool comes_forward_ = false;
    std::string filter_;
    Show show_ = Show::All;
    std::vector<FileOfTome> files_;
    std::string chosen_;                        // the name of one of them
    std::optional<std::pair<int, int>> state_;  // of the tome
    int version_ = 0;                           // of the files on the disk
    std::optional<Wish> wish_;
};

}  // namespace ors::creator
