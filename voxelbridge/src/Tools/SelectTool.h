//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_SELECTTOOL_H
#define VOXELBRIDGE_SELECTTOOL_H
#include "ButtonHelper.h"
#include "imgui.h"
#include "Tool.h"
#include <iterator>

class SelectTool : public Tool {
public:
    const char* Name() const override { return "Select Tool"; }
    int ShortcutKey() const override { return GLFW_KEY_3; }

    void OnUpdate(ToolContext &context) override {
        if (context.input.rotatePressed) m_Rotation = static_cast<std::uint8_t>((m_Rotation + 1) % 4);
        if (context.input.canInteract && context.input.leftPressed && context.pick.hit) {

        }


    }

    ToolPreview GetPreview(const ToolContext& ctx) const override {
        if (!ctx.pick.hit) return {};
        const glm::ivec3 c = ctx.pick.PlaceCell();
        return {true, c, c, ShapeState{m_VoxelShape, m_Rotation}};

    }

    void OnImGuiOptions() override {
        int id = m_VoxelId;
        if (ImGui::SliderInt("Selected: ", &id, 1, 255)) m_VoxelId = static_cast<VoxelId>(id);

    }
private:
    VoxelId m_VoxelId = 1;
    VoxelShape m_VoxelShape = VoxelShape::CUBE;
    std::uint8_t m_Rotation = 0;
};

#endif //VOXELBRIDGE_SELECTTOOL_H
