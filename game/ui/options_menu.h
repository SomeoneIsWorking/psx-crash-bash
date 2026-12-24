#pragma once

class Core;

namespace crashbash::ui {

// OPTIONS, on the title's menu and in the pause menu, opens the port's menu (assets/menu) over the screen it was chosen
// on (docs/plans/0056). The game's own sound and controller pages are no longer opened.
void registerOptionsMenuOverrides(Core &core);

// At a frame start, before the guest's update: the game follows its options in the settings file.
void frameStart(Core &core);

} // namespace crashbash::ui
