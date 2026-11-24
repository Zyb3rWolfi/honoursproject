//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_ADDTOOL_H
#define VOXELBRIDGE_ADDTOOL_H
#include "imgui.h"
#include "Tool.h"

class AddTool : public Tool {
public:
    const char* Name() const override { return "Add Tool"; }
    int ShortcutKey() const override { return GLFW_KEY_1; }

    void OnUpdate(ToolContext &context) override {
        if (context.input.canInteract && context.input.leftPressed && context.pick.hit) {
            const glm::ivec3 c = context.pick.PlaceCell();
            context.world.SetVoxel(c.x, c.y, c.z, m_VoxelId);
        }
    }

    ToolPreview GetPreview(const ToolContext& ctx) const override {
        if (!ctx.pick.hit) return {};
        const glm::ivec3 c = ctx.pick.PlaceCell();
        return {true, c, c};
    }

    void OnImGuiOptions() override {
        int id = m_VoxelId;
        if (ImGui::SliderInt("Voxel ID", &id, 1, 255)) m_VoxelId = static_cast<VoxelId>(id);
    }
private:
    VoxelId m_VoxelId = 1;
};

#endif //VOXELBRIDGE_ADDTOOL_H
