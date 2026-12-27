#include "app/windows/trace_window.h"

#include <cstddef>

#include "app/windows/dialog_parts.h"

namespace ors::app {

// 2004:Dt_Main.frm:1252
void TraceWindow::frame(Ui& ui) {
    const DialogFrame frame = draw_dialog(ui, list_dialog_height, "");
    ui.text(styles::small, title_, {frame.x, frame.y + 13, dialog_width, 14},
            engine::Align::Centre);
    draw_face(ui, nullptr, frame.x + 10, frame.y + 33);
    const ListBox::Layout layout = draw_list_field(ui, frame, 14);
    if (rows_.empty()) {
        for (const std::string& line : lines_) {
            for (const auto& row :
                 engine::break_lines(ui.fonts.font(styles::text, line), line, layout.rows.w)) {
                rows_.emplace_back(row.text);
            }
        }
    }
    list_.frame(ui, layout, static_cast<int>(rows_.size()),
                [&](int row, const SDL_FRect& area, bool chosen) {
                    ui.text(chosen ? styles::text_gold : styles::text,
                            rows_[static_cast<std::size_t>(row)], area);
                });
    const bool halt =
        ui.button(frame.x + dialog_width - 198, frame.y + frame.height - 30, "button.halt") ||
        ui.key(SDLK_ESCAPE);
    const bool done =
        ui.button(frame.x + dialog_width - 102, frame.y + frame.height - 30, "button.done") ||
        ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER);
    halted_ = halt;
    if (halt || done) {
        close();
    }
}

}  // namespace ors::app
