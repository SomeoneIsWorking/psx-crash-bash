#include "ui/options_menu.h"

#include "core.h"
#include "execution/guest_execution.h"
#include "game.h"
#include "title/guest.h"
#include "ui/game_options.h"

#include <lucent/log.h>

#include <cstdint>

namespace crashbash::ui {
namespace {

void open(Core &core) {
  core.game->rml_overlay.setVisible(true);
  lucent::info("crashbash-options", "OPTIONS opens the port's menu");
}

void processInterrupt(Core *core) {
  if (core->r[psx::cpu::kA0] == guest::kMenuSceneTransition && core->r[psx::cpu::kA1] == guest::kTitlesOptionsScreen) {
    open(*core);
    return;
  }
  runtime::callOriginal(*core, runtime::GuestImage::Resident, guest::kProcessInterrupt);
}

// Taking OPTIONS sets its bit and moves the cursor to the first row of the page it would open: both are undone, so the
// pause menu stands as it was behind the port's.
void updatePause(Core *core) {
  const std::uint32_t row = core->mem_r32(guest::kPauseChoice);
  runtime::callOriginal(*core, runtime::GuestImage::Boot, guest::kUpdatePause);
  const std::uint32_t flags = core->mem_r32(guest::kPauseFlags);
  if ((flags & guest::kPauseOptionsBit) == 0u) {
    return;
  }
  core->mem_w32(guest::kPauseFlags, flags & ~guest::kPauseOptionsBit);
  core->mem_w32(guest::kPauseChoice, row);
  open(*core);
}

} // namespace

void registerOptionsMenuOverrides(Core &core) {
  runtime::registerNativeOverride(
      core, runtime::GuestImage::Resident, guest::kProcessInterrupt, "CrashBash::OptionsMenu::title", processInterrupt);
  runtime::registerNativeOverride(
      core, runtime::GuestImage::Boot, guest::kUpdatePause, "CrashBash::OptionsMenu::pause", updatePause);
}

void frameStart(Core &core) {
  if (core.mem_r32(guest::kSceneTransition + guest::kSceneCurrentSlot) != guest::kModeScene) {
    return;
  }
  followGameOptions(core);
  // The demo does not start behind the menu.
  if (core.game->rml_overlay.visible()) {
    core.mem_w32(guest::kJoypadIdleCount, 0u);
  }
}

} // namespace crashbash::ui
