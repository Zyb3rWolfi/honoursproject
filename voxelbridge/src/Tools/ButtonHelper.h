//
// Created by anton on 30/11/2026.
//

#ifndef VOXELBRIDGE_BUTTONHELPER_H
#define VOXELBRIDGE_BUTTONHELPER_H
#include "imgui.h"

class ButtonHelper {
public:
    static bool ShapeButton(const char* label, bool selected) {
        if (selected) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
        }
        const bool clicked = ImGui::Button(label, ImVec2(64,64));


        if (selected) {
            ImGui::PopStyleColor();

        }
        return clicked;
    }

};

// Unity-style number: drag the label left/right to change it, or click the box and type.
static bool ScrubInt(const char* axis, int* v, float pixelsPerStep = 8.0f) {
    ImGui::PushID(axis);
    bool changed = false;

    // The label is the drag handle
    ImGui::Button(axis);
    if (ImGui::IsItemHovered() || ImGui::IsItemActive())
        ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);

    // Mouse movement is fractional, values are whole numbers, so collect movement
    // until it adds up to at least one step. ImGui's storage remembers it between frames.
    float* accum = ImGui::GetStateStorage()->GetFloatRef(ImGui::GetID("accum"), 0.0f);
    if (ImGui::IsItemActive()) {
        *accum += ImGui::GetIO().MouseDelta.x / pixelsPerStep;
        const int steps = static_cast<int>(*accum);     // whole steps only
        if (steps != 0) {
            *v += steps;
            *accum -= static_cast<float>(steps);
            changed = true;
        }
    } else {
        *accum = 0.0f;
    }

    // The box you can type into
    ImGui::SameLine(0.0f, 2.0f);
    ImGui::SetNextItemWidth(50.0f);
    changed |= ImGui::InputInt("##value", v, 0, 0);     // step 0 = no +/- buttons

    ImGui::PopID();
    return changed;
}

// Three of them on one row, like Unity's Transform
static bool ScrubInt3(const char* label, glm::ivec3& v) {
    ImGui::PushID(label);
    ImGui::TextUnformatted(label);
    bool changed = false;
    changed |= ScrubInt("X", &v.x);  ImGui::SameLine();
    changed |= ScrubInt("Y", &v.y);  ImGui::SameLine();
    changed |= ScrubInt("Z", &v.z);
    ImGui::PopID();
    return changed;
}

#endif //VOXELBRIDGE_BUTTONHELPER_H
