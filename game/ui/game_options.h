#pragma once

#include "title_settings.h"

#include <span>

class Core;

namespace crashbash::ui {

// The game's own sound options as settings of the port's menu (docs/plans/0056): PSXPORT_CRASHBASH_MUSIC and _EFFECTS
// in percent, _SPEAKERS (0 stereo, 1 mono). The player's settings file owns them, whatever a loaded save put there.
std::span<const psx::game::TitleIntSetting> gameOptionSettings();

// Gives the game each option where its own differs.
void followGameOptions(Core &core);

} // namespace crashbash::ui
