//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_SUBTRACTTOOL_H
#define VOXELBRIDGE_SUBTRACTTOOL_H
#include "Tool.h"

class SubtractTool : public Tool {
    bool m_Dragging = false;
    glm::ivec3 m_Start = glm::ivec3(0);
public:
    const char* Name() const override { return "Subtract Tool"; };
    int ShortcutKey() const override { return GLFW_KEY_2; }

    void OnUpdate(ToolContext& ctx) override {

        if (!ctx.pick.hit || !ctx.input.canInteract) return;
        if (ctx.input.leftPressed)  { m_Start = ctx.pick.PlaceCell(); m_Dragging = true; }
        if (ctx.input.leftReleased && m_Dragging) {
            auto [mn, mx] = Bounds(m_Start, ctx.pick.PlaceCell());
            for (int x = mn.x; x <= mx.x; ++x)
                for (int y = mn.y; y <= mx.y; ++y)
                    for (int z = mn.z; z <= mx.z; ++z)
                        ctx.world.SetVoxel(x, y, z, AIR, ShapeState{});
            m_Dragging = false;
        }

    }
    ToolPreview GetPreview(const ToolContext& ctx) const override {
        if (!ctx.pick.hit) return {};
        glm::ivec3 end = ctx.pick.PlaceCell();
        auto [mn, mx] = Bounds(m_Dragging ? m_Start : end, end);
        return {true, mn, mx};
    }
private:
    static std::pair<glm::ivec3, glm::ivec3> Bounds(glm::ivec3 a, glm::ivec3 b) {
        return {glm::min(a, b), glm::max(a, b)};
    }
};

#endif //VOXELBRIDGE_SUBTRACTTOOL_H
