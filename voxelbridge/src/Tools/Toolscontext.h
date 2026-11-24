//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_TOOLSCONTEXT_H
#define VOXELBRIDGE_TOOLSCONTEXT_H
#include "../Editor/PickResult.h"
#include "../Voxel/World.h"

struct ToolInput {
    bool leftPressed = false;
    bool leftDown = false;
    bool leftReleased = false;
    bool canInteract = false;
};

struct ToolContext {
    World& world;
    const PickResult& pick;
    const ToolInput& input;
    float dt;
};

struct ToolPreview {
    bool visible = false;
    glm::ivec3 min{0}, max{0};
};

#endif //VOXELBRIDGE_TOOLSCONTEXT_H
