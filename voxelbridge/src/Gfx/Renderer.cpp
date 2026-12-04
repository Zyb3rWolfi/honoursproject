//
// Created by antonscereskevics on 29/10/2026.
//

#include "Renderer.h"
#include <fstream>
#include <sstream>
#include <glad/glad.h>


// Init the renderer
Renderer::Renderer()
    : m_Shader(LoadTextFile("src/Shaders/kVertex.vert").c_str(), LoadTextFile("src/Shaders/kFragment.frag").c_str()), m_LineShader(LoadTextFile("src/Shaders/lineVertex.vert").c_str(), LoadTextFile("src/Shaders/lineFragment.frag").c_str()) {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

// Clears the screen
void Renderer::Clear(const glm::vec3 &color) {
    glClearColor(color.r, color.g, color.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// Begin our Scene
void Renderer::BeginScene(const Camera& camera, float aspectRatio) {
    const glm::mat4 viewProj = camera.Projection(aspectRatio) * camera.View();

    m_Shader.Bind();
    m_Shader.SetMat4("uViewProj", viewProj);

    m_LineShader.Bind();
    m_LineShader.SetMat4("uViewProj", viewProj);
}

// Select the current mesh for render
void Renderer::Submit(const Mesh& mesh, const glm::mat4& model) {
    m_Shader.Bind();
    m_Shader.SetMat4("uModel", model);
    mesh.Draw();
}

void Renderer::SubmitLines(const Mesh& mesh, const glm::mat4& model) {
    m_LineShader.Bind();
    m_LineShader.SetMat4("uModel", model);
    mesh.Draw();    // Draw() already knows it's a line mesh
}
 void Renderer::SubmitGhosts(const Mesh& mesh, const glm::mat4& model, float alpha) {
    m_Shader.Bind();
    m_Shader.SetMat4("uModel", model);
    m_Shader.SetFloat("uAlpha", alpha);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    mesh.Draw();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    m_Shader.SetFloat("uAlpha", 1.0f);
}

std::string Renderer::LoadTextFile(const std::string &path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
