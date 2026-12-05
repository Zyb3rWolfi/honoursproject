//
// Created by anton on 04/12/2026.
//

#ifndef VOXELBRIDGE_LEVEL_H
#define VOXELBRIDGE_LEVEL_H
#include <cstdint>
#include <vector>
#include "Brush.h"
#include "../Voxel/World.h"

class Level {
public:
    explicit Level(World& world) : m_World(world) {}

    Level(const Level&)            = delete;
    Level& operator=(const Level&) = delete;

    std::uint32_t AddBrush(Brush brush);         // returns the new brush's id
    bool RemoveBrush(std::uint32_t id);          // false if no brush has that id
    const Brush* FindBrush(std::uint32_t id) const;

    std::uint32_t BrushAt(const glm::ivec3& cell) const;
    bool UpdateBrush(std::uint32_t id, const Brush& brush);
    const std::vector<Brush>& Brushes() const { return m_Brushes; }

private:
    // Rebuilds the cells inside [regionMin, regionMax] from the brush list.
    void Refill(const glm::ivec3& regionMin, const glm::ivec3& regionMax);

    World& m_World;
    std::vector<Brush> m_Brushes;      // order = the order brushes are applied in
    std::uint32_t m_NextId = 1;        // 0 is never used, so it can mean "no brush"
};


#endif //VOXELBRIDGE_LEVEL_H
