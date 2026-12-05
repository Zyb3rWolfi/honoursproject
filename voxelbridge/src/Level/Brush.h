//
// Created by anton on 04/12/2026.
//

#ifndef VOXELBRIDGE_BRUSH_H
#define VOXELBRIDGE_BRUSH_H
#include <cstdint>

#include "../Voxel/VoxelConfig.h"
#include "glm/glm.hpp"

struct Brush {
    std::uint32_t id = 0;
    glm::ivec3 min{0}, max{0};
    ShapeState shape {};
    VoxelId material = 1;
    bool subtract = false;
};

#endif //VOXELBRIDGE_BRUSH_H
