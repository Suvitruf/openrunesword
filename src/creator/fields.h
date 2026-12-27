// The rows of a sheet: a phrase on the left, a widget on the right. What the author changes goes
// right into the object, and the document hears about it.
#pragma once

#include <imgui.h>

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "core/model/model.h"
#include "creator/desk.h"
#include "creator/objects.h"
#include "engine/canvas.h"

namespace ors::creator {

/// A line of a list to choose from.
struct Choice {
    int value = 0;
    std::string name;
};
using Choices = std::vector<Choice>;

struct Range {
    int from = 0;
    int to = 0;
};
// As much as the files have room for.
inline constexpr Range byte_range{0, 255};
inline constexpr Range natural_range{0, 32767};
inline constexpr Range whole_range{-32768, 32767};

/// Everything returns true if the author has changed the value. The robot knows the widgets by the
/// keys of their phrases. If there is a phrase "item.bulk.hint", the mouse shows it over
/// "item.bulk".
class Fields {
public:
    Fields(Desk& desk_, const Path& place_) : gui(desk_.gui), desk(desk_), place(place_) {}

    const Gui& gui;
    Desk& desk;
    const Path& place;  // of the object

    bool line(std::string_view key, std::string& text) const;
    bool paragraph(std::string_view key, std::string& text, int lines) const;
    bool number(std::string_view key, int& value, Range range) const;
    /// Changes the value only when the author has left the field: "4" is not a width yet if it is
    /// the beginning of "40".
    bool patient_number(std::string_view key, int& value, Range range) const;
    bool choice(std::string_view key, int& value, const Choices& choices) const;

    bool flag(std::string_view key, bool& on) const;
    /// One bit of a number.
    bool bit(std::string_view key, int& bits, int bit) const;
    /// One property of an object, for example Creature::Male.
    template <class T, class Flag>
    bool flag(std::string_view key, T& object, Flag bit) const {
        bool on = object.is(bit);
        if (!flag(key, on)) {
            return false;
        }
        object.set(bit, on);
        return true;
    }

    /// One of the files that the tome can use. Pictures and films are shown, sounds and music can
    /// be heard.
    /// `none` is the phrase for no file at all.
    bool file(std::string_view key, std::string& name, core::Asset kind,
              std::string_view none = "file.none") const;
    /// Any name, and a list of those that the tome has.
    bool name(std::string_view key, std::string& text,
              const std::function<std::vector<std::string>()>& names) const;
    /// One of the tiles of the map, 0 is none.
    bool tile(std::string_view key, int& index, const core::Map& map) const;
    /// One of the pictures of its tiles.
    bool tile_picture(std::string_view key, int& number, const core::Map& map) const;
    // The same without a row of their own, for tables.
    bool type_number(std::string_view name, int& value, Range range) const;
    /// A long list has a field to look for a name in it.
    bool choose(std::string_view name, int& value, const Choices& choices,
                ImGuiComboFlags flags = ImGuiComboFlags_None) const;

    /// Which locks and keys belong together: five bits, the first one is 8.
    bool keys(std::string_view key, int& mask) const;
    /// Where a way leads: an area, a map in it and an entry point there. If the author chooses
    /// another map, its first entry point comes with it. `others` are not areas.
    bool way(int& area, int& map, int& entry, const Choices& others = {}) const;

    /// A button that lets the generator make this object, see Document::make().
    void make(std::string_view key) const;

    /// Something that the author cannot change here.
    void fact(std::string_view key, const std::string& value) const;
    /// Something is wrong here.
    void warning(std::string_view key) const;

    /// For all other widgets.
    void changed() const { desk.document().touch(place); }
    /// The phrase, then the cursor stands where the widget begins and the widget fills the rest.
    void begin_row(std::string_view key) const;
    /// The last widget belongs to this phrase.
    void end_row(std::string_view key) const;

private:
    struct Pick {
        int value = 0;
        int picture = 0;
        std::string name;
    };
    bool pick(std::string_view key, int& value, const std::string& shown,
              const std::vector<Pick>& picks, const core::Map& map) const;
    /// The field over a long list, `desk.filter` is what it holds. True if the author has pressed
    /// Enter: that means the first name that fits.
    bool draw_filter(float width) const;
    std::optional<std::string> draw_files(std::string_view key, const std::string& name,
                                          core::Asset kind, const std::string& no_file) const;
    void draw_preview(core::Asset kind, std::string_view name, float size) const;
    /// A film moves in a small window until it ends or until the author has seen enough.
    void draw_film(const std::string& window, const std::string& name) const;
};

/// "family.0", "family.1"... `english` tells the names that scripts compare: in another language
/// the author sees both, "Броня — Armor".
using EnglishName = std::string_view (*)(int number);
Choices terms(const Gui& gui, std::string_view prefix, int count, EnglishName english = nullptr);
/// How well somebody is protected from a kind of damage: see core::Item::resistance_bonus().
Choices protections(const Gui& gui);

/// A tab of a sheet. What is in it scrolls, the tabs stay.
class Page {
public:
    Page(const Gui& gui, std::string_view key);
    /// With the number of parts in the title.
    Page(const Gui& gui, std::string_view key, std::size_t count,
         ImGuiTabItemFlags flags = ImGuiTabItemFlags_None);
    ~Page();
    Page(const Page&) = delete;
    Page& operator=(const Page&) = delete;

    explicit operator bool() const { return is_open_; }

private:
    void begin(const Gui& gui, const std::string& title, std::string_view key,
               ImGuiTabItemFlags flags);

    bool is_open_ = false;
};

/// Fields side by side.
class Columns {
public:
    Columns(const char* name, int count);
    ~Columns();
    Columns(const Columns&) = delete;
    Columns& operator=(const Columns&) = delete;

    void next() const;

private:
    bool is_open_;
};

/// A picture as large as it is, or smaller if it does not fit. Returns its scale.
float draw_picture(const engine::Texture& texture, ImVec2 room);
/// A part of a texture, sides go from 0 to 1. The last item is there after that.
void draw_part(const engine::Texture& texture, const SDL_FRect& part, ImVec2 size,
               bool flipped = false);

}  // namespace ors::creator
