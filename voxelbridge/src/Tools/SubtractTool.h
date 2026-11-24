//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_SUBTRACTTOOL_H
#define VOXELBRIDGE_SUBTRACTTOOL_H
#include "Tool.h"

class SubtractTool : public Tool {
public:
    const char* Name() const override { return "Subtract Tool"; };
    int ShortcutKey() const override { return GLFW_KEY_2; }

    void OnUpdate(ToolContext& ctx) override {
        if (ctx.input.canInteract && ctx.input.leftPressed && ctx.pick.hit && ctx.pick.solid) {
            ctx.world.SetVoxel(ctx.pick.voxel.x, ctx.pick.voxel.y, ctx.pick.voxel.z, AIR);

        }
    }
    ToolPreview GetPreview(const ToolContext& ctx) const override {
        if (!ctx.pick.hit || !ctx.pick.solid) return {};
        return {true, ctx.pick.voxel, ctx.pick.voxel};
    }
};

#endif //VOXELBRIDGE_SUBTRACTTOOL_H
