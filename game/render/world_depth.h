// world_depth.h — the view depth of the models of the 3D scene, and which draws psxport tests by it.
#pragma once

#include "gte.h"

#include <cstdint>

class Core;

namespace crashbash::render {

// The depth of what the model draw FUN_80019A60 of `component` projects: known for a model of the game world, unknown
// (0) for the score, the menus and what the guest places on the screen itself.
psx::cpu::DepthUnit modelDepth(Core &core, std::uint32_t component);

void installWorldDepth(Core &core);

} // namespace crashbash::render
