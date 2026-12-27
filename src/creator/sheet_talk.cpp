// The sheets of a conversation and of its topics. Am_ConvoProp.frm, Am_TopicProp.frm
#include <string>

#include "creator/labels.h"
#include "creator/rules.h"
#include "creator/sheets.h"

namespace ors::creator {
namespace {

template <class T>
Choices names_of(const Gui& gui, const core::Collection<T>& list) {
    Choices names;
    for (const auto& part : list) {
        names.push_back({part->index, short_label_of(gui, Object(part))});
    }
    return names;
}

/// What an action needs: another conversation of the creature or another topic of this one.
/// Am_TopicProp.frm:350
Choices goals_of(const Fields& fields, core::Topic::Action action) {
    using Action = core::Topic::Action;
    const Document& document = fields.desk.document();
    const Path talk = owner_of(fields.place);
    if (action == Action::ChangeConversation) {
        if (const auto creature = document.find(owner_of(talk)).as<core::Creature>()) {
            return names_of(fields.gui, creature->conversations);
        }
    } else if (action == Action::AddTopic || action == Action::ReplaceTopic) {
        if (const auto conversation = document.find(talk).as<core::Conversation>()) {
            return names_of(fields.gui, conversation->topics);
        }
    }
    return {};
}

}  // namespace

void draw_sheet(const Fields& fields, core::Conversation& conversation) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        fields.line("field.name", conversation.name);
        const auto creature =
            fields.desk.document().find(owner_of(fields.place)).as<core::Creature>();
        if (creature) {
            bool is_current = creature->current_conversation == conversation.index;
            if (fields.flag("conversation.current", is_current)) {
                creature->current_conversation = is_current ? conversation.index : 0;
            }
            if (!lets_go(*creature)) {
                fields.warning("conversation.never_ends");
            }
        }
        fields.paragraph("conversation.first_talk", conversation.first_talk, 6);
        fields.paragraph("conversation.second_talk", conversation.second_talk, 6);
        fields.flag("conversation.have_talked", conversation, core::Conversation::HaveTalked);
    }
    draw_parts_page(fields, Kind::Topic);
    ImGui::EndTabBar();
}

void draw_sheet(const Fields& fields, core::Topic& topic) {
    if (!ImGui::BeginTabBar("pages")) {
        return;
    }
    if (const Page page(fields.gui, "page.general"); page) {
        fields.paragraph("topic.say", topic.say, 3);
        fields.paragraph("topic.reply", topic.reply, 8);
        bool enabled = topic.enabled != 0;
        if (fields.flag("topic.enabled", enabled)) {
            topic.enabled = enabled ? -1 : 0;
        }
        const auto goals = [&] {
            return goals_of(fields, static_cast<core::Topic::Action>(topic.action));
        };
        if (fields.choice("topic.action", topic.action, terms(fields.gui, "topic_action", 6))) {
            const Choices first = goals();
            topic.action_ref = first.empty() ? 0 : first.front().value;
        }
        if (const Choices choices = goals(); !choices.empty()) {
            fields.choice("topic.goal", topic.action_ref, choices);
        }
    }
    draw_parts_page(fields, Kind::Trigger);
    draw_parts_page(fields, Kind::Factoid);
    ImGui::EndTabBar();
}

}  // namespace ors::creator
