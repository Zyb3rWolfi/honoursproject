//
// Created by antonscereskevics on 29/10/2026.
//

#include "Application.h"

#include <GLFW/glfw3.h>   // only for GLFW_KEY_* / GLFW_MOUSE_BUTTON_* constants
#include <imgui.h>
#include <glm/gtc/matrix_transform.hpp>

#include <stdexcept>

#include "../Editor/Picking.h"
#include "../Tools/AddTool.h"
#include "../Tools/BoxTool.h"
#include "../Tools/SelectTool.h"
#include "../Tools/SubtractTool.h"

Application::Application() : m_Window(WindowConfig{}), m_Level(m_World) {
    if (!m_Gui.Init(m_Window.Handle(), "#version 330"))
        throw std::runtime_error("Failed to initialize ImGui");

    // Seed one 1x1x1 brush so there is something to click on at startup.
    m_Level.AddBrush(Brush{ .origin = {0, 0, 0}, .material = 1 });

    for (std::size_t i = 0; i < m_ghosts.size(); ++i) {
        const MeshData data = m_Mesher.BuildShapeMesh(static_cast<VoxelShape>(i), glm::vec3(0.7f));
        m_ghosts[i].SetData(data.vertices, data.indices);
    }

    m_Tools.Register<AddTool>();
    m_Tools.Register<SubtractTool>();
    m_Tools.Register<BoxTool>();
    m_Tools.Register<SelectTool>();
}

void Application::Run() {
    double lastTime = Window::Time();

    while (!m_Window.ShouldClose()) {
        m_Window.PollEvents();

        // Getting the DeltaTime
        const double now = Window::Time();
        const float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        OnUpdate(dt);
        OnRender();

        // Updating the ImGUI Interface
        m_Gui.BeginFrame();
        OnImGui();
        m_Gui.EndFrame();

        m_Window.SwapBuffers();


    }
}

// Main Application Update Function
void Application::OnUpdate(float dt) {
    const ImGuiIO& io = ImGui::GetIO();

    // The Movement
    if (!io.WantCaptureKeyboard) {
        const float speed = 5.0f * dt;
        if (m_Window.IsKeyDown(GLFW_KEY_W))          m_Camera.Position += m_Camera.Forward() * speed;
        if (m_Window.IsKeyDown(GLFW_KEY_S))          m_Camera.Position -= m_Camera.Forward() * speed;
        if (m_Window.IsKeyDown(GLFW_KEY_D))          m_Camera.Position += m_Camera.Right() * speed;
        if (m_Window.IsKeyDown(GLFW_KEY_A))          m_Camera.Position -= m_Camera.Right() * speed;
        if (m_Window.IsKeyDown(GLFW_KEY_SPACE))      m_Camera.Position.y += speed;
        if (m_Window.IsKeyDown(GLFW_KEY_LEFT_SHIFT)) m_Camera.Position.y -= speed;
    }

    // Moving around the area
    double mx, my;
    m_Window.GetCursorPosition(mx, my);

    const bool looking = m_Window.IsMouseButtonDown(GLFW_MOUSE_BUTTON_RIGHT)
                         && !io.WantCaptureMouse;
    if (looking && m_WasLooking) {
        m_Camera.Yaw   += static_cast<float>(mx - m_LastMouseX) * 0.1f;
        m_Camera.Pitch -= static_cast<float>(my - m_LastMouseY) * 0.1f;
        m_Camera.Pitch  = glm::clamp(m_Camera.Pitch, -89.0f, 89.0f);
    }
    m_WasLooking = looking;
    m_LastMouseX = mx;
    m_LastMouseY = my;

    m_Angle += dt;

    glm::vec2 ndc = m_Window.cursorInNDC();
    glm::mat4 view = m_Camera.View();
    glm::mat4 projection = m_Camera.Projection(m_Window.AspectRatio());

    m_ray = m_Picking.ScreenToRay(ndc, view, projection);
    m_Pick = m_Picking.Pick(m_World, m_ray, 100.0f);

    const bool leftDown = m_Window.IsMouseButtonDown(GLFW_MOUSE_BUTTON_LEFT);

    m_ToolInput.leftPressed = leftDown && !m_WasLeftDown;
    m_ToolInput.leftReleased = !leftDown && m_WasLeftDown;
    m_ToolInput.leftDown = leftDown;
    m_ToolInput.canInteract = !io.WantCaptureMouse && !looking;
    m_WasLeftDown = leftDown;

    if (!io.WantCaptureKeyboard) m_Tools.HandleShortcuts(m_Window);

    const bool rotateDown = m_Window.IsKeyDown(GLFW_KEY_R);
    m_ToolInput.rotatePressed = rotateDown && !m_WasRotateDown && !io.WantCaptureKeyboard;
    m_WasRotateDown = rotateDown;

    ToolContext context{m_World, m_Level, m_Pick, m_ToolInput, dt};
    m_Tools.OnUpdate(context);
}


// Responsible for rendering the application
void Application::OnRender() {
    m_Renderer.Clear(glm::vec3(0.15f, 0.15f, 0.2f));
    m_Renderer.BeginScene(m_Camera, m_Window.AspectRatio());

    // Rebuild only chunks whose voxel data changed, then draw every resident mesh.
    for (const ChunkCoord& coord : m_World.DirtyChunks()) {
        MeshData data = m_Mesher.BuildChunkMesh(m_World, coord);
        auto [it, inserted] = m_ChunkMeshes.try_emplace(coord);
        it->second.SetData(data.vertices, data.indices);
        it->second.SetPrimitive(Mesh::Primitive::Triangle);
        if (Chunk* chunk = m_World.GetChunk(coord)) {
            chunk->ClearDirty();
        }
    }

    for (const auto& [coord, mesh] : m_ChunkMeshes) {
        const WorldPos origin = ChunkOrigin(coord);
        const glm::mat4 model = glm::translate(
            glm::mat4(1.0f),
            glm::vec3(static_cast<float>(origin.x),
                      static_cast<float>(origin.y),
                      static_cast<float>(origin.z)));
        m_Renderer.Submit(mesh, model);
    }

    if (m_ShowGrid) {
        m_Renderer.SubmitLines(m_grid);
    }

    ToolContext ctx{m_World, m_Level, m_Pick, m_ToolInput, 0.0f};
    ToolPreview p = m_Tools.GetPreview(ctx);

    if (m_ShowHit && p.visible && !m_WasLooking) {
        const glm::vec3 size = glm::vec3(p.max - p.min + 1);

        // Rotate about the cell centre; grow slightly on all sides to avoid z-fighting.
        glm::mat4 ghost = glm::translate(glm::mat4(1.0f), glm::vec3(p.min) + size * 0.5f);
        ghost = glm::scale(ghost, size * 1.002f);
        ghost = glm::rotate(ghost, glm::radians(90.0f * static_cast<float>(p.shape.rotation)), glm::vec3(0, 1, 0));
        ghost = glm::translate(ghost, glm::vec3(-0.5f));
        m_Renderer.SubmitGhosts(m_ghosts[static_cast<std::size_t>(p.shape.shape)], ghost, 0.25f);

        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(p.min) + glm::vec3(0, 0.01f, 0));
        model = glm::scale(model, size);
        m_Renderer.SubmitLines(m_highlighted, model);
    }
}

void Application::OnImGui() {
    std::size_t totalVoxels = 0;
    for (const auto& [coord, chunk] : m_World.Chunks()) {
        totalVoxels += static_cast<std::size_t>(chunk.FilledCount());
    }

    ToolContext ctx{m_World, m_Level, m_Pick, m_ToolInput, 0.0f};
    m_Tools.OnImGui(ctx);

    if (m_ShowDemoWindow) {
        ImGui::Begin("Debug Menu", &m_ShowDemoWindow);
        ImGui::Text("Application average %.1f FPS", ImGui::GetIO().Framerate);
        ImGui::Separator();
        ImGui::Text("Window: %d x %d", m_Window.Width(), m_Window.Height());
        ImGui::Text("Ray: %.3f", glm::dot(m_ray.direction, m_Camera.Forward()) );

        ImGui::Text("Camera: %.1f, %.1f, %.1f",
                    m_Camera.Position.x, m_Camera.Position.y, m_Camera.Position.z);
        ImGui::Text("WASD move, Space/Shift up/down, hold RMB to look");
        ImGui::Checkbox("Show grid", &m_ShowGrid);
        ImGui::Checkbox("Show Selected Grid", &m_ShowHit);

        ImGui::Text("Created voxels: %zu", totalVoxels);
        ImGui::Text("Chunks: %zu", m_World.ChunkCount());
        ImGui::Separator();
        if (m_World.Chunks().empty()) {
            ImGui::TextDisabled("No voxels created");
        } else {
            for (const auto& [coord, chunk] : m_World.Chunks()) {
                ImGui::BulletText("Chunk (%d, %d, %d): %d voxels",
                                  coord.x, coord.y, coord.z, chunk.FilledCount());
            }
        }

        ImGui::SeparatorText("Brushes");
        ImGui::Text("Count: %zu", m_Level.Brushes().size());

        std::uint32_t toDelete = 0;   // 0 = nothing; ids start at 1
        for (const Brush& b : m_Level.Brushes()) {
            ImGui::PushID(static_cast<int>(b.id));
            if (ImGui::SmallButton("Delete")) toDelete = b.id;
            ImGui::SameLine();
            const glm::ivec3 lo = b.Min(), hi = b.Max();
            ImGui::Text("#%u %s (%d,%d,%d)-(%d,%d,%d)",
                        b.id, b.subtract ? "SUB" : "ADD",
                        lo.x, lo.y, lo.z,
                        hi.x, hi.y, hi.z);
            ImGui::PopID();
        }
        if (toDelete != 0) m_Level.RemoveBrush(toDelete);

        ImGui::End();
    }


}