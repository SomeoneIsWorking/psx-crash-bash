#include "save/adventure_autosave.h"

#include "core.h"
#include "execution/guest_execution.h"
#include "game.h"
#include "runtime/session.h"
#include "save/override_call.h"
#include "save/save_times.h"
#include "title/guest.h"

#include <lucent/log.h>

#include <algorithm>
#include <array>
#include <string_view>

namespace crashbash::save {
namespace {

// The card file's own name; the copies carry it.
constexpr const char *kFileName = "BASCUS-94570";

constexpr std::uint32_t kUp = 0x10u;
constexpr std::uint32_t kDown = 0x40u;
constexpr std::uint32_t kCross = 0x4000u;
constexpr std::uint32_t kMoveSound = 0x190u;
constexpr std::uint32_t kChooseSound = 0x192u;
constexpr std::uint32_t kHintFrames = 0x5Au;

// A slot's bytes: four characters, four computer players, then the game's state, whose fields these offsets name.
constexpr std::uint32_t kSlotState = 8u;
constexpr std::uint32_t kOptionsBytes = 0x10u;
constexpr std::uint32_t kStateWarpRoom = kSlotState + 0x62u;
constexpr std::uint32_t kStateCreditsDone = kSlotState + 0x75u;
constexpr std::uint32_t kStateOptions = kSlotState + 0xD0u;
constexpr std::uint32_t kStateStage = kSlotState + 0xE0u;
constexpr std::uint32_t kStateWon = kSlotState + 0xE4u;

// SELECT GAME TYPE's panel: its own nine places' records end the list; CONTINUE's sub comes after their eight, so the
// guest's indices stand.
constexpr std::uint32_t kPlaces = 8u;
constexpr std::uint32_t kPanelPlace = 0u;
constexpr std::uint32_t kFirstRow = 1u;
constexpr std::uint32_t kRows = 4u;
constexpr std::uint32_t kHintSub = 5u;
constexpr std::uint32_t kContinueSub = kPlaces;
constexpr std::uint32_t kPlaceData = 0x14u;
constexpr std::uint32_t kPlaceTop = 0x8u;
constexpr std::int16_t kPanelTop = -0x4C;
constexpr std::int16_t kTopRowY = -0x35;
constexpr std::int16_t kRowStep = 0x1E;
constexpr std::uint32_t kSubText = 0x6Cu;
constexpr std::uint32_t kSubHighlight = 0x7Cu;
constexpr std::uint32_t kHighlighted = 2u;

// The hint lies in MENU's reworded level-lock prompt, after the empty string it now is.
constexpr std::uint32_t kHintText = guest::kTextCheckCardForSave + 1u;
constexpr std::string_view kHint = "go on from the last save";

std::uint32_t menuSub(Core &core, std::uint32_t index) {
  return core.mem_r32(guest::kEnginePool + guest::kEngineSubs) + index * guest::kSubBytes;
}

// The page was placed with CONTINUE; read from the guest, so a loaded state answers too.
bool offersContinue(Core &core) {
  return core.mem_r32(menuSub(core, kContinueSub) + kSubText) == guest::kTextContinue;
}

void playSound(Core &core, std::uint32_t sound) {
  constexpr std::uint32_t kFrame = 0x18u;
  core.r[psx::cpu::kSp] -= kFrame;
  core.mem_w32(core.r[psx::cpu::kSp] + 0x10u, 0x1E00u);
  core.mem_w32(core.r[psx::cpu::kSp] + 0x14u, 0u);
  call(core, guest::kPlaySfx, sound, 0u, 0u, 0x1000u);
  core.r[psx::cpu::kSp] += kFrame;
}

// What UpdateSaveMenu writes into a slot.
std::vector<std::uint8_t> gameRecord(Core &core) {
  std::vector<std::uint8_t> record(guest::kCardSlotBytes);
  for (std::uint32_t player = 0; player < 4u; ++player) {
    record[player] = core.mem_r8(guest::kGameHeroChoice + player);
    record[4u + player] = core.mem_r8(guest::kGameHeroCpu + player);
  }
  for (std::uint32_t at = kSlotState; at < guest::kCardSlotBytes; ++at) {
    record[at] = core.mem_r8(guest::kGameInfo + at - kSlotState);
  }
  for (std::uint32_t at = 0; at < kOptionsBytes; ++at) {
    record[kStateOptions + at] = core.mem_r8(guest::kOptionMusic + at);
  }
  return record;
}

// What a player would miss: everything won, how far the adventure is and the warp room.
std::vector<std::uint8_t> progress(const std::vector<std::uint8_t> &record) {
  std::vector<std::uint8_t> kept(record.begin() + kStateStage, record.end());
  kept.push_back(record[kStateCreditsDone]);
  kept.push_back(record[kStateWarpRoom]);
  return kept;
}

bool anythingWon(const std::vector<std::uint8_t> &record) {
  return std::any_of(record.begin() + kStateWon, record.end(), [](std::uint8_t won) {
    return won != 0u;
  });
}

// An adventure's warp room is up and nothing asks to leave it.
bool inWarpRoom(Core &core) {
  const std::uint16_t mode = core.mem_r16(guest::kGameMode);
  return core.mem_r32(guest::kSceneTransition + guest::kSceneCurrentSlot) == guest::kModeScene &&
         core.mem_r32(guest::kSceneTransition + guest::kSceneTargetSlot) == 0u && mode >= guest::kFirstWarpRoom &&
         mode <= guest::kLastWarpRoom && core.mem_r32(guest::kGameDemo) == 0u &&
         core.mem_r32(guest::kPauseFlags) == 0u && (core.mem_r16(guest::kGameExitFlags) & guest::kExitRequested) == 0u;
}

} // namespace

void AdventureAutosave::frameStart(Core &core) {
  if (!inWarpRoom(core)) {
    return;
  }
  const Record record = gameRecord(core);
  Record now = progress(record);
  if (!anythingWon(record) || now == seen_) {
    return;
  }
  seen_ = std::move(now);
  const std::optional<Record> kept = core.game->cardAutosave.newestBytes();
  if (kept && kept->size() == record.size() && progress(*kept) == seen_) {
    return;
  }
  const bool saved = core.game->cardAutosave.keptBytes(kFileName, record);
  lucent::info(
      "crashbash-saves", "autosave in level 0x{:X} {}", core.mem_r16(guest::kGameMode), saved ? "kept" : "not written");
}

std::optional<AdventureAutosave::Record> AdventureAutosave::newest(Core &core) {
  std::optional<Record> copy = core.game->cardAutosave.newestBytes();
  if (copy && copy->size() != guest::kCardSlotBytes) {
    lucent::error("crashbash-saves", "the newest automatic save has {} bytes; left alone", copy->size());
    copy.reset();
  }
  const std::optional<std::uint32_t> slot = savesReadable(core) ? newestSlot(core) : std::nullopt;
  if (!slot) {
    return copy;
  }
  if (copy) {
    const auto copies = core.game->cardAutosave.keptSaves();
    if (!copies.empty() && copies.front().writtenAt >= slotTime(core, *slot).value_or(0u)) {
      return copy;
    }
  }
  Record record(guest::kCardSlotBytes);
  for (std::uint32_t at = 0; at < guest::kCardSlotBytes; ++at) {
    record[at] = core.mem_r8(guest::kCardSlots + *slot * guest::kCardSlotBytes + at);
  }
  return record;
}

// The page as retail places it, and again with a fifth row on top when there is a save.
void AdventureAutosave::mainMenuInit(Core *host) {
  Core &core = *host;
  runtime::callOriginal(core, runtime::GuestImage::Menu, guest::kMainMenuInit);
  session(core).autosave.loading_.reset();
  if (!newest(core)) {
    return;
  }
  constexpr std::uint32_t kListBytes = (kPlaces + 2u) * guest::kPlaceBytes;
  constexpr std::uint32_t kArguments = 0x18u;
  core.r[psx::cpu::kSp] -= kListBytes + kArguments;
  const std::uint32_t list = core.r[psx::cpu::kSp] + kArguments;
  const auto place = [&](std::uint32_t index) {
    return list + index * guest::kPlaceBytes;
  };
  const auto copyPlace = [&](std::uint32_t to, std::uint32_t from) {
    for (std::uint32_t at = 0; at < guest::kPlaceBytes; at += 4u) {
      core.mem_w32(place(to) + at, core.mem_r32(guest::kMainMenuPlaces + from * guest::kPlaceBytes + at));
    }
  };
  for (std::uint32_t index = 0; index < kPlaces; ++index) {
    copyPlace(index, index);
  }
  copyPlace(kContinueSub, kFirstRow);
  copyPlace(kContinueSub + 1u, kPlaces);
  core.mem_w16(place(kPanelPlace) + kPlaceTop, static_cast<std::uint16_t>(kPanelTop));
  core.mem_w32(place(kContinueSub) + kPlaceData, guest::kTextContinue);
  core.mem_w16(place(kContinueSub) + guest::kPlaceY, static_cast<std::uint16_t>(kTopRowY));
  for (std::uint32_t row = 0; row < kRows; ++row) {
    const int y = kTopRowY + static_cast<int>(row + 1u) * kRowStep;
    core.mem_w16(place(kFirstRow + row) + guest::kPlaceY, static_cast<std::uint16_t>(y));
  }
  call(core, guest::kPlaceEngineSlot, 0u, list);
  core.r[psx::cpu::kSp] += kListBytes + kArguments;

  std::uint32_t at = kHintText;
  for (const char letter : kHint) {
    core.mem_w8(at++, static_cast<std::uint8_t>(letter));
  }
  core.mem_w8(at, 0u);
  core.mem_w32(menuSub(core, kContinueSub) + kSubHighlight, kHighlighted);
}

void AdventureAutosave::chooseContinue(Core &core) {
  loading_ = newest(core);
  if (!loading_) {
    return;
  }
  playSound(core, kChooseSound);
  call(core, guest::kMusicRequest, 0xFFFFFFFFu);
  call(core, guest::kGotoProcess, guest::kLevelLoadProcess, 0x200u);
}

// The guest's own page moves and answers while its rows are selected; CONTINUE's sub holds whether it is.
void AdventureAutosave::mainMenuUpdate(Core *host) {
  Core &core = *host;
  if (!offersContinue(core)) {
    runtime::callOriginal(core, runtime::GuestImage::Menu, guest::kMainMenuUpdate);
    return;
  }
  AdventureAutosave &autosave = session(core).autosave;
  const std::uint32_t pressed = core.mem_r32(guest::kPadPressed);
  const std::uint32_t highlight = menuSub(core, kContinueSub) + kSubHighlight;
  bool selected = core.mem_r32(highlight) == kHighlighted;
  bool ownsPress = selected;
  if (autosave.loading_) {
    core.mem_w32(guest::kJoypadIdleCount, 0u);
  } else if (selected && (pressed & kDown) != 0u) {
    selected = false;
    playSound(core, kMoveSound);
    core.mem_w32(guest::kMainMenuHintTimer, kHintFrames);
  } else if (selected && (pressed & kCross) != 0u) {
    autosave.chooseContinue(core);
  } else if (!selected && (pressed & kUp) != 0u && core.mem_r32(guest::kMainMenuCursor) == 0u) {
    selected = true;
    ownsPress = true;
    playSound(core, kMoveSound);
    core.mem_w32(guest::kMainMenuHintTimer, kHintFrames);
  }
  if (ownsPress) {
    core.mem_w32(guest::kPadPressed, 0u);
  }
  runtime::callOriginal(core, runtime::GuestImage::Menu, guest::kMainMenuUpdate);
  core.mem_w32(guest::kPadPressed, pressed);
  core.mem_w32(highlight, selected ? kHighlighted : 0u);
  if (selected) {
    core.mem_w32(menuSub(core, kFirstRow + core.mem_r32(guest::kMainMenuCursor)) + kSubHighlight, 0u);
    if (core.mem_r32(guest::kMainMenuHintTimer) != 0u) {
      core.mem_w32(menuSub(core, kHintSub) + kSubText, kHintText);
    }
  }
}

// LevelLoadProcess begins: the titles are left, and the record becomes the game's state as LOAD GAME makes a slot's.
void AdventureAutosave::initLevelLoad(Core *host) {
  Core &core = *host;
  AdventureAutosave &autosave = session(core).autosave;
  if (autosave.loading_) {
    const Record &record = *autosave.loading_;
    for (std::uint32_t at = kSlotState; at < guest::kCardSlotBytes; ++at) {
      core.mem_w8(guest::kGameInfo + at - kSlotState, record[at]);
    }
    for (std::uint32_t at = 0; at < kOptionsBytes; ++at) {
      core.mem_w8(guest::kOptionMusic + at, record[kStateOptions + at]);
    }
    lucent::info("crashbash-saves", "CONTINUE loads level 0x{:X}", core.mem_r16(guest::kGameMode));
    autosave.loading_.reset();
  }
  runtime::callOriginal(core, runtime::GuestImage::Boot, guest::kInitLevelLoad);
}

void AdventureAutosave::registerOverrides(Core &core) {
  using runtime::GuestImage;
  using runtime::registerNativeOverride;
  core.game->cardAutosave.setHostOnly(true);
  registerNativeOverride(core, GuestImage::Menu, guest::kMainMenuInit, "CrashBash::MainMenuInit", mainMenuInit);
  registerNativeOverride(core, GuestImage::Menu, guest::kMainMenuUpdate, "CrashBash::MainMenuUpdate", mainMenuUpdate);
  registerNativeOverride(core, GuestImage::Boot, guest::kInitLevelLoad, "CrashBash::InitLevelLoad", initLevelLoad);
}

} // namespace crashbash::save
