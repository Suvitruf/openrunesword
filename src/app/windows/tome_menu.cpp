#include "app/windows/tome_menu.h"

#include <algorithm>
#include <string>

#include "core/vb.h"

namespace ors::app::tome_menu {

using engine::Align;

void draw(Ui& ui, std::string_view heading, std::string_view list_title) {
    ui.picture("TomeMenu", left, top);
    ui.focus(at(0, 0, 577, 395));
    ui.text(styles::title, heading, at(30, 12, 519, 14), Align::Centre);
    ui.text(styles::title, list_title, at(19, 45, 273, 14), Align::Centre);
}

void draw_paper_title(Ui& ui, std::string_view title) {
    ui.text(styles::title_black, title, at(332, 48, 217, 15), Align::Centre);
}

bool button(Ui& ui, float x, float y, std::string_view phrase) {
    return ui.button(left + x, top + y, phrase);
}

bool world_button(Ui& ui) { return button(ui, 110, 364, "button.world"); }

std::string world_title(const Ui& ui, const core::World& world) {
    return ui.texts.phrase(core::is_community(world.folder) ? "world.community" : "world.first",
                           {{"world", ui.texts.name(world.name)}});
}

bool check_box(Ui& ui, const SDL_FRect& area, std::string_view name, bool checked) {
    ui.picture("Misc", {checked ? 18.0F : 0.0F, 18, 18, 18}, area.x, area.y);
    if (!ui.clicks(area, name)) {
        return false;
    }
    ui.sounds.click();
    return true;
}

// 2004:Dt_Main.frm:6955
void draw_characteristics(Ui& ui, const core::Creature& creature) {
    // The one in the middle is a little higher. Russian words are longer than the places of the
    // original, so the middle is between the words that stand at the edges.
    constexpr float text_left = 330;
    constexpr float text_right = 552;
    const TextStyle style = styles::text_black;
    const std::string strength = ui.texts.phrase("status.strength", {{"value", creature.strength}});
    const std::string will = ui.texts.phrase("status.will", {{"value", creature.will}});
    const std::string agility = ui.texts.phrase("status.agility", {{"value", creature.agility}});
    const float margin = ui.texts.language() == l10n::Language::English ? 8 : 0;
    const float will_left = text_left + margin + ui.text_width(style, strength);
    const float agility_left = text_right - margin - ui.text_width(style, agility);
    ui.text(style, strength, at(text_left + margin, 84, 100, 14));
    ui.text(style, will, at(will_left, 76, agility_left - will_left, 14), Align::Centre);
    ui.text(style, agility, at(agility_left, 84, 100, 14));
    const int percent =
        core::vb::floor(100.0 * std::max(creature.hp, 0) / std::max(creature.hp_max, 1));
    ui.phrase(style, "status.health",
              {{"now", creature.hp}, {"most", creature.hp_max}, {"percent", percent}},
              at(328, 308, 220, 14), Align::Centre);
    ui.phrase(style, "status.defense", {{"value", creature.defense()}}, at(328, 328, 220, 14),
              Align::Centre);
}

}  // namespace ors::app::tome_menu
