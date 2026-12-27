// Pictures, sounds, music and films that belong to a tome: which of them it needs, which are not
// there, and what has to go along to another computer. Am_mdi.Frm:4879, 4986
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/files.h"
#include "core/game/tome_package.h"
#include "creator/document.h"
#include "creator/needs.h"
#include "creator/objects.h"

namespace ors::creator {

/// What a file is by the end of its name, nothing if a tome has no use for it. The game cannot read
/// all of them: see core::is_readable().
std::optional<core::Asset> kind_of_file(std::string_view name);

/// A file that something in the tome names, or one that only lies in the folder of the tome.
struct FileOfTome {
    struct Use {
        Path place{};
        std::string_view key{};
        int line = -1;  // see FileUse
    };

    /// Of the first use. If nothing needs the file, only its name tells what it may be.
    std::optional<core::Asset> kind{};
    std::string name{};  // as the tome calls it, or as it is on the disk
    std::string path{};  // the full name, empty if there is no such file
    /// The tome names this old file, but the game takes the other one.
    std::string instead{};
    std::vector<Use> uses{};

    bool is_missing() const { return path.empty(); }
    /// MIDI or AVI: the original can play it, the port cannot.
    bool is_old() const;
    /// The player sees and hears nothing where the tome names it.
    bool is_trouble() const {
        return !uses.empty() && (is_missing() || (is_old() && instead.empty()));
    }
};

/// By names. If the tome has a folder of its own, everything in it is there, except the tome and
/// its areas. The author has added some files, but maybe nothing names them yet.
std::vector<FileOfTome> files_of_tome(const core::GameFiles& files, const Document& document,
                                      const std::string& folder,
                                      const std::vector<std::string>& added = {});

/// The game would take another file with this name: it looks for sounds, for example, in the common
/// folders first.
bool is_hidden(const core::GameFiles& files, core::Asset kind, const std::string& folder,
               const std::string& name);

/// The tome that has been saved in this folder, with everything that other computers do not have.
/// Those of the game stay behind: everybody has them, and who plays tomes of 2.6.x has 2.6.x.
core::TomePackage pack_tome(const core::GameFiles& files, const Document& document);

}  // namespace ors::creator
