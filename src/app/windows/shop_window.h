// The party buys and sells things.
#pragma once

#include <array>
#include <vector>

#include "app/party_panel.h"
#include "app/ui/list_box.h"
#include "app/ui/window.h"
#include "core/game/trade.h"

namespace ors::app {

/// One of these.
struct ShopRequest {
    core::ItemPtr buy{};
    core::ItemPtr sell{};
};

class ShopWindow : public AskingWindow<ShopRequest> {
public:
    using Request = ShopRequest;

    ShopWindow(core::Game& game, const core::Shop& shop, PartyPanel& party_panel)
        : game_(game), shop_(shop), party_panel_(party_panel) {}

    void frame(Ui& ui) override;
    /// The conversation goes on after that.
    bool hides_others() const override { return true; }

    const core::Shop& shop() const { return shop_; }

private:
    enum Side : std::size_t { Goods, Own };
    struct List {
        ListBox box;
        std::vector<core::ItemPtr> things;
        core::ItemPtr chosen;
    };

    void draw_list(Ui& ui, Side side);
    void read_keys(Ui& ui);
    void trade(Side side);

    core::Game& game_;
    const core::Shop& shop_;
    PartyPanel& party_panel_;
    std::array<List, 2> lists_;
    Side side_ = Goods;  // the keys move along this list
};

}  // namespace ors::app
