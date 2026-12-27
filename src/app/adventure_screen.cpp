#include "app/adventure_screen.h"

#include <algorithm>
#include <array>
#include <string_view>
#include <utility>
#include <vector>

#include "app/border.h"
#include "app/screen.h"
#include "core/game/rest.h"

namespace ors::app {
namespace {

using engine::Align;

constexpr float panel_top = PartyPanel::top;
constexpr float panel_height = PartyPanel::height;
constexpr float buttons_top = 475;

}  // namespace

std::optional<Command> AdventureScreen::take_command() {
    if (commands_.empty()) {
        return std::nullopt;
    }
    return std::exchange(commands_, {}).back();  // only the last wish counts
}

void AdventureScreen::forget_commands() {
    std::erase_if(commands_,
                  [](const Command& command) { return !is_about_program(command.action); });
}

void AdventureScreen::show_line(std::string text) {
    line_ = std::move(text);
    line_seconds_ = 4;
}

void AdventureScreen::frame(Ui& ui) {
    if (game_.in_combat()) {
        battle_view_.draw_field(ui);
    } else {
        map_view_.draw(ui, game_);
    }
    draw_frame(ui);
    journal_.frame(ui);
    draw_runes(ui);
    draw_buttons(ui);
    draw_side_buttons(ui);
    if (game_.in_combat()) {
        battle_view_.draw_panel(ui);
    } else {
        party_panel_.draw(ui);
    }
    draw_message(ui);
    if (!game_.in_combat()) {
        read_map_input(ui);
    } else if (auto command = battle_view_.read_input(ui)) {
        commands_.push_back(std::move(*command));
    }
    read_keys(ui);
}

void AdventureScreen::draw_frame(Ui& ui) {
    draw_border(ui);
    draw_border_row(ui, panel_top - 32);
    draw_border_row(ui, panel_top - 16);
    const float left = game_.in_combat() ? FightPanel::left : PartyPanel::left;
    for (float x = 32; x < left; x += 47) {
        const float width = std::min(left - x, 47.0F);
        ui.picture("DialogShow", {6, 64, width, panel_height}, x, panel_top);
        ui.picture("DialogShow", {6, 64, width, panel_height}, screen_width - x - width, panel_top);
    }

    const core::Tome& tome = game_.tome;
    ui.text(
        styles::small,
        ui.texts.phrase(
            "time.now",
            {{"turn", tome.turn}, {"day", tome.cycle}, {"moon", tome.moon}, {"year", tome.year}}),
        {0, 2, screen_width, 14}, Align::Centre);
}

// 2004:Dt_Main.frm:9604
void AdventureScreen::draw_runes(Ui& ui) {
    if (game_.map->is(core::Map::NoRunes)) {
        lit_runes_.clear();
        return;
    }
    if (!lit_runes_.empty()) {
        if (rune_seconds_ == 0) {
            ui.sounds.signal("cast");
        }
        rune_seconds_ += ui.seconds();
        if (rune_seconds_ > 0.35) {
            lit_runes_.pop_front();
            rune_seconds_ = 0;
        }
    }
    const auto is_lit = [this](int rune) {
        return !lit_runes_.empty() &&
               std::count(lit_runes_.front().begin(), lit_runes_.front().end(), rune) > 0;
    };
    for (int rune = 0; rune < 20; ++rune) {
        const float x = rune < 10 ? 0 : screen_width - 32;
        const float y = static_cast<float>(16 + rune % 10 * 32);
        const int count = game_.map->runes[static_cast<std::size_t>(rune)];
        if (ui.points_at({x, y, 32, 32})) {
            const std::string name = ui.texts.phrase("rune." + std::to_string(rune));
            show_hint(ui.texts.phrase("hint.rune", {{"count", count}, {"name", name}}));
        }
        const float shade = is_lit(rune) ? 128 : count > 0 ? 0 : 64;
        ui.picture("RuneSet",
                   {static_cast<float>(rune % 10 * 32), static_cast<float>(rune / 10 * 32) + shade,
                    32, 32},
                   x, y);
        ui.text(styles::small, count > 0 ? std::to_string(count) : "-", {x, y + 22, 32, 10},
                Align::Centre);
    }
}

// 2004:Dt_Main.frm:9638
void AdventureScreen::draw_buttons(Ui& ui) {
    struct Item {
        float x;
        const char* phrase;
        Action action;
    };
    constexpr std::array on_map{Item{236, "button.search", Action::Search},
                                Item{334, "button.listen", Action::Listen},
                                Item{432, "button.open", Action::Open}};
    constexpr std::array in_battle{Item{236, "button.defend", Action::Defend},
                                   Item{334, "button.wait", Action::Wait},
                                   Item{432, "button.flee", Action::Flee}};
    std::vector<Item> buttons{
        {40, "button.equip", Action::Equip},
        {138, "button.talk", Action::Talk},
        {670, battle_view_.is_choosing() ? "button.cancel" : "button.skills", Action::Skills}};
    const auto& others = game_.in_combat() ? in_battle : on_map;
    buttons.insert(buttons.end(), others.begin(), others.end());
    const bool can_guard = game_.in_combat() && game_.rules.party_can_guard;
    const bool can_camp = core::can_camp(game_);
    if (can_guard || can_camp) {  // Dt_Main.frm:11350
        buttons.push_back(can_guard ? Item{530, "button.guard", Action::Guard}
                                    : Item{530, "button.camp", Action::Camp});
    }
    std::string hint = std::exchange(hint_, {});
    if (battle_view_.is_choosing()) {
        hint = ui.texts.phrase("battle.choose_target");
    }
    if (!hint.empty()) {
        ui.text(styles::text, hint, {40, buttons_top, 504, 14}, Align::Centre);
    }
    for (const Item& item : buttons) {
        const bool hidden = !hint.empty() && item.action != Action::Skills;
        if (!hidden && ui.button(item.x, buttons_top, item.phrase)) {
            press(item.action);
        }
    }
    const bool is_here = !game_.in_combat() || game_.battle->find(game_.active) != nullptr;
    if (is_here && !can_guard && !can_camp) {
        ui.text(styles::title, ui.texts.name(game_.active->name), {528, buttons_top, 136, 14},
                Align::Right);
    }

    // The menu and the journal are in the corners.
    struct Corner {
        float x;
        float picture;
        Action action;
        std::string_view name;
    };
    constexpr float y = panel_top - 32;
    for (const Corner& corner : {Corner{0, 0, Action::Menu, "menu"},
                                 Corner{screen_width - 32, 64, Action::Journal, "journal"}}) {
        const SDL_FRect area{corner.x, y, 32, 32};
        const float pressed = ui.holds(area) ? 32 : 0;
        ui.picture("Misc", {corner.picture + pressed, 147, 32, 32}, corner.x, y);
        if (ui.clicks(area, corner.name)) {
            ui.sounds.click();
            press(corner.action);
        }
    }
}

void AdventureScreen::press(Action action) {
    if (action == Action::Journal) {
        turn_journal();
    } else if (action == Action::Skills && battle_view_.is_choosing()) {
        battle_view_.choose(nullptr);  // this button is "Cancel" now
    } else {
        commands_.push_back({.action = action});
    }
}

/// A window of another shape than the screen has free room beside it or below. There fingers get
/// larger buttons.
void AdventureScreen::draw_side_buttons(Ui& ui) {
    struct Item {
        const char* phrase;
        Action action;
    };
    using Group = std::vector<Item>;
    const bool is_choosing = battle_view_.is_choosing();
    const Group usual{{"button.menu", Action::Menu},
                      {"button.journal", Action::Journal},
                      {"button.equip", Action::Equip},
                      {is_choosing ? "button.cancel" : "button.skills", Action::Skills}};
    Group here = game_.in_combat() ? Group{{"button.defend", Action::Defend},
                                           {"button.wait", Action::Wait},
                                           {"button.flee", Action::Flee},
                                           {"button.talk", Action::Talk}}
                                   : Group{{"button.search", Action::Search},
                                           {"button.open", Action::Open},
                                           {"button.listen", Action::Listen},
                                           {"button.talk", Action::Talk}};
    if (game_.in_combat() && game_.rules.party_can_guard) {
        here.push_back({"button.guard", Action::Guard});
    } else if (core::can_camp(game_)) {
        here.push_back({"button.camp", Action::Camp});
    }
    const auto draw = [&](const Group& group, SDL_FRect place, SDL_FPoint step) {
        for (const Item& item : group) {
            const bool hidden = is_choosing && item.action != Action::Skills;
            if (!hidden && ui.large_button(place, ui.texts.phrase(item.phrase))) {
                press(item.action);
            }
            place.x += step.x;
            place.y += step.y;
        }
    };

    constexpr float gap = 12;
    const SDL_FRect& area = ui.canvas().area();
    const float beside = -area.x - 2 * gap;
    const float below = area.y + area.h - screen_height - gap;
    constexpr float smallest_width = 110;
    constexpr float smallest_height = 60;
    if (!ui.by_finger()) {
        return;
    }
    if (beside >= smallest_width) {
        const float width = std::min(beside, 190.0F);
        const auto draw_column = [&](const Group& group, float x) {
            constexpr float height = 90;
            const auto count = static_cast<float>(group.size());
            const float pause = (screen_height - count * height) / (count + 1);
            draw(group, {x, pause, width, height}, {0, pause + height});
        };
        draw_column(usual, area.x + gap);
        draw_column(here, area.x + area.w - gap - width);
    } else if (below >= 2 * (smallest_height + gap)) {
        const float height = std::min(below / 2 - gap, 100.0F);
        const auto draw_row = [&](const Group& group, float y) {
            const float width = (screen_width - gap) / static_cast<float>(group.size()) - gap;
            draw(group, {gap, y, width, height}, {width + gap, 0});
        };
        const float top = screen_height + gap;
        draw_row(here, top);
        draw_row(usual, top + height + gap);  // nearer to the hand
    }
}

void AdventureScreen::draw_message(Ui& ui) {
    line_seconds_ = std::max(line_seconds_ - ui.seconds(), 0.0);
    if (game_.in_combat()) {
        return;  // the names of the two fighters are here
    }
    if (line_seconds_ > 0) {
        ui.text(styles::small, line_, {0, screen_height - 14, screen_width, 14}, Align::Centre);
        return;
    }
    // The name of the place under the mouse, if the party has been there. 2004:Dt_Main.frm:3156
    if (ui.points_at(MapView::area)) {
        const core::Point cell = map_view_.cell_under(ui.input().mouse);
        const auto encounter =
            game_.map->contains(cell.x, cell.y) ? game_.map->encounter_at(cell.x, cell.y) : nullptr;
        if (encounter && encounter->is(core::Encounter::UseHint) &&
            encounter->is(core::Encounter::HaveEntered)) {
            ui.text(styles::text, ui.texts.name(encounter->name),
                    {0, screen_height - 16, screen_width, 14}, Align::Centre);
        }
    }
}

void AdventureScreen::read_map_input(Ui& ui) {
    map_view_.drag(game_, ui.slide(MapView::area));
    if (ui.clicks(MapView::area)) {
        commands_.push_back({.cell = map_view_.cell_under(ui.input().mouse)});
    }
    if (core::CreaturePtr member = party_panel_.clicked_member(ui)) {
        commands_.push_back({.member = std::move(member)});
    }
    if (core::CreaturePtr target = party_panel_.target_member(ui)) {
        commands_.push_back({.action = Action::QuickSkill, .member = std::move(target)});
    } else if (ui.right_clicks(MapView::area)) {
        commands_.push_back({.action = Action::QuickSkill});
    }
    scroll_at_border(ui);
}

void AdventureScreen::read_keys(Ui& ui) {
    const auto scroll = [this](int right, int down) {
        if (!game_.in_combat()) {
            map_view_.scroll(game_, right, down);
        }
    };
    for (const Key& key : ui.input().keys) {
        switch (const Action action = action_for(key)) {
            case Action::None:
            case Action::PreviousMember:  // see PartyPanel
            case Action::NextMember: break;
            case Action::ScrollLeft: scroll(-1, 0); break;
            case Action::ScrollRight: scroll(1, 0); break;
            case Action::ScrollUp: scroll(0, -1); break;
            case Action::ScrollDown: scroll(0, 1); break;
            case Action::Journal: turn_journal(); break;
            case Action::Menu: escape(); break;
            default:
                if (!is_setting(action) && (!key.repeat || action <= Action::StepDown)) {
                    commands_.push_back({.action = action});
                }
        }
    }
}

void AdventureScreen::escape() {
    if (battle_view_.is_choosing()) {
        battle_view_.choose(nullptr);
    } else if (journal_.is_open()) {
        journal_.close();
    } else {
        commands_.push_back({.action = Action::Menu});
    }
}

void AdventureScreen::turn_journal() {
    if (journal_.is_open()) {
        journal_.close();
    } else {
        journal_.open();
    }
}

/// The mouse at the edge of the screen moves the map. 2004:Dt_Main.frm:12887
void AdventureScreen::scroll_at_border(Ui& ui) {
    scroll_pause_ = std::max(scroll_pause_ - ui.seconds(), 0.0);
    const SDL_FPoint mouse = ui.input().mouse;
    constexpr SDL_FRect screen{0, 0, screen_width, screen_height};
    if (scroll_pause_ > 0 || !contains(screen, mouse) || ui.input().device != Device::Mouse) {
        return;
    }
    int right = 0;
    int down = 0;
    // Buttons and runes lie near the borders, so only the very edge counts.
    if (mouse.x < 3 || mouse.x > screen_width - 4) {
        right = mouse.x < 3 ? -1 : 1;
    } else if (mouse.y < 8 || mouse.y > screen_height - 8) {
        down = mouse.y < 8 ? -1 : 1;
    }
    if (right != 0 || down != 0) {
        map_view_.scroll(game_, right, down);
        scroll_pause_ = 0.12;
    }
}

}  // namespace ors::app
