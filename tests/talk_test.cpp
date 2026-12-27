// Conversations: who can talk, what the party can say and what comes of it.
#include "core/game/talk.h"

#include <doctest/doctest.h>

#include <string>
#include <vector>

#include "camp.h"
#include "core/game/encounter.h"

using namespace ors::core;
using namespace ors::tests;

namespace {

using Action = Topic::Action;
using Texts = std::vector<std::string>;

/// The goblin has a conversation with three topics.
class Chat {
public:
    Chat() {
        camp.host.game = &camp.game;
        camp.goblin->current_conversation = conversation->index;
        conversation->first_talk = "Who are you?";
        for (const TopicPtr& topic : {name, trade, leave}) {
            topic->reply = topic->say + "?";
        }
    }

    TopicPtr add_topic(const std::string& say, Conversation* to = nullptr) const {
        const auto topic = (to != nullptr ? to : conversation.get())->topics.add();
        topic->say = say;
        return topic;
    }

    /// The party says these and then goes away.
    void say(const std::vector<TopicPtr>& topics) {
        camp.host.clear();
        std::size_t next = 0;
        camp.host.topic = [&](const Talk&) {
            return next < topics.size() ? topics[next++] : nullptr;
        };
        run(talk(camp.game));
        CHECK(next == topics.size());
    }
    const Talk& last() const { return camp.host.talks.back(); }
    /// What the partner has said, line by line. Phrases of the game are only keys here.
    std::string words() const {
        std::string text;
        for (const Message& line : last().words) {
            text += (text.empty() ? "" : "|") + line.english();
        }
        return text;
    }
    /// What the party can say in the end.
    Texts topics() const {
        Texts texts;
        for (const Talk::Choice& choice : last().topics) {
            texts.push_back(choice.topic->say);
        }
        return texts;
    }

    Camp camp;
    std::shared_ptr<Conversation> conversation = camp.goblin->conversations.add();
    TopicPtr name = add_topic("Name");
    TopicPtr trade = add_topic("Trade");
    TopicPtr leave = add_topic("Leave");
};

}  // namespace

TEST_CASE("The party can talk with everybody alive who has a conversation") {
    Chat chat;
    Camp& camp = chat.camp;
    chat.say({});
    CHECK(chat.last().people == std::vector{camp.goblin});
    CHECK(chat.last().partner == camp.goblin);
    CHECK(camp.game.globals.creature_target == camp.goblin);
    CHECK(camp.game.globals.creature_now == camp.borak);

    // The second one belongs to the party. The active member does not talk with itself.
    for (const auto& member : {camp.borak, camp.nira}) {
        member->conversations.add();
        member->current_conversation = 1;
    }
    chat.say({});
    CHECK(chat.last().people == std::vector{camp.goblin, camp.nira});

    // A silent stranger is here, a silent friend is not.
    camp.goblin->current_conversation = 0;
    camp.nira->current_conversation = 0;
    chat.say({});
    CHECK(chat.last().people == std::vector{camp.goblin});
    CHECK(chat.words() == "talk.silent");
    CHECK(chat.last().topics.empty());

    camp.goblin->hp = 0;
    camp.host.clear();
    run(talk(camp.game));
    CHECK(camp.host.talks.empty());
    REQUIRE(camp.host.dialogs.size() == 1);
    CHECK(camp.host.dialogs[0].text.text == "talk.nobody");
}

TEST_CASE("The second meeting has its own words") {
    Chat chat;
    chat.say({});
    CHECK(chat.words() == "Who are you?");
    chat.say({});
    CHECK(chat.words() == "Who are you?");
    chat.conversation->second_talk = "You again?";
    chat.say({});
    CHECK(chat.words() == "You again?");
    CHECK(chat.conversation->is(Conversation::HaveTalked));
}

TEST_CASE("Topics change the conversation") {
    Chat chat;
    chat.say({chat.name});
    CHECK(chat.words() == "Name?");
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave"});

    const TopicPtr secret = chat.add_topic("Secret");
    secret->enabled = 0;
    chat.name->action = static_cast<int>(Action::AddTopic);
    chat.name->action_ref = secret->index;
    chat.say({});
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave"});
    chat.say({chat.name});
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave", "Secret"});

    chat.trade->action = static_cast<int>(Action::RemoveTopic);
    chat.say({chat.trade});
    CHECK(chat.topics() == Texts{"Name", "Leave", "Secret"});

    secret->action = static_cast<int>(Action::ReplaceTopic);
    secret->action_ref = chat.trade->index;
    chat.say({secret});
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave"});

    // A number of a topic that does not exist would stop the original.
    chat.leave->action = static_cast<int>(Action::AddTopic);
    chat.leave->action_ref = 99;
    chat.say({chat.leave});
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave"});
}

TEST_CASE("A topic leads to another conversation") {
    Chat chat;
    const auto quest = chat.camp.goblin->conversations.add();
    quest->first_talk = "Kill the lich.";
    chat.add_topic("Agree", quest.get());
    chat.name->action = static_cast<int>(Action::ChangeConversation);
    chat.name->action_ref = quest->index;
    chat.say({chat.name});
    CHECK(chat.words() == "Name?");
    CHECK(chat.topics() == Texts{"Agree"});
    CHECK_FALSE(quest->is(Conversation::HaveTalked));

    chat.say({});
    CHECK(chat.words() == "Kill the lich.");

    chat.camp.goblin->current_conversation = chat.conversation->index;
    chat.name->action_ref = 99;  // there is no such conversation
    chat.say({chat.name});
    CHECK(chat.words() == "Name?");
    CHECK(chat.topics().empty());
}

TEST_CASE("The player can read the last words") {
    Chat chat;
    chat.leave->action = static_cast<int>(Action::EndConversation);
    add_sound(chat.leave->triggers, Event::PostTopic, "door");
    chat.say({chat.name, chat.leave});
    CHECK(chat.last().over);
    REQUIRE(chat.camp.host.brief.size() == 1);
    CHECK(chat.camp.host.brief[0].first == chat.camp.goblin);
    CHECK(chat.camp.host.brief[0].second.text == "Leave?");
    CHECK(chat.camp.host.sounds == Texts{"door"});

    // Nobody has written an answer.
    for (const std::string& reply : {std::string(), Topic{}.reply}) {
        chat.leave->reply = reply;
        chat.say({chat.leave});
        CHECK(chat.last().over);
        CHECK(chat.camp.host.brief.empty());
    }
}

TEST_CASE("Scripts and facts decide what can be said") {
    Chat chat;
    Tome& tome = chat.camp.game.tome;
    chat.trade->factoids.add()->text = "The goblin is a merchant";
    chat.trade->factoids.add()->text = "We have money";
    const auto forbid = add_sound(chat.leave->triggers, Event::PreTopic, "leave");
    make_fail(*forbid);
    add_sound(chat.trade->triggers, Event::PreTopic, "trade");
    chat.say({});
    CHECK(chat.topics() == Texts{"Name"});
    // The scripts run for topics that are not seen as well.
    CHECK(chat.camp.host.sounds == Texts{"trade", "leave"});

    tome.factoids.add()->text = "The goblin is a merchant";
    tome.factoids.add()->text = "we have money";
    chat.say({});
    CHECK(chat.topics() == Texts{"Name"});
    tome.factoids.add()->text = "We have money";
    chat.say({});
    CHECK(chat.topics() == Texts{"Name", "Trade"});

    for (int i = 0; i < 12; ++i) {
        chat.add_topic("Topic");
    }
    chat.say({});
    CHECK(chat.topics().size() == Talk::most_topics);
}

TEST_CASE("A script can end the conversation") {
    Chat chat;
    const auto script = add_sound(chat.name->triggers, Event::PostTopic, "slap");
    chat.say({chat.name, chat.name});
    CHECK_FALSE(chat.last().over);
    make_fail(*script);
    chat.say({chat.name});
    CHECK(chat.last().over);
    CHECK(chat.camp.host.brief.empty());  // the script itself has told why

    // A battle ends it too.
    chat.camp.encounter->set(Encounter::CanFight, true);
    add_script(chat.trade->triggers, Event::PostTopic, {statement(Op::CombatStart)});
    chat.say({chat.trade});
    CHECK(chat.last().over);
    CHECK(chat.camp.game.in_combat());
    CHECK(chat.camp.host.returns_to_map == 1);
}

TEST_CASE("Some partners of 2.6.4 insist on an answer") {
    Chat chat;
    Camp& camp = chat.camp;
    const auto last_text = [&] { return chat.last().topics.back().text.text; };
    camp.goblin->set(Creature::Aggressive, true);
    chat.say({});
    CHECK_FALSE(chat.last().insists);  // in 2004 the party went away when it liked
    CHECK(chat.last().topics.size() == 3);

    camp.game.rules = community_rules();
    chat.say({});
    CHECK(chat.last().insists);
    // None of the topics ends this conversation, so the game adds one.
    REQUIRE(chat.last().topics.size() == 4);
    CHECK(last_text() == "talk.end");
    camp.host.topic = [](const Talk& talk) { return talk.topics.back().topic; };
    run(talk(camp.game));
    CHECK(chat.last().over);
    CHECK(camp.host.brief.empty());

    chat.leave->action = static_cast<int>(Action::EndConversation);
    chat.say({});
    CHECK(chat.last().insists);
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave"});
    chat.leave->factoids.add()->text = "A secret";
    chat.say({});
    CHECK(last_text() == "talk.end");

    // The farewell belongs to another conversation. The original did not mind if the party can
    // never come to it.
    chat.conversation->topics.remove(chat.leave);
    const auto quest = camp.goblin->conversations.add();
    const TopicPtr farewell = chat.add_topic("Farewell", quest.get());
    farewell->action = static_cast<int>(Action::EndConversation);
    chat.say({});
    CHECK(last_text() == "talk.end");
    const TopicPtr secret = chat.add_topic("Secret");
    secret->enabled = 0;
    secret->action = static_cast<int>(Action::ChangeConversation);
    secret->action_ref = quest->index;
    chat.name->action = static_cast<int>(Action::AddTopic);
    chat.name->action_ref = secret->index;
    chat.say({});
    CHECK(chat.topics() == Texts{"Name", "Trade"});
    // A script may hide it when the party is there.
    add_sound(farewell->triggers, Event::PreTopic, "farewell");
    chat.say({});
    CHECK(last_text() == "talk.end");
    farewell->triggers.clear();
    chat.say({chat.name, secret, farewell});
    CHECK(chat.last().over);
    camp.goblin->current_conversation = chat.conversation->index;

    // Somebody else among the people can be left at once.
    camp.orc->conversations.add()->first_talk = "Go on.";
    camp.orc->current_conversation = 1;
    camp.host.partner = "Orc";
    chat.say({});
    CHECK(chat.last().partner == camp.orc);
    CHECK_FALSE(chat.last().insists);
    CHECK(chat.last().topics.empty());

    // Whoever keeps silent does not insist.
    camp.goblin->current_conversation = 0;
    camp.host.partner = "Goblin";
    chat.say({});
    CHECK(chat.last().partner == camp.goblin);
    CHECK_FALSE(chat.last().insists);
    CHECK(chat.last().topics.empty());
}

TEST_CASE("A partner of 2.6.4 begins the next conversation at once and knows all names") {
    Chat chat;
    const auto quest = chat.camp.goblin->conversations.add();
    quest->first_talk = "Kill the lich.";
    chat.add_topic("I am [CreatureNow.Name], [Orc].", quest.get());
    chat.name->reply = "[CreatureTarget.Name] greets [CreatureNow].";
    chat.name->action = static_cast<int>(Action::ChangeConversation);
    chat.name->action_ref = quest->index;
    chat.say({chat.name});
    CHECK(chat.words() == "[CreatureTarget.Name] greets [CreatureNow].");
    CHECK(chat.last().topics[0].text.english() == "I am [CreatureNow.Name], [Orc].");

    chat.camp.game.rules = community_rules();
    chat.camp.goblin->current_conversation = chat.conversation->index;
    chat.say({chat.name});
    CHECK(chat.words() == "Goblin greets Borak.|Kill the lich.");
    CHECK(chat.last().topics[0].text.english() == "I am Borak, [Orc].");
    CHECK_FALSE(quest->is(Conversation::HaveTalked));

    // Nobody has written how it begins.
    quest->first_talk.clear();
    chat.camp.goblin->current_conversation = chat.conversation->index;
    chat.say({chat.name});
    CHECK(chat.words() == "Goblin greets Borak.");
}

TEST_CASE("The party talks after the scripts of the place have run") {
    Chat chat;
    Camp& camp = chat.camp;
    for (const auto& guest : {camp.goblin, camp.orc}) {
        guest->set(Creature::Friendly, true);
    }
    camp.encounter->set(Encounter::CanTalk, true);
    add_script(camp.encounter->triggers, Event::PostEnterEncounter,
               {statement(Op::AddFactoid, {}, "The goblin is a merchant")});
    chat.trade->factoids.add()->text = "The goblin is a merchant";
    camp.host.answer = Button::Talk;
    run(enter_encounter(camp.game));
    REQUIRE(camp.host.talks.size() == 1);
    CHECK(chat.topics() == Texts{"Name", "Trade", "Leave"});
}
