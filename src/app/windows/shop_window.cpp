#include "app/windows/shop_window.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "app/map/map_view.h"
#include "app/screen.h"
#include "app/windows/dialog_parts.h"
#include "core/game/gear.h"

namespace ors::app {
namespace {

using engine::Align;

constexpr float width = 686;
constexpr float height = 392;
constexpr float left = (screen_width - width) / 2;
constexpr float top = (MapView::area.h - height) / 2;
constexpr float buttons_y = height - 30;
constexpr float row_height = 102;

SDL_FRect at(float x, float y, float w, float h) { return {left + x, top + y, w, h}; }

struct Column {
    float title;
    float rows;
    float picture;
    float text;
    float bar;
    float button;
    std::string_view button_phrase;
};
constexpr std::array columns{Column{47, 43, 43, 115, 23, 41, "button.buy"},
                             Column{351, 357, 578, 357, 644, 351, "button.sell"}};

/// Gold has a short name. The original has a word for every currency, and with an "s" at the end
/// of it, so in Colony Prime everything cost "Creditss". modDialog.bas:732
std::string price_text(const Ui& ui, const core::Ruleset& rules, int price) {
    return rules.money_is_gold
               ? ui.texts.phrase("shop.price", {{"price", price}})
               : ui.texts.phrase("shop.price_in",
                                 {{"price", price}, {"currency", ui.texts.name(rules.currency)}});
}

/// modDialog.bas:764
std::string title_of(const Ui& ui, const core::Ruleset& rules, const core::Item& item) {
    const std::string name = ui.texts.name(item.name);
    if (item.is_ready()) {
        return ui.texts.phrase("shop.worn", {{"item", name}});
    }
    if (rules.things_have_limits && item.min_level() > 1) {
        return ui.texts.phrase("shop.with_level", {{"item", name}, {"level", item.min_level()}});
    }
    return name;
}

/// Protection of an armor or damage of a weapon.
std::string use_of(const Ui& ui, const core::Item& item) {
    if (item.wear_type() < core::Item::OneHand) {
        return ui.texts.phrase("shop.protection", {{"percent", item.resistance}});
    }
    if (item.damage > 0) {
        return ui.texts.phrase("shop.damage",
                               {{"dice", core::Dice::from_code(item.damage - 1).text()}});
    }
    return {};
}

void draw_thing(Ui& ui, const core::Ruleset& rules, const Column& column, float y,
                const core::Item& item, int price, bool chosen) {
    const SDL_FPoint size = item_size(ui, item);
    draw_item(ui, item,
              {left + column.picture + std::floor((64 - size.x) / 2),
               y - 2 + std::floor((96 - size.y) / 2)});

    const TextStyle style = chosen ? styles::text_gold : styles::text;
    const auto write = [&](const std::string& text, float line) {
        return ui.text(style, text, {left + column.text, line, 214, 28}, Align::Centre);
    };
    std::vector<std::string> facts{
        ui.texts.phrase("shop.size", {{"bulk", item.bulk()}, {"weight", item.weight()}})};
    if (rules.things_have_limits && !item.fits_everybody()) {
        facts.push_back(ui.texts.phrase(
            "shop.only_for", {{"size", ui.texts.phrase(core::size_phrase(item.size()))}}));
    }
    facts.push_back(use_of(ui, item));

    // The name of the original is always in one line. Below a longer one the lines come closer.
    constexpr float text_line = 14;
    constexpr float usual_step = 18;
    const float place_for_price = y + 78;
    float line = y + 6;
    line += std::max(write(title_of(ui, rules, item), line), text_line);
    const float room = (place_for_price - line) / static_cast<float>(facts.size());
    const float step = std::min(std::floor(room), usual_step);
    for (const std::string& fact : facts) {
        write(fact, line + step - text_line);
        line += step;
    }
    write(price_text(ui, rules, price), place_for_price);
}

}  // namespace

// 2004:Dt_Main.frm:10938
void ShopWindow::frame(Ui& ui) {
    party_panel_.stand_beside(ui, {left, top, width, height});
    const core::CreaturePtr member = party_panel_.clicked_member(ui);
    if (member && member != game_.active) {
        game_.active = member;
        lists_[Own] = {};
    }
    read_keys(ui);

    ui.picture("DialogBuySell", left, top);
    constexpr float title_width = 284;
    const std::string money = price_text(ui, game_.rules, game_.active->money());
    const float place_for_name = title_width - ui.text_width(styles::title, money) - 8;
    ui.text(styles::title, ui.texts.name(shop_.merchant->name),
            at(columns[Goods].title, 12, title_width, 14));
    ui.text(styles::title, ui.texts.name(game_.active->name),
            at(columns[Own].title, 12, place_for_name, 14));
    ui.text(styles::title, money, at(columns[Own].title, 12, title_width, 14), Align::Right);
    draw_list(ui, Goods);
    draw_list(ui, Own);
    if (ui.button(left + width - 102, top + buttons_y, "button.done")) {
        close();
    }
}

void ShopWindow::draw_list(Ui& ui, Side side) {
    const Column& column = columns[side];
    List& list = lists_[side];
    list.things = core::things_for_sale(side == Goods ? *shop_.goods : game_.active->items);
    if (list.chosen &&
        std::find(list.things.begin(), list.things.end(), list.chosen) == list.things.end()) {
        list.box.choose(std::max(list.box.chosen() - 1, 0));  // it has been bought
    }
    const ListBox::Layout layout{.rows = at(column.rows, 50, 278, 3 * row_height),
                                 .row_height = row_height,
                                 .bar = at(column.bar, 44, 18, 312),
                                 .has_keys = side == side_};
    list.box.frame(ui, layout, static_cast<int>(list.things.size()),
                   [&](int row, const SDL_FRect& area, bool chosen) {
                       const core::Item& item = *list.things[static_cast<std::size_t>(row)];
                       draw_thing(ui, game_.rules, column, area.y, item,
                                  side == Goods ? shop_.price_of(item) : shop_.offer_for(item),
                                  chosen);
                   });
    if (side == Goods && list.things.empty()) {
        ui.phrase(
            styles::text, "shop.nothing_left", {{"name", ui.texts.name(shop_.merchant->name)}},
            at(column.rows + 10, 50 + row_height, layout.rows.w - 20, row_height), Align::Centre);
    }
    if (ui.clicks(layout.rows)) {
        side_ = side;
    }
    const int chosen = list.box.chosen();
    list.chosen = chosen >= 0 ? list.things[static_cast<std::size_t>(chosen)] : nullptr;
    if (ui.button(left + column.button, top + buttons_y, column.button_phrase)) {
        trade(side);
    }
}

/// The original did not know them here.
void ShopWindow::read_keys(Ui& ui) {
    for (const Key& key : ui.input().keys) {
        if (key.repeat) {
            continue;
        }
        switch (key.code) {
            case SDLK_LEFT: side_ = Goods; break;
            case SDLK_RIGHT: side_ = Own; break;
            case SDLK_TAB: side_ = side_ == Goods ? Own : Goods; break;
            case SDLK_B: trade(Goods); break;
            case SDLK_S: trade(Own); break;
            case SDLK_RETURN:
            case SDLK_KP_ENTER: trade(side_); break;
            case SDLK_ESCAPE: close(); break;
            default: break;
        }
    }
}

void ShopWindow::trade(Side side) {
    if (const core::ItemPtr& thing = lists_[side].chosen) {
        ask(side == Goods ? Request{.buy = thing} : Request{.sell = thing});
    }
}

}  // namespace ors::app
