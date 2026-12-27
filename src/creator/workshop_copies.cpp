// Copies of changes that are not saved yet. The tome itself changes only if the author saves it.
#include <imgui.h>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <utility>

#include "app/date.h"
#include "core/game/tome_package.h"
#include "core/log.h"
#include "creator/tome_dialogs.h"
#include "creator/workshop.h"

namespace ors::creator {
namespace {

/// More than this is not lost if the editor falls.
constexpr float seconds_between_copies = 10;
/// New music can make a tome large as long as it has no folder, and its copy is written less often
/// then: no disk has trouble with so much in a second.
constexpr float bytes_per_second = 512 * 1024;

}  // namespace

void Workshop::follow_changes() {
    if (is_over_) {
        return;
    }
    const Desk::Moment now = desk_.moment();
    const bool is_saved = desk_.is_saved();
    if (is_saved || copied_.tome != now.tome) {
        copies_.forget();
        copied_ = {};
    }
    if (is_saved || copied_ == now) {
        seconds_without_copy_ = 0;
        return;
    }
    seconds_without_copy_ += ImGui::GetIO().DeltaTime;
    if (seconds_without_copy_ >=
        std::max(seconds_between_copies, static_cast<float>(copies_.size()) / bytes_per_second)) {
        write_copy();
    }
}

void Workshop::write_copy() {
    if (copies_.empty()) {
        const Document& document = desk_.document();
        tome_on_disk_ = sum_of_tome(desk_.files(), document.folder(), document.file());
    }
    UnsavedTome tome = desk_.unsaved_tome();
    tome.time = app::now();
    tome.on_disk = tome_on_disk_;
    // After a failure there is no other try until the next change.
    copies_.write(tome);
    copied_ = desk_.moment();
    seconds_without_copy_ = 0;
}

void Workshop::offer_copies() {
    if (!copies_.find().empty()) {
        run(open_copy());
    }
}

core::Task<> Workshop::open_copy() {
    if (!co_await may_leave()) {
        co_return;
    }
    std::vector<UnsavedCopies::Found> found = copies_.find();
    while (!found.empty()) {
        CopiesDialog dialog(desk_.files(), found);
        co_await dialogs_.show(dialog);
        if (dialog.answer().empty()) {
            co_return;
        }
        const auto copy = found.begin() + static_cast<std::ptrdiff_t>(dialog.chosen());
        const std::string name = copy->tome ? copy->tome->name : std::string();
        if (dialog.answer() == "button.delete") {
            Question question("unsaved.title", gui_.text("unsaved.really_delete", {{"tome", name}}),
                              {"button.delete", "button.cancel"});
            if (copy->tome) {
                co_await dialogs_.show(question);
            }
            if (!copy->tome || question.answer() == "button.delete") {
                copies_.remove(*copy);
                found.erase(copy);
            }
            continue;
        }
        const UnsavedTome tome = std::move(*copy->tome);
        if (!core::has_world(desk_.files(), tome.shelf)) {
            const std::string world = world_of(tome.shelf);
            co_await say(gui_.text("package.no_world", {{"world", world}}));
        } else if (!desk_.put(tome)) {
            co_await say(gui_.text("open.failed", {{"file", name}}));
        } else {
            sheets_.close_all();
            tome_on_disk_ = tome.on_disk;
            copies_.take_over(std::move(*copy));
            copied_ = desk_.moment();
        }
        co_return;
    }
}

}  // namespace ors::creator
