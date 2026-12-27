#include "app/battle/fight_panel.h"

#include <algorithm>
#include <format>
#include <string>

#include "app/party_panel.h"
#include "app/screen.h"
#include "app/windows/dice.h"
#include "core/game/gear.h"

namespace ors::app {
namespace {

using engine::Align;

constexpr float x_of(float inside) { return FightPanel::left + inside; }
constexpr float y_of(float inside) { return FightPanel::top + inside; }

/// The name at the bottom of the screen, below the portrait.
void draw_name(Ui& ui, const core::Creature& creature, bool on_the_left) {
    const core::ItemPtr weapon = creature.item_in_hand();
    std::string name = ui.texts.name(creature.name);
    if (weapon->name != "Hand") {
        name = ui.texts.phrase("battle.fighter",
                               {{"name", name}, {"weapon", ui.texts.name(weapon->name)}});
    }
    ui.text(styles::text, name, {FightPanel::left, screen_height - 14, FightPanel::width, 14},
            on_the_left ? Align::Left : Align::Right);
}

void draw_fighter(Ui& ui, const core::Creature& creature, bool on_the_left) {
    PartyPanel::draw_member(ui, creature, x_of(on_the_left ? 36 : 424), y_of(4));
    draw_name(ui, creature, on_the_left);
}

/// More shields for more parts of the body that are covered, better ones for better armour.
/// 2004:Dt_Main.frm:4979
void draw_armour(Ui& ui, const core::Creature& creature) {
    int parts = 0;
    int sum = 0;
    for (int part = 0; part < 8; ++part) {
        if (const int percent = creature.body_resistance_with_armor(part); percent > 0) {
            ++parts;
            sum += percent;
        }
    }
    if (parts == 0) {
        return;
    }
    const double mean = static_cast<double>(sum) / parts;
    const auto shield = mean < 26   ? Pictures::Piece::WoodenShield
                        : mean < 76 ? Pictures::Piece::SilverShield
                                    : Pictures::Piece::GoldenShield;
    for (int i = 0; i < (parts + 1) / 2; ++i) {
        ui.canvas().draw(ui.pictures.piece(shield), x_of(268 + 36 * static_cast<float>(i)),
                         y_of(2));
    }
}

/// The bonuses that the player may see: a friend does not know everything about its own things, and
/// a blow that misses tells nothing about its bonus. Dt_Main.frm:1427
core::BattleDice without_secrets(const core::Game& game, const core::Creature& opponent,
                                 core::BattleDice dice) {
    if (!game.rules.things_have_limits) {
        return dice;
    }
    if (game.active->is(core::Creature::Friendly)) {
        const core::GearBonuses hidden = core::hidden_bonuses(*game.active, game.rules);
        dice.attack_bonus -= hidden.attack;
        dice.damage_bonus -= hidden.damage;
    }
    if (game.globals.attack_roll < opponent.defense()) {
        dice.attack_bonus = 0;
    }
    return dice;
}

}  // namespace

// 2004:Dt_Main.frm:1604
void FightPanel::draw(Ui& ui, const core::Game& game, const core::CreaturePtr& opponent,
                      const core::BattleDice* dice) {
    ui.picture("CombatRoll", left, top);
    if (game.battle->find(game.active) == nullptr) {
        return;  // nobody has had a turn yet
    }
    const bool on_the_left = game.active->is(core::Creature::Friendly);
    draw_fighter(ui, *game.active, on_the_left);
    if (!opponent || opponent == game.active) {
        return;
    }
    ui.text(styles::large, std::to_string(core::known_defense(*opponent, game.rules)),
            {x_of(128), y_of(8), 46, 28}, Align::Centre);
    draw_fighter(ui, *opponent, !on_the_left);
    draw_armour(ui, *opponent);
    if (dice != nullptr) {
        draw_dice(ui, without_secrets(game, *opponent, *dice));
    }
}

void FightPanel::draw_dice(Ui& ui, const core::BattleDice& dice) {
    constexpr double seconds_per_side = 0.06;
    constexpr float y = y_of(40);
    seconds_ += ui.seconds();
    // Between two frames the state goes one step on, so sides change with the time only.
    if (seconds_ > seconds_per_side) {
        seconds_ = 0;
        SDL_rand_r(&random_, 2);
    }
    Uint64 random = random_;
    const auto side_of = [&](int side, int sides, bool rolls) {
        if (!rolls) {
            return side;
        }
        return SDL_rand_r(&random, 2) == 0 ? SDL_rand_r(&random, sides) + 1
                                           : -SDL_rand_r(&random, 4);
    };
    const auto draw_bonus = [&](int bonus, float x) {
        if (bonus != 0) {
            ui.text(styles::small, std::format("{:+}", bonus), {x_of(x), y, die_size, 10},
                    Align::Right);
        }
    };
    if (dice.attack > 0) {
        const bool rolls = rolling_ == Rolling::Attack;
        draw_die(ui, 20, side_of(dice.attack, 20, rolls), x_of(132), y);
        draw_bonus(rolls ? 0 : dice.attack_bonus, 132);
    }
    const bool rolls = rolling_ == Rolling::Damage;
    float x = 180;
    for (const int side : dice.damage) {
        draw_die(ui, dice.sides, side_of(side, dice.sides, rolls), x_of(x), y);
        x += 46;
    }
    if (!dice.damage.empty()) {
        draw_bonus(rolls ? 0 : dice.damage_bonus, x - 46 + 2);
    }
}

}  // namespace ors::app
