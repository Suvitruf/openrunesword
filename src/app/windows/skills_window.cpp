#include "app/windows/skills_window.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "app/screen.h"

namespace ors::app {
namespace {

using engine::Align;

// Next to the runes, the original covered them. 2004:Dt_Main.frm:8128
constexpr float window_width = 577;
constexpr float window_height = 395;
constexpr float window_x = screen_width - 32 - window_width;
constexpr float window_y = PartyPanel::top - 32 - window_height;

SDL_FRect at(float x, float y, float width, float height) {
    return {window_x + x, window_y + y, width, height};
}

// 2004:Dt_Main.frm:8098
std::string level_name(const Ui& ui, const core::Trigger& skill) {
    if (core::is_spell(skill)) {
        return "*";
    }
    const auto level = core::level_of(skill);
    if (!level) {
        return ui.texts.phrase("skills.weakness");
    }
    switch (*level) {
        case 0:
        case 1: return ui.texts.phrase("skills.novice");
        case 2: return ui.texts.phrase("skills.adept");
        case 3: return ui.texts.phrase("skills.expert");
        case 4: return ui.texts.phrase("skills.master");
        default: return ui.texts.phrase("skills.above_master", {{"level", *level - 4}});
    }
}

}  // namespace

// 2004:Dt_Main.frm:8028
void SkillsWindow::frame(Ui& ui) {
    if (is_busy()) {
        ui.set_active(false);
    }
    const core::Creature& creature = *game_.active;
    if (std::exchange(shown_, game_.active) != game_.active) {
        list_ = {};
    }
    ui.picture("TomeMenu", window_x, window_y);
    party_panel_.stand_beside(ui, at(0, 0, window_width, window_height));
    ui.phrase(styles::title, "skills.title", {{"name", ui.texts.name(creature.name)}},
              at(30, 12, 519, 14), Align::Centre);
    ui.phrase(styles::title, "skills.points", {{"points", creature.skill_points}},
              at(28, 45, 180, 14));
    ui.phrase(styles::title, "skills.level", {}, at(202, 45, 64, 14), Align::Right);

    const std::vector<core::Skill> skills = core::skills_of(creature);
    list_.frame(ui, {.rows = at(26, 73, 248, 250), .row_height = 25, .bar = at(276, 62, 18, 267)},
                static_cast<int>(skills.size()), [&](int row, const SDL_FRect& area, bool chosen) {
                    const core::Trigger& skill = *skills[static_cast<std::size_t>(row)].trigger;
                    const TextStyle style = chosen ? styles::text_gold : styles::text;
                    const std::string level = level_name(ui, skill);
                    const float width = ui.text_width(style, level);
                    ui.text(style, level, {area.x, area.y + 3, 240, 14}, Align::Right);
                    ui.text(style, ui.texts.name(skill.name),
                            {area.x, area.y + 3, 236 - width, 14});
                });
    const core::Skill* chosen =
        list_.chosen() >= 0 ? &skills[static_cast<std::size_t>(list_.chosen())] : nullptr;
    if (chosen != nullptr) {
        draw_skill(ui, *chosen);
    }
    if (ui.button(window_x + window_width - 102, window_y + 364, "button.done")) {
        close();
    }
    if (core::CreaturePtr member = party_panel_.clicked_member(ui)) {
        ask({.kind = Request::Kind::ChooseMember, .member = std::move(member)});
    }
    read_keys(ui, chosen);
}

void SkillsWindow::draw_skill(Ui& ui, const core::Skill& skill) {
    const core::Trigger& trigger = *skill.trigger;
    core::Creature& creature = *game_.active;
    ui.text(styles::title_black, ui.texts.name(trigger.name), at(332, 48, 217, 15), Align::Centre);
    ui.text(styles::text_black, ui.texts.show(core::Message::from_tome(trigger.comments)),
            at(328, 80, 220, 190));

    if (core::is_spell(trigger)) {
        draw_runes(ui, trigger);
    } else {
        ui.phrase(styles::text_black, "skills.cost", {{"points", trigger.turns}},
                  at(328, 300, 220, 14), Align::Centre);
        if (core::can_lower(trigger) && ui.button(window_x + 60, window_y + 331, "button.lower")) {
            ask({.kind = Request::Kind::Lower, .skill = skill.trigger});
        }
        if (core::can_raise(creature, trigger) &&
            ui.button(window_x + 156, window_y + 331, "button.raise")) {
            ask({.kind = Request::Kind::Raise, .skill = skill.trigger});
        }
    }

    if (!core::is_usable(trigger)) {
        ui.phrase(styles::text_black, "skills.always_on", {}, at(332, 328, 217, 14), Align::Centre);
        return;
    }
    const bool quick = core::is_quick(creature, skill);
    ui.phrase(styles::text_black, "skills.right_button", {}, at(328, 328, 168, 14), Align::Right);
    ui.picture("Misc", {quick ? 18.0F : 0.0F, 18, 18, 18}, window_x + 500, window_y + 325);
    if (ui.clicks(at(328, 325, 190, 18), "skills.right_button")) {
        ui.sounds.click();
        core::set_quick_skill(creature, quick ? std::nullopt : std::optional(skill));
    }
    if (ui.button(window_x + window_width - 198, window_y + 364, "button.use")) {
        used_ = skill;
        close();
    }
}

// 2004:Dt_Main.frm:8064
void SkillsWindow::draw_runes(Ui& ui, const core::Trigger& spell) {
    const auto statement = core::runes_of(spell);
    if (!statement) {
        return;
    }
    bool enough = true;
    constexpr int most_runes = 6;
    for (int i = 0; i < most_runes; ++i) {
        const int rune = statement->b[static_cast<std::size_t>(i)] - 1;
        if (rune < 0 || rune >= static_cast<int>(game_.map->runes.size())) {
            continue;
        }
        const bool found = game_.map->runes[static_cast<std::size_t>(rune)] > 0;
        enough = enough && found;
        ui.picture("RuneSet",
                   {static_cast<float>(rune % 10 * 32),
                    static_cast<float>(rune / 10 * 32 + (found ? 128 : 64)), 32, 32},
                   window_x + 340 + 32 * static_cast<float>(i), window_y + 272);
    }
    // Only in a battle a spell needs action points.
    const bool tired = game_.in_combat() && game_.active->action_points() < 10;
    if (tired || !enough) {
        ui.phrase(styles::text_black, tired ? "skills.no_action_points" : "skills.no_runes", {},
                  at(328, 308, 220, 14), Align::Centre);
    }
}

void SkillsWindow::read_keys(Ui& ui, const core::Skill* skill) {
    if (ui.key(SDLK_ESCAPE) || ui.key(SDLK_K)) {
        close();
    } else if ((ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER)) && skill != nullptr &&
               core::is_usable(*skill->trigger)) {
        used_ = *skill;
        close();
    }
}

}  // namespace ors::app
