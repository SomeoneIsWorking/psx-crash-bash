#include "render/mesh_cull.h"

#include "core.h"
#include "execution/guest_execution.h"
#include "game.h"
#include "gte_registers.h"
#include "title/guest.h"

#include <cstdint>

namespace crashbash::render {
namespace {

constexpr std::uint32_t kPixel = 1u << 16;

// The guest drops a mesh whose box lies outside the columns 0 to clipX1. Projected `margin` columns further right
// against a clip two margins wider, the same test covers the margins beside the 4:3 picture.
void boxVisible(Core *core) {
  const auto margin = static_cast<std::uint32_t>(core->game->guestDisplay.plan().presentationHorizontalMargin);
  const std::uint32_t offset = core->gte().readControl(psx::gte::kOfx);
  const std::uint16_t clip = core->mem_r16(guest::kRenderStateClipRight);
  core->gte().writeControl(psx::gte::kOfx, offset + margin * kPixel);
  core->mem_w16(guest::kRenderStateClipRight, static_cast<std::uint16_t>(clip + 2u * margin));
  runtime::callOriginal(*core, runtime::GuestImage::Resident, guest::kBoxVisible);
  core->mem_w16(guest::kRenderStateClipRight, clip);
  core->gte().writeControl(psx::gte::kOfx, offset);
}

} // namespace

void registerMeshCullOverride(Core &core) {
  runtime::registerNativeOverride(
      core, runtime::GuestImage::Resident, guest::kBoxVisible, "CrashBash::BoxVisible", boxVisible);
}

} // namespace crashbash::render
