// A new tome out of the library: the place where the adventure begins, maps around it and stories
// that are scattered all over them. What the author does not choose is up to the dice.
// Uber Wizard.frm
#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/game/tome_wizard.h"
#include "core/vb.h"
#include "core/world.h"
#include "creator/dialogs.h"
#include "creator/gallery.h"
#include "creator/preview.h"

namespace ors::creator {

/// The original had ten pages, two of them did nothing: the wizard forgot which creatures and
/// things the author had chosen. Here are four, and the tome can be made from any of them.
class WizardDialog : public Dialog {
public:
    WizardDialog(const Gui& gui, const core::GameFiles& files, Gallery::Settings settings);

    void frame(const Gui& gui) override;
    void open_again() override;

    /// The author wants the tome.
    bool is_confirmed() const { return confirmed_; }
    core::MadeTome make(core::vb::Random& random) const;
    /// "Roster", "Community/Roster/Eternia"
    const std::string& world() const { return worlds_[world_].folder; }
    /// Folders of the author's library with everything that may be in the tome.
    std::vector<std::string> own_folders() const;

private:
    struct Beginning {
        std::string file;
        std::string name;
        std::shared_ptr<core::Tome> story;
        std::shared_ptr<const core::Map> map;  // null if this is a whole story
    };
    /// A map of the library, and how many times the author wants it.
    struct Draft {
        int count = 0;
        core::MapWish wish{};
    };

    void look_at_world();
    void begin_with(std::size_t number);

    void draw_beginnings();
    void draw_tome();
    void draw_maps();
    void draw_wish(const core::Map& map, core::MapWish& wish) const;
    void draw_stories();
    /// The right half of a page.
    void show(const Object& object, const std::string& file);

    const Gui& gui_;
    const core::GameFiles& files_;
    Gallery gallery_;
    Preview preview_;
    std::string folder_;  // of the object in the preview
    bool confirmed_ = false;

    std::vector<core::World> worlds_;
    std::size_t world_ = 0;
    core::Materials materials_;           // of this world
    std::vector<std::string> map_names_;  // of all materials, no two are the same
    std::vector<std::string> theme_names_;
    std::vector<Beginning> beginnings_;
    std::size_t beginning_ = 0;

    std::string name_;
    std::string comments_;
    core::TomePlan plan_;  // without maps and stories
    bool dice_choose_maps_ = true;
    std::vector<Draft> drafts_;       // the same maps as in the library
    std::optional<std::size_t> map_;  // the one that the author looks at, nothing is the first map
    bool dice_choose_stories_ = true;
    std::vector<bool> stories_;  // the same themes as in the library
    std::size_t story_ = 0;
};

}  // namespace ors::creator
