#include "app/windows/items_window.h"

#include <algorithm>
#include <array>
#include <utility>

#include "app/party_panel.h"
#include "app/windows/dialog_parts.h"
#include "core/game/gear.h"
#include "core/game/items.h"
#include "core/vb.h"

namespace ors::app {
namespace {

using engine::Align;

// The original had all these windows at the left edge, one over the other. Here the runes stay in
// view, and an open chest does not hide what lies on the ground.
constexpr float window_top = 32;
constexpr float window_left = 32;
constexpr float window_height = 436;
constexpr float inventory_width = 584;
constexpr float grid_width = 316;

constexpr float cell_size = 34;
constexpr float buttons_y = 406;

struct Block {
    int first;
    int last;
    int columns;
    SDL_FPoint corner;
};
// 2004:Dt_Main.frm:9798
constexpr std::array inventory_blocks{
    Block{1, 6, 2, {22, 44}},
    Block{7, 12, 2, {190, 44}},
    Block{13, 16, 2, {106, 44}},
    Block{17, 20, 2, {22, 160}},
    Block{21, 24, 2, {190, 160}},
    Block{25, 26, 2, {106, 120}},
    Block{27, 30, 2, {106, 154}},
    Block{31, 32, 2, {106, 222}},
    Block{33, 38, 2, {22, 244}},
    Block{39, 44, 2, {190, 244}},
    Block{45, 48, 2, {106, 328}},
    Block{core::first_bag_cell, core::last_bag_cell, core::bag_columns, {290, 44}}};
constexpr std::array grid_blocks{Block{1, core::last_container_cell, core::bag_columns, {23, 45}}};

/// In 2.6.4 only those who have examined a thing know what it does. Item.cls:236
std::string hint_of(const Ui& ui, const core::Item& item, const core::Ruleset& rules) {
    const std::string name = ui.texts.item(item);
    const bool is_known = !rules.things_have_limits || item.is_examined();
    if (is_known && item.wear_type() < core::Item::OneHand) {
        return ui.texts.phrase("hint.armor", {{"name", name},
                                              {"bulk", item.bulk()},
                                              {"weight", item.weight()},
                                              {"percent", item.resistance}});
    }
    if (is_known && item.damage > 0) {
        const std::string dice = core::Dice::from_code(item.damage - 1).text();
        return ui.texts.phrase(
            "hint.weapon",
            {{"name", name}, {"bulk", item.bulk()}, {"weight", item.weight()}, {"dice", dice}});
    }
    return ui.texts.phrase("hint.item",
                           {{"name", name}, {"bulk", item.bulk()}, {"weight", item.weight()}});
}

}  // namespace

void ItemsWindow::go_on() {
    AskingWindow::go_on();
    // A script may take the chest away, then nothing should be put into it.
    const auto& party = game_.tome.creatures;
    const bool within_reach =
        !container_ || core::has_item(game_.encounter->items, *container_) ||
        std::any_of(party.begin(), party.end(), [&](const core::CreaturePtr& member) {
            return core::has_item(member->items, *container_);
        });
    if (!within_reach) {
        container_ = nullptr;
    }
}

// --------------------------------------------------------------------------------- Places

SDL_FRect ItemsWindow::area_of(List list) const {
    if (list != List::Container) {
        return {window_left, window_top, searching() ? grid_width : inventory_width, window_height};
    }
    return {searching() ? window_left + grid_width : 0, window_top, grid_width, window_height};
}

SDL_FPoint ItemsWindow::corner_of(List list, int cell) const {
    const auto find = [&](const auto& blocks) {
        const auto block = std::find_if(blocks.begin(), blocks.end(),
                                        [&](const Block& b) { return cell <= b.last; });
        const int number = cell - block->first;
        const SDL_FRect area = area_of(list);
        return SDL_FPoint{
            area.x + block->corner.x + cell_size * static_cast<float>(number % block->columns),
            area.y + block->corner.y + cell_size * static_cast<float>(number / block->columns)};
    };
    return list == List::Bag || list == List::Worn ? find(inventory_blocks) : find(grid_blocks);
}

int ItemsWindow::cell_at(List list, SDL_FPoint point, bool with_item) const {
    const auto& cells = cells_of(list).cells;
    int nearest = 0;
    float shortest = reach_;
    for (std::size_t cell = 1; cell < cells.size(); ++cell) {
        const SDL_FPoint corner = corner_of(list, static_cast<int>(cell));
        const float right = std::max(corner.x - point.x, point.x - corner.x - cell_size);
        const float down = std::max(corner.y - point.y, point.y - corner.y - cell_size);
        const float way = std::hypot(std::max(right, 0.0F), std::max(down, 0.0F));
        if (way <= shortest && (cells[cell] || !with_item)) {
            nearest = static_cast<int>(cell);
            shortest = way;
        }
    }
    return nearest;
}

std::optional<ItemsWindow::Place> ItemsWindow::place_at(SDL_FPoint point) const {
    List list = main_list();
    if (container_ && contains(area_of(List::Container), point)) {
        list = List::Container;
    } else if (page_ == Page::Status) {
        return std::nullopt;
    }
    const int cell = cell_at(list, point, /*with_item=*/true);
    const core::ItemPtr item =
        cell > 0 ? cells_of(list).cells[static_cast<std::size_t>(cell)] : nullptr;
    if (!item) {
        return std::nullopt;
    }
    const SDL_FPoint corner = corner_of(list, item->inventory_spot);
    return Place{item, list == List::Bag && item->is_ready() ? List::Worn : list, corner};
}

// -------------------------------------------------------------------------------- Drawing

void ItemsWindow::frame(Ui& ui) {
    const bool has_menu = menu_.has_value();
    const bool is_active = !is_busy();
    reach_ = ui.by_finger() ? ui.units(12) : 0;
    ui.set_active(is_active && !has_menu);
    const core::SizeInCells size_of = [&](const core::Item& item) {
        constexpr float cell = 32;
        const SDL_FPoint size = item_size(ui, item);
        return core::CellSize{static_cast<int>(size.x / cell), static_cast<int>(size.y / cell)};
    };
    if (page_ == Page::Items) {
        main_ = core::arrange_inventory(game_.active->items, size_of);
        draw_items(ui);
    } else if (page_ == Page::Ground) {
        main_ = core::arrange_container(game_.encounter->items, size_of);
        draw_grid(ui, List::Ground);
    } else {
        main_ = {};
        const SDL_FRect area = area_of(List::Bag);
        status_.frame(ui, *game_.active, area.x, area.y);
        ui.text(styles::title, ui.texts.name(game_.active->name), {area.x, area.y + 12, area.w, 14},
                Align::Centre);
        if (status_of_ != game_.active) {
            status_of_ = game_.active;
            ask_for(Request::Kind::UpdateStatus);
        }
    }
    if (!searching()) {
        const SDL_FRect area = area_of(List::Bag);
        if (ui.button(area.x + 386, area.y + buttons_y,
                      page_ == Page::Items ? "button.status" : "button.equip")) {
            page_ = page_ == Page::Items ? Page::Status : Page::Items;
            status_of_ = nullptr;
            container_ = nullptr;
        }
        if (ui.button(area.x + 482, area.y + buttons_y, "button.done")) {
            close();
        }
    }
    if (container_) {
        inside_ = core::arrange_container(container_->items, size_of);
        draw_grid(ui, List::Container);
    }

    SDL_FRect window = area_of(main_list());
    if (container_) {
        const SDL_FRect inside = area_of(List::Container);
        SDL_GetRectUnionFloat(&window, &inside, &window);
    }
    PartyPanel& party_panel = screen_.party_panel();
    party_panel.stand_beside(ui, window);
    if (const core::CreaturePtr member = party_panel.clicked_member(ui)) {
        game_.active = member;
    }
    read_keys(ui);
    read_mouse(ui);
    if (has_menu) {
        ui.set_active(is_active);
        draw_menu(ui);
    }
}

// 2004:Dt_Main.frm:2197
void ItemsWindow::draw_items(Ui& ui) {
    const core::Creature& creature = *game_.active;
    const SDL_FRect area = area_of(List::Bag);
    ui.picture("DialogInventory", area.x, area.y);
    ui.text(styles::title, ui.texts.name(creature.name), {area.x, area.y + 12, area.w, 14},
            Align::Centre);
    const auto percent = [](int part, int whole) {
        return core::vb::floor(static_cast<double>(part) / std::max(whole, 1) * 100);
    };
    const auto write = [&](float x, float y, const std::string& text) {
        ui.text(styles::text, text, {area.x + x, area.y + y, 82, 14}, Align::Centre);
    };
    const int bulk = game_.rules.agility_limits_bulk
                         ? percent(creature.bulk(), creature.bulk_max(game_.rules))
                         : creature.bulk();
    const std::string weight = ui.texts.phrase(
        "inventory.weight", {{"percent", percent(creature.weight(), creature.weight_max())}});
    write(16, 360, ui.texts.phrase("inventory.bulk", {{"percent", bulk}}));
    if (game_.rules.things_have_limits) {  // Dt_Main.frm:2256
        const std::string size = ui.texts.phrase(core::size_phrase(creature.body_size()));
        ui.text(styles::title, ui.texts.phrase("inventory.size", {{"size", size}}),
                {area.x, area.y + 30, area.w, 14}, Align::Centre);
        write(16, 380, weight);
        write(186, 360,
              ui.texts.phrase("inventory.defense",
                              {{"points", core::known_defense(creature, game_.rules)}}));
        write(186, 380,
              ui.texts.phrase("inventory.attack",
                              {{"points", core::known_attack(creature, game_.rules)}}));
    } else {
        write(186, 360, weight);
    }
    draw_cells(ui, List::Bag);
    if (main_.too_many && ui.button(area.x + 290, area.y + buttons_y, "button.more")) {
        core::show_other_items(game_.active->items);
    }
}

// 2004:Dt_Main.frm:2459, 2004:Dt_Main.frm:9165
void ItemsWindow::draw_grid(Ui& ui, List list) {
    const bool inside = list == List::Container;
    const SDL_FRect area = area_of(list);
    ui.picture("DialogSearch", area.x, area.y);
    ui.text(styles::title, inside ? ui.texts.item(*container_) : ui.texts.phrase("search.title"),
            {area.x, area.y + 12, area.w, 14}, Align::Centre);
    draw_cells(ui, list);
    if (cells_of(list).too_many && ui.button(area.x + 22, area.y + buttons_y, "button.more")) {
        core::show_other_items(inside ? container_->items : game_.encounter->items);
    }
    if (ui.button(area.x + 118, area.y + buttons_y, inside ? "button.empty" : "button.take_all")) {
        ask_for(inside ? Request::Kind::Empty : Request::Kind::TakeAll);
    }
    if (ui.button(area.x + 214, area.y + buttons_y, "button.done")) {
        if (inside) {
            container_ = nullptr;
        } else {
            close();
        }
    }
}

void ItemsWindow::draw_cells(Ui& ui, List list) {
    const auto& cells = cells_of(list).cells;
    for (std::size_t cell = 1; cell < cells.size(); ++cell) {
        const core::ItemPtr& item = cells[cell];
        const bool carried = drag_ && drag_->moved && drag_->from.item == item;
        if (!item || item->inventory_spot != static_cast<int>(cell) || carried) {
            continue;
        }
        const SDL_FPoint corner = corner_of(list, item->inventory_spot);
        draw_item(ui, *item, corner);
        const SDL_FPoint size = item_size(ui, *item);
        const bool is_below =
            container_ && list != List::Container && contains(area_of(List::Container), corner);
        if (!is_below) {
            ui.add_target({.area = {corner.x, corner.y, size.x, size.y}, .name = "thing"});
        }
    }
}

// ------------------------------------------------------------------------ The menu of a thing

std::vector<ItemsWindow::MenuRow> ItemsWindow::menu_rows(const Ui& ui) const {
    const Place& thing = menu_->thing;
    const bool is_own = thing.list == List::Bag || thing.list == List::Worn;
    std::vector<MenuRow> rows;
    const auto add = [&](const char* phrase, Request::Kind kind, core::ItemMove move = {}) {
        move.item = thing.item;
        move.from = thing.list;
        move.owner = game_.active;
        move.receiver = move.receiver ? move.receiver : game_.active;
        move.container = container_;
        move.searching = searching();
        rows.push_back({ui.texts.phrase(phrase), Request{kind, std::move(move)}});
    };
    if (menu_->gives) {
        for (const core::CreaturePtr& member : game_.tome.creatures) {
            if (member != game_.active) {
                add("thing.give", Request::Kind::Move,
                    {.to = is_own ? List::Friend : List::Bag, .receiver = member});
                rows.back().label = ui.texts.name(member->name);
            }
        }
        return rows;
    }
    add(searching() ? "thing.examine" : "thing.examine_or_use", Request::Kind::Examine);
    if (is_own) {
        const bool is_worn = thing.list == List::Worn;
        add(is_worn ? "thing.take_off" : "thing.put_on", Request::Kind::Move,
            {.to = is_worn ? List::Bag : List::Worn});
    } else {
        add("thing.take", Request::Kind::Move, {.to = List::Bag});
    }
    if (container_ && thing.list != List::Container) {
        add("thing.put_inside", Request::Kind::Move, {.to = List::Container});
    }
    // The portraits are not there in a battle, so nobody else can get it.
    if (!game_.in_combat() && game_.tome.creatures.size() > 1) {
        rows.push_back({ui.texts.phrase("thing.give"), std::nullopt});
    }
    if (is_own) {
        add("thing.drop", Request::Kind::Drop);
    } else if (thing.list == List::Container) {
        add("thing.drop", Request::Kind::Move, {.to = List::Ground});
    }
    return rows;
}

void ItemsWindow::draw_menu(Ui& ui) {
    constexpr float row_height = 36;
    constexpr float edge = 8;
    const std::vector<MenuRow> rows = menu_rows(ui);
    float width = 210;
    for (const MenuRow& row : rows) {
        width = std::max(width, std::ceil(ui.text_width(styles::touch, row.label)) + 4 * edge);
    }
    const Place& thing = menu_->thing;
    const std::string title =
        menu_->gives ? ui.texts.phrase("thing.give_to") : hint_of(ui, *thing.item, game_.rules);
    const float title_height = ui.text_height(styles::text, title, width - 2 * edge) + 6;
    const float height = 2 * edge + title_height + row_height * static_cast<float>(rows.size());

    // Beside the thing, but inside the window
    const SDL_FRect window = area_of(thing.list);
    const float right = window.x + window.w - width - edge;
    const float beside = thing.corner.x + item_size(ui, *thing.item).x + edge;
    const SDL_FRect area{
        beside <= right ? beside : std::max(thing.corner.x - width - edge, window.x + edge),
        std::clamp(thing.corner.y - edge, window.y + edge, window.y + window.h - height - edge),
        width, height};
    ui.canvas().fill({area.x - 1, area.y - 1, area.w + 2, area.h + 2}, {0, 0, 0, 255});
    ui.picture("DialogShow", {6, 64, area.w, area.h}, area.x, area.y);
    ui.text(styles::text, title, {area.x + edge, area.y + edge, width - 2 * edge, title_height},
            Align::Centre);
    SDL_FRect place{area.x + edge, area.y + edge + title_height, width - 2 * edge, row_height - 2};
    if (std::exchange(menu_->is_new, false)) {
        ui.call_pointer(place);
    }
    const MenuRow* chosen = nullptr;
    for (const MenuRow& row : rows) {
        chosen = ui.large_button(place, row.label) ? &row : chosen;
        place.y += row_height;
    }
    const bool is_elsewhere = ui.input().pressed && !ui.points_at(area);
    if (chosen != nullptr && !chosen->request) {
        *menu_ = {.thing = thing, .gives = true};
        return;
    }
    if (chosen != nullptr) {
        ask(*chosen->request);
    } else if (is_elsewhere || ui.key(SDLK_ESCAPE)) {
        ui.forget_press();
    } else {
        return;
    }
    const SDL_FPoint size = item_size(ui, *thing.item);
    ui.call_pointer({thing.corner.x, thing.corner.y, size.x, size.y});
    menu_.reset();
}

// ---------------------------------------------------------------------------------- Input

void ItemsWindow::read_keys(Ui& ui) {
    for (const Key& key : ui.input().keys) {
        if (key.repeat) {
            continue;
        }
        if (key.code == SDLK_ESCAPE || key.code == SDLK_RETURN || key.code == SDLK_KP_ENTER) {
            if (container_) {
                container_ = nullptr;
            } else {
                close();
            }
            continue;
        }
        const Action action = action_for(key);
        if ((action != Action::Equip && action != Action::Status) || searching()) {
            continue;
        }
        const Page page = action == Action::Equip ? Page::Items : Page::Status;
        if (page == page_) {
            close();
        }
        page_ = page;
        status_of_ = nullptr;
        container_ = nullptr;
    }
}

void ItemsWindow::read_mouse(Ui& ui) {
    const Input& input = ui.input();
    const std::optional<Place> place = place_at(input.mouse);
    const bool free = place && place->item != container_;
    if (free && ui.right_clicks(area_of(place->list))) {
        ui.sounds.click();
        ask_for(Request::Kind::Examine, {.item = place->item});
        drag_.reset();
        return;
    }
    if (free && input.pressed) {
        drag_ = Drag{*place, {input.mouse.x - place->corner.x, input.mouse.y - place->corner.y}};
    }
    if (!drag_) {
        if (place) {
            screen_.show_hint(hint_of(ui, *place->item, game_.rules));
        }
        return;
    }
    drag_->moved = ui.has_dragged();
    if (drag_->moved && input.held) {
        draw_item(ui, *drag_->from.item,
                  {input.mouse.x - drag_->grip.x, input.mouse.y - drag_->grip.y});
    }
    if (input.released && drag_->moved) {
        // Somewhere between the corner of the picture and the mouse, as in the original.
        drop({input.mouse.x - drag_->grip.x / 2, input.mouse.y - drag_->grip.y / 2});
    } else if (input.released && input.device != Device::Mouse) {
        menu_ = ThingMenu{drag_->from};
    }
    if (!input.held) {
        drag_.reset();
    }
}

// 2004:Dt_Main.frm:1892, 2004:Dt_Main.frm:1773, 2004:Dt_Main.frm:2655
void ItemsWindow::drop(SDL_FPoint point) {
    const List from = drag_->from.list;
    core::ItemMove move{.item = drag_->from.item,
                        .from = from,
                        .owner = game_.active,
                        .receiver = game_.active,
                        .container = container_,
                        .searching = searching()};
    const auto put_into_cell = [&](List list) {
        const int cell = cell_at(list, point);
        if (cell == 0) {
            return;
        }
        move.to = list == List::Bag && cell < core::first_bag_cell ? List::Worn : list;
        move.onto = cells_of(list).cells[static_cast<std::size_t>(cell)];
        move.spot = cell;
        ask_for(Request::Kind::Move, std::move(move));
    };

    if (container_ && contains(area_of(List::Container), point)) {
        if (from == List::Container) {
            put_into_cell(List::Container);
        } else {
            move.to = List::Container;
            ask_for(Request::Kind::Move, std::move(move));
        }
    } else if (contains(area_of(List::Bag), point)) {
        if (from != List::Container) {
            put_into_cell(searching() ? List::Ground : List::Bag);
        } else {
            move.to = searching() ? List::Ground : List::Bag;
            ask_for(Request::Kind::Move, std::move(move));
        }
    } else if (screen_.party_panel().has_place(point)) {
        move.receiver = screen_.party_panel().member_at(point);
        move.to = from == List::Bag || from == List::Worn ? List::Friend : List::Bag;
        if (move.receiver) {
            ask_for(Request::Kind::Move, std::move(move));
        }
    } else if (from == List::Container) {
        move.to = List::Ground;
        ask_for(Request::Kind::Move, std::move(move));
    } else if (from != List::Ground) {
        ask_for(Request::Kind::Drop, std::move(move));
    }
}

}  // namespace ors::app
