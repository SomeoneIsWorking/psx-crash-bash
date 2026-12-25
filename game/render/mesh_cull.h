// mesh_cull.h — the guest's test of a mesh's bounding box against the picture, over the widened picture.
#pragma once

class Core;

namespace crashbash::render {

void registerMeshCullOverride(Core &core);

} // namespace crashbash::render
