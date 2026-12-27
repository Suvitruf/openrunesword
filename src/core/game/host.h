// What the rules ask from the screen. The game answers with windows, a test answers at once.
#pragma once

#include <string>
#include <vector>

#include "core/game/message.h"
#include "core/model/model.h"
#include "core/task.h"

namespace ors::core {

enum class Button {
    Done,
    Ok,
    Cancel,
    Yes,
    No,
    Roll,
    Talk,
    Flee,
    Fight,
    Ignore,
    Use,
    Split,
    Bash,
    Pick,
    Search
};

struct Dialog {
    enum class Kind {
        Message,
        Replies,  // the player chooses one of the texts instead of pressing a button
        Text,     // the player types an answer
        Dice,     // the dice below the text are thrown before the player can press the button
    };

    Kind kind = Kind::Message;
    CreaturePtr speaker;        // null: the Game Master
    ItemPtr item;               // shown instead of the speaker, with its name, weight and bulk
    bool size_matters = false;  // the size of the item is shown too
    Message text;
    std::vector<Message> notes;  // more about the item, each on a line of its own
    /// From left to right. Enter presses the first one.
    std::vector<Button> buttons{Button::Done};
    std::vector<Message> replies;
    int die_sides = 0;
    std::vector<int> dice;  // what they show in the end
};

struct Answer {
    Button button = Button::Done;
    int reply = 0;       // counts from 0
    std::string text{};  // what the player has typed
};

/// A picture and a text on the empty screen.
struct Scene {
    /// Where the picture is. 2004:Dt_Main.frm:1387
    enum class Style {
        PictureLeft,
        PictureRight,
        PictureAbove,
        PictureBelow,
        PictureOnly,
        TextOnly
    };

    Style style = Style::TextOnly;
    Message text;
    std::string picture;
};

/// Something in a battle that the player has to see before it goes on.
enum class Moment {
    TurnEnds,    // the field stays for a while as it is
    TurnBegins,  // of the active creature
    Step,        // the active creature has come to the next cell
    CannotAct,   // the active creature, its last line tells why
    AttackDie,   // the die has fallen, see Battle::dice
    DamageDice,
    BattleEnds,  // the map is seen again
    RunesTaken,  // see light_runes(), the spell comes after them
};

/// Fire, an arrow or something else that flies over the field of a battle.
struct Effect {
    enum class Style {
        Fling,      // flies from one creature to the other
        Stream,     // the same, and leaves a trail
        FlashHere,  // around the first one
        FlashThere,
        Fall,  // from the sky on the second one, leaves a trail
    };

    std::string picture;  // a film strip
    int frames = 1;
    Style style = Style::Fling;
    int slowness = 0;  // 0-2
    bool from_head = false;
    CreaturePtr from;
    CreaturePtr to;
};

struct Shop;  // see trade.h
struct Talk;  // see talk.h

class Host {
public:
    virtual ~Host() = default;

    /// Shows a window and waits for the answer.
    virtual Task<Answer> show(Dialog dialog) = 0;
    virtual Task<> show_scene(Scene scene) = 0;

    /// The player points at one of them. Null if the player refuses.
    virtual Task<CreaturePtr> choose_creature(std::vector<CreaturePtr> creatures) = 0;
    virtual Task<ItemPtr> choose_item(std::vector<ItemPtr> items) = 0;

    /// The rest happens on the map or on the field of a battle, so all windows are closed.
    virtual void show_map() = 0;
    /// A window with everything that lies around, the player takes what it likes.
    virtual Task<> show_ground() = 0;
    /// The player talks until it has enough or the conversation is over, see speak_to() and say().
    virtual Task<> show_talk(Talk& talk) = 0;
    /// The player buys and sells until it has enough, see buy() and sell().
    virtual Task<> show_shop(const Shop& shop) = 0;

    virtual Task<> show_moment(Moment moment) = 0;
    /// Waits until it is over. Without such a picture there is nothing to see.
    virtual Task<> play_effect(Effect effect) = 0;
    /// The same with a creature on the field of a battle: for a moment it looks like the frames of
    /// this film strip, one after another.
    virtual Task<> animate(CreaturePtr creature, std::string film, int frames) = 0;

    /// A short line below the map, nobody waits for it.
    virtual void show_line(const Message& message) = 0;
    /// Words of a creature that disappear by themselves. The speaker is null for the Game Master.
    virtual void show_brief(CreaturePtr speaker, Message text) = 0;
    /// Runes on the border of the screen light up together: they have grown, or somebody takes
    /// them.
    virtual void light_runes(std::vector<int> runes) = 0;
    /// The player tries something that cannot be done.
    virtual void refuse() = 0;

    /// Names are those in the files, often without an extension.
    virtual Task<> play_sound(std::string name, bool wait) = 0;
    virtual void play_music(std::string name) = 0;
    virtual Task<> play_video(std::string name) = 0;

    /// What a script has done, for the author of a tome. False if the author has seen enough.
    virtual Task<bool> show_trace(std::string title, std::vector<std::string> lines) = 0;

protected:
    Host() = default;
    Host(const Host&) = default;
    Host& operator=(const Host&) = default;
};

}  // namespace ors::core
