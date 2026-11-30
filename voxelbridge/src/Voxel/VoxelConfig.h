//
// Created by anton on 03/11/2026.
//

#ifndef VOXELBRIDGE_VOXELCONFIG_H
#define VOXELBRIDGE_VOXELCONFIG_H
#include <string>
#include <glm/glm.hpp>

#include <cstdint>

inline constexpr int CHUNK_SIZE   = 16;
inline constexpr int CHUNK_VOLUME = CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE;   // 4096

using VoxelId = std::uint8_t;           // a voxel is just a small number
inline constexpr VoxelId AIR = 0;       // 0 means empty

enum class VoxelShape : std::uint8_t {
    CUBE, SLOPE,
    Count   // number of shapes, keep last
};

struct ShapeState {
    VoxelShape shape = VoxelShape::CUBE;
    std::uint8_t rotation = 0;

    bool operator==(VoxelShape s) const { return shape == s; }

    bool operator==(const ShapeState& other) const {
        return shape == other.shape && rotation == other.rotation;
    }
};

#endif //VOXELBRIDGE_VOXELCONFIG_H



