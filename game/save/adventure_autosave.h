// adventure_autosave.h - the adventure saved by itself, and CONTINUE on SELECT GAME TYPE.
#pragma once

#include <cstdint>
#include <optional>
#include <vector>

class Core;

namespace crashbash::save {

// Retail saves only at the warp rooms' save gate, which fills one of the card file's four slots with the game's state.
// Here the same record is also kept as a psxport CardAutosave host copy, the card untouched, whenever a warp room is
// up with progress the newest copy lacks. SELECT GAME TYPE leads with CONTINUE while there is a save: it loads the one
// made last, a copy or a slot of the player's, the way LOAD GAME loads a slot.
class AdventureAutosave {
public:
  static void registerOverrides(Core &core);
  // Before the guest's frame.
  void frameStart(Core &core);

private:
  using Record = std::vector<std::uint8_t>; // a card slot's bytes

  static void mainMenuInit(Core *core);
  static void mainMenuUpdate(Core *core);
  static void initLevelLoad(Core *core);
  [[nodiscard]] static std::optional<Record> newest(Core &core);
  void chooseContinue(Core &core);

  // The progress last looked at, so a warp room compares once.
  Record seen_;
  // What CONTINUE loads, from its press until the level load begins.
  std::optional<Record> loading_;
};

} // namespace crashbash::save
