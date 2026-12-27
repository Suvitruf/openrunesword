#include "app/windows/status_page.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include "app/ui/list_box.h"
#include "core/game/status.h"
#include "core/vb.h"

namespace ors::app {
namespace {

using engine::Align;

constexpr float row_height = 18;
constexpr int visible_rows = 18;

std::string health_of(const Ui& ui, const core::Creature& creature) {
    if (creature.hp_max <= 0) {
        return ui.texts.phrase("status.stone_dead");
    }
    const int percent = core::vb::floor(static_cast<double>(creature.hp) / creature.hp_max * 100);
    return ui.texts.phrase(creature.is_alive() ? "status.health" : "status.dead",
                           {{"now", creature.hp}, {"most", creature.hp_max}, {"percent", percent}});
}

}  // namespace

// 2004:Dt_Main.frm:2284
void StatusPage::frame(Ui& ui, const core::Creature& creature, float x, float y) {
    ui.picture("DialogStatus", x, y);
    const CreaturePicture& picture = ui.pictures.creature(creature.picture(), creature.portrait(),
                                                          creature.face_left, creature.face_top);
    ui.fitted_picture(picture.plain, {x + 35, y + 81, 228, 266});  // 2004:Dt_Main.frm:2288
    const auto write = [&](float line, Align align, const std::string& text) {
        ui.text(styles::text_black, text, {x + 45, y + line, 216, 14}, align);
    };
    const auto number = [&](const char* phrase, int value) {
        return ui.texts.phrase(phrase, {{"value", value}});
    };
    write(52, Align::Centre, ui.texts.phrase("status.level", {{"level", creature.level}}));
    write(82, Align::Centre, number("status.will", creature.will_now()));
    write(102, Align::Left, number("status.strength", creature.strength_now()));
    write(102, Align::Right, number("status.agility", creature.agility_now()));
    write(335, Align::Centre, health_of(ui, creature));
    write(365, Align::Centre, number("status.defense", creature.defense()));

    const std::vector<core::StatusLine> lines = core::status_lines(creature);
    const int count = static_cast<int>(lines.size());
    const SDL_FRect rows{x + 305, y + 50, 235, row_height * visible_rows};
    first_line_ -= ui.scrolled_lines({x + 290, y, 250, 400}, row_height);
    first_line_ -= ui.wheel({x + 540, y, 44, 400});
    for (const Key& key : ui.input().keys) {
        first_line_ += key.code == SDLK_DOWN ? 1 : key.code == SDLK_UP ? -1 : 0;
    }
    scroll_bar(ui, {x + 544, y + 45, 18, 338}, count, visible_rows, first_line_);
    for (int i = 0; i < visible_rows && first_line_ + i < count; ++i) {
        const core::StatusLine& line = lines[static_cast<std::size_t>(first_line_ + i)];
        std::string text = ui.texts.show(line.text);
        if (!line.value.empty()) {
            const std::string value = ui.texts.show(line.value);
            text = ui.texts.phrase("status.row", {{"name", text}, {"value", value}});
        }
        ui.text(line.kind == core::StatusLine::Kind::Heading ? styles::text_gold : styles::text,
                text, {rows.x, rows.y + static_cast<float>(i) * row_height, rows.w, 14},
                Align::Centre);
    }
}

}  // namespace ors::app
