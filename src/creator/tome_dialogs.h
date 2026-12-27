// Which tome to open, and where to save it.
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "core/files.h"
#include "core/game/tome_package.h"
#include "core/player_files.h"
#include "core/world.h"
#include "creator/dialogs.h"
#include "creator/unsaved.h"

namespace ors::creator {

/// A tome that can be opened.
struct TomeOnShelf {
    std::string shelf;   // "Tomes", "Community/Tomes/Eternia"
    std::string folder;  // "Tomes/The Hunt"
    std::string file;    // "hunt.tom"
    std::string name;    // empty if the file is damaged
    bool is_own = false;
};
/// Tomes of the author are the first ones.
std::vector<TomeOnShelf> list_tomes_on_shelves(const core::GameFiles& files,
                                               const core::PlayerFiles& own);

/// "Eternia" for the shelf of a world of 2.6.x, empty for the tomes of 2004.
std::string world_of(const std::string& shelf);

class OpenDialog : public Dialog {
public:
    explicit OpenDialog(std::vector<TomeOnShelf> tomes)
        : Dialog("open.title"), tomes_(std::move(tomes)) {}

    void frame(const Gui& gui) override;
    const std::optional<TomeOnShelf>& choice() const { return choice_; }

private:
    std::vector<TomeOnShelf> tomes_;
    std::string filter_;
    std::optional<std::size_t> chosen_;
    std::optional<TomeOnShelf> choice_;
};

/// The rules of the new tome: of 2004, or of a world of 2.6.x.
class NewDialog : public Dialog {
public:
    /// Shelves for the tome.
    explicit NewDialog(std::vector<std::string> shelves)
        : Dialog("new_tome.title"), shelves_(std::move(shelves)) {}

    void frame(const Gui& gui) override;
    const std::optional<std::string>& choice() const { return choice_; }

private:
    std::vector<std::string> shelves_;
    std::size_t chosen_ = 0;
    std::optional<std::string> choice_;
};

/// The name of the folder and of the file. Tomes of the game keep their names for themselves.
class SaveDialog : public Dialog {
public:
    SaveDialog(const core::GameFiles& files, const core::PlayerFiles& own, std::string shelf,
               std::string name);

    void frame(const Gui& gui) override;
    /// The name of the folder, empty if the author has changed their mind.
    const std::string& choice() const { return choice_; }

private:
    core::FolderOwner owner_of(const std::string& name) const;

    const core::GameFiles& files_;
    const core::PlayerFiles& own_;
    std::string shelf_;
    std::string name_;
    std::string choice_;
};

/// What fallen editors have left.
class CopiesDialog : public Dialog {
public:
    /// The list has to stay until the dialog is closed.
    CopiesDialog(const core::GameFiles& files, const std::vector<UnsavedCopies::Found>& copies);

    void frame(const Gui& gui) override;
    /// The key of the button, empty if the author will decide later.
    const std::string& answer() const { return answer_; }
    /// The place in the list.
    std::size_t chosen() const { return chosen_; }

private:
    struct Line {
        const UnsavedTome* tome = nullptr;  // null if the copy is damaged
        bool is_outdated = false;           // the tome itself has been saved since then
    };
    std::vector<Line> lines_;
    std::size_t chosen_ = 0;
    std::string answer_;
};

}  // namespace ors::creator
