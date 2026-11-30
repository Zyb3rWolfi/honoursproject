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

#endif //VOXELBRIDGE_BUTTONHELPER_H
