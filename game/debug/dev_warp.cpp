#include "debug/dev_warp.h"

#include "core.h"
#include "runtime/session.h"
#include "title/guest.h"
#include "title_debug_menu.h"

#include <lucent/log.h>

#include <array>

namespace crashbash::debug {
namespace {

// InitGameState's characters, and no teammates.
constexpr std::array<std::uint8_t, 4> kCharacters{1, 3, 5, 7};
constexpr std::uint8_t kNoTeammate = 0xFFu;
// GameState.levelFlags as InitGameState leaves it: an adventure level played for its trophy.
constexpr std::uint16_t kTrophyLevel = 0x14u;
// Its bits that belong to the level still running (a boss, nobody can win, no replay); the game clears them itself
// when the next level loads.
constexpr std::uint16_t kRunningLevel = 0x0B00u;

std::string levelName(Core &core, std::uint32_t level) {
  std::string name;
  std::uint32_t at = core.mem_r32(guest::kLevelNames + level * 4u);
  for (char letter = 0; name.size() < 32u && (letter = static_cast<char>(core.mem_r8(at))) != 0; ++at) {
    name += letter;
  }
  return name.empty() ? lucent::format("level {}", level) : name;
}

// A level is being played or a menu of the titles is up, and nothing has asked to leave it.
bool atRest(Core &core) {
  return core.mem_r32(guest::kSceneTransition + guest::kSceneCurrentSlot) == guest::kModeScene &&
         core.mem_r32(guest::kSceneTransition + guest::kSceneTargetSlot) == 0u &&
         (core.mem_r16(guest::kGameExitFlags) & guest::kExitRequested) == 0u;
}

} // namespace

std::vector<psx::game::WarpPlace> DevWarp::places(Core &core) {
  std::vector<psx::game::WarpPlace> levels;
  for (std::uint32_t level = 0; level < guest::kArenaCount; ++level) {
    const auto by = [level](const char *name, Player player) {
      return psx::game::WarpPlace{.name = name, .places = {}, .arrive = [level, player](Core &at) {
                                    return session(at).devWarp.arm(level, player);
                                  }};
    };
    levels.push_back({.name = levelName(core, level),
                      .places = {by("one player", Player::One), by("computer", Player::Computer)},
                      .arrive = {}});
  }
  return levels;
}

std::string DevWarp::arm(std::uint32_t level, Player player) {
  request_ = {.armed = true, .level = level, .player = player};
  return lucent::format("armed: level {} loads as soon as the current one can be left", level);
}

void DevWarp::applyArmed(Core &core, std::uint32_t frame) {
  if (!request_.armed || !atRest(core)) {
    return;
  }
  const bool computer = request_.player == Player::Computer;
  for (std::uint32_t player = 0; player < kCharacters.size(); ++player) {
    core.mem_w8(guest::kGameHeroChoice + player, kCharacters[player]);
    core.mem_w8(guest::kGameTeammateChoice + player, kNoTeammate);
    core.mem_w8(guest::kGameHeroCpu + player, computer || player != 0u ? 1u : 0u);
  }
  core.mem_w8(guest::kGamePlayers, 1u);
  core.mem_w32(guest::kGameTeams, 0u);
  core.mem_w32(guest::kGameDemo, computer ? 1u : 0u);
  core.mem_w8(guest::kGameCredits, 0u);
  const std::uint16_t running = core.mem_r16(guest::kGameLevelFlags) & kRunningLevel;
  core.mem_w16(guest::kGameLevelFlags, static_cast<std::uint16_t>(running | kTrophyLevel));
  core.mem_w16(guest::kGameExitDelay, 0u);
  core.mem_w32(guest::kNextGameMode, request_.level);
  core.mem_w16(guest::kGameExitFlags, guest::kExitRequested | guest::kExitToNextMode);
  lucent::info("crashbash-warp", "level {} requested at f{}", request_.level, frame);
  request_ = {};
}

} // namespace crashbash::debug
