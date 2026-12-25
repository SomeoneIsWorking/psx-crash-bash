#include "boot/nested_module_image.h"

#include "execution/dat22510_image_identity.h"
#include "execution/dat28019_image_identity.h"
#include "execution/dat28041_image_identity.h"
#include "execution/dat28082_image_identity.h"
#include "execution/dat28096_image_identity.h"
#include "execution/dat28118_image_identity.h"
#include "execution/dat28136_image_identity.h"
#include "execution/dat28194_image_identity.h"
#include "execution/dat28241_image_identity.h"
#include "execution/dat28272_image_identity.h"
#include "execution/dat28310_image_identity.h"
#include "execution/dat28359_image_identity.h"
#include "execution/dat28382_image_identity.h"
#include "execution/guest_execution.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace crashbash {
namespace {

// The overlay whose CMake-derived identity header is namespace `module`.
#define CRASHBASH_NESTED_SPEC(image, module)                                                                           \
  AuthenticatedModuleSpec {                                                                                            \
    runtime::GuestImage::image, "crashbash-usa-" #module, module##_image::kDiscLba, module##_image::kLoadAddress,      \
        module##_image::kSectorCount, module##_image::kPayloadBytes, module##_image::kSha256,                          \
        module##_image::kEntryPointerOffset, module##_image::kEntry                                                    \
  }
// Every overlay the game's ModeOverlayFiles names but MENU: one left out ends the game when its level is chosen.
constexpr std::array kNestedSpecs{
    CRASHBASH_NESTED_SPEC(Dat28136, dat28136),
    CRASHBASH_NESTED_SPEC(Dat28272, dat28272),
    CRASHBASH_NESTED_SPEC(Dat28241, dat28241),
    CRASHBASH_NESTED_SPEC(Dat28382, dat28382),
    CRASHBASH_NESTED_SPEC(Dat22510, dat22510),
    CRASHBASH_NESTED_SPEC(Dat28118, dat28118),
    CRASHBASH_NESTED_SPEC(Dat28359, dat28359),
    CRASHBASH_NESTED_SPEC(Dat28310, dat28310),
    CRASHBASH_NESTED_SPEC(Dat28194, dat28194),
    CRASHBASH_NESTED_SPEC(Dat28096, dat28096),
    CRASHBASH_NESTED_SPEC(Dat28041, dat28041),
    CRASHBASH_NESTED_SPEC(Dat28019, dat28019),
    CRASHBASH_NESTED_SPEC(Dat28082, dat28082),
};
#undef CRASHBASH_NESTED_SPEC

static_assert(std::ranges::all_of(kNestedSpecs, validModuleSpec));

// One nested slot address: a manifest edit that moves a load address must not publish two owners of one range.
constexpr std::uint32_t kNestedLoadAddress = 0x800B32B4u;
static_assert(std::ranges::all_of(kNestedSpecs, [](const AuthenticatedModuleSpec &spec) {
  return spec.loadAddress == kNestedLoadAddress;
}));

// Distinct disc LBAs keep a read matching exactly one specification.
constexpr bool distinctDiscLbas() {
  for (std::size_t a = 0; a < kNestedSpecs.size(); ++a) {
    for (std::size_t b = a + 1; b < kNestedSpecs.size(); ++b) {
      if (kNestedSpecs[a].discLba == kNestedSpecs[b].discLba) {
        return false;
      }
    }
  }
  return true;
}
static_assert(distinctDiscLbas());

} // namespace

std::span<const AuthenticatedModuleSpec> NestedModuleImage::specs() {
  return std::span<const AuthenticatedModuleSpec>(kNestedSpecs.data(), kNestedSpecs.size());
}

std::size_t NestedModuleImage::specCount() {
  return kNestedSpecs.size();
}

bool NestedModuleImage::isNestedModuleRead(std::uint32_t lba, std::uint32_t destination, std::uint32_t sectorCount) {
  for (const AuthenticatedModuleSpec &spec : kNestedSpecs) {
    if (isModuleImageRead(spec, lba, destination, sectorCount)) {
      return true;
    }
  }
  return false;
}

ModuleImageReadResult
NestedModuleImage::offer(Core &core, std::uint32_t lba, std::uint32_t destination, std::uint32_t sectorCount) {
  // Every specification sees the read so a matched-but-wrong read fails and an asset read matching none does not.
  bool anyMatched = false;
  ModuleImageReadResult published = ModuleImageReadResult::Unrelated;
  for (const AuthenticatedModuleSpec &spec : kNestedSpecs) {
    const ModuleImageReadResult result = completeModuleImageRead(core, spec, lba, destination, sectorCount);
    if (result != ModuleImageReadResult::Unrelated) {
      anyMatched = true;
    }
    if (result == ModuleImageReadResult::Rejected) {
      return result;
    }
    if (result == ModuleImageReadResult::Published) {
      published = result;
    }
  }
  return anyMatched ? published : ModuleImageReadResult::Unrelated;
}

} // namespace crashbash
