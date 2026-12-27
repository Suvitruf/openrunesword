// The menu of the program, and the menu of a game that goes on.
#pragma once

#include <array>

#include "app/ui/window.h"

namespace ors::app {

enum class MenuItem {
    NewTome,
    SavedTomes,
    Characters,
    Options,
    Quit,
    // Only in a game
    Resume,
    LoadTome,
    SaveTome,
    MainMenu
};

class MenuWindow : public AskingWindow<MenuItem> {
public:
    enum class Kind { Program, Game };
    explicit MenuWindow(Kind kind) : kind_(kind) {}

    void frame(Ui& ui) override;

    /// As if the player had done it.
    void choose(MenuItem item);

private:
    void draw_words(Ui& ui);
    int read_input(Ui& ui);

    Kind kind_;
    int lit_ = 0;
};

}  // namespace ors::app
