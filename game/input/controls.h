#pragma once

#include "key_layout.h"
#include "touch_layout.h"

namespace crashbash::input {

// The controls on keyboard, controller and touch screen. docs/controls.md gives the reasons.
psx::input::KeyLayout keyLayout();
psx::input::TouchLayout touchLayout();

} // namespace crashbash::input
