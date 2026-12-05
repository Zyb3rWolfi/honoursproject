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
    glm::ivec3 origin{0};
    glm::ivec3 size{1};
    ShapeState shape {};
    VoxelId material = 1;
    bool subtract = false;

    glm::ivec3 FarCorner() const { return origin + size - glm::sign(size); }
    glm::ivec3 Min() const { return glm::min(origin, FarCorner()); }
    glm::ivec3 Max() const { return glm::max(origin, FarCorner()); }

    // Brush covering cells a..b (inclusive), with origin at a (where a drag started).
    static Brush FromCorners(const glm::ivec3& a, const glm::ivec3& b) {
        Brush br;
        br.origin = a;
        const glm::ivec3 d = b - a;
        for (int i = 0; i < 3; ++i) br.size[i] = d[i] + (d[i] >= 0 ? 1 : -1);
        return br;
    }
};

#endif //VOXELBRIDGE_BRUSH_H
