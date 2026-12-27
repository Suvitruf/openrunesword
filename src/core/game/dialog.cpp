#include "core/game/dialog.h"

#include <algorithm>
#include <numeric>
#include <utility>

namespace ors::core {

Task<> tell(Game& game, Message text) {
    Dialog dialog;
    dialog.text = std::move(text);
    co_await game.host.show(std::move(dialog));
}

std::vector<int> throw_dice(Game& game, int count, int sides) {
    game.globals.die_count = std::clamp(count, 1, 5);
    game.globals.die_sides = sides;
    std::vector<int> dice(static_cast<std::size_t>(game.globals.die_count));
    for (int& die : dice) {
        die = game.random.die(sides);
    }
    return dice;
}

Task<int> roll_openly(Game& game, CreaturePtr speaker, Message text, int dice_code) {
    Dialog dialog;
    dialog.kind = Dialog::Kind::Dice;
    dialog.speaker = std::move(speaker);
    dialog.text = std::move(text);
    dialog.buttons = {Button::Roll};
    co_await game.host.show(dialog);

    constexpr int first_twenty = 24;
    const Dice dice = dice_code < first_twenty ? Dice::from_code(dice_code) : Dice{1, 20, 0};
    dialog.die_sides = dice.sides;
    dialog.dice = throw_dice(game, dice.count, dice.sides);
    dialog.buttons = {Button::Ok};
    const int sum = std::accumulate(dialog.dice.begin(), dialog.dice.end(), 0);
    co_await game.host.show(std::move(dialog));
    co_return sum;
}

CreaturePtr find_speaker(const Game& game, std::string_view name) {
    if (name == "CreatureWithTurn" || name == "CreatureNow") {
        return game.active;
    }
    if (name == "CreatureTarget") {
        return game.globals.creature_target;
    }
    using Creatures = const Collection<Creature>*;
    for (const Creatures creatures :
         {Creatures(&game.tome.creatures), Creatures(&game.encounter->creatures)}) {
        for (const CreaturePtr& creature : *creatures) {
            if (creature->name.find(name) != std::string::npos) {
                return creature;
            }
        }
    }
    return nullptr;
}

}  // namespace ors::core
