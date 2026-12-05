// hud_anchor.h — BOOT DrawLevelHud's elements moved to the widened picture's edges: each run of its draws (the clock,
// the countdown, each big score, each player's portrait with its score digits, the HUD engines) anchors as one element.
#pragma once

#include "hud_anchor_packets.h"

#include <array>
#include <cstddef>
#include <cstdint>

class Core;

namespace crashbash::render {

class HudAnchor final {
public:
  // DrawLevelHud is drawing: the pool cursor where it began.
  void open(std::uint32_t cursor);
  // An element begins at `cursor` (an eng_render or eng_render_subs DrawLevelHud calls).
  void split(std::uint32_t cursor);
  // The open element ends at `cursor`; what the pool hands out until the next split belongs to none (the DRAWENV
  // gfx_set_viewport takes before its DR_ENV is no packet).
  void end(std::uint32_t cursor);
  // DrawLevelHud returned with the pool at `cursor`: each element anchored in the walk from `walkRoot`.
  void close(Core &core, std::uint32_t walkRoot, std::uint32_t cursor);
  [[nodiscard]] bool drawing() const {
    return drawing_;
  }

private:
  // The clock, the countdown, two big scores, four players and the HUD engines, with room to spare.
  static constexpr std::size_t kMaxElements = 16;
  std::array<psx::present::HudElementPackets, kMaxElements> elements_{};
  std::size_t count_ = 0;
  bool open_ = false;
  bool drawing_ = false;
};

void registerHudAnchorOverrides(Core &core);

} // namespace crashbash::render
