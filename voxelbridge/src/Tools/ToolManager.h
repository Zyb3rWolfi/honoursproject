//
// Created by antonscereskevics on 24/11/2026.
//

#ifndef VOXELBRIDGE_TOOLMANAGER_H
#define VOXELBRIDGE_TOOLMANAGER_H
#include "imgui.h"
#include "Tool.h"
#include <memory>
#include <vector>

#include "GLFW/glfw3.h"

class ToolManager {
public:
    template <typename T, typename... Args>
    T& Register(Args&&... args) {
        auto& tool = m_Tools.emplace_back(std::make_unique<T>(std::forward<Args>(args)...));
        if (!m_Active) SetActive(tool.get());
        return static_cast<T&>(*tool);
    }

    void SetActive(Tool* tool) {
        if (m_Active == tool) return;
        if (m_Active) m_Active->OnDeactivate();
        m_Active = tool;
        if (m_Active) m_Active->OnActivate();
    }

    Tool* Active() const { return m_Active; }

    void HandleShortcuts(const Window& window) {
        for (auto& t : m_Tools)
            if (t->ShortcutKey() != 0 && window.IsKeyDown(t->ShortcutKey())) {
                SetActive(t.get());
            }


    }

    void OnUpdate(ToolContext& context) {
        if (m_Active) m_Active->OnUpdate(context);
    }

    ToolPreview GetPreview(const ToolContext& ctx) const {
        return m_Active ? m_Active->GetPreview(ctx) : ToolPreview{};
    }

    void OnImGui(ToolContext& tools) {
        ImGui::Begin("Tools");
        for (auto& t : m_Tools) {
            if (ImGui::Selectable(t->Name(), t.get() == m_Active)) {
                SetActive(t.get());
            }
        }
        if (m_Active) {
            ImGui::SeparatorText(m_Active->Name());
            m_Active->OnImGuiOptions(tools);
        }
        ImGui::End();
    }
private:
    std::vector<std::unique_ptr<Tool>> m_Tools;
    Tool* m_Active = nullptr;
};

#endif //VOXELBRIDGE_TOOLMANAGER_H
