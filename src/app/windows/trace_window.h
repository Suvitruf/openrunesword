// What a script has done. Authors of tomes turn it on with Ctrl + D.
#pragma once

#include <string>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/window.h"

namespace ors::app {

class TraceWindow : public Window {
public:
    TraceWindow(std::string title, std::vector<std::string> lines)
        : title_(std::move(title)), lines_(std::move(lines)) {}

    void frame(Ui& ui) override;
    /// The player wants no more of them.
    bool halted() const { return halted_; }

private:
    std::string title_;
    std::vector<std::string> lines_;
    std::vector<std::string> rows_;  // the same, but every one fits the window
    ListBox list_;
    bool halted_ = false;
};

}  // namespace ors::app
