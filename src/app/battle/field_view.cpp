#include "app/battle/field_view.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "core/game/battlefield.h"
#include "core/vb.h"

namespace ors::app {
namespace {

constexpr float width = 48;  // of a cell
constexpr float height = 24;
constexpr float left = FieldView::area.x + 12;  // of the first column
constexpr float bottom = FieldView::area.y + 447;

const CreaturePicture& picture_of(Ui& ui, const core::Creature& creature) {
    if (!creature.is_alive()) {
        return ui.pictures.creature(creature.corpse(), {}, 0, 0);
    }
    return ui.pictures.creature(creature.picture(), creature.portrait(), creature.face_left,
                                creature.face_top);
}

bool looks_right(const core::Creature& creature) {
    return !creature.is_alive() || creature.facing == 1;
}

// 2004:Events.bas:968
constexpr double seconds_of_frame = 0.05;

/// Creatures stand on the lower edge of their cells.
SDL_FRect figure_area(const core::Creature& creature, SDL_FPoint size) {
    const SDL_FRect cell = FieldView::cell_area(core::cell_of(creature));
    return {cell.x - std::floor((size.x - width) / 2), cell.y + height - size.y, size.x, size.y};
}
SDL_FRect figure_area(const core::Creature& creature, const engine::Texture& picture) {
    return figure_area(creature, {picture.width(), picture.height()});
}

/// From the far edge of the field to the near one, the dead lie behind the others.
/// 2004:Dt_Main.frm:4570
std::vector<const core::Fighter*> in_order_of_rows(const core::Battle& battle) {
    std::vector<const core::Fighter*> fighters;
    for (const core::Fighter& fighter : battle.fighters) {
        fighters.push_back(&fighter);
    }
    const auto place = [](const core::Fighter* fighter) {
        return fighter->creature->row * 2 + (fighter->creature->is_alive() ? 0 : 1);
    };
    std::stable_sort(fighters.begin(), fighters.end(),
                     [&](const auto* a, const auto* b) { return place(a) > place(b); });
    return fighters;
}

/// The active creature reaches the other one with its weapon and does not have to move.
bool can_strike(const core::Game& game, const core::Creature& target) {
    const core::ItemPtr weapon = game.active->item_in_hand();
    const int distance = core::combat_range(*game.active, target);
    return distance >= weapon->min_range(game.rules) && distance <= weapon->max_range(game.rules);
}

}  // namespace

// 2004:Dt_Main.frm:4126
SDL_FRect FieldView::cell_area(core::Point cell) {
    const float shift = static_cast<float>(cell.y % 2) * width / 2;
    return {left + shift + static_cast<float>(cell.x) * width,
            bottom - static_cast<float>(cell.y + 1) * height, width, height};
}

// 2004:Dt_Main.frm:3483
core::Point FieldView::cell_at(SDL_FPoint point) {
    const int row = std::clamp(static_cast<int>(std::floor((bottom - point.y) / height)), 0,
                               core::Field::rows - 1);
    const SDL_FRect first = cell_area({0, row});
    const int column = static_cast<int>(std::floor((point.x - first.x) / width));
    return {std::clamp(column, 0, core::Field::columns - 1), row};
}

// 2004:Dt_Main.frm:4584
core::CreaturePtr FieldView::fighter_at(Ui& ui, const core::Battle& battle, SDL_FPoint point,
                                        const Fits& fits) {
    const std::vector<const core::Fighter*> fighters = in_order_of_rows(battle);
    for (auto it = fighters.rbegin(); it != fighters.rend(); ++it) {
        const core::CreaturePtr& creature = (*it)->creature;
        const CreaturePicture& picture = picture_of(ui, *creature);
        const SDL_FRect place = figure_area(*creature, picture.plain);
        if (fits(creature) && contains(place, point) &&
            picture.shape.covers(static_cast<int>(point.x - place.x),
                                 static_cast<int>(point.y - place.y), looks_right(*creature))) {
            return creature;
        }
    }
    // The original wanted the mouse to be exactly over the figure. Its cell counts too.
    const core::Point cell = cell_at(point);
    for (const core::Fighter* fighter : fighters) {
        if (core::cell_of(*fighter->creature) == cell && fits(fighter->creature)) {
            return fighter->creature;
        }
    }
    return nullptr;
}

// 2004:Dt_Main.frm:4025
void FieldView::draw(Ui& ui, const core::Game& game, const Marks& marks) {
    const core::Battle& battle = *game.battle;
    const auto clip = ui.canvas().clip(area);
    const engine::Texture* wallpaper = &ui.pictures.wallpaper(battle.wallpaper);
    if (!*wallpaper) {
        wallpaper = &ui.pictures.wallpaper("forest1.bmp");
    }
    ui.canvas().draw(*wallpaper, {0, 0, wallpaper->width(), wallpaper->height()}, area);
    draw_points(ui, *game.active);
    for (const core::Point step : marks.steps) {
        const SDL_FRect cell = cell_area(step);
        ui.canvas().draw(ui.pictures.piece(Pictures::Piece::Step), cell.x, cell.y);
    }

    const core::CreaturePtr& teller = marks.teller ? marks.teller : game.active;
    for (const core::Fighter* fighter : in_order_of_rows(battle)) {
        const core::Creature& creature = *fighter->creature;
        const CreaturePicture& picture = picture_of(ui, creature);
        const bool is_target = fighter->creature == marks.target && can_strike(game, creature);
        const engine::Texture& figure = fighter->creature == game.active ? picture.active
                                        : is_target                      ? picture.target
                                                                         : picture.plain;
        if (animation_ && animation_->creature == fighter->creature) {
            draw_animation(ui);
        } else {
            ui.canvas().draw(figure, {0, 0, figure.width(), figure.height()},
                             figure_area(creature, figure),
                             looks_right(creature) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        }
        if (fighter->creature == teller) {
            draw_lines(ui, *fighter);
        }
    }
    if (effect_) {
        effect_->draw(ui);
        if (effect_->is_over()) {
            effect_.reset();
        }
    }
    if (animation_) {
        animation_->seconds += ui.seconds();
        if (animation_->seconds >= animation_->frames * seconds_of_frame) {
            animation_.reset();
        }
    }
}

/// A frame has its own size, and nothing around it tells whose turn it is.
void FieldView::draw_animation(Ui& ui) const {
    const engine::Texture& film = *animation_->film;
    const core::Creature& creature = *animation_->creature;
    const int frame =
        std::min(static_cast<int>(animation_->seconds / seconds_of_frame), animation_->frames - 1);
    const SDL_FPoint size{std::floor(film.width() / static_cast<float>(animation_->frames)),
                          film.height()};
    ui.canvas().draw(film, {static_cast<float>(frame) * size.x, 0, size.x, size.y},
                     figure_area(creature, size),
                     looks_right(creature) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

// 2004:Events.bas:931
void FieldView::animate(Ui& ui, core::CreaturePtr creature, std::string_view film, int frames) {
    if (const engine::Texture& texture = ui.pictures.effect(film)) {
        animation_ = {std::move(creature), &texture, std::max(frames, 1)};
    }
}

/// A ball for every action point.
void FieldView::draw_points(Ui& ui, const core::Creature& active) {
    constexpr int balls = 20;
    constexpr float size = 25;
    constexpr float x = area.x + (area.w - balls * size) / 2;
    for (int i = 0; i < balls; ++i) {
        const auto ball =
            i < active.action_points() ? Pictures::Piece::FullBall : Pictures::Piece::EmptyBall;
        ui.canvas().draw(ui.pictures.piece(ball), x + static_cast<float>(i) * size, area.y + 8);
    }
    if (const int more = active.action_points() - balls; more > 0) {  // Dt_Main.frm:4820
        ui.text(styles::text, "+" + std::to_string(more), {x + 525, area.y + 14, 60, 14});
    }
}

void FieldView::draw_lines(Ui& ui, const core::Fighter& fighter) {
    constexpr float text_width = 256;
    if (fighter.lines.empty()) {
        return;
    }
    std::vector<std::string> lines;
    std::vector<float> heights;
    float above = 0;  // the last line has its own place
    for (const core::Message& line : fighter.lines) {
        lines.push_back(ui.texts.show(line));
        heights.push_back(ui.text_height(styles::small, lines.back(), text_width));
        above += heights.back();
    }
    above -= heights.back();
    const SDL_FRect cell = cell_area(core::cell_of(*fighter.creature));
    const float head = picture_of(ui, *fighter.creature).plain.height() * 4 / 3;
    const bool at_border = cell.x + text_width > area.x + area.w;
    const float x = at_border ? area.x + area.w - text_width - 8 : cell.x;
    float y = std::max(cell.y + height - std::floor(head) - above, area.y + 32);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        ui.text(styles::small, lines[i], {x, y, text_width, heights[i]},
                at_border ? engine::Align::Right : engine::Align::Left);
        y += heights[i];
    }
}

// The original counted from the top of the figures, and its arrows flew above the heads.
// 2004:Dt_Main.frm:9364
void FieldView::play(Ui& ui, const core::Effect& effect, double pace) {
    using Style = core::Effect::Style;
    const engine::Texture& film = ui.pictures.effect(effect.picture);
    if (!film) {
        return;
    }
    const bool flies = effect.style == Style::Fling || effect.style == Style::Stream;
    const auto aim = [&](const core::Creature& creature) {
        const SDL_FRect figure = figure_area(creature, picture_of(ui, creature).plain);
        return SDL_FPoint{figure.x + figure.w / 2, figure.y + figure.h / (flies ? 3.0F : 2.0F)};
    };
    const core::Creature& from = *effect.from;
    FlyingEffect::Path path{
        .from = aim(from), .to = aim(*effect.to), .to_the_left = effect.to->column < from.column};
    if (effect.style == Style::Fall) {
        path = {.from = {path.to.x, area.y}, .to = path.to};
    } else if (effect.from_head && from.is_alive()) {
        const SDL_FRect figure = figure_area(from, picture_of(ui, from).plain);
        constexpr float half_of_face = 20;
        const auto size = static_cast<float>(Pictures::battle_size);
        const float x = (static_cast<float>(from.face_left) + half_of_face) * size;
        path.from = {figure.x + (looks_right(from) ? figure.w - x : x),
                     figure.y + (static_cast<float>(from.face_top) + half_of_face) * size};
    }
    effect_.emplace(film, effect, path, pace);
}

}  // namespace ors::app
