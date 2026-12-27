// Who has made the game: first the original one, then the port. Shown when the player leaves.
#pragma once

#include "app/ui/window.h"
#include "app/windows/dialog_parts.h"

namespace ors::app {

/// The player wants to read all licences.
struct LicencesRequest {};

class CreditsWindow : public AskingWindow<LicencesRequest> {
public:
    using Request = LicencesRequest;

    void frame(Ui& ui) override;

private:
    enum class Page { Original, Port };
    Page page_ = Page::Original;
};

}  // namespace ors::app
