#include "app/windows/scene_window.h"

#include <algorithm>
#include <cmath>

#include "app/map/map_view.h"
#include "app/windows/dialog_parts.h"

namespace ors::app {

// 2004:Dt_Main.frm:1363
void SceneWindow::frame(Ui& ui) {
    using Style = core::Scene::Style;
    constexpr SDL_FRect area = MapView::area;
    constexpr float width = 608;
    constexpr float left = area.x + (area.w - width) / 2;
    constexpr float gap = 6;

    ui.canvas().fill(area, {0, 0, 0, 255});
    const engine::Texture& picture = ui.pictures.scene(scene_.picture);
    const Style style = picture ? scene_.style : Style::TextOnly;
    const std::string text = style == Style::PictureOnly ? "" : ui.texts.show(scene_.text);
    const auto middle = [](float outer, float inner) { return std::floor((outer - inner) / 2); };

    if (style == Style::PictureLeft || style == Style::PictureRight) {
        const float text_width = std::max(width - picture.width() - 3 * gap, 1.0F);
        const float height = ui.text_height(styles::text, text, text_width);
        const float y = area.y + std::max(middle(area.h, std::max(height, picture.height())), 0.0F);
        const bool on_left = style == Style::PictureLeft;
        ui.canvas().draw(picture, left + (on_left ? gap : 2 * gap + text_width), y);
        ui.text(styles::text, text,
                {left + (on_left ? picture.width() + 2 * gap : gap), y, text_width, area.h});
    } else {
        const bool has_text = style != Style::PictureOnly;
        const bool has_picture = style != Style::TextOnly;
        const float height = has_text ? ui.text_height(styles::text, text, width) : 0;
        const float picture_height = has_picture ? picture.height() : 0;
        const float between = has_text && has_picture ? gap : 0;
        const float y = area.y + std::max(middle(area.h, height + between + picture_height), 0.0F);
        const bool picture_first = style != Style::PictureBelow;
        if (has_picture) {
            ui.canvas().draw(picture, area.x + middle(area.w, picture.width()),
                             picture_first ? y : y + height + between);
        }
        ui.text(
            styles::text, text,
            {left, picture_first && has_picture ? y + picture_height + between : y, width, area.h});
    }

    if (wants_to_continue(ui)) {
        close();
    }
}

}  // namespace ors::app
