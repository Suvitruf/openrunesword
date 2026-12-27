#include "app/brief_messages.h"

#include "app/screen.h"
#include "app/windows/dialog_parts.h"

namespace ors::app {

/// Friends speak on the left, others on the right.
SDL_FRect BriefMessages::area() const {
    constexpr float width = 300;
    constexpr float height = 179;
    if (messages_.empty()) {
        return {};
    }
    const core::Creature* speaker = messages_.front().speaker.get();
    const bool is_friend = speaker != nullptr && speaker->is(core::Creature::Friendly);
    return {is_friend ? 0 : screen_width - width, 0, width, height};
}

// 2004:Dt_Main.frm:14028
void BriefMessages::read_input(Ui& ui) {
    if (messages_.empty()) {
        return;
    }
    seconds_left_ -= ui.seconds();
    const bool clicked = ui.clicks(area());
    if (clicked) {
        ui.forget_press();
    }
    if (clicked || seconds_left_ <= 0) {
        messages_.pop_front();
        seconds_left_ = seconds_to_read;
    }
}

void BriefMessages::draw(Ui& ui) {
    if (messages_.empty()) {
        return;
    }
    const auto& [speaker, text] = messages_.front();
    const SDL_FRect place = area();
    ui.picture("DialogBrief", place.x, place.y);
    ui.text(styles::title,
            speaker ? ui.texts.name(speaker->name) : ui.texts.phrase("dialog.game_master"),
            {place.x, place.y + 12, place.w, 14}, engine::Align::Centre);
    draw_face(ui, speaker.get(), place.x + 10, place.y + 33);
    ui.text(styles::text, ui.texts.show(text),
            {place.x + 90, place.y + 37, place.w - 96, place.h - 43});
}

}  // namespace ors::app
