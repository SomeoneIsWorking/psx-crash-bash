#include "render/world_depth.h"

#include "core.h"
#include "depth_test.h"
#include "title/guest.h"

namespace crashbash::render {
namespace {

// FUN_800193A8 sorts a triangle into slot (SZ / 4 + bias) / 2.
constexpr float kBiasViewUnits = 4.0f;
constexpr float kSlotViewUnits = 8.0f;

// Whether the current draw slice links into one of the two tables a frame walks. The hub portal sorts its models in a
// table of its own at its own scale and links that whole table into one slot, so its depths compare with nothing else.
bool linksIntoFrameTable(Core &core) {
  const std::uint32_t base = core.mem_r32(guest::kDrawOtBase);
  constexpr std::uint32_t kBytes = guest::kOrderingTableBuckets * 4u;
  return base - guest::kOrderingTableA < kBytes || base - guest::kOrderingTableB < kBytes;
}

} // namespace

psx::cpu::DepthUnit modelDepth(Core &core, std::uint32_t component) {
  const bool world = core.mem_r32(guest::kRenderStateContext) == guest::kMainCamera && linksIntoFrameTable(core) &&
                     (core.mem_r32(component) & guest::kComponentScreenSpace) == 0u;
  const auto bias = static_cast<std::int16_t>(core.mem_r16(guest::kRenderStateDepthBias));
  return {core.gte(), world ? 1.0f : 0.0f, world ? -kBiasViewUnits * bias : 0.0f};
}

void installWorldDepth(Core &core) {
  core.depthTest.mark(guest::kDrawVertices, psx::present::DepthOrder::Polygon, kSlotViewUnits);
}

} // namespace crashbash::render
