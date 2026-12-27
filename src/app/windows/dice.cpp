#include "app/windows/dice.h"

#include <algorithm>
#include <cmath>

namespace ors::app {

// Eight pictures in a row. 2004:Dt_Main.frm:5032
SDL_Point place_of_die(int sides, int side) {
    const int number = std::max(side, 1) - 1;
    if (side > 0) {
        switch (sides) {
            case 20: return {number % 8, number / 8};
            case 12: return number < 6 ? SDL_Point{2 + number, 7} : SDL_Point{number - 6, 8};
            case 10: return number < 8 ? SDL_Point{number, 6} : SDL_Point{number - 8, 7};
            case 8: return {number, 3};
            case 6: return {number, 5};
            default: return {3 + number, 4};
        }
    }
    const int turn = std::abs(side + 1);  // from 0 to 2
    switch (sides) {
        case 20: return {4 + turn, 2};
        case 12: return {6 + turn % 2, 8};
        case 10:
        case 8: return {turn, 4};
        case 6: return {6 + turn % 2, 5};
        default: return {7, 4};  // the original showed the side with 2
    }
}

void draw_die(Ui& ui, int sides, int side, float x, float y) {
    const SDL_Point place = place_of_die(sides, side);
    ui.canvas().draw(ui.pictures.dice(),
                     {static_cast<float>(place.x) * die_size,
                      static_cast<float>(place.y) * die_size, die_size, die_size},
                     x, y);
}

}  // namespace ors::app
