#include "app/windows/movie_window.h"

#include "app/map/map_view.h"
#include "app/windows/dialog_parts.h"

namespace ors::app {

// 2004:Dt_Main.frm:1301
void MovieWindow::frame(Ui& ui) {
    if (film_.play(ui.seconds())) {
        if (picture_) {
            picture_.change(film_.frame());
        } else {
            picture_ = engine::Texture(ui.canvas().renderer(), film_.frame(), SDL_SCALEMODE_LINEAR);
        }
    }
    ui.canvas().fill(MapView::area, {0, 0, 0, 255});
    ui.fitted_picture(picture_, MapView::area);
    if (wants_to_continue(ui) || film_.is_over()) {
        close();
    }
}

}  // namespace ors::app
