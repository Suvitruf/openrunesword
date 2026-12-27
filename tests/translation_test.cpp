// Every text of the tomes in Russian: the windows have to have room for all of it.
#include <doctest/doctest.h>

#include <algorithm>
#include <memory>
#include <string>
#include <string_view>

#include "app/battle/fight_panel.h"
#include "app/graphics/fonts.h"
#include "app/map/map_view.h"
#include "app/screen.h"
#include "core/game/message.h"
#include "core/model/file_format.h"
#include "core/text.h"
#include "data_files.h"
#include "running_game.h"

using namespace ors;
using namespace ors::tests;

namespace {

/// Reads everything that the player can read and measures it.
class Reader {
public:
    explicit Reader(const app::Ui& ui) : ui_(ui) {}

    int count() const { return count_; }

    void read(const core::Tome& tome) {
        fits(tome.comments, 215, 227);
        read_all(tome.triggers);
        read_all(tome.creatures);
    }
    void read(const core::Plot& plot) { read_all(plot.maps); }
    void read(const core::Map& map) {
        for (const auto& exit : map.entry_points) {
            in_window(exit->description);
        }
        read_all(map.themes);
        read_all(map.encounters);
    }
    void read(const core::Theme& theme) {
        read_all(theme.encounters);
        read_all(theme.creatures);
        read_all(theme.items);
        read_all(theme.triggers);
    }
    void read(const core::Encounter& encounter) {
        in_one_line(encounter.name, app::styles::text, app::screen_width);
        in_window(encounter.first_entry);
        in_window(core::part_of(encounter.second_entry, 1));
        read_all(encounter.triggers);
        read_all(encounter.creatures);
        read_all(encounter.items);
    }
    void read(const core::Creature& creature) {
        in_one_line(creature.name, app::styles::text, app::FightPanel::width / 2);
        fits(creature.comments, 220, 190);
        read_all(creature.triggers);
        read_all(creature.items);
    }
    void read(const core::Item& item) {
        in_one_line(item.name, app::styles::text, 244);
        fits(item.comments, 380, window - 90);
        read_all(item.triggers);
        read_all(item.items);
    }
    void read(const core::Trigger& trigger) {
        if (trigger.is(core::Trigger::Skill)) {
            in_one_line(trigger.name, app::styles::text, 156);
            fits(trigger.comments, 220, 190);
        } else if (trigger.is(core::Trigger::Curse) || trigger.is(core::Trigger::Poison) ||
                   trigger.is(core::Trigger::Fear) || trigger.is(core::Trigger::Magic)) {
            in_one_line(trigger.name, app::styles::text, 235);  // on the page Status
        }
        read_all(trigger.triggers);
        read_all(trigger.creatures);
        read_all(trigger.items);
        float question = 0;  // with the replies so far
        for (const core::Statement& statement : trigger.statements) {
            const std::string_view first = core::part_of(statement.text, 1);
            const std::string_view second = core::part_of(statement.text, 2);
            switch (statement.op()) {
                case core::Op::DialogShow:
                    question = 0;
                    if (statement.b[0] == 0) {
                        in_window(second);
                    } else if (statement.b[0] == 1) {
                        fits(second, 204, 136);
                    } else if (statement.b[0] <= 3) {
                        question = 74 + height(second, 354);
                    } else {
                        in_one_line(second, app::styles::small, app::screen_width);
                    }
                    break;
                case core::Op::DialogReply: {
                    CAPTURE(statement.text);
                    question += height(statement.text, 354) + 4;
                    CHECK(question <= window);
                    break;
                }
                case core::Op::DialogDice: fits(second, 354, window - 90); break;
                case core::Op::AddJournalEntry: fits(statement.text, 276, 236); break;
                case core::Op::AddQuest:
                    CHECK(engine::text_height(font(app::styles::title_black, first), shown(first),
                                              276) <= 32);
                    fits(second, 276, 202);
                    break;
                case core::Op::CutScene: scene(statement, first, second); break;
                default: break;
            }
        }
    }

private:
    static constexpr float window = 498;

    std::string shown(std::string_view english) const {
        return ui_.texts.show(core::Message::from_tome(std::string(english)));
    }
    engine::Font& font(app::TextStyle style, std::string_view english) const {
        return ui_.fonts.font(style, shown(english));
    }
    float height(std::string_view english, float width) const {
        return engine::text_height(font(app::styles::text, english), shown(english), width);
    }
    void fits(std::string_view english, float width, float room) {
        ++count_;
        const std::string text = shown(english);
        CAPTURE(text);
        CHECK(height(english, width) <= room);
    }
    void in_one_line(std::string_view english, app::TextStyle style, float width) const {
        const std::string text = ui_.texts.name(core::trim(english));
        CAPTURE(text);
        CHECK(engine::text_width(ui_.fonts.font(style, text), text) <= width);
    }
    void in_window(std::string_view english) { fits(english, 354, window - 70); }

    void scene(const core::Statement& statement, std::string_view text, std::string_view picture) {
        using Style = core::Scene::Style;
        const engine::Texture& shown_picture = ui_.pictures.scene(std::string(picture));
        const auto style =
            shown_picture ? static_cast<Style>(std::clamp(statement.b[0], 0, 5)) : Style::TextOnly;
        constexpr float room = app::MapView::area.h;
        switch (style) {
            case Style::PictureLeft:
            case Style::PictureRight: fits(text, 608 - shown_picture.width() - 18, room); break;
            case Style::PictureAbove:
            case Style::PictureBelow: fits(text, 608, room - shown_picture.height() - 6); break;
            case Style::TextOnly: fits(text, 608, room); break;
            case Style::PictureOnly: break;
        }
    }

    template <class T>
    void read_all(const core::Collection<T>& objects) {
        for (const auto& object : objects) {
            read(*object);
        }
    }

    const app::Ui& ui_;
    int count_ = 0;
};

template <class T>
void read_files(Reader& reader, const std::string& extension, const std::string& folder) {
    for (const auto& path : files_with(extension)) {
        const std::string name = path.lexically_relative(original_data()).generic_string();
        if (name.starts_with(folder)) {
            CAPTURE(name);
            const auto file = core::from_bytes<T>(read_file(path));
            REQUIRE(file.object);
            reader.read(*file.object);
        }
    }
}

int read_folder(const app::Ui& ui, const std::string& folder) {
    Reader reader(ui);
    read_files<core::Tome>(reader, ".tom", folder);
    read_files<core::Plot>(reader, ".rsa", folder);
    read_files<core::Map>(reader, ".rsm", folder);
    read_files<core::Theme>(reader, ".rsr", folder);
    read_files<core::Encounter>(reader, ".rse", folder);
    read_files<core::Creature>(reader, ".rsc", folder);
    read_files<core::Item>(reader, ".rsi", folder);
    read_files<core::Trigger>(reader, ".rst", folder);
    return reader.count();
}

}  // namespace

TEST_CASE("There is room for every Russian text") {
    for (const char* tome : {"The Dragon Merchant", "The Hunt", "The Land Beyond",
                             "The Ninth Mirror", "Wumpus Games"}) {
        CAPTURE(tome);
        RunningGame running(tome, l10n::Language::Russian);
        CHECK(read_folder(running.ui(), running.game().tome_folder + "/") > 0);
    }
}

TEST_CASE("There is room for every Russian text of the library and the roster") {
    const RunningGame running("The Ninth Mirror", l10n::Language::Russian);
    CHECK(read_folder(running.ui(), "Library/") > 0);
    CHECK(read_folder(running.ui(), "Roster/") > 0);
}
