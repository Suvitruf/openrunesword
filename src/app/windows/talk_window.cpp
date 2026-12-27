#include "app/windows/talk_window.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <utility>

#include "app/map/map_view.h"
#include "app/screen.h"
#include "app/ui/list_box.h"

namespace ors::app {
namespace {

constexpr float width = 452;
constexpr float height = 393;
constexpr float left = (screen_width - width) / 2;
const float top = std::floor((MapView::area.h - height) / 2);

SDL_FRect at(float x, float y, float w, float h) { return {left + x, top + y, w, h}; }

constexpr int visible_people = 4;
constexpr float line_height = 14;
constexpr float gap = 4;  // between topics

}  // namespace

// 2004:Dt_Main.frm:11476
void TalkWindow::frame(Ui& ui) {
    ui.picture("DialogTalk", left, top);
    party_panel_.stand_beside(ui, {left, top, width, height});
    ui.phrase(styles::title, "talk.title", {{"name", ui.texts.name(talk_.partner->name)}},
              at(0, 12, width, 14), engine::Align::Centre);
    draw_people(ui);
    draw_words(ui);
    read_keys(ui);
    if (core::CreaturePtr member = party_panel_.clicked_member(ui)) {
        ask({.member = std::move(member)});
    }
    constexpr SDL_FPoint done{left + 350, 363};
    if (talk_.insists) {
        ui.idle_button(done.x, top + done.y, "button.done");
    } else if (ui.button(done.x, top + done.y, "button.done") || ui.key(SDLK_ESCAPE)) {
        close();
    }
}

void TalkWindow::go_on() {
    AskingWindow::go_on();
    chosen_ = 0;
    first_line_ = 0;
    is_new_ = true;
}

void TalkWindow::draw_people(Ui& ui) {
    const int count = static_cast<int>(talk_.people.size());
    if (count > visible_people) {
        const SDL_FRect bar = at(85, 37, 18, 317);
        first_ -= ui.scrolled_lines(at(18, 37, 67, 317), 80) + ui.wheel(bar);
        scroll_bar(ui, bar, count, visible_people, first_);
        let_cross_scroll(ui, at(18, 37, 67, 317), count, visible_people, first_);
    }
    for (int i = 0; i < visible_people && first_ + i < count; ++i) {
        const core::CreaturePtr& person = talk_.people[static_cast<std::size_t>(first_ + i)];
        const SDL_FRect area = at(18, 38 + 80 * static_cast<float>(i), 66, 76);
        ui.canvas().draw(ui.pictures
                             .creature(person->picture(), person->portrait(), person->face_left,
                                       person->face_top)
                             .portrait,
                         area.x, area.y);
        if (person == talk_.partner) {
            ui.canvas().draw(ui.pictures.selection(), area.x, area.y);
        }
        if (ui.clicks(area, "person " + std::to_string(first_ + i))) {
            ui.sounds.click();
            ask({.partner = person});
        }
    }
}

/// What the partner has said and below it what the party can say.
void TalkWindow::draw_words(Ui& ui) {
    const SDL_FRect field = at(119, 42, 312, 306);
    std::string words;
    for (const core::Message& line : talk_.words) {
        words += (words.empty() ? "" : "\n") + ui.texts.show(line);
    }
    std::vector<std::string> topics;
    std::transform(talk_.topics.begin(), talk_.topics.end(), std::back_inserter(topics),
                   [&](const auto& choice) { return ui.texts.show(choice.text); });

    // Places as if everything fitted into the window, the first one is that of the words.
    const auto arrange = [&](float text_width) {
        std::vector<SDL_FRect> places{
            {field.x, field.y, text_width, ui.text_height(styles::text, words, text_width)}};
        float y = places[0].y + places[0].h + 16;
        for (const std::string& topic : topics) {
            places.push_back(
                {field.x, y, text_width, ui.text_height(styles::text, topic, text_width)});
            y += places.back().h + gap;
        }
        return places;
    };
    const auto bottom_of = [](const std::vector<SDL_FRect>& places) {
        return places.back().y + places.back().h;
    };
    std::vector<SDL_FRect> places = arrange(field.w);
    if (bottom_of(places) > field.y + field.h) {
        constexpr float bar_width = 18;
        places = arrange(field.w - bar_width - 2);
        const auto lines = [](float points) {
            return static_cast<int>(std::ceil(points / line_height));
        };
        const SDL_FRect bar{field.x + field.w - bar_width, field.y, bar_width, field.h};
        const SDL_FRect rows{field.x, field.y, field.w - bar_width, field.h};
        first_line_ -= ui.scrolled_lines(rows, line_height) + ui.wheel(bar);
        const int count = lines(bottom_of(places) - field.y);
        scroll_bar(ui, bar, count, lines(field.h) - 1, first_line_);
        let_cross_scroll(ui, field, count, lines(field.h) - 1, first_line_);
        for (SDL_FRect& place : places) {
            place.y -= static_cast<float>(first_line_) * line_height;
        }
    }

    const auto clip = ui.canvas().clip(field);
    ui.text(styles::text, words, places[0]);
    places_.assign(places.begin() + 1, places.end());
    for (std::size_t i = 0; i < topics.size(); ++i) {
        SDL_FRect area{};
        const bool visible = SDL_GetRectIntersectionFloat(&places_[i], &field, &area);
        if (visible && ui.points_at(area) && ui.mouse_moved()) {
            chosen_ = i;
        }
        ui.text(i == chosen_ ? styles::text_gold : styles::text_grey, topics[i], places_[i]);
        if (visible && ui.clicks(area, "topic " + std::to_string(i))) {
            choose(ui, i);
        }
        places_[i] = visible ? area : SDL_FRect{};
    }
    // The partner has said something new, so a gamepad begins again.
    if (std::exchange(is_new_, false)) {
        const bool has_place = !places_.empty() && places_.front().h > 0;
        ui.call_pointer(has_place ? places_.front() : field);
    }
}

/// The original did not know them here.
void TalkWindow::read_keys(Ui& ui) {
    const std::size_t count = talk_.topics.size();
    for (const Key& key : ui.input().keys) {
        if (key.code == SDLK_UP && chosen_ > 0) {
            --chosen_;
        } else if (key.code == SDLK_DOWN && chosen_ + 1 < count) {
            ++chosen_;
        } else if (key.repeat) {
            continue;
        } else if (key.code == SDLK_RETURN || key.code == SDLK_KP_ENTER) {
            if (count > 0) {
                choose(ui, chosen_);
            } else {
                close();  // whoever insists has something to say
            }
        } else if (key.code >= SDLK_0 && key.code <= SDLK_9) {
            const std::size_t number = key.code == SDLK_0 ? 9 : key.code - SDLK_1;
            if (number < count) {
                choose(ui, number);
            }
        }
    }
}

void TalkWindow::choose(Ui& ui, std::size_t topic) {
    ui.sounds.click();
    ask({.topic = talk_.topics[topic].topic});
}

std::optional<SDL_FPoint> TalkWindow::place_of(const core::TopicPtr& topic) const {
    const auto found = std::find_if(talk_.topics.begin(), talk_.topics.end(),
                                    [&](const auto& choice) { return choice.topic == topic; });
    const auto number = static_cast<std::size_t>(found - talk_.topics.begin());
    if (number >= places_.size() || places_[number].h <= 0) {
        return std::nullopt;
    }
    const SDL_FRect& place = places_[number];
    return SDL_FPoint{place.x + 10, place.y + place.h / 2};
}

}  // namespace ors::app
