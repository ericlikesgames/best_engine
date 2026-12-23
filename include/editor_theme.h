#pragma once
#include "imgui.h"

void ApplyEditorTheme() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding    = 0.0f;
    s.ChildRounding     = 6.0f;
    s.FrameRounding     = 5.0f;
    s.GrabRounding      = 4.0f;
    s.PopupRounding     = 6.0f;
    s.ScrollbarRounding = 6.0f;
    s.WindowRounding    = 0.0f;


    s.WindowPadding     = ImVec2(12.0f, 10.0f);
    s.FramePadding      = ImVec2(8.0f, 5.0f);
    s.ItemSpacing       = ImVec2(8.0f, 7.0f);
    s.WindowBorderSize  = 1.0f;
    s.FrameBorderSize   = 0.0f;

    ImVec4* c = s.Colors;
    c[ImGuiCol_Text]                 = ImVec4(0.88f, 0.89f, 0.91f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.52f, 0.55f, 1.00f);
    c[ImGuiCol_WindowBg]             = ImVec4(0.15f, 0.15f, 0.16f, 1.00f);
    c[ImGuiCol_ChildBg]              = ImVec4(0.12f, 0.12f, 0.13f, 1.00f);
    c[ImGuiCol_Border]               = ImVec4(0.08f, 0.08f, 0.09f, 1.00f);
    c[ImGuiCol_FrameBg]              = ImVec4(0.10f, 0.10f, 0.11f, 1.00f);
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.18f, 0.19f, 0.21f, 1.00f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.22f, 0.23f, 0.26f, 1.00f);
    c[ImGuiCol_TitleBg]              = ImVec4(0.11f, 0.11f, 0.12f, 1.00f);
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.11f, 0.11f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarBg]          = ImVec4(0.11f, 0.11f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarGrab]        = ImVec4(0.26f, 0.27f, 0.29f, 1.00f);
    c[ImGuiCol_CheckMark]            = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_SliderGrab]           = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_SliderGrabActive]     = ImVec4(0.36f, 0.66f, 1.00f, 1.00f);
    c[ImGuiCol_Button]               = ImVec4(0.21f, 0.22f, 0.24f, 1.00f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.28f, 0.29f, 0.32f, 1.00f);
    c[ImGuiCol_ButtonActive]         = ImVec4(0.22f, 0.49f, 0.82f, 1.00f);
    c[ImGuiCol_Header]               = ImVec4(0.20f, 0.42f, 0.68f, 0.85f);
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.24f, 0.48f, 0.76f, 0.90f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_Separator]            = ImVec4(0.22f, 0.23f, 0.25f, 1.00f);
}
