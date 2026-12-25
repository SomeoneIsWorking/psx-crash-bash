#include "debug/debug_menu.h"

#include "debug/dev_pause.h"
#include "debug/dev_warp.h"
#include "runtime/session.h"

#include "core.h"

namespace crashbash::debug {

DebugMenu::DebugMenu() {
  using psx::game::DebugCall;
  using psx::game::DebugNames;
  using psx::game::DebugParam;
  warp({.levels = {"level", "players"}, .places = DevWarp::places, .refusal = {}});
  section("Pause Page");
  verb({
      .name = "pause",
      .summary = "Open or walk the pause page",
      .params = {DebugParam::word("action", DebugNames::of(DevPause::kActionNames))},
      .run =
          [](const DebugCall &call) {
            call.reply = session(call.core).devPause.arm(call.core, call.values.u32(0));
          },
  });
}

} // namespace crashbash::debug
