#include "app/windows/character_window.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>

#include "app/windows/tome_menu.h"
#include "core/text.h"

namespace ors::app {

using engine::Align;
using tome_menu::at;

void CharacterWindow::show_world(const core::World& world) {
    world_ = &world;
    kingdom_ = 0;
    page_ = Page::Kingdom;
}

void CharacterWindow::frame(Ui& ui) {
    if (is_busy()) {
        ui.set_active(false);
    }
    switch (page_) {
        case Page::Kingdom: draw_kingdom(ui); break;
        case Page::Skills: draw_skills(ui); break;
        case Page::Look: draw_look(ui); break;
        case Page::Name: draw_name(ui); break;
    }
}

// 2004:Dt_Main.frm:7270
void CharacterWindow::draw_buttons(Ui& ui, std::string_view back, std::string_view next) {
    if (tome_menu::button(ui, 380, 364, back) || ui.key(SDLK_ESCAPE)) {
        open_previous();
    } else if (tome_menu::button(ui, 476, 364, next) || ui.key(SDLK_RETURN) ||
               ui.key(SDLK_KP_ENTER)) {
        open_next(ui);
    }
}

void CharacterWindow::open_previous() {
    switch (page_) {
        case Page::Kingdom: close(); break;
        case Page::Skills: page_ = Page::Kingdom; break;
        case Page::Look: page_ = Page::Skills; break;
        case Page::Name: page_ = Page::Look; break;
    }
}

void CharacterWindow::open_next(Ui& ui) {
    switch (page_) {
        case Page::Kingdom:
            skills_ = core::skills_of(kingdom());
            has_skill_.assign(skills_.size(), false);
            skill_list_ = {};
            choose_sex(true);
            picture_ = 0;
            page_ = Page::Skills;
            break;
        case Page::Skills: page_ = Page::Look; break;
        case Page::Look:
            suggest_names(ui);
            page_ = Page::Name;
            break;
        case Page::Name: {
            const std::string_view name = core::trim(name_.text());
            if (name.empty()) {
                ui.sounds.signal("pass");
                break;
            }
            core::NewCharacter character{
                .name = std::string(name), .picture = picture(), .male = male_};
            for (std::size_t i = 0; i < skills_.size(); ++i) {
                if (has_skill_[i]) {
                    character.skills.push_back(skills_[i]);
                }
            }
            ask({&kingdom(), std::move(character)});
            break;
        }
    }
}

// 2004:Dt_Main.frm:6938
void CharacterWindow::draw_kingdom(Ui& ui) {
    const core::Creature& character = *kingdom().character;
    tome_menu::draw(
        ui, ui.texts.phrase("create.where_from"),
        may_change_world_ ? tome_menu::world_title(ui, *world_) : ui.texts.name(world_->name));
    tome_menu::draw_paper_title(ui, ui.texts.name(kingdom().name));

    const engine::Texture& map = ui.pictures.file(world_->picture);
    const SDL_FRect place = at(20, 63, 254, 265);
    ui.canvas().draw(
        map,
        {std::min(static_cast<float>(kingdom().left), map.width() - place.w),
         std::min(static_cast<float>(kingdom().top), map.height() - place.h), place.w, place.h},
        place.x, place.y);
    ui.text(styles::text_black, ui.texts.show(core::Message::from_tome(character.comments)),
            at(328, 108, 220, 190));
    tome_menu::draw_characteristics(ui, character);

    if (may_change_world_ && tome_menu::world_button(ui)) {
        ask({});
    }
    const std::size_t count = world_->kingdoms.size();
    if (tome_menu::button(ui, 62, 331, "button.back") || ui.key(SDLK_UP) || ui.key(SDLK_LEFT)) {
        kingdom_ = (kingdom_ + count - 1) % count;
    }
    if (tome_menu::button(ui, 158, 331, "button.more") || ui.key(SDLK_DOWN) || ui.key(SDLK_RIGHT)) {
        kingdom_ = (kingdom_ + 1) % count;
    }
    draw_buttons(ui, "button.cancel", "button.next");
}

int CharacterWindow::points_left() const {
    int points = kingdom().character->skill_points;
    for (std::size_t i = 0; i < skills_.size(); ++i) {
        points -= has_skill_[i] ? skills_[i]->turns : 0;
    }
    return points;
}

// 2004:Dt_Main.frm:7414
void CharacterWindow::turn_skill(Ui& ui, std::size_t skill) {
    if (!has_skill_[skill] && points_left() < skills_[skill]->turns) {
        ui.sounds.signal("pass");
        return;
    }
    has_skill_[skill] = !has_skill_[skill];
    ui.sounds.click();
}

// 2004:Dt_Main.frm:7072
void CharacterWindow::draw_skills(Ui& ui) {
    tome_menu::draw(ui, ui.texts.phrase("create.what_skills"), "");
    ui.phrase(styles::title, "create.skills_of", {{"kingdom", ui.texts.name(kingdom().name)}},
              at(32, 45, 180, 14));
    ui.phrase(styles::title, "create.cost", {}, at(217, 45, 50, 14), Align::Centre);
    const SDL_FRect bar = tome_menu::rows(25).bar;
    skill_list_.frame(
        ui, {.rows = at(26, 73, 248, 250), .row_height = 25, .bar = bar},
        static_cast<int>(skills_.size()), [&](int row, const SDL_FRect& area, bool chosen) {
            const auto number = static_cast<std::size_t>(row);
            const core::Trigger& skill = *skills_[number];
            const TextStyle style = chosen ? styles::text_gold : styles::text;
            const SDL_FRect box{area.x, area.y, 18, 18};
            ui.picture("Misc", {has_skill_[number] ? 18.0F : 0.0F, 18, box.w, box.h}, box.x, box.y);
            if (ui.clicks(box, "box " + std::to_string(row)) || (chosen && ui.key(SDLK_SPACE))) {
                turn_skill(ui, number);
            }
            ui.text(style, ui.texts.name(skill.name), {area.x + 27, area.y + 3, 156, 14});
            ui.text(style, std::to_string(skill.turns), {area.x + 191, area.y + 3, 50, 14},
                    Align::Centre);
        });
    if (skill_list_.chosen() >= 0) {
        const core::Trigger& skill = *skills_[static_cast<std::size_t>(skill_list_.chosen())];
        tome_menu::draw_paper_title(ui, ui.texts.name(skill.name));
        ui.text(styles::text_black, ui.texts.show(core::Message::from_tome(skill.comments)),
                at(328, 80, 220, 260));
    }
    ui.phrase(styles::title, "skills.points", {{"points", points_left()}}, at(32, 332, 232, 15),
              Align::Centre);
    draw_buttons(ui, "button.back", "button.next");
}

core::Kingdom::Picture CharacterWindow::picture() const {
    return picture_ < pictures_.size() ? pictures_[picture_] : core::Kingdom::Picture{};
}

/// In 2.6.x men and women have other pictures. modCreateCharacter.bas:225
void CharacterWindow::choose_sex(bool male) {
    male_ = male;
    std::vector<core::Kingdom::Picture> pictures = kingdom().pictures_for(male);
    if (pictures.empty()) {
        pictures = kingdom().pictures;
    }
    const auto is_same = [](const auto& a, const auto& b) { return a.file == b.file; };
    if (!std::equal(pictures.begin(), pictures.end(), pictures_.begin(), pictures_.end(),
                    is_same)) {
        picture_ = 0;
    }
    pictures_ = std::move(pictures);
}

// 2004:Dt_Main.frm:7046
void CharacterWindow::draw_figure(Ui& ui) {
    const auto [file, face_left, face_top, male] = picture();
    constexpr float largest = 175;
    ui.fitted_picture(ui.pictures.creature(file, "", face_left, face_top).plain,
                      at(336 + (200 - largest) / 2, 104 + (188 - largest) / 2, largest, largest));
    tome_menu::draw_characteristics(ui, *kingdom().character);
}

// 2004:Dt_Main.frm:6973
void CharacterWindow::draw_look(Ui& ui) {
    tome_menu::draw(ui, ui.texts.phrase("create.what_look"), ui.texts.phrase("create.portraits"));
    tome_menu::draw_paper_title(ui, ui.texts.name(kingdom().character->name));
    constexpr std::size_t columns = 3;
    constexpr std::size_t most = 9;
    const std::size_t count = std::min(pictures_.size(), most);
    for (std::size_t i = 0; i < count; ++i) {
        const auto& [file, face_left, face_top, male] = pictures_[i];
        const SDL_FRect face = at(28 + 84 * static_cast<float>(i % columns),
                                  73 + 86 * static_cast<float>(i / columns), 66, 76);
        ui.picture("Misc", {0, 36, 74, 84}, face.x - 4, face.y - 4);
        ui.canvas().draw(ui.pictures.creature(file, "", face_left, face_top).portrait, face.x,
                         face.y);
        if (i == picture_) {
            ui.canvas().draw(ui.pictures.selection(), face.x, face.y);
        }
        if (ui.clicks(face, "face " + std::to_string(i))) {
            ui.sounds.click();
            picture_ = i;
        }
    }
    for (const Key& key : ui.input().keys) {
        const std::size_t step = key.code == SDLK_RIGHT  ? 1
                                 : key.code == SDLK_LEFT ? count - 1
                                 : key.code == SDLK_DOWN ? columns
                                 : key.code == SDLK_UP   ? count - std::min(columns, count)
                                                         : 0;
        picture_ = count > 0 ? (picture_ + step) % count : 0;
    }

    if (tome_menu::check_box(ui, at(52, 331, 82, 18), "create.male", male_)) {
        choose_sex(true);
    }
    if (tome_menu::check_box(ui, at(166, 331, 98, 18), "create.female", !male_)) {
        choose_sex(false);
    }
    ui.phrase(styles::title, "create.male", {}, at(74, 334, 84, 14));
    ui.phrase(styles::title, "create.female", {}, at(188, 334, 84, 14));

    draw_figure(ui);
    draw_buttons(ui, "button.back", "button.next");
}

/// The names are shown in the language of the player, and the character is called so.
void CharacterWindow::suggest_names(Ui& ui) {
    for (std::string& name : names_) {
        name = ui.texts.name(core::make_name(random_, *world_, kingdom().name_set));
    }
    name_list_ = {};
    name_.suggest(names_.front());
}

// 2004:Dt_Main.frm:7145
void CharacterWindow::draw_name(Ui& ui) {
    tome_menu::draw(ui, ui.texts.phrase("create.what_name"), ui.texts.phrase("create.names"));
    tome_menu::draw_paper_title(ui, ui.texts.name(kingdom().character->name));
    const int before = name_list_.chosen();
    bool clicked = false;
    name_list_.frame(ui, {.rows = at(24, 68, 245, 264), .row_height = 22},
                     static_cast<int>(names_.size()),
                     [&](int row, const SDL_FRect& area, bool chosen) {
                         clicked = clicked || ui.clicks(area);
                         ui.text(chosen ? styles::text_gold : styles::text,
                                 names_[static_cast<std::size_t>(row)], area, Align::Centre);
                     });
    if (clicked || name_list_.chosen() != before) {
        name_.suggest(names_[static_cast<std::size_t>(name_list_.chosen())]);
    }
    const SDL_FRect field = at(16, 352, 263, 28);
    ui.picture("DialogAcceptText", field.x, field.y);
    name_.frame(ui, field);

    draw_figure(ui);
    draw_buttons(ui, "button.back", "button.save");
}

}  // namespace ors::app
