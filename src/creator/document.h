// The tome that the author works on.
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "core/model/model.h"
#include "core/player_files.h"
#include "core/ruleset.h"
#include "core/vb.h"
#include "creator/brush.h"
#include "creator/history.h"
#include "creator/objects.h"

namespace ors::creator {

/// A tome with all its areas. Everything that the author does with whole objects is here, and all
/// of it can be undone.
///
/// Fields of objects are changed from outside. Whoever does it calls touch(), and commit() when the
/// change is finished: when the author has left the field or has let the mouse button go.
///
/// Undo reads a former file anew, so objects must be looked up by their places every time.
class Document {
public:
    using ReadFile = std::function<std::optional<std::string>(const std::string& name)>;

    /// A new tome for the rules of 2004 or of 2.6.x. Like the original, it begins with default.tom
    /// of the game, or with an empty map if there is no such file. Am_mdi.Frm:3323
    static std::unique_ptr<Document> create(const ReadFile& read, bool community);

    /// A tome that the wizard has made. All its areas are in memory, and nobody has saved it yet.
    static std::unique_ptr<Document> of(std::shared_ptr<core::Tome> tome, bool community);

    /// Null if the file of the tome is damaged. An area that cannot be read stays closed and keeps
    /// its file. A tome of the game can be opened as the game plays it, see
    /// core/game/corrections.h.
    static std::unique_ptr<Document> open(const ReadFile& read, std::string_view folder,
                                          std::string_view file, bool corrected = false);

    /// Nobody has saved the tome as it is now. Its place is known, or empty.
    void mark_unsaved(std::string_view folder, std::string_view file);

    /// For everything that chance decides.
    void set_seed(std::uint32_t seed) { random_ = core::vb::Random(seed); }

    const std::shared_ptr<core::Tome>& tome() const { return tome_; }
    Object find(const Path& place) const { return creator::find(tome_, place); }
    bool is_community() const { return community_; }

    /// "Tomes/The Hunt" and "The Hunt.tom". Empty if the tome has never been saved.
    const std::string& folder() const { return folder_; }
    const std::string& file() const { return file_; }

    // ------------------------------------------------------------------------- Changes

    /// Something in this object is different now, or will be soon.
    void touch(const Path& place);
    /// The change is finished, from now on it can be undone. False if nothing is different.
    bool commit();
    bool is_finished() const { return touched_.empty(); }

    bool can_undo() const { return history_.can_undo(); }
    bool can_redo() const { return history_.can_redo(); }
    /// The place of the change, so that the author sees it. The object itself may be gone.
    std::optional<Path> undo();
    std::optional<Path> redo();
    bool is_saved() const { return history_.is_saved(); }
    /// Another number means: something is different since the last time.
    int version() const { return history_.version(); }
    /// The same, but it counts what is not finished too.
    int moment() const { return version() + touches_; }
    /// For tests: nobody has changed anything and has forgotten to call touch().
    bool knows_everything() const;

    // ------------------------------------------------------------------- Whole objects
    // They return the place of the object, or nothing if it cannot be there.

    /// Whether the owner may get a part of this kind.
    bool can_add(const Path& owner, Kind kind) const;

    /// A new object, with an empty map if it is an area. Am_mdi.Frm:1684
    /// The cell is for what stands on a map: an entry point, an encounter, a creature or a thing.
    std::optional<Path> add(const Path& owner, Kind kind,
                            const std::optional<core::Point>& cell = {});

    /// A copy of this object. If the owner has a part with the same name, the new one gets a
    /// number. Am_mdi.Frm:764
    std::optional<Path> paste(const Path& owner, const Object& object,
                              const std::optional<core::Point>& cell = {});

    /// The same, but it keeps its name: three wolves are "Wolf" for the player too. It can come in
    /// front of another part. Am_mdi.Frm:1169
    std::optional<Path> insert(const Path& owner, const Object& object,
                               const std::optional<core::Point>& cell = {},
                               std::optional<int> next = std::nullopt);

    /// To another owner, or in front of another part of the same one: the order of triggers
    /// matters. Without `next` it becomes the last one.
    std::optional<Path> move(const Path& object, const Path& owner,
                             std::optional<int> next = std::nullopt);

    /// Together with everything on the map that refers to it. The last area and the last map are
    /// replaced with empty ones. Am_mdi.Frm:1947
    bool remove(const Path& object);

    /// The search can put copies of an object of these kinds instead of what it finds.
    static constexpr bool can_replace(Kind kind) {
        return kind == Kind::Encounter || kind == Kind::Creature || kind == Kind::Item ||
               kind == Kind::Trigger;
    }
    /// The objects at these places become copies of another one, all of it is one change. They keep
    /// their numbers and their places on the map. Objects of other kinds stay, and what was inside
    /// of a former object is gone with it. Returns how many are different now. Am_mdi.Frm:1518
    int replace(const std::vector<Path>& places, const Object& object);

    // --------------------------------------------------------------------- Places on maps

    /// The object comes to a cell of this map. An encounter gets the cell for itself. A creature or
    /// a thing joins the encounter that has the cell, and if nobody has it, the cell becomes a part
    /// of theirs. The spot is the place on the cell: several of them can stand there.
    std::optional<Path> bring(const Path& object, const Path& map, core::Point cell, int spot = 0);
    /// Who would be the owner then. Nothing if the object cannot be there.
    std::optional<Path> owner_on(const Path& object, const Path& map, core::Point cell) const;
    /// The same for something new.
    std::optional<Path> owner_on(Kind kind, const Path& map, core::Point cell) const;
    /// All creatures and things of an encounter that are not on the map get places there.
    void gather(const Path& encounter);
    /// The author has changed the cells of encounters, see Owners. The change is not finished yet.
    void settle(const Path& map, const Owners& before);

    // -------------------------------------------------------------------- The generator

    /// Whether the generator can make something of this object: a map, the encounters of a theme
    /// or of its map, a random thing.
    bool can_make(const Path& place) const;
    /// Makes it. False if there is nothing to make.
    bool make(const Path& place, const core::Ruleset& rules);

    // --------------------------------------------------------------------------- Files

    /// Writes the tome and its areas. False if that has failed, then the log tells why.
    /// Am_mdi.Frm:3258
    bool save(core::PlayerFiles& files, std::string_view folder, std::string_view file);

    /// What would be in the folder of the tome then, also changes that are not finished. The tome
    /// itself gets the name `file`. An area that cannot be read keeps its file and is not here.
    std::map<std::string, std::string> files_as(std::string_view file) const;

private:
    Document(std::shared_ptr<core::Tome> tome, bool community);

    std::set<int> numbers() const;
    History::Files contents(const std::set<int>& numbers) const;
    std::optional<Path> restore(const std::optional<History::Move>& move);

    /// Changes that are not finished yet.
    std::optional<Path> put(const Path& owner, const Object& object, bool with_new_name,
                            const std::optional<core::Point>& cell = {});
    void take(const Path& place);
    void arrange(const Path& place, std::optional<int> next) const;
    void add_missing(const Path& owner);
    void adapt(const Object& object) const;
    void set_place(const Path& owner, const Object& object, const std::optional<core::Point>& cell);
    void redirect(const Path& old_map, const Path& new_map);
    void mend_scripts();

    std::shared_ptr<core::Tome> tome_;
    bool community_ = false;
    std::string folder_;
    std::string file_;
    std::set<int> touched_;  // numbers of files, see History
    int touches_ = 0;        // that there have been
    Path place_;             // of the last change
    History history_;
    core::vb::Random random_;
};

}  // namespace ors::creator
