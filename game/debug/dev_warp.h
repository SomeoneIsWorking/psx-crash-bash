#pragma once

#include <cstdint>
#include <string>
#include <vector>

class Core;

namespace psx::game {
struct WarpPlace;
}

namespace crashbash::debug {

// The debug menu's warp to any level of the game's level table: arenas, boss fights, warp rooms, menus. Arming only
// records a request; the frame driver applies it at a frame boundary by leaving the level being played the way the
// game does (its exit flags with the next level named), so the game's own load runs.
class DevWarp {
public:
  // Who plays the first character; the others are the computer's.
  enum class Player : std::uint8_t { One, Computer };

  // Every level the table names, each by one player or as the computer's demonstration.
  static std::vector<psx::game::WarpPlace> places(Core &core);
  std::string arm(std::uint32_t level, Player player);

  void applyArmed(Core &core, std::uint32_t frame);

private:
  struct Request {
    bool armed = false;
    std::uint32_t level = 0;
    Player player = Player::One;
  };
  Request request_{};
};

} // namespace crashbash::debug
