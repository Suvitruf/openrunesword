// What an object is like, for an author who looks through the library.
#pragma once

#include <string>

#include "creator/gallery.h"
#include "creator/gui.h"
#include "creator/objects.h"

namespace ors::creator {

/// The picture, a few numbers, the words of the author and what is inside. Nothing can be changed.
class Preview {
public:
    /// The gallery finds the pictures of the object.
    Preview(const Gui& gui, Gallery& gallery) : gui_(gui), gallery_(gallery) {}

    void show(Object object);
    const Object& object() const { return object_; }

    void draw();

private:
    void draw_parts(const Object& owner);

    // What there is to tell about each kind.
    void tell(const core::Tome& tome);
    void tell(const core::Map& map);
    void tell(const core::Theme& theme);
    void tell(const core::Encounter& encounter);
    void tell(const core::Creature& creature);
    void tell(const core::Item& item);
    void tell(const core::Trigger& trigger);
    void tell(const core::Conversation& conversation);
    void tell(const auto& /*other*/) {}

    void picture(core::Asset kind, const std::string& file);
    void words(const std::string& text);
    /// Several of them stand in one line if there is room.
    void fact(std::string_view key, const std::string& value);
    void fact(std::string_view key, int value) { fact(key, std::to_string(value)); }
    /// The value has a phrase: "item_family.3".
    void term(std::string_view key, std::string_view terms, int value);

    const Gui& gui_;
    Gallery& gallery_;
    Object object_;
    std::string script_;  // of a trigger, as a text
    bool begins_line_ = true;
};

}  // namespace ors::creator
