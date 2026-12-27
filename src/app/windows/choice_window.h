// The player picks a creature or an item from a list.
#pragma once

#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/window.h"
#include "core/model/model.h"

namespace ors::app {

class CreatureChoice : public Window {
public:
    explicit CreatureChoice(std::vector<core::CreaturePtr> creatures)
        : creatures_(std::move(creatures)) {}

    void frame(Ui& ui) override;
    /// Null if the player refused.
    core::CreaturePtr answer() const { return answer_; }
    /// Whom the frame marks now.
    core::CreaturePtr chosen() const;

private:
    std::vector<core::CreaturePtr> creatures_;
    core::CreaturePtr answer_;
    ListBox list_;
};

class ItemChoice : public Window {
public:
    explicit ItemChoice(std::vector<core::ItemPtr> items) : items_(std::move(items)) {}

    void frame(Ui& ui) override;
    core::ItemPtr answer() const { return answer_; }

private:
    std::vector<core::ItemPtr> items_;
    core::ItemPtr answer_;
    ListBox list_;
};

}  // namespace ors::app
