#include "save/save_screens.h"

#include "core.h"
#include "execution/guest_execution.h"
#include "frame/measured_guest_call.h"
#include "r3000.h"
#include "save/save_times.h"
#include "title/guest.h"

#include <array>
#include <cstdint>
#include <string>

namespace crashbash::save {
namespace {

constexpr std::uint32_t kSquare = 0x8000u;

// UpdateSaveMenu's states (0x8009F640).
constexpr std::uint32_t kStateList = 0u;
constexpr std::uint32_t kStateSaving = 1u;
constexpr std::uint32_t kStateNaming = 3u;
constexpr std::uint32_t kStateSaved = 5u;
constexpr std::uint32_t kStateDamaged = 8u;

// The save list: two rows of slots, the selected save's trophies and the button prompts (slot 3's engine), in 640x480
// units. Retail's rows are 0x5E apart; the line over the prompts is gone and its height goes to the rows.
constexpr std::uint32_t kRowGain = 0x12u;
constexpr std::uint32_t kLowerRowY = 0x7Cu + kRowGain;
constexpr std::uint32_t kStatsY = 0xDAu + 2u * kRowGain;
constexpr std::uint32_t kStatsEngine = guest::kEnginePool + 3u * guest::kEngineBytes;
constexpr std::uint32_t kPromptPanel = 11u;
constexpr std::uint32_t kFirstPrompt = 13u;

// A guest call from an override: the argument registers and the return address are the override's again afterwards.
template <typename... Args> std::uint32_t call(Core &core, std::uint32_t target, Args... args) {
  const std::array<std::uint32_t, 5> saved{core.r[4], core.r[5], core.r[6], core.r[7], core.r[psx::cpu::kRa]};
  const std::uint32_t value = measuredGuestCall(core, target, core.r[psx::cpu::kRa], 0u, args...);
  for (std::uint32_t index = 0; index < 4u; ++index) {
    core.r[4u + index] = saved[index];
  }
  core.r[psx::cpu::kRa] = saved[4];
  return value;
}

void bootOriginal(Core &core, std::uint32_t address) {
  runtime::callOriginal(core, runtime::GuestImage::Boot, address);
}

// The hub's save page opens on the first empty slot, else on the save made last.
void initSaveMenu(Core *core) {
  bootOriginal(*core, guest::kInitSaveMenu);
  if (!savesReadable(*core)) {
    return;
  }
  std::uint32_t slot = 0;
  while (slot < kSaveSlots && slotUsed(*core, slot)) {
    ++slot;
  }
  core->mem_w32(guest::kCardSlotIndex, slot < kSaveSlots ? slot : newestSlot(*core).value_or(0u));
}

// LOAD GAME opens on the save made last.
void initLoadMenu(Core *core) {
  bootOriginal(*core, guest::kInitCardPromptMenu);
  if (savesReadable(*core)) {
    core->mem_w32(guest::kCardSlotIndex, newestSlot(*core).value_or(0u));
  }
}

void updateSaveMenu(Core *core) {
  const std::uint32_t state = core->mem_r32(guest::kSaveMenuState);
  if (state == kStateSaved) {
    // What a Cross press does here in retail; the words stay while the screen fades.
    call(*core, guest::kGotoProcess, guest::kModeScene, 0x200u);
    core->mem_w16(guest::kGameExitFlags, static_cast<std::uint16_t>(core->mem_r16(guest::kGameExitFlags) | 0x200u));
  } else if (state == kStateDamaged && (core->mem_r32(guest::kPadPressed) & kSquare) != 0u) {
    // Four empty slots over the damaged file, which stays as it is until the player saves.
    call(*core, guest::kCardClearSlots);
    core->mem_w32(guest::kCardStatus, guest::kCardPresent | guest::kCardHasSaves);
    core->mem_w32(guest::kSaveMenuState, kStateList);
  }
  bootOriginal(*core, guest::kUpdateSaveMenu);
  if (state == kStateNaming && core->mem_r32(guest::kSaveMenuState) == kStateSaving) {
    // The slot is filled and card_save requested; the file is written by a later card_poll.
    stampSlot(*core, core->mem_r32(guest::kCardSlotIndex));
  }
}

void updateLoadMenu(Core *core) {
  const bool damaged = (core->mem_r32(guest::kCardStatus) & guest::kCardDamaged) != 0u;
  core->mem_w32(guest::kNoSavedGamesTable, damaged ? guest::kTextSavesDamaged : guest::kTextNoSavedGames);
  bootOriginal(*core, guest::kUpdateCardPrompt);
}

// DrawSysText(x, y, text, top colour, bottom colour, flash) with the text and the last two arguments on the guest
// stack.
void drawText(
    Core &core, std::uint32_t x, std::uint32_t y, const std::string &text, std::uint32_t c0, std::uint32_t c1) {
  constexpr std::uint32_t kFrame = 0x40u;
  constexpr std::uint32_t kText = 0x18u;
  core.r[psx::cpu::kSp] -= kFrame;
  const std::uint32_t frame = core.r[psx::cpu::kSp];
  std::uint32_t at = frame + kText;
  for (const char letter : text) {
    core.mem_w8(at++, static_cast<std::uint8_t>(letter));
  }
  core.mem_w8(at, 0u);
  core.mem_w32(frame + 0x10u, c1);
  core.mem_w32(frame + 0x14u, 0u);
  call(core, guest::kDrawSysText, x, y, frame + kText, c0);
  core.r[psx::cpu::kSp] += kFrame;
}

std::uint32_t slotEngine(std::uint32_t slot) {
  return guest::kEnginePool + (4u + slot) * guest::kEngineBytes;
}

// ShowCardSlots places the slots' panels two by two; the lower row follows the taller upper one.
void showCardSlots(Core *core) {
  bootOriginal(*core, guest::kShowCardSlots);
  for (std::uint32_t slot = 2; slot < kSaveSlots; ++slot) {
    core->mem_w32(slotEngine(slot) + guest::kEngineY, kLowerRowY);
  }
}

void showCardSlotStats(Core *core) {
  bootOriginal(*core, guest::kShowCardSlotStats);
  core->mem_w32(kStatsEngine + guest::kEngineY, kStatsY);
}

// UpdateCardSlots draws the four slots; each save's date goes under its heroes in the button prompts' lettering.
void updateCardSlots(Core *core) {
  constexpr std::uint32_t kDateX = 0x0Cu;
  constexpr std::uint32_t kDateY = 0x55u;
  bootOriginal(*core, guest::kUpdateCardSlots);
  const std::uint32_t prompt = core->mem_r32(kStatsEngine + guest::kEngineSubs) + kFirstPrompt * guest::kSubBytes;
  for (std::uint32_t slot = 0; slot < kSaveSlots; ++slot) {
    const std::string date = slotUsed(*core, slot) ? slotDate(*core, slot) : std::string();
    if (date.empty()) {
      continue;
    }
    core->mem_w32(guest::kFontPage, core->mem_r32(prompt + guest::kSubTextFont));
    drawText(*core,
             core->mem_r32(slotEngine(slot) + guest::kEngineX) + kDateX,
             core->mem_r32(slotEngine(slot) + guest::kEngineY) + kDateY,
             date,
             core->mem_r32(prompt + guest::kSubTextColours),
             core->mem_r32(prompt + guest::kSubTextColours + 4u));
  }
}

void updateCupMenu(Core *core) {
  if (savesReadable(*core)) {
    call(*core, guest::kCountSavedWins, 1u);
  }
  bootOriginal(*core, guest::kUpdateCupMenu);
}

void updateLevelSelect(Core *core) {
  if (savesReadable(*core)) {
    call(*core, guest::kUnlockCardLevels, 1u);
  }
  runtime::callOriginal(*core, runtime::GuestImage::Menu, guest::kSelectBattleTypeUpdate);
}

void movePlace(Core &core, std::uint32_t record, std::uint32_t field, int by) {
  core.mem_w16(record + field, static_cast<std::uint16_t>(core.mem_r16(record + field) + by));
}

} // namespace

void layOutSaveScreens(Core &core) {
  constexpr int kGain = static_cast<int>(kRowGain);
  constexpr int kPromptsUp = -0x26;
  movePlace(core, guest::kCardSlotPanel, guest::kPlaceBottom, kGain);
  movePlace(core, guest::kSaveScreenPanel, guest::kPlaceBottom, kGain);
  const auto place = [](std::uint32_t index) {
    return guest::kCardSlotsPanel + index * guest::kPlaceBytes;
  };
  movePlace(core, place(kPromptPanel), guest::kPlaceBottom, -2 * kGain);
  movePlace(core, place(kFirstPrompt), guest::kPlaceY, kPromptsUp);
  movePlace(core, place(kFirstPrompt + 1u), guest::kPlaceY, kPromptsUp);
}

void registerSaveScreenOverrides(Core &core) {
  using runtime::GuestImage;
  using runtime::registerNativeOverride;
  registerNativeOverride(core, GuestImage::Boot, guest::kInitSaveMenu, "CrashBash::InitSaveMenu", initSaveMenu);
  registerNativeOverride(core, GuestImage::Boot, guest::kInitCardPromptMenu, "CrashBash::InitLoadMenu", initLoadMenu);
  registerNativeOverride(core, GuestImage::Boot, guest::kUpdateSaveMenu, "CrashBash::UpdateSaveMenu", updateSaveMenu);
  registerNativeOverride(core, GuestImage::Boot, guest::kUpdateCardPrompt, "CrashBash::UpdateLoadMenu", updateLoadMenu);
  registerNativeOverride(
      core, GuestImage::Boot, guest::kUpdateCardSlots, "CrashBash::UpdateCardSlots", updateCardSlots);
  registerNativeOverride(core, GuestImage::Boot, guest::kShowCardSlots, "CrashBash::ShowCardSlots", showCardSlots);
  registerNativeOverride(
      core, GuestImage::Boot, guest::kShowCardSlotStats, "CrashBash::ShowCardSlotStats", showCardSlotStats);
  registerNativeOverride(core, GuestImage::Boot, guest::kUpdateCupMenu, "CrashBash::UpdateCupMenu", updateCupMenu);
  registerNativeOverride(
      core, GuestImage::Menu, guest::kSelectBattleTypeUpdate, "CrashBash::UpdateLevelSelect", updateLevelSelect);
}

} // namespace crashbash::save
