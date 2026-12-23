#include "save/save_times.h"

#include "core.h"
#include "title/guest.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <ctime>

namespace crashbash::save {
namespace {

// The table: this word, then a {Unix seconds, sum of the slot's words} pair a slot.
constexpr std::uint32_t kMagic = 0x45544243u; // "CBTE"
constexpr std::uint32_t kTimes = guest::kCardSaveRest + 4u;
constexpr std::uint32_t kPairBytes = 8u;

std::uint32_t slotSum(Core &core, std::uint32_t slot) {
  const std::uint32_t first = guest::kCardSlots + slot * guest::kCardSlotBytes;
  std::uint32_t sum = 0;
  for (std::uint32_t offset = 0; offset < guest::kCardSlotBytes; offset += 4u) {
    sum += core.mem_r32(first + offset);
  }
  return sum;
}

} // namespace

bool savesReadable(Core &core) {
  const std::uint32_t wanted = guest::kCardPresent | guest::kCardHasSaves;
  return (core.mem_r32(guest::kCardStatus) & (wanted | guest::kCardChecking)) == wanted;
}

bool slotUsed(Core &core, std::uint32_t slot) {
  return core.mem_r32(guest::kCardSlots + slot * guest::kCardSlotBytes) != 0u;
}

std::optional<std::uint32_t> slotTime(Core &core, std::uint32_t slot) {
  const std::uint32_t pair = kTimes + slot * kPairBytes;
  if (core.mem_r32(guest::kCardSaveRest) != kMagic || core.mem_r32(pair) == 0u ||
      core.mem_r32(pair + 4u) != slotSum(core, slot)) {
    return std::nullopt;
  }
  return core.mem_r32(pair);
}

void stampSlot(Core &core, std::uint32_t slot) {
  if (core.mem_r32(guest::kCardSaveRest) != kMagic) {
    core.mem_w32(guest::kCardSaveRest, kMagic);
    for (std::uint32_t word = 0; word < kSaveSlots * kPairBytes; word += 4u) {
      core.mem_w32(kTimes + word, 0u);
    }
  }
  const auto seconds =
      std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch());
  core.mem_w32(kTimes + slot * kPairBytes, static_cast<std::uint32_t>(seconds.count()));
  core.mem_w32(kTimes + slot * kPairBytes + 4u, slotSum(core, slot));
}

std::string slotDate(Core &core, std::uint32_t slot) {
  const std::optional<std::uint32_t> time = slotTime(core, slot);
  if (!time) {
    return {};
  }
  const auto seconds = static_cast<std::time_t>(*time);
  const std::tm *const local = std::localtime(&seconds);
  std::array<char, 32> text{};
  if (local == nullptr || std::strftime(text.data(), text.size(), "%d %b %Y %H:%M", local) == 0u) {
    return {};
  }
  std::string date = text.data();
  std::ranges::transform(date, date.begin(), [](unsigned char letter) {
    return static_cast<char>(std::toupper(letter));
  });
  return date;
}

std::optional<std::uint32_t> newestSlot(Core &core) {
  std::optional<std::uint32_t> newest;
  std::uint32_t newestTime = 0;
  for (std::uint32_t slot = 0; slot < kSaveSlots; ++slot) {
    if (!slotUsed(core, slot)) {
      continue;
    }
    const std::uint32_t time = slotTime(core, slot).value_or(0u);
    if (!newest || time > newestTime) {
      newest = slot;
      newestTime = time;
    }
  }
  return newest;
}

} // namespace crashbash::save
