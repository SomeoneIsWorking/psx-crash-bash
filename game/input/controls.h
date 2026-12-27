#pragma once

#include "escape_key.h"
#include "host_input.h"
#include "key_layout.h"
#include "touch_layout.h"

#include <cstdint>

class Core;

namespace crashbash::input {

// Every game reads the two buttons of a side as one, except Medieval Mayhem, whose heroes turn on L2 and R2 alone.
inline constexpr std::uint16_t kRightSide = psx::input::kButtonR1 | psx::input::kButtonR2;
inline constexpr std::uint16_t kLeftSide = psx::input::kButtonL1 | psx::input::kButtonL2;

// The controls on keyboard, controller and touch screen. docs/controls.md gives the reasons.
psx::input::KeyLayout keyLayout();
psx::input::TouchLayout touchLayout();
// Its buttons that mean something now, by the game being played.
std::uint32_t touchButtonsShown(Core &core);
// What Esc does now (psx::game::GameRuntime::escapeStep), and whether Start ends what is on screen (skippable).
psx::input::EscapeStep escapeStep(Core &core);
bool skippable(Core &core);

} // namespace crashbash::input
