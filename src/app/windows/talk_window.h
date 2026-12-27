// The party talks with somebody.
#pragma once

#include <optional>
#include <vector>

#include "app/party_panel.h"
#include "app/ui/window.h"
#include "core/game/talk.h"

namespace ors::app {

/// One of these.
struct TalkRequest {
    core::TopicPtr topic{};       // the party says it
    core::CreaturePtr partner{};  // the party speaks to somebody else
    core::CreaturePtr member{};   // another member of the party goes on with the conversation
};

class TalkWindow : public AskingWindow<TalkRequest> {
public:
    using Request = TalkRequest;

    TalkWindow(const core::Talk& talk, PartyPanel& party_panel)
        : talk_(talk), party_panel_(party_panel) {}

    void frame(Ui& ui) override;
    void go_on() override;

    const core::Talk& talk() const { return talk_; }
    /// Where the player has to click to say this. Nothing if the topic is not there or not in view.
    std::optional<SDL_FPoint> place_of(const core::TopicPtr& topic) const;

private:
    void draw_people(Ui& ui);
    void draw_words(Ui& ui);
    void read_keys(Ui& ui);
    void choose(Ui& ui, std::size_t topic);

    const core::Talk& talk_;
    PartyPanel& party_panel_;
    int first_ = 0;  // of the visible people
    std::size_t chosen_ = 0;
    int first_line_ = 0;  // a long text can be scrolled
    bool is_new_ = true;
    std::vector<SDL_FRect> places_;
};

}  // namespace ors::app
