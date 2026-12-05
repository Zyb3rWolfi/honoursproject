//
// Created by anton on 04/12/2026.
//

#include "Level.h"

#include <algorithm>

std::uint32_t Level::AddBrush(Brush brush) {
    // Tools may pass the corners in any order; store them as a proper min/max.
    const glm::ivec3 lo = glm::min(brush.min, brush.max);
    const glm::ivec3 hi = glm::max(brush.min, brush.max);
    brush.min = lo;
    brush.max = hi;

    brush.id = m_NextId++;
    m_Brushes.push_back(brush);

    Refill(brush.min, brush.max);
    return brush.id;
}

const Brush* Level::FindBrush(std::uint32_t id) const {
    for (const Brush& b : m_Brushes) {
        if (b.id == id) return &b;
    }
    return nullptr;
}

void Level::Refill(const glm::ivec3& regionMin, const glm::ivec3& regionMax) {
    // 1. Wipe the region.
    for (int z = regionMin.z; z <= regionMax.z; ++z)
        for (int y = regionMin.y; y <= regionMax.y; ++y)
            for (int x = regionMin.x; x <= regionMax.x; ++x)
                m_World.SetVoxel(x, y, z, AIR, ShapeState{});

    // 2. Re-apply every brush that overlaps the region, in list order.
    for (const Brush& b : m_Brushes) {
        // Overlap of the brush's box and the region's box
        const glm::ivec3 lo = glm::max(b.min, regionMin);
        const glm::ivec3 hi = glm::min(b.max, regionMax);
        if (lo.x > hi.x || lo.y > hi.y || lo.z > hi.z) {
            continue;   // no overlap
        }

        const VoxelId    id    = b.subtract ? AIR : b.material;
        const ShapeState shape = b.subtract ? ShapeState{} : b.shape;

        for (int z = lo.z; z <= hi.z; ++z)
            for (int y = lo.y; y <= hi.y; ++y)
                for (int x = lo.x; x <= hi.x; ++x)
                    m_World.SetVoxel(x, y, z, id, shape);
    }
}

bool Level::RemoveBrush(std::uint32_t id) {
    const auto it = std::find_if(m_Brushes.begin(), m_Brushes.end(),
                                 [id](const Brush& b) { return b.id == id; });
    if (it == m_Brushes.end()) return false;

    // Remember the area it covered, erase it, then rebuild that area from what's left.
    const glm::ivec3 lo = it->min;
    const glm::ivec3 hi = it->max;
    m_Brushes.erase(it);
    Refill(lo, hi);
    return true;
}
