#include "app/windows/options_window.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <iterator>
#include <string>
#include <string_view>

#include "app/windows/dice.h"
#include "app/windows/tome_menu.h"
#include "core/text.h"

namespace ors::app {
namespace {

using engine::Align;
using tome_menu::at;

/// Goes round the list, and from an unknown value to the beginning.
template <class List, class Value>
auto next_in(const List& list, const Value& current, int step) {
    const auto count = std::ssize(list);
    const auto place = std::find(list.begin(), list.end(), current) - list.begin();
    return list[static_cast<std::size_t>(place == count ? 0 : (place + step + count) % count)];
}

/// Players can add skins and dice of their own, those are shown by the names of their files.
std::string name_of(const Ui& ui, std::string_view group, std::string_view file) {
    std::string name = core::to_lower(file);
    std::replace(name.begin(), name.end(), ' ', '_');
    const std::string key = std::format("{}.{}", group, name);
    return ui.texts.has_phrase(key) ? ui.texts.phrase(key) : std::string(file);
}

/// A value that two buttons change. The functions get one step back or forward.
struct Value {
    std::string_view less;
    std::string_view more;
    std::string (*show)(const Settings& settings, const Ui& ui);
    void (*change)(Settings& settings, const Ui& ui, int step);
};

constexpr Value language{"button.back", "button.next",
                         [](const Settings& /*settings*/, const Ui& ui) {
                             return ui.texts.phrase("options.language_is");
                         },
                         [](Settings& settings, const Ui& ui, int step) {
                             settings.language =
                                 next_in(l10n::all_languages, ui.texts.language(), step);
                         }};

template <int Settings::* volume>
constexpr Value volume_of{"button.quieter", "button.louder",
                          [](const Settings& settings, const Ui& ui) {
                              return ui.texts.phrase("options.volume_is",
                                                     {{"volume", settings.*volume}});
                          },
                          [](Settings& settings, const Ui& /*ui*/, int step) {
                              settings.*volume = std::clamp(settings.*volume + 10 * step, 0, 100);
                          }};
constexpr const Value& music_volume = volume_of<&Settings::music_volume>;
constexpr const Value& sound_volume = volume_of<&Settings::sound_volume>;

constexpr Value speed{"button.slower", "button.faster",
                      [](const Settings& settings, const Ui& ui) {
                          return ui.texts.phrase("options.speed_is", {{"speed", settings.speed}});
                      },
                      [](Settings& settings, const Ui& /*ui*/, int step) {
                          settings.speed = std::clamp(settings.speed + step, 1, Settings::fastest);
                      }};

constexpr Value skin{"button.back", "button.next",
                     [](const Settings& settings, const Ui& ui) {
                         return ui.texts.phrase("options.interface_is",
                                                {{"name", name_of(ui, "skin", settings.skin)}});
                     },
                     [](Settings& settings, const Ui& ui, int step) {
                         settings.skin = next_in(ui.pictures.skins(), settings.skin, step);
                     }};

constexpr Value dice{"button.back", "button.next",
                     [](const Settings& settings, const Ui& ui) {
                         const std::string_view file = settings.dice;
                         return ui.texts.phrase(
                             "options.dice_set_is",
                             {{"name", name_of(ui, "dice", file.substr(0, file.rfind('.')))}});
                     },
                     [](Settings& settings, const Ui& ui, int step) {
                         settings.dice = next_in(ui.pictures.dice_sets(), settings.dice, step);
                     }};

/// It can be turned off, or it has a value, or both, or something of its own. The phrases are
/// "options.<name>" and "options.<name>_help".
struct Option {
    std::string_view name;
    bool Settings::* flag = nullptr;
    const Value* value = nullptr;
};

/// The first three are new, the rest go in the order of 2004:Dt_Main.frm:8299.
constexpr std::array options{Option{"language", nullptr, &language},
                             Option{"full_screen", &Settings::full_screen},
                             Option{"community"},
                             Option{"music", &Settings::music, &music_volume},
                             Option{"right_click", &Settings::skills_on_right_click},
                             Option{"speed", nullptr, &speed},
                             Option{"show_dice", &Settings::show_dice},
                             Option{"sound", &Settings::sound, &sound_volume},
                             Option{"debug", &Settings::debug},
                             Option{"overswing", &Settings::overswing},
                             Option{"click_sound", &Settings::click_sound},
                             Option{"auto_end_turn", &Settings::auto_end_turn},
                             Option{"fast_move", &Settings::fast_move},
                             Option{"interface", nullptr, &skin},
                             Option{"dice_set", nullptr, &dice}};

constexpr std::size_t community_row = 2;
static_assert(options[community_row].name == "community");

/// With RuneSword 2.6 or without it.
int count_options(bool with_community) {
    return static_cast<int>(options.size()) - (with_community ? 0 : 1);
}
const Option& option_at(int row, bool with_community) {
    const auto place = static_cast<std::size_t>(row);
    return options[place >= community_row && !with_community ? place + 1 : place];
}

std::string title_of(const Ui& ui, const Option& option) {
    return ui.texts.phrase(std::format("options.{}", option.name));
}

}  // namespace

// 2004:Dt_Main.frm:8286
void OptionsWindow::frame(Ui& ui) {
    tome_menu::draw(ui, ui.texts.phrase("options.title"), ui.texts.phrase("menu.options"));
    list_.frame(
        ui, {.rows = at(26, 73, 248, 250), .row_height = 25, .bar = tome_menu::rows(25).bar},
        count_options(worlds_ != nullptr), [&](int row, const SDL_FRect& area, bool chosen) {
            const Option& option = option_at(row, worlds_ != nullptr);
            if (option.flag != nullptr) {
                const SDL_FRect box{area.x, area.y, 18, 18};
                bool& flag = settings_.*option.flag;
                if (ui.clicks(box, option.name) || (chosen && ui.key(SDLK_SPACE))) {
                    flag = !flag;
                }
                ui.picture("Misc", {flag ? 18.0F : 0.0F, 18, box.w, box.h}, box.x, box.y);
            }
            ui.text(chosen ? styles::text_gold : styles::text, title_of(ui, option),
                    {area.x + 27, area.y + 3, area.w - 27, 14});
        });
    draw_paper(ui);

    if (tome_menu::button(ui, 380, 364, "button.default")) {
        Settings usual;
        usual.language = settings_.language;  // the player has to understand what is on the screen
        usual.world = settings_.world;
        usual.community = settings_.community;
        settings_ = usual;
    }
    if (tome_menu::button(ui, 476, 364, "button.done") || ui.key(SDLK_ESCAPE) ||
        ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER)) {
        close();
    }
}

void OptionsWindow::draw_paper(Ui& ui) {
    const Option& option = option_at(list_.chosen(), worlds_ != nullptr);
    tome_menu::draw_paper_title(ui, title_of(ui, option));
    float y = 80;
    y += ui.text(styles::text_black, ui.texts.phrase(std::format("options.{}_help", option.name)),
                 at(328, y, 220, 190));
    const engine::Tags& music = ui.sounds.music().playing();
    if (option.value == &music_volume && !music.title.empty()) {
        // Free music asks to name its author where the player can see it.
        y += 14;
        y += ui.phrase(styles::text_black, "options.music_is", {{"name", music.title}},
                       at(328, y, 220, 42));
        y += ui.text(styles::text_black, music.artist, at(328, y, 220, 28));
        ui.text(styles::text_black, music.copyright, at(328, y, 220, 42));
    }
    if (option.value == &dice) {
        constexpr std::array sides{4, 6, 8, 12, 20};
        for (std::size_t i = 0; i < sides.size(); ++i) {
            const SDL_FRect place = at(334 + 42 * static_cast<float>(i), 214, die_size, die_size);
            draw_die(ui, sides[i], sides[i], place.x, place.y);
        }
    }
    if (&option == &options[community_row]) {
        draw_community(ui, y + 14);
    }
    if (option.value == nullptr) {
        return;
    }
    const Value& value = *option.value;
    ui.text(styles::text_black, value.show(settings_, ui), at(328, 272, 220, 14), Align::Centre);
    if (tome_menu::button(ui, 340, 296, value.less) || ui.key(SDLK_LEFT)) {
        value.change(settings_, ui, -1);
    }
    if (tome_menu::button(ui, 435, 296, value.more) || ui.key(SDLK_RIGHT)) {
        value.change(settings_, ui, 1);
    }
}

void OptionsWindow::draw_community(Ui& ui, float y) {
    std::vector<std::string> names;
    for (const core::World& world : *worlds_) {
        if (core::is_community(world.folder)) {
            names.push_back(ui.texts.name(world.name));
        }
    }
    const std::string& folder = settings_.community;
    const SDL_FRect area = at(328, y, 220, 290 - y);
    if (!names.empty()) {
        ui.phrase(styles::text_black, "options.community_is", {{"worlds", ui.texts.list(names)}},
                  area);
    } else if (!folder.empty()) {
        ui.phrase(styles::text_black, "options.not_community", {{"folder", folder}}, area);
    }
    if (tome_menu::button(ui, 340, 296, "button.connect") || ui.key(SDLK_SPACE)) {
        ask({});
    }
    if (folder.empty()) {
        ui.idle_button(tome_menu::left + 435, tome_menu::top + 296, "button.forget");
    } else if (tome_menu::button(ui, 435, 296, "button.forget")) {
        settings_.community.clear();
    }
}

}  // namespace ors::app
