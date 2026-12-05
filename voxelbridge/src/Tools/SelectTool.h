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
    int ShortcutKey() const override { return GLFW_KEY_4; }

    void OnUpdate(ToolContext &context) override {
        if (context.input.canInteract && context.input.leftPressed && context.pick.hit) {
            if (context.pick.solid) {
                m_Selected = context.level.BrushAt(context.pick.voxel);
            } else {
                m_Selected = 0;
            }
        }


    }

    ToolPreview GetPreview(const ToolContext& ctx) const override {
        if (const Brush* b = ctx.level.FindBrush(m_Selected)) {
            return {true, b->Min(), b->Max()};
        }
        return {};

    }

    void OnImGuiOptions(ToolContext& ctx) override {
        const Brush* b = ctx.level.FindBrush(m_Selected);
        if (!b) { ImGui::TextDisabled("Nothing selected"); return; }

        Brush edit = *b;
        const glm::ivec3 before = edit.size;     // to know which way a value was moving

        bool changed = false;
        changed |= ScrubInt3("Position", edit.origin);
        changed |= ScrubInt3("Size", edit.size);

        if (changed) {
            // 0 isn't a valid size: jump past it in the direction the value was going
            for (int a = 0; a < 3; ++a)
                if (edit.size[a] == 0)
                    edit.size[a] = (before[a] > 0) ? -1 : 1;

            edit.size = glm::clamp(edit.size, glm::ivec3(-512), glm::ivec3(512));
            ctx.level.UpdateBrush(m_Selected, edit);
        }

        if (ImGui::Button("Delete")) { ctx.level.RemoveBrush(m_Selected); m_Selected = 0; }
    }
private:
    VoxelId m_VoxelId = 1;
    VoxelShape m_VoxelShape = VoxelShape::CUBE;
    std::uint8_t m_Rotation = 0;
    std::uint32_t m_Selected = 0;
};

#endif //VOXELBRIDGE_SELECTTOOL_H
