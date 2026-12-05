//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_ADDTOOL_H
#define VOXELBRIDGE_ADDTOOL_H
#include "ButtonHelper.h"
#include "imgui.h"
#include "Tool.h"
#include <iterator>

class AddTool : public Tool {
public:
    const char* Name() const override { return "Add Tool"; }
    int ShortcutKey() const override { return GLFW_KEY_1; }

    void OnUpdate(ToolContext &context) override {
        if (context.input.rotatePressed) m_Rotation = static_cast<std::uint8_t>((m_Rotation + 1) % 4);
        if (context.input.canInteract && context.input.leftPressed && context.pick.hit) {
            const glm::ivec3 c = context.pick.PlaceCell();
            context.level.AddBrush(Brush{ .origin = c,
                                          .shape = ShapeState{m_VoxelShape, m_Rotation},
                                          .material = m_VoxelId });
        }
    }

    ToolPreview GetPreview(const ToolContext& ctx) const override {
        if (!ctx.pick.hit) return {};
        const glm::ivec3 c = ctx.pick.PlaceCell();
        return {true, c, c, ShapeState{m_VoxelShape, m_Rotation}};

    }

    void OnImGuiOptions(ToolContext& ctx) override{
        int id = m_VoxelId;
        if (ImGui::SliderInt("Voxel ID", &id, 1, 255)) m_VoxelId = static_cast<VoxelId>(id);

        static constexpr const char* SHAPE_NAMES[] = {"Cube", "Slope"};
        static_assert(std::size(SHAPE_NAMES) == static_cast<std::size_t>(VoxelShape::Count));
        ImGui::SeparatorText("Shape");
        for (int i = 0; i < static_cast<int>(VoxelShape::Count); ++i) {
            if (i > 0) ImGui::SameLine();
            ImGui::PushID(i);
            if (ButtonHelper::ShapeButton(SHAPE_NAMES[i], m_VoxelShape == static_cast<VoxelShape>(i)))
                m_VoxelShape = static_cast<VoxelShape>(i);
            ImGui::PopID();
        }

    }
private:
    VoxelId m_VoxelId = 1;
    VoxelShape m_VoxelShape = VoxelShape::CUBE;
    std::uint8_t m_Rotation = 0;
};

#endif //VOXELBRIDGE_ADDTOOL_H
