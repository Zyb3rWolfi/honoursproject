//
// Created by antonscereskevics on 06/11/2026.
//

#include "Mesher.h"

#include <span>

enum class Side : std::uint32_t {PX, NX, PY, NY, PZ, NZ , Inner};

struct ShapePoly {
    Side side;
    int count;
    glm::vec3 v[4];
};

struct Face {
    int       nx, ny, nz;   // normal, which is also the direction of the neighbour to test
    glm::vec3 origin;
    glm::vec3 u;
    glm::vec3 v;
};




const ShapePoly CUBE_POLYS[] = {
    { Side::PX, 4, {{1,0,1},{1,0,0},{1,1,0},{1,1,1}} },
    { Side::NX, 4, {{0,0,0},{0,0,1},{0,1,1},{0,1,0}} },
    { Side::PY, 4, {{0,1,1},{1,1,1},{1,1,0},{0,1,0}} },
    { Side::NY, 4, {{0,0,0},{1,0,0},{1,0,1},{0,0,1}} },
    { Side::PZ, 4, {{0,0,1},{1,0,1},{1,1,1},{0,1,1}} },
    { Side::NZ, 4, {{1,0,0},{0,0,0},{0,1,0},{1,1,0}} },
};

const ShapePoly SLOPE_POLYS[] = {
    { Side::NY,    4, {{0,0,0},{1,0,0},{1,0,1},{0,0,1}} },   // bottom
    { Side::NZ,    4, {{1,0,0},{0,0,0},{0,1,0},{1,1,0}} },   // tall back
    { Side::Inner, 4, {{0,0,1},{1,0,1},{1,1,0},{0,1,0}} },   // ramp surface
    { Side::PX,    3, {{1,0,1},{1,0,0},{1,1,0}} },           // right triangle
    { Side::NX,    3, {{0,0,0},{0,0,1},{0,1,0}} },           // left triangle
};

glm::vec3 VoxelColor(VoxelId id) {
    static const glm::vec3 palette[] = {
        {0.90f, 0.40f, 0.20f},   // id 1: orange
        {0.35f, 0.65f, 0.35f},   // id 2: green
        {0.40f, 0.55f, 0.90f},   // id 3: blue
        {0.85f, 0.80f, 0.35f},   // id 4: yellow
        {0.70f, 0.70f, 0.70f},   // id 5: grey
    };
    constexpr int count = static_cast<int>(sizeof(palette) / sizeof(palette[0]));
    return palette[(static_cast<int>(id) - 1) % count];
}

// 4 vertices + 6 indices (two triangles) for one face of the voxel at 'pos'.
void AddFace(MeshData& mesh, const glm::vec3& pos, const Face& f, const glm::vec3& color) {
    const auto base = static_cast<std::uint32_t>(mesh.vertices.size());
    const glm::vec3 normal(static_cast<float>(f.nx), static_cast<float>(f.ny), static_cast<float>(f.nz));
    const glm::vec3 p0 = pos + f.origin;

    mesh.vertices.push_back({p0,                 normal, color});
    mesh.vertices.push_back({p0 + f.u,           normal, color});
    mesh.vertices.push_back({p0 + f.u + f.v,     normal, color});
    mesh.vertices.push_back({p0 + f.v,           normal, color});

    for (std::uint32_t i : {0u, 1u, 2u, 0u, 2u, 3u})
        mesh.indices.push_back(base + i);
}


std::span<const ShapePoly> PolysFor(VoxelShape shape) {
    switch (shape) {
        case VoxelShape::SLOPE: return SLOPE_POLYS;
        case VoxelShape::CUBE: return CUBE_POLYS;
        default:
            return CUBE_POLYS;
    }
}

glm::ivec3 SideDir(Side s) {
    static const glm::ivec3 dirs[6] = {
        { 1, 0, 0}, {-1, 0, 0},
        { 0, 1, 0}, { 0,-1, 0},
        { 0, 0, 1}, { 0, 0,-1},
    };
    return dirs[static_cast<int>(s)];
}

Side Opposite(Side s) {
    return static_cast<Side>(static_cast<int>(s) ^ 1);   // PX<->NX, PY<->NY, PZ<->NZ
}

glm::vec3 RotationPoint(glm::vec3 p, int turns) {
    for (int i = 0; i < turns; ++i) p = {p.z, p.y, 1.0f - p.x};
    return p;
}

Side RotateSide(Side s, int turns) {
    for (int i = 0; i < turns; ++i) {
        switch (s) {
            case Side::PX: s = Side::NZ; break;
            case Side::NZ: s = Side::NX; break;
            case Side::NX: s = Side::PZ; break;
            case Side::PZ: s = Side::PX; break;
            default: break;              // PY, NY and Inner don't change
        }
    }
    return s;
}

bool CoversSide(ShapeState s, Side side) {
    switch (s.shape) {
        case VoxelShape::SLOPE: {
            const Side local = RotateSide(side, (4 - s.rotation) % 4);
            return local == Side::NY || local == Side::NZ;
        }
        case VoxelShape::CUBE:
        default:                return true;
    }
}
bool IsHiddenBy(const World& world, glm::ivec3 pos, Side side) {
    if (world.GetVoxel(pos.x, pos.y, pos.z) == AIR) return false;
    return CoversSide(world.GetShape(pos.x, pos.y, pos.z), side);
}

void AddPolygon(MeshData& mesh, const glm::vec3& pos, const ShapePoly& p, const glm::vec3& color) {
    const auto base = static_cast<std::uint32_t>(mesh.vertices.size());

    // Normal from the first three corners (they're anticlockwise, so it points outward)
    const glm::vec3 normal = glm::normalize(glm::cross(p.v[1] - p.v[0], p.v[2] - p.v[0]));

    for (int i = 0; i < p.count; ++i)
        mesh.vertices.push_back({pos + p.v[i], normal, color});

    // Triangle 0,1,2; a quad adds a second triangle 0,2,3
    mesh.indices.push_back(base + 0);
    mesh.indices.push_back(base + 1);
    mesh.indices.push_back(base + 2);
    if (p.count == 4) {
        mesh.indices.push_back(base + 0);
        mesh.indices.push_back(base + 2);
        mesh.indices.push_back(base + 3);
    }
}

MeshData Mesher::BuildShapeMesh(VoxelShape shape, const glm::vec3& color) const {
    MeshData mesh;
    for (const ShapePoly& p : PolysFor(shape)) {
        AddPolygon(mesh, glm::vec3(0.0f), p, color);
    }
    return mesh;
}

MeshData Mesher::BuildChunkMesh(const World& world, ChunkCoord coord) const {
    MeshData mesh;

    const Chunk* chunk = world.GetChunk(coord);
    if (chunk == nullptr || chunk->IsEmpty()) {
        return mesh;
    }

    const WorldPos origin = ChunkOrigin(coord);

    for (int z = 0; z < CHUNK_SIZE; z++) {
        for (int y = 0; y < CHUNK_SIZE; y++) {
            for (int x = 0; x < CHUNK_SIZE; x++) {
                const VoxelId id = chunk->Get(x, y, z);
                if (id == AIR) {
                    continue; // Skip empty voxels
                }

                const ShapeState shape = chunk->GetShape(x,y,z);
                const glm::vec3 pos(x,y,z);
                const glm::ivec3 cell(origin.x + x, origin.y + y, origin.z + z);   // world, for neighbours
                const glm::vec3 color = VoxelColor(id);

                for (ShapePoly p : PolysFor(shape.shape)) {        // a copy, not const&
                    p.side = RotateSide(p.side, shape.rotation);
                    for (int i = 0; i < p.count; ++i) p.v[i] = RotationPoint(p.v[i], shape.rotation);
                    if (p.side != Side::Inner &&
                        IsHiddenBy(world, cell + SideDir(p.side), Opposite(p.side))) {
                        continue;
                        }
                    AddPolygon(mesh, pos, p, color);
                }
            }
        }
    }
    return mesh;
}
