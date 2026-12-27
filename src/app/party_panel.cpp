#include "app/party_panel.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "app/ui/action.h"
#include "core/vb.h"

namespace ors::app {
namespace {

constexpr float left_arrow = 8;
constexpr float right_arrow = 618;

SDL_FRect arrow_area(float x) { return {PartyPanel::left + x - 8, PartyPanel::top, 32, 84}; }
std::string name_of(std::size_t member) { return "member " + std::to_string(member); }

}  // namespace

void PartyPanel::keep_active_in_view() {
    const auto& party = game_.tome.creatures;
    const auto active = std::find(party.begin(), party.end(), game_.active);
    if (active != party.end()) {
        const auto number = static_cast<std::size_t>(active - party.begin());
        first_ = std::min(first_, number);
        first_ = std::max(first_, number >= places ? number - places + 1 : 0);
    }
    first_ = std::min(first_, party.size() > places ? party.size() - places : 0);
}

// 2004:Dt_Main.frm:1674
void PartyPanel::draw(Ui& ui) {
    beside_.clear();  // the window may be closed
    keep_active_in_view();
    const auto& party = game_.tome.creatures;
    for (std::size_t i = 0; i <= places; ++i) {
        ui.picture("Misc", {139, 89, 32, height}, place_left(i), top);
    }
    for (std::size_t i = 0; i < places; ++i) {
        const float x = place_left(i) + 36;
        const float y = top + 4;
        ui.picture("Misc", {0, 36, 90, height}, x - 4, top);
        if (first_ + i >= party.size()) {
            ui.canvas().draw(ui.pictures.hatch(), x, y);
            continue;
        }
        const auto& member = party[first_ + i];
        draw_member(ui, *member, x, y);
        if (member == game_.active) {
            ui.canvas().draw(ui.pictures.selection(), x, y);
        }
    }
    if (first_ > 0) {
        ui.picture("Misc", {144, 18, 18, 18}, left + left_arrow, top + 32);
    }
    if (first_ + places < party.size()) {
        ui.picture("Misc", {108, 18, 18, 18}, left + right_arrow, top + 32);
    }
}

void PartyPanel::stand_beside(Ui& ui, const SDL_FRect& window) {
    ui.focus(window);
    if (!ui.display().is_small || game_.in_combat()) {
        return;
    }
    constexpr std::size_t rows = 5;
    constexpr float width = 90;
    const auto& party = game_.tome.creatures;
    const float side = window.x + window.w + 8;
    const auto columns = static_cast<float>((party.size() + rows - 1) / rows);
    const SDL_FRect& whole = ui.display().whole;
    if (whole.h > whole.w || side + columns * width > whole.x + whole.w) {
        ui.focus({left, top, place_width * places + 32, height});
        return;
    }
    for (std::size_t i = 0; i < party.size(); ++i) {
        const SDL_FRect place{side + width * static_cast<float>(i / rows),
                              window.y + height * static_cast<float>(i % rows), width, height};
        beside_.push_back(place);
        ui.focus(place);
        ui.picture("Misc", {0, 36, width, height}, place.x, place.y);
        draw_member(ui, *party[i], place.x + 4, place.y + 4);
        if (party[i] == game_.active) {
            ui.canvas().draw(ui.pictures.selection(), place.x + 4, place.y + 4);
        }
    }
}

// 2004:Dt_Main.frm:1733
void PartyPanel::draw_member(Ui& ui, const core::Creature& creature, float x, float y) {
    ui.canvas().draw(ui.pictures
                         .creature(creature.picture(), creature.portrait(), creature.face_left,
                                   creature.face_top)
                         .portrait,
                     x, y);
    if (!creature.can_act()) {
        ui.canvas().draw(ui.pictures.hatch(), x, y);
    }
    float full = 0;
    float colour = 0;
    if (creature.hp_max > 0 && creature.is_alive()) {
        const double health = static_cast<double>(creature.hp) / creature.hp_max;
        full = static_cast<float>(core::vb::round(height * health));
        colour = health * 100 <= 50 ? 32 : 16;
    }
    ui.picture("Misc", {90, 36, 16, height - full}, x + 70, y - 4);
    ui.picture("Misc", {90 + colour, 36 + height - full, 16, full}, x + 70, y - 4 + height - full);
}

core::CreaturePtr PartyPanel::member_by_key(const Ui& ui) const {
    const auto& party = game_.tome.creatures;
    const auto active = std::find(party.begin(), party.end(), game_.active);
    const std::size_t number = static_cast<std::size_t>(active - party.begin());
    for (const Key& key : ui.input().keys) {
        switch (action_for(key)) {
            case Action::NextMember: return party[(number + 1) % party.size()];
            case Action::PreviousMember: return party[(number + party.size() - 1) % party.size()];
            default: break;
        }
    }
    return nullptr;
}

// 2004:Dt_Main.frm:13881
core::CreaturePtr PartyPanel::clicked_member(Ui& ui) {
    if (game_.in_combat() || game_.tome.creatures.empty()) {
        return nullptr;
    }
    if (core::CreaturePtr member = member_by_key(ui)) {
        ui.sounds.click();
        return member;
    }
    const auto& party = game_.tome.creatures;
    for (std::size_t i = 0; i < std::min(beside_.size(), party.size()); ++i) {
        if (ui.clicks(beside_[i], name_of(i))) {
            ui.sounds.click();
            return party[i];
        }
    }
    // An arrow moves the row by one, the frame around the active member stays in its place.
    const auto active = std::find(party.begin(), party.end(), game_.active);
    const auto number = static_cast<std::size_t>(active - party.begin());
    std::size_t chosen = party.size();
    if (first_ > 0 && ui.clicks(arrow_area(left_arrow))) {
        --first_;
        chosen = std::min(number, first_ + places - 1);
    } else if (first_ + places < party.size() && ui.clicks(arrow_area(right_arrow))) {
        ++first_;
        chosen = std::max(number, first_);
    }
    for (std::size_t i = 0; i < places && first_ + i < party.size(); ++i) {
        if (ui.clicks(place_area(i), name_of(first_ + i))) {
            chosen = first_ + i;
        }
    }
    if (chosen >= party.size()) {
        return nullptr;
    }
    ui.sounds.click();
    return party[chosen];
}

core::CreaturePtr PartyPanel::target_member(Ui& ui) const {
    const auto& party = game_.tome.creatures;
    for (std::size_t i = 0; i < places && first_ + i < party.size(); ++i) {
        if (ui.right_clicks(place_area(i))) {
            ui.sounds.click();
            return party[first_ + i];
        }
    }
    return nullptr;
}

bool PartyPanel::has_place(SDL_FPoint point) const {
    return point.y > top - 32 ||
           std::any_of(beside_.begin(), beside_.end(),
                       [&](const SDL_FRect& place) { return contains(place, point); });
}

// 2004:Dt_Main.frm:1925
core::CreaturePtr PartyPanel::member_at(SDL_FPoint point) const {
    if (game_.in_combat()) {
        return nullptr;
    }
    for (std::size_t i = 0; i < beside_.size(); ++i) {
        if (contains(beside_[i], point)) {
            return game_.tome.creatures[i];
        }
    }
    const float place = std::clamp(std::floor((point.x - left) / place_width), 0.0F, 4.0F);
    const std::size_t number = first_ + static_cast<std::size_t>(place);
    const auto& party = game_.tome.creatures;
    return number < party.size() ? party[number] : nullptr;
}

}  // namespace ors::app
