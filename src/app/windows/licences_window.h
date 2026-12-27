// Whose work is in the program, with the texts of all licences. They are in assets/LICENSES.txt.
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "app/ui/list_box.h"
#include "app/ui/window.h"

namespace ors::app {

class LicencesWindow : public Window {
public:
    explicit LicencesWindow(std::string text) : text_(std::move(text)) {}

    void frame(Ui& ui) override;

private:
    struct Row {
        std::string text;
        bool is_heading = false;
    };
    /// The lines of the file are made for 80 letters, but the window is narrower.
    void arrange(engine::Font& font, float width);

    std::string text_;
    std::vector<Row> rows_;
    int first_ = 0;
};

}  // namespace ors::app
