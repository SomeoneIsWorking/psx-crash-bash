#pragma once

class Core;

namespace crashbash::save {

// The save, load and unlock screens as a PC game has them (plan 0053): the lists open on the slot the player wants and
// show when each save was made, a finished save goes on by itself, damaged saves can be replaced, and what the saves
// unlocked is open in the battle and tournament menus without asking.
// Makes room for the dates in BOOT's panel records; follows the authenticated read of BOOT.
void layOutSaveScreens(Core &core);

void registerSaveScreenOverrides(Core &core);

} // namespace crashbash::save
