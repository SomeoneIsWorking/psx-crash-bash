#include "input/controls.h"

#include "core.h"
#include "host_input.h"
#include "title/guest.h"

#include <SDL3/SDL_scancode.h>

#include <array>
#include <cstdint>

namespace crashbash::input {
namespace {

using namespace psx::input;

// A prompt shows the first action of its button that has a key: Jump for Cross, which the how-to-play pages name and
// the menus answer to as well, and Back for Triangle. Most menus do not answer Start, so Enter is Confirm and P pauses.
constexpr std::array kLayout{
    KeyBinding{"jump", "Jump, Force Field", kButtonCross, {SDL_SCANCODE_SPACE, SDL_SCANCODE_Z}, {kPadSouth}},
    KeyBinding{"confirm", "Confirm", kButtonCross, {SDL_SCANCODE_RETURN, SDL_SCANCODE_KP_ENTER}, {}},
    KeyBinding{"back", "Back", kButtonTriangle, {SDL_SCANCODE_BACKSPACE}, {}},
    KeyBinding{"attack", "Kick, Shoot, Charge", kButtonSquare, {SDL_SCANCODE_J, SDL_SCANCODE_X}, {kPadWest}},
    KeyBinding{"grab", "Pick Up, Throw, Drop Mine", kButtonCircle, {SDL_SCANCODE_L, SDL_SCANCODE_C}, {kPadEast}},
    KeyBinding{"faster",
               "Go Faster, Turn Right",
               kRightSide,
               {SDL_SCANCODE_LSHIFT, SDL_SCANCODE_E},
               {kPadRightTrigger, kPadRightShoulder}},
    KeyBinding{"turn_left", "Turn Left", kLeftSide, {SDL_SCANCODE_Q}, {kPadLeftTrigger, kPadLeftShoulder}},
    KeyBinding{"taunt", "Taunt", kButtonTriangle, {SDL_SCANCODE_T}, {kPadNorth}},
    KeyBinding{"pause", "Pause", kButtonStart, {SDL_SCANCODE_P}, {kPadStart}},
};

// Two thumbs and three actions: jump and attack side by side, the third above them. The shoulder actions come up in the
// games that read them; the accelerator stays on after a tap, as the thumb that would hold it jumps and boosts. All
// stand in the margin beside the 4:3 picture of a 20:9 phone, 2.5 units wide, where no gauge is.
enum Touch : std::uint8_t { Attack, Jump, Grab, Faster, TurnLeft, Accelerate, Pause, Back, Count };

constexpr std::array<TouchButton, Touch::Count> kTouch{{
    {"attack", "attack", kButtonSquare, TouchCorner::BottomRight, 1.95F, 0.7F, 1.15F},
    {"jump", "jump", kButtonCross, TouchCorner::BottomRight, 0.72F, 0.85F, 1.4F},
    {"grab", "use", kButtonCircle, TouchCorner::BottomRight, 0.65F, 2.15F, 1.15F},
    {"faster", "turbo", kRightSide, TouchCorner::BottomRight, 1.9F, 1.85F, 1.1F},
    {"turn_left", "rewind", kLeftSide, TouchCorner::BottomRight, 1.9F, 2.95F, 1.0F},
    {"accelerate", "turbo", kRightSide, TouchCorner::BottomRight, 0.65F, 2.15F, 1.15F, false, true},
    {"pause", "pause", kButtonStart, TouchCorner::TopRight, 0.4F, 0.4F, 0.8F},
    {"back", "back", kButtonTriangle, TouchCorner::TopRight, 1.6F, 0.4F, 0.8F},
}};

constexpr std::uint32_t bit(Touch button) {
  return 1u << button;
}

} // namespace

KeyLayout keyLayout() {
  return kLayout;
}

TouchLayout touchLayout() {
  return {.buttons = kTouch};
}

std::uint32_t touchButtonsShown(Core &core) {
  const std::uint32_t menus = bit(Attack) | bit(Jump) | bit(Pause) | bit(Back);
  const std::uint32_t mode = core.mem_r32(guest::kGameMode);
  if ((core.mem_r32(guest::kPauseFlags) & guest::kPauseOpenBit) != 0u || mode >= guest::kArenaCount) {
    return menus;
  }
  switch (core.mem_r16(guest::kArenaTable + mode * guest::kArenaRecordBytes)) {
  case guest::kLevelTitles:
  case guest::kLevelPogo:
    return menus;
  case guest::kLevelMedieval:
    return menus | bit(Faster) | bit(TurnLeft);
  case guest::kLevelTanks:
    return menus | bit(Grab) | bit(Faster) | bit(TurnLeft);
  case guest::kLevelCrashball:
    return menus | bit(Faster);
  case guest::kLevelRace:
    return menus | bit(Accelerate);
  default:
    return menus | bit(Grab);
  }
}

EscapeStep escapeStep(Core &core) {
  const std::uint32_t pause = core.mem_r32(guest::kPauseFlags);
  if ((pause & guest::kPauseOpenBit) != 0u) {
    if ((pause & guest::kPauseRulesBit) != 0u && core.mem_r32(guest::kRulesPanel) == 0u) {
      return {}; // nothing comes before the first panel
    }
    return EscapeStep::back((pause & guest::kPausePageBits) == 0u ? kButtonStart : kButtonTriangle);
  }
  const std::uint32_t mode = core.mem_r32(guest::kGameMode);
  const bool plays = core.mem_r32(guest::kSceneTransition + guest::kSceneCurrentSlot) == guest::kModeScene &&
                     mode < guest::kArenaCount &&
                     core.mem_r16(guest::kArenaTable + mode * guest::kArenaRecordBytes) != guest::kLevelTitles;
  return plays ? EscapeStep::pause(kButtonStart) : EscapeStep{};
}

bool skippable(Core &core) {
  const std::uint32_t scene = core.mem_r32(guest::kSceneTransition + guest::kSceneCurrentSlot);
  return scene != 0u && core.mem_r32(scene + guest::kSceneTransitionUpdateSlot) == guest::kBootLogoUpdate;
}

} // namespace crashbash::input
