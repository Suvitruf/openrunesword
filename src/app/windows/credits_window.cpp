#include "app/windows/credits_window.h"

#include <array>
#include <string_view>

namespace ors::app {
namespace {

using engine::Align;

/// Writes centred lines from top to bottom.
class Column {
public:
    Column(Ui& ui, const DialogFrame& frame, float gap = 10)
        : ui_(ui), frame_(frame), y_(frame.y + 32), gap_(gap) {}

    void heading(std::string_view phrase) {
        y_ += ui_.phrase(styles::title, phrase, line(), Align::Centre);
    }
    void phrase(std::string_view key) {
        y_ += ui_.phrase(styles::text, key, line(), Align::Centre);
    }
    /// Names are the same in all languages.
    void text(std::string_view text) { y_ += ui_.text(styles::text, text, line(), Align::Centre); }
    void small(std::string_view text) {
        y_ += ui_.text(styles::small, text, line(), Align::Centre);
    }
    void two(std::string_view left, std::string_view right) {
        ui_.text(styles::small, right, line(), Align::Right);
        y_ += ui_.text(styles::small, left, line());
    }
    void gap() { y_ += gap_; }
    void go_to(float y) { y_ = frame_.y + y; }

private:
    SDL_FRect line() const { return {frame_.x + 12, y_, dialog_width - 24, frame_.height}; }

    Ui& ui_;
    const DialogFrame& frame_;
    float y_;
    float gap_;
};

// 2004:Dt_Main.frm:5416
void draw_original(Ui& ui, const DialogFrame& frame) {
    Column column(ui, frame);
    column.heading("credits.design");
    column.text("Dan Schnake and Adam West");
    column.text("CrossCut Games, Inc.");
    column.gap();
    column.heading("credits.story");
    column.text("Dan Schnake");
    column.gap();
    column.heading("credits.program");
    column.text("Adam West");
    column.gap();
    column.heading("credits.graphics");
    column.text("Adam Krantz (Sarchimus)");
    column.gap();
    column.heading("credits.testers");
    struct Pair {
        std::string_view left;
        std::string_view right;
    };
    constexpr std::array testers{Pair{"Richard Arnesen", "VampiricDread (J P Carvalho)"},
                                 Pair{"Scott Clinton", "Comar (Mike Ely)"},
                                 Pair{"Carl Hotchkiss", "Sarchimus (Adam Krantz)"},
                                 Pair{"Mruiz (Mark)", "Mejilan (Ilan Mejer)"},
                                 Pair{"Monty (Frank Montellano)", "Seawolf (Rob)"},
                                 Pair{"Drago (Juan Rodriguez)", "Corporate Dog (Dave Sanborn)"},
                                 Pair{"Shodan (George Shannon)", "Danimal (Dan Spezzano)"}};
    for (const Pair& pair : testers) {
        column.two(pair.left, pair.right);
    }
    column.small("Argh (Greg Wolfe)");
    column.gap();
    column.heading("credits.publisher");
    column.text("Shrapnel Games");
    column.go_to(450);
    column.small("Copyright (c) 2001 CrossCut Games, Inc.");
}

/// The licences ask for these names, see assets/README.md and third_party.
void draw_port(Ui& ui, const DialogFrame& frame) {
    Column column(ui, frame, 6);
    column.heading("credits.port");
    column.text("OpenRuneSword");
    column.small("Copyright (c) 2026 Andrei Apanasik");
    column.gap();
    column.heading("credits.open_source");  // versions 2.4 to 2.6, their code helps to understand
    column.small(
        "Titi (Thierry Petitjean), Monty (Frank Montellano), DangNabIt (Daniel Glover), "
        "VampiricDread (J P Carvalho), Borfaux (Rob Blair), Phule (Robert Buchanan), "
        "Count0 (Todd Alexander), Darkstar (Michael Fernie), PaleoT (Travis Smith), Ephestion, "
        "Pat1 (Pat Roseinblume)");
    column.gap();
    column.heading("credits.music");
    column.text("Kevin MacLeod (incompetech.com)");
    column.text(
        "\"Long Road Ahead\", \"Teller of the Tales\", \"Lord of the Land\", "
        "\"Willow and the Light\", \"The Path of the Goblin King\", \"Temple of the Manes\", "
        "\"Five Armies\", \"Darkling\", \"Crossing the Chasm\"");
    column.text("Licensed under Creative Commons: By Attribution 4.0");
    column.text("https://creativecommons.org/licenses/by/4.0/");
    column.phrase("credits.music_changes");
    column.gap();
    column.heading("credits.fonts");
    column.text("Philosopher: The Philosopher Project Authors");
    column.text("PT Serif: ParaType Ltd.");
    column.text("SIL Open Font License 1.1");
    column.gap();
    column.heading("credits.libraries");
    column.text("SDL, SDL_image, SDL_mixer, SDL_ttf: Sam Lantinga and others");
    column.text("FreeType: The FreeType Project (www.freetype.org)");
    column.text("PL_MPEG: Dominic Szablewski");
    column.text("JSON for Modern C++: Niels Lohmann");
}

}  // namespace

void CreditsWindow::frame(Ui& ui) {
    const DialogFrame frame = draw_dialog(ui, 498, ui.texts.phrase("credits.title"));
    const bool is_last = page_ == Page::Port;
    if (is_last) {
        draw_port(ui, frame);
        if (ui.button(frame.x + 12, frame.y + frame.height - 30, "button.licences")) {
            ask({});
        }
    } else {
        draw_original(ui, frame);
    }
    if (ui.button(frame.x + dialog_width - 6 - 96, frame.y + frame.height - 30,
                  is_last ? "button.done" : "button.next") ||
        ui.key(SDLK_RETURN) || ui.key(SDLK_KP_ENTER)) {
        if (is_last) {
            close();
        }
        page_ = Page::Port;
    }
    if (ui.key(SDLK_ESCAPE)) {
        close();
    }
}

}  // namespace ors::app
