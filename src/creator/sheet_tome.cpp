// The sheets of a tome and of its simplest parts: areas, journal entries and factoids.
// Am_TomeProp.frm, Am_Journal.frm, Am_Factoid.frm
#include "creator/rules.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

// Am_TomeProp.frm:858
void draw_beginning(const Fields& fields, core::Tome& tome) {
    fields.gui.title("tome.beginning");
    fields.way(tome.area_index, tome.map_index, tome.entry_index);
    if (!leads_somewhere(tome, tome.area_index, tome.map_index, tome.entry_index)) {
        fields.warning("tome.no_beginning");
    }
    fields.number("tome.turn", tome.turn, {1, 200});
    fields.number("tome.day", tome.cycle, {1, 50});
    fields.number("tome.moon", tome.moon, {1, 10});
    fields.number("tome.year", tome.year, {1, 10000});
}

}  // namespace

// The place of the party and "On Adventure" belong to a game that somebody plays, so they are not
// here. Am_TomeProp.frm:520
void draw_sheet(const Fields& fields, core::Tome& tome) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        fields.line("field.name", tome.name);
        fields.paragraph("tome.comments", tome.comments, 6);
        fields.gui.title("tome.party");
        fields.number("tome.party_size", tome.party_size, {0, 9});
        fields.number("tome.level", tome.party_average_level, {1, 255});
        draw_beginning(fields, tome);
        if (fields.desk.document().is_community()) {
            fields.gui.title("tome.more");
            fields.flag("tome.persistent", tome, core::Tome::Persistent);
        }
    }
    for (const Kind kind :
         {Kind::Area, Kind::Creature, Kind::Journal, Kind::Factoid, Kind::Trigger}) {
        draw_parts_page(fields, kind);
    }
    ImGui::EndTabBar();
}

void draw_sheet(const Fields& fields, core::Area& area) {
    fields.line("field.name", area.name);
    if (ImGui::BeginTabBar("pages")) {
        draw_parts_page(fields, Kind::Map);
        ImGui::EndTabBar();
    }
}

void draw_sheet(const Fields& fields, core::Journal& journal) {
    fields.paragraph("journal.text", journal.text, 20);
}

void draw_sheet(const Fields& fields, core::Factoid& factoid) {
    fields.paragraph("factoid.text", factoid.text, 20);
}

}  // namespace ors::creator
