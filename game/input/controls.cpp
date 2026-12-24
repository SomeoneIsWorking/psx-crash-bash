#include "input/controls.h"

#include "host_input.h"

#include <SDL3/SDL_scancode.h>

#include <array>

namespace crashbash::input {
namespace {

using namespace psx::input;

// Every game reads the two buttons of a side as one, except Medieval Mayhem, whose heroes turn on L2 and R2 alone.
constexpr std::uint16_t kRightSide = kButtonR1 | kButtonR2;
constexpr std::uint16_t kLeftSide = kButtonL1 | kButtonL2;

// A prompt shows the first action of its button that has a key; the prompts stand in menus, so Confirm and Back come
// before the actions of play. Most menus do not answer Start, so Enter is Confirm and P pauses.
constexpr std::array kLayout{
    KeyBinding{"confirm", "Confirm", kButtonCross, {SDL_SCANCODE_RETURN, SDL_SCANCODE_KP_ENTER}, {}},
    KeyBinding{"back", "Back", kButtonTriangle, {SDL_SCANCODE_BACKSPACE}, {}},
    KeyBinding{"attack", "Kick, Shoot, Charge", kButtonSquare, {SDL_SCANCODE_J, SDL_SCANCODE_X}, {kPadWest}},
    KeyBinding{
        "jump", "Jump, Force Field", kButtonCross, {SDL_SCANCODE_SPACE, SDL_SCANCODE_K, SDL_SCANCODE_Z}, {kPadSouth}},
    KeyBinding{"grab", "Pick Up, Throw, Drop Mine", kButtonCircle, {SDL_SCANCODE_L, SDL_SCANCODE_C}, {kPadEast}},
    KeyBinding{"faster",
               "Go Faster, Turn Right",
               kRightSide,
               {SDL_SCANCODE_LSHIFT, SDL_SCANCODE_E},
               {kPadRightTrigger, kPadRightShoulder}},
    KeyBinding{"turn_left", "Turn Left", kLeftSide, {SDL_SCANCODE_Q}, {kPadLeftTrigger, kPadLeftShoulder}},
    KeyBinding{"taunt", "Taunt", kButtonTriangle, {SDL_SCANCODE_I}, {kPadNorth}},
    KeyBinding{"pause", "Pause", kButtonStart, {SDL_SCANCODE_P}, {kPadStart}},
};

// Two thumbs and three actions: attack and jump large, the third above them, the held speed on the inner side.
constexpr std::array kTouch{
    TouchButton{"attack", "attack", kButtonSquare, TouchCorner::BottomRight, 2.65F, 1.0F, 1.45F},
    TouchButton{"jump", "jump", kButtonCross, TouchCorner::BottomRight, 1.0F, 1.1F, 1.5F},
    TouchButton{"grab", "use", kButtonCircle, TouchCorner::BottomRight, 1.0F, 2.7F, 1.2F},
    TouchButton{"faster", "turbo", kRightSide, TouchCorner::BottomRight, 2.5F, 2.5F, 1.1F},
    TouchButton{"turn_left", "rewind", kLeftSide, TouchCorner::BottomRight, 3.85F, 2.1F, 0.95F},
    TouchButton{"pause", "pause", kButtonStart, TouchCorner::TopRight, 0.4F, 0.4F, 0.8F},
    TouchButton{"back", "back", kButtonTriangle, TouchCorner::TopRight, 1.6F, 0.4F, 0.8F},
};

} // namespace

KeyLayout keyLayout() {
  return kLayout;
}

TouchLayout touchLayout() {
  return {.buttons = kTouch};
}

} // namespace crashbash::input
