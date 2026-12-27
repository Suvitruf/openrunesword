// Where an object goes in the library of the author.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "creator/dialogs.h"
#include "creator/library.h"

namespace ors::creator {

/// Asks for a name and for a folder: one of those that are there or a new one.
class KeepDialog : public Dialog {
public:
    /// The files of the whole library. The new one gets the kind of `file`, its folder is only a
    /// suggestion, and so is its name.
    KeepDialog(const std::vector<LibraryFile>& library, LibraryFile file);

    void frame(const Gui& gui) override;
    /// Nothing if the author has changed their mind.
    const std::optional<LibraryFile>& choice() const { return choice_; }

private:
    bool is_taken(const LibraryFile& file) const;

    std::vector<LibraryFile> own_;
    std::vector<std::string> folders_;
    LibraryFile file_;
    std::string name_;
    std::string folder_;
    std::optional<LibraryFile> choice_;
};

}  // namespace ors::creator
