// Which tome to play, and whether to go on with it. New tomes begin here, too.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/window.h"
#include "app/windows/wizard_page.h"
#include "core/game/tome_wizard.h"
#include "core/game/tomes.h"
#include "core/world.h"

namespace ors::app {

struct TomesRequest {
    enum class Kind { Create, Play, Info, Delete, NextWorld, Open, LookAround };
    Kind kind = Kind::Play;
    core::TomeFile tome{};  // the story if a new one should be made
    core::TomeWish wish{};  // for a new one
    bool reset = false;     // everything that has happened in the tome is forgotten
    std::string package{};  // to open, empty if the player still has to choose it
};

class TomesWindow : public AskingWindow<TomesRequest> {
public:
    using Request = TomesRequest;

    /// What there is to choose from. It may change while a request is carried out.
    struct Shelf {
        const core::World* world = nullptr;     // null if there is only one
        std::vector<core::TomeFile> stories{};  // for new tomes
        std::vector<core::TomeFile> tomes{};
        std::vector<bool> in_play{};  // for every tome: whether somebody has been there
        bool has_files = false;       // of the computer: a package with a tome can be opened
    };
    explicit TomesWindow(const Shelf& shelf) : shelf_(shelf), wizard_(shelf.stories) {}

    void frame(Ui& ui) override;

    /// Somebody else asks for something, but the player comes first.
    void request(Request request);

    std::optional<core::TomeFile> chosen() const;
    /// The tome comes into view.
    void choose(const core::TomeFile& file);
    /// The shelf has the tomes of another world now.
    void begin_anew();

private:
    /// The row that makes a new tome is the first one. Without stories there is none.
    int first_tome() const { return shelf_.stories.empty() ? 0 : 1; }

    /// The name, and the folder too if the player has made a tome out of another one.
    std::string title_of(const Ui& ui, const core::TomeFile& file) const;
    void draw_tome(Ui& ui, std::size_t number);
    /// The line at the bottom of the paper.
    void draw_reset(Ui& ui);
    void play(int row);

    const Shelf& shelf_;
    WizardPage wizard_;
    ListBox list_;
    int reset_row_ = -1;
};

}  // namespace ors::app
