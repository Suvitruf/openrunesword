#include "app/windows/menu_window.h"

#include <cstddef>
#include <string_view>

#include "app/screen.h"

namespace ors::app {
namespace {

using engine::Align;

constexpr float left = static_cast<int>((screen_width - 505) / 2);
constexpr float top = (screen_height - 388) / 2;

constexpr int item_count = 5;
constexpr float item_height = 39;
constexpr SDL_FRect items{left + 122, top + 103, 288, item_count* item_height};

struct Item {
    MenuItem item;
    std::string_view phrase;
};
constexpr std::array<Item, item_count> program_menu{{{MenuItem::NewTome, "menu.new_tome"},
                                                     {MenuItem::SavedTomes, "menu.saved_tomes"},
                                                     {MenuItem::Characters, "menu.characters"},
                                                     {MenuItem::Options, "menu.options"},
                                                     {MenuItem::Quit, "menu.quit"}}};
constexpr std::array<Item, item_count> game_menu{{{MenuItem::Resume, "menu.resume"},
                                                  {MenuItem::LoadTome, "menu.load_tome"},
                                                  {MenuItem::SaveTome, "menu.save_tome"},
                                                  {MenuItem::Options, "menu.options"},
                                                  {MenuItem::MainMenu, "menu.main_menu"}}};

const Item& item_of(MenuWindow::Kind kind, int number) {
    const auto& menu = kind == MenuWindow::Kind::Program ? program_menu : game_menu;
    return menu[static_cast<std::size_t>(number)];
}

SDL_FRect area_of(int item) {
    return {items.x, items.y + item_height * static_cast<float>(item), items.w, item_height};
}

}  // namespace

// 2004:Dt_Main.frm:13789
void MenuWindow::frame(Ui& ui) {
    if (is_busy()) {
        ui.set_active(false);
    }
    const int chosen = read_input(ui);
    ui.picture("MainMenu", left, top);
    ui.focus({left, top, 505, 388});
    draw_words(ui);

    const SDL_FRect line{left + 12, top + 368, 481, 14};
    ui.phrase(styles::small, "menu.authors", {}, line);
    if (const char* version = SDL_GetAppMetadataProperty(SDL_PROP_APP_METADATA_VERSION_STRING)) {
        ui.phrase(styles::small, "menu.version", {{"version", version}}, line, Align::Right);
    }

    if (chosen >= 0) {
        ui.sounds.click(Sounds::Click::Menu);
        lit_ = chosen;
        ask(item_of(kind_, chosen).item);
    }
}

void MenuWindow::choose(MenuItem item) {
    if (!is_busy()) {
        ask(item);
    }
}

/// Returns the item that the player has chosen, or -1.
int MenuWindow::read_input(Ui& ui) {
    int chosen = -1;
    for (int i = 0; i < item_count; ++i) {
        if (ui.mouse_moved() && ui.points_at(area_of(i))) {
            lit_ = i;
        }
        if (ui.clicks(area_of(i), item_of(kind_, i).phrase)) {
            chosen = i;
        }
    }
    for (const Key& key : ui.input().keys) {
        switch (key.code) {
            case SDLK_UP: lit_ = (lit_ + item_count - 1) % item_count; break;
            case SDLK_DOWN: lit_ = (lit_ + 1) % item_count; break;
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
                if (!key.repeat) {
                    chosen = lit_;
                }
                break;
            case SDLK_ESCAPE:
                if (kind_ == Kind::Game && !key.repeat) {
                    chosen = 0;  // go on
                }
                break;
            default: break;
        }
    }
    return chosen;
}

void MenuWindow::draw_words(Ui& ui) {
    const bool in_game = kind_ == Kind::Game;
    const SDL_FRect lit = area_of(lit_);
    if (ui.texts.language() == l10n::Language::English) {
        if (in_game) {
            ui.picture("MainMenuRollOver", {0, 340, items.w, items.h}, items.x, items.y);
        }
        const float lit_words = in_game ? 536 : 144;
        ui.picture("MainMenuRollOver",
                   {0, lit_words + item_height * static_cast<float>(lit_), lit.w, lit.h}, lit.x,
                   lit.y);
        return;
    }
    const Pictures::Menu& menu = ui.pictures.menu();
    ui.canvas().draw(menu.blank, items.x, items.y);
    for (int i = 0; i < item_count; ++i) {
        engine::Font& font = ui.fonts.menu(i == lit_ ? menu.lit_colour : menu.colour);
        engine::draw_text(ui.canvas(), font, ui.texts.phrase(item_of(kind_, i).phrase), area_of(i),
                          Align::Centre);
    }
}

}  // namespace ors::app
