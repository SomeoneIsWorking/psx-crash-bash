#pragma once

#include "core.h"
#include "frame/measured_guest_call.h"
#include "r3000.h"
#include "title/guest.h"

#include <array>
#include <cstdint>

namespace crashbash::save {

// A guest call from an override: the argument registers and the return address are the override's again afterwards.
template <typename... Args> std::uint32_t call(Core &core, std::uint32_t target, Args... args) {
  const std::array<std::uint32_t, 5> saved{core.r[4], core.r[5], core.r[6], core.r[7], core.r[psx::cpu::kRa]};
  const std::uint32_t value = measuredGuestCall(core, target, core.r[psx::cpu::kRa], 0u, args...);
  for (std::uint32_t index = 0; index < 4u; ++index) {
    core.r[4u + index] = saved[index];
  }
  core.r[psx::cpu::kRa] = saved[4];
  return value;
}

} // namespace crashbash::save
