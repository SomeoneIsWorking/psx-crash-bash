#include "render/hud_anchor.h"

#include "core.h"
#include "execution/guest_execution.h"
#include "game.h"
#include "hud_anchor_packets.h"
#include "r3000.h"
#include "runtime/session.h"
#include "title/guest.h"

#include <cstdlib>
#include <lucent/log.h>

namespace crashbash::render {
namespace {

std::uint32_t poolCursor(Core &core) {
  return core.mem_r32(core.mem_r32(guest::kOrderingTablePointer) + guest::kOrderingTablePoolCursor);
}

bool calledFromHud(const Core &core) {
  const std::uint32_t caller = core.r[psx::cpu::kRa];
  return caller >= guest::kDrawLevelHud && caller < guest::kDrawLevelHudEnd;
}

void drawLevelHud(Core *core) {
  HudAnchor &anchor = session(*core).hudAnchor;
  anchor.open(poolCursor(*core));
  runtime::callOriginal(*core, runtime::GuestImage::Boot, guest::kDrawLevelHud);
  anchor.close(*core, core->mem_r32(guest::kOrderingTablePointer) + guest::kOrderingTableWalkHead, poolCursor(*core));
}

template <std::uint32_t Address> void engineRender(Core *core) {
  HudAnchor &anchor = session(*core).hudAnchor;
  if (anchor.drawing() && calledFromHud(*core)) {
    anchor.split(poolCursor(*core));
  }
  runtime::callOriginal(*core, runtime::GuestImage::Resident, Address);
}

} // namespace

void HudAnchor::open(std::uint32_t cursor) {
  starts_[0] = cursor;
  count_ = 1;
  drawing_ = true;
}

void HudAnchor::split(std::uint32_t cursor) {
  if (count_ == kMaxElements) {
    lucent::error("crashbash-hud", "DrawLevelHud drew more than {} elements", kMaxElements);
    std::abort();
  }
  starts_[count_++] = cursor;
}

void HudAnchor::close(Core &core, std::uint32_t walkRoot, std::uint32_t cursor) {
  drawing_ = false;
  const int centre = core.game->guestDisplay.plan().nativeExtent.width / 2;
  for (std::size_t element = 0; element < count_; ++element) {
    const std::uint32_t end = element + 1 < count_ ? starts_[element + 1] : cursor;
    psx::present::anchorHudElement(core, walkRoot, {.first = starts_[element], .end = end}, centre);
  }
}

void registerHudAnchorOverrides(Core &core) {
  runtime::registerNativeOverride(
      core, runtime::GuestImage::Boot, guest::kDrawLevelHud, "CrashBash::DrawLevelHud", drawLevelHud);
  runtime::registerNativeOverride(core,
                                  runtime::GuestImage::Resident,
                                  guest::kEngineRender,
                                  "CrashBash::EngineRender",
                                  engineRender<guest::kEngineRender>);
  runtime::registerNativeOverride(core,
                                  runtime::GuestImage::Resident,
                                  guest::kEngineRenderSubs,
                                  "CrashBash::EngineRenderSubs",
                                  engineRender<guest::kEngineRenderSubs>);
}

} // namespace crashbash::render
