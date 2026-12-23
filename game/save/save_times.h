#pragma once

#include <cstdint>
#include <optional>
#include <string>

class Core;

namespace crashbash::save {

inline constexpr std::uint32_t kSaveSlots = 4u;

// Whether the game holds a save file it read and accepted.
bool savesReadable(Core &core);

bool slotUsed(Core &core, std::uint32_t slot);

// When each of the four slots was saved. The times lie in the save file's block after everything the game sums or
// reads, so a file without them loads and a file with them loads in the original game. A time counts only while its
// slot still holds the save it was written with.
std::optional<std::uint32_t> slotTime(Core &core, std::uint32_t slot);
void stampSlot(Core &core, std::uint32_t slot);

// "23 DEC 2026 19:16" in the player's time; empty for a save without a time.
std::string slotDate(Core &core, std::uint32_t slot);

// The used slot saved last; one without a time counts as older than every other. None when no slot is used.
std::optional<std::uint32_t> newestSlot(Core &core);

} // namespace crashbash::save
