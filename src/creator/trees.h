// The two trees: the tome above, the maps of one area below. Am_mdi.Frm:3382
#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "creator/desk.h"
#include "creator/labels.h"

namespace ors::creator {

class Trees {
public:
    /// Names of the windows for the layout.
    static constexpr const char* tome_window = "###tree.tome";
    static constexpr const char* area_window = "###tree.area";

    explicit Trees(Desk& desk) : desk_(desk) {}

    void frame();

    /// For tests: everything is open.
    void open_all(bool on) { all_open_ = on; }
    /// How many lines the last frame had.
    int lines() const { return lines_; }

private:
    /// Where an object goes that the mouse carries.
    struct Target {
        Path owner;
        std::optional<int> next;  // the new place is in front of this part
    };

    void draw_menu();
    void draw_folder(const Path& owner, const Object& object, Kind kind);
    void draw_object(const Path& place, const Object& object);
    void draw_parts(const Path& owner, const Object& object, Kind kind);
    /// True if the line is open, then end_line() is needed. The top is there if the author has
    /// opened it just now.
    bool begin_line(const Line& line, const std::string& label, Icon icon, bool has_parts);
    static void end_line(std::optional<float> top);
    void carry(const Line& line);
    void drop(const Line& line);
    std::optional<Target> target_of(const Line& line, Kind kind) const;
    std::string folder_name(Kind owner, Kind kind) const;

    Desk& desk_;
    std::optional<Line> focused_;
    std::optional<float> top_;  // of a line that the author has just opened
    bool opens_menu_ = false;
    bool all_open_ = false;
    int lines_ = 0;
};

}  // namespace ors::creator
