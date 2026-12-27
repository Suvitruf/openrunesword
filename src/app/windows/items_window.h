// The things of the active creature or those on the ground, and an open container beside them. The
// player drags them with the mouse, the rules do the rest.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "app/adventure_screen.h"
#include "app/ui/window.h"
#include "app/windows/status_page.h"
#include "core/game/arrange.h"
#include "core/game/inventory.h"

namespace ors::app {

struct ItemsRequest {
    enum class Kind { Move, Drop, Examine, TakeAll, Empty, UpdateStatus };
    Kind kind = Kind::Move;
    core::ItemMove move{};  // of the others only Drop and Examine use it, for the item
};

class ItemsWindow : public AskingWindow<ItemsRequest> {
public:
    using Request = ItemsRequest;
    enum class Page { Items, Status, Ground };
    using List = core::ItemList;

    ItemsWindow(core::Game& game, AdventureScreen& screen, Page page)
        : game_(game), screen_(screen), page_(page) {}

    void frame(Ui& ui) override;

    void go_on() override;

    bool searching() const { return page_ == Page::Ground; }
    const core::ItemPtr& container() const { return container_; }
    void open_container(core::ItemPtr container) { container_ = std::move(container); }

    /// What lies in the cells of a list, see core/game/arrange.h.
    const core::ItemCells& cells_of(List list) const {
        return list == List::Container ? inside_ : main_;
    }
    /// The left top corner of a cell on the screen.
    SDL_FPoint corner_of(List list, int cell) const;

private:
    /// Where a thing is drawn.
    struct Place {
        core::ItemPtr item;
        List list = List::Bag;
        SDL_FPoint corner;
    };
    struct Drag {
        Place from;
        SDL_FPoint grip;  // the mouse in the picture
        bool moved = false;
    };

    /// What can be done with a thing. Only a mouse drags well, so others get this.
    struct ThingMenu {
        Place thing;
        bool gives = false;  // the player chooses to whom
        bool is_new = true;  // a gamepad has not pointed at the first row yet
    };
    struct MenuRow {
        std::string label;
        std::optional<Request> request;  // none: opens the list of friends
    };
    std::vector<MenuRow> menu_rows(const Ui& ui) const;
    void draw_menu(Ui& ui);

    void draw_items(Ui& ui);
    void draw_grid(Ui& ui, List list);
    void draw_cells(Ui& ui, List list);
    void read_keys(Ui& ui);
    void read_mouse(Ui& ui);
    void drop(SDL_FPoint point);

    /// Which cell is under the point, 0 if none.
    int cell_at(List list, SDL_FPoint point, bool with_item = false) const;
    std::optional<Place> place_at(SDL_FPoint point) const;
    SDL_FRect area_of(List list) const;
    List main_list() const { return searching() ? List::Ground : List::Bag; }
    void ask_for(Request::Kind kind, core::ItemMove move = {}) { ask({kind, std::move(move)}); }

    core::Game& game_;
    AdventureScreen& screen_;
    Page page_;
    StatusPage status_;
    core::CreaturePtr status_of_;  // for whom the scripts have counted the status
    core::ItemPtr container_;
    core::ItemCells main_;    // the inventory or the ground
    core::ItemCells inside_;  // the container
    std::optional<Drag> drag_;
    std::optional<ThingMenu> menu_;
    float reach_ = 0;  // a finger may miss a cell by that much
};

}  // namespace ors::app
