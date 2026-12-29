#include "debug/debug_menu.h"

#include "debug/dev_warp.h"

namespace crashbash::debug {

DebugMenu::DebugMenu() {
  warp({.levels = {"level", "players"}, .places = DevWarp::places, .refusal = {}});
}

} // namespace crashbash::debug
