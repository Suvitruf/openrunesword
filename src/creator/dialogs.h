// Windows in front of all others: the author has to answer first. A rule opens one and waits until
// it is closed.
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "core/task.h"
#include "creator/gui.h"

namespace ors::creator {

class Dialog {
public:
    /// The key of its title.
    explicit Dialog(std::string title) : title_(std::move(title)) {}
    virtual ~Dialog() = default;
    Dialog(const Dialog&) = delete;
    Dialog& operator=(const Dialog&) = delete;

    /// What is inside, once per frame.
    virtual void frame(const Gui& gui) = 0;
    /// Escape has been pressed, or the cross of the window.
    virtual void cancel() { close(); }

    const std::string& title() const { return title_; }
    bool is_closed() const { return closed_; }
    void close() { closed_ = true; }
    /// Once more, with everything that the author has chosen the last time.
    virtual void open_again() { closed_ = false; }

private:
    std::string title_;
    bool closed_ = false;
};

/// A text with buttons. Their keys are the answers.
class Question : public Dialog {
public:
    Question(std::string title, std::string text, std::vector<std::string> buttons)
        : Dialog(std::move(title)), text_(std::move(text)), buttons_(std::move(buttons)) {}

    void frame(const Gui& gui) override;
    /// Empty if the author has closed the window.
    const std::string& answer() const { return answer_; }

private:
    std::string text_;
    std::vector<std::string> buttons_;
    std::string answer_;
};

class Dialogs {
public:
    explicit Dialogs(core::Scheduler& scheduler) : scheduler_(scheduler) {}

    /// The dialog belongs to the caller.
    core::Task<> show(Dialog& dialog);
    bool empty() const { return dialogs_.empty(); }

    void frame(const Gui& gui) { draw(gui, 0); }

private:
    class Opened;
    void draw(const Gui& gui, std::size_t number);

    core::Scheduler& scheduler_;
    std::vector<Dialog*> dialogs_;  // each one in front of the one before
};

}  // namespace ors::creator
