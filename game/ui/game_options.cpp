#include "ui/game_options.h"

#include "config_var.h"
#include "core.h"
#include "frame/measured_guest_call.h"
#include "title/guest.h"

#include <array>
#include <cstdint>

namespace crashbash::ui {
namespace {

// What the game starts with.
psx::config::Var<long> cvMusic("PSXPORT_CRASHBASH_MUSIC", 70, psx::config::kSaved);
psx::config::Var<long> cvEffects("PSXPORT_CRASHBASH_EFFECTS", 100, psx::config::kSaved);
psx::config::Var<long> cvSpeakers("PSXPORT_CRASHBASH_SPEAKERS", 0, psx::config::kSaved);
psx::config::Var<long> cvKeyboardPlayer("PSXPORT_CRASHBASH_KEYBOARD_PLAYER", 0, psx::config::kSaved);
const psx::config::Registration kRegistration{cvMusic, cvEffects, cvSpeakers, cvKeyboardPlayer};

constexpr psx::config::SteppedRange kPercent{.min = 0, .max = 100, .step = 5};
constexpr std::array<const char *, 2> kSpeakers{"Stereo", "Mono"};
constexpr std::array<const char *, 2> kKeyboardPlayers{"The first controller", "Nobody"};

const std::array<psx::game::TitleIntSetting, 4> kSettings{{
    {.id = "music", .label = "Music", .unit = "%", .var = &cvMusic, .range = kPercent},
    {.id = "effects", .label = "Effects", .unit = "%", .var = &cvEffects, .range = kPercent},
    {.id = "speakers",
     .label = "Speakers",
     .unit = "",
     .var = &cvSpeakers,
     .range = {.min = 0, .max = 1, .step = 1},
     .labels = kSpeakers},
    {.id = "keyboard_player",
     .label = "Keyboard plays with",
     .unit = "",
     .var = &cvKeyboardPlayer,
     .range = {.min = 0, .max = 1, .step = 1},
     .labels = kKeyboardPlayers},
}};

void follow(Core &core, std::uint32_t option, const psx::config::Var<long> &percent) {
  const auto wanted = static_cast<std::uint32_t>(kPercent.clamp(percent.get()));
  if (core.mem_r32(option) != wanted) {
    core.mem_w32(option, wanted);
  }
}

} // namespace

std::span<const psx::game::TitleIntSetting> gameOptionSettings() {
  return kSettings;
}

bool keyboardPlaysAlone() {
  return cvKeyboardPlayer.get() != 0;
}

void followGameOptions(Core &core) {
  if (core.mem_r32(guest::kCreditsActive) != 0u) {
    return;
  }
  follow(core, guest::kOptionMusic, cvMusic);
  follow(core, guest::kOptionEffects, cvEffects);
  const std::uint32_t stereo = cvSpeakers.get() == 0 ? 1u : 0u;
  if (core.mem_r32(guest::kOptionStereo) != stereo) {
    core.mem_w32(guest::kOptionStereo, stereo);
    const R3000 resume = core;
    measuredGuestCall(core, stereo != 0u ? guest::kSoundSetStereo : guest::kSoundSetMono, core.r[psx::cpu::kRa], 0u);
    static_cast<R3000 &>(core) = resume;
  }
}

} // namespace crashbash::ui
