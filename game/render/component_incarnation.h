// game/render/component_incarnation.h — which life of a render component a sample holds.
//
// The guest pools and rebuilds render components in place: a page flip re-initialises a UI layer's
// components, an effect respawns into a freed slot. Each copy of the render template 0x8005A830 into a
// component starts a new incarnation; the copiers are overridden here and count it, so a component's key
// changes exactly when the guest re-initialises it. A component inside an object's extension also ends its life when
// the extension is freed: its memory is then laid out as another object's, and nothing may be written there for it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

class Core;

namespace crashbash::render {

class ComponentIncarnations {
public:
  // The guest copied the render template into `component`.
  void begin(std::uint32_t component);
  // The guest freed the `bytes` at `first`: no component that began there lives on.
  void end(std::uint32_t first, std::uint32_t bytes);
  // How many times the guest has re-initialised or freed `component`.
  [[nodiscard]] std::uint32_t generation(std::uint32_t component) const;

private:
  // One per word of main RAM.
  static constexpr std::size_t kWords = 0x200000u / 4u;
  std::vector<std::uint32_t> generations_ = std::vector<std::uint32_t>(kWords);
};

// Overrides every copier of the render template so each re-initialisation begins an incarnation.
void registerComponentIncarnationOwners(Core &core);

} // namespace crashbash::render
