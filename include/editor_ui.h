#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <cstring>
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "cam.h"
#include "mesh.h"
#include "objmesh.h"
#include "primitives.h"
#include "portable-file-dialogs.h"



namespace fs = std::filesystem;

struct EditorState {
    float fov = 400.0f;
    int maxFps = 60;
    bool isPlaying = true;
    bool autorotate = false;
    bool showHitbox = false;
    int selectedIndex = 0;
    bool isViewportHovered = false;

    bool showCodeEditor = false;
    std::string openedFilePath = "";
    char fileBuffer[32768] = "";
    std::string terminalLog = "[Prism Engine] Ready. Hold Right-Click in Scene (or press TAB) to fly.";
};

// Custom modern panel header replacing ImGui's default title bar
inline void DrawPanelHeader(const char* badge, const char* title, ImVec4 badgeColor = ImVec4(0.26f, 0.59f, 0.98f, 1.0f)) {
    using namespace ImGui;
    TextColored(badgeColor, "%s", badge);
    SameLine();
    Text("%s", title);
    Spacing();
    Separator();
    Spacing();
}

// Unity/Blender-style colored X, Y, Z transform row (click X/Y/Z to reset to 0)
inline void DrawVec3Control(const char* label, Vec3& values, float resetValue = 0.0f) {
    using namespace ImGui;
    PushID(label);

    TextDisabled("%s", label);
    float availW = GetContentRegionAvail().x;
    float fieldW = (availW - 88.0f) / 3.0f;
    if (fieldW < 35.0f) fieldW = 35.0f;

    // X Axis (Red)
    PushStyleColor(ImGuiCol_Button, ImVec4(0.76f, 0.22f, 0.22f, 1.0f));
    PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.88f, 0.30f, 0.30f, 1.0f));
    if (Button("X", ImVec2(22, 24))) values.x = resetValue;
    PopStyleColor(2);
    SameLine(0, 3);
    SetNextItemWidth(fieldW);
    DragFloat("##X", &values.x, 0.1f, 0.0f, 0.0f, "%.2f");
    SameLine(0, 6);

    // Y Axis (Green)
    PushStyleColor(ImGuiCol_Button, ImVec4(0.22f, 0.64f, 0.30f, 1.0f));
    PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.30f, 0.76f, 0.38f, 1.0f));
    if (Button("Y", ImVec2(22, 24))) values.y = resetValue;
    PopStyleColor(2);
    SameLine(0, 3);
    SetNextItemWidth(fieldW);
    DragFloat("##Y", &values.y, 0.1f, 0.0f, 0.0f, "%.2f");
    SameLine(0, 6);

    // Z Axis (Blue)
    PushStyleColor(ImGuiCol_Button, ImVec4(0.22f, 0.46f, 0.84f, 1.0f));
    PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.30f, 0.56f, 0.95f, 1.0f));
    if (Button("Z", ImVec2(22, 24))) values.z = resetValue;
    PopStyleColor(2);
    SameLine(0, 3);
    SetNextItemWidth(fieldW);
    DragFloat("##Z", &values.z, 0.1f, 0.0f, 0.0f, "%.2f");

    PopID();
}

// 1. Top Toolbar (Play / Pause / Camera Reset)
inline void DrawTopToolbar(EditorState& ed, Cam& cam, float screenW, float toolbarH) {
    using namespace ImGui;
    SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    SetNextWindowSize(ImVec2(screenW, toolbarH), ImGuiCond_Always);

    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 6));
    PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    Begin("##Toolbar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
        TextColored(ImVec4(0.35f, 0.68f, 1.0f, 1.0f), "PRISM");
        SameLine(0, 4);
        TextDisabled("ENGINE");

        SameLine((screenW * 0.5f) - 80.0f);
        if (Button(ed.isPlaying ? "Pause" : "Play", ImVec2(70, 26))) {
            ed.isPlaying = !ed.isPlaying;
            ed.terminalLog = ed.isPlaying ? "[Engine] Simulation resumed" : "[Engine] Simulation paused";
        }
        SameLine();
        if (Button("Reset Cam", ImVec2(90, 26))) {
            cam = Cam();
            ed.terminalLog = "[Camera] Reset to origin";
        }
    End();
    PopStyleVar(2);
}

// 2. Left Panel: Project Files & Hierarchy (Full Height)
inline void DrawProjectFilesPanel(EditorState& ed, std::vector<obj>& scene, std::vector<std::string>& sceneNames, float x, float y, float w, float h) {
    using namespace ImGui;
    SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    SetNextWindowSize(ImVec2(w, h), ImGuiCond_Always);

    Begin("##ProjectFiles", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
        DrawPanelHeader("[3D]", "HIERARCHY");

        for (int i = 0; i < (int)scene.size(); i++) {
            bool isSelected = (ed.selectedIndex == i && !ed.showCodeEditor);
            if (Selectable(("  " + sceneNames[i] + "##obj" + std::to_string(i)).c_str(), isSelected)) {
                ed.selectedIndex = i;
                ed.showCodeEditor = false;
            }
        }

        Spacing(); Spacing();
        DrawPanelHeader("[DIR]", "PROJECT FILES", ImVec4(0.95f, 0.72f, 0.28f, 1.0f));

        if (fs::exists(".")) {
            for (const auto& entry : fs::directory_iterator(".")) {
                std::string fileName = entry.path().filename().string();
                if (fileName[0] == '.' || entry.is_directory()) continue;

                bool isOpened = (ed.openedFilePath == entry.path().string() && ed.showCodeEditor);
                if (Selectable(("  " + fileName).c_str(), isOpened)) {
                    ed.openedFilePath = entry.path().string();
                    std::ifstream inFile(ed.openedFilePath);
                    std::stringstream ss;
                    ss << inFile.rdbuf();
                    std::string content = ss.str();
                    std::strncpy(ed.fileBuffer, content.c_str(), sizeof(ed.fileBuffer) - 1);
                    ed.fileBuffer[sizeof(ed.fileBuffer) - 1] = '\0';
                    ed.showCodeEditor = true;
                    ed.terminalLog = "[Editor] Opened " + fileName;
                }
            }
        }
    End();
}

// 3. Center Panel: 3D Scene OR Built-in Code Editor
inline void DrawScenePanel(EditorState& ed, RenderTexture2D& viewport, float x, float y, float w, float h) {
    using namespace ImGui;
    SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    SetNextWindowSize(ImVec2(w, h), ImGuiCond_Always);

    if (!ed.showCodeEditor) {
        PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        Begin("##Scene", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
            rlImGuiImageRenderTexture(&viewport);
            ed.isViewportHovered = IsItemHovered();
        End();
        PopStyleVar();
    } else {
        ed.isViewportHovered = false;
        Begin("##CodeEditor", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
            DrawPanelHeader("[CODE]", ed.openedFilePath.c_str(), ImVec4(0.45f, 0.85f, 0.55f, 1.0f));
            if (Button("Save File", ImVec2(90, 26))) {
                std::ofstream outFile(ed.openedFilePath);
                outFile << ed.fileBuffer;
                ed.terminalLog = "[Editor] Saved " + ed.openedFilePath;
            }
            SameLine();
            if (Button("Back to 3D Scene", ImVec2(140, 26))) {
                ed.showCodeEditor = false;
            }
            Spacing();
            InputTextMultiline("##source", ed.fileBuffer, sizeof(ed.fileBuffer), ImVec2(-1, -1));
        End();
    }
}

// 4. Right Panel: Inspector (Colored Transform, Rename, Delete, Spawner & Settings)
inline void DrawInspectorPanel(EditorState& ed, std::vector<obj>& scene, std::vector<std::string>& sceneNames, float x, float y, float w, float h) {
    using namespace ImGui;
    SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    SetNextWindowSize(ImVec2(w, h), ImGuiCond_Always);

    Begin("##Inspector", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
        DrawPanelHeader("[INS]", "INSPECTOR");

        if (ed.selectedIndex >= 0 && ed.selectedIndex < (int)scene.size()) {
            char nameBuf[64];
            std::strncpy(nameBuf, sceneNames[ed.selectedIndex].c_str(), sizeof(nameBuf) - 1);
            nameBuf[sizeof(nameBuf) - 1] = '\0';
            SetNextItemWidth(-1);
            if (InputText("##ObjName", nameBuf, sizeof(nameBuf))) {
                sceneNames[ed.selectedIndex] = nameBuf;
            }

            Spacing();
            DrawVec3Control("Position", scene[ed.selectedIndex].pos);
            Spacing();

            PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.18f, 0.18f, 1.0f));
            PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.72f, 0.24f, 0.24f, 1.0f));
            if (Button("Delete Object", ImVec2(-1, 26))) {
                ed.terminalLog = "[Scene] Deleted " + sceneNames[ed.selectedIndex];
                scene.erase(scene.begin() + ed.selectedIndex);
                sceneNames.erase(sceneNames.begin() + ed.selectedIndex);
                if (ed.selectedIndex >= (int)scene.size()) {
                    ed.selectedIndex = (int)scene.size() - 1;
                }
            }
            PopStyleColor(2);
        } else {
            TextDisabled("No object selected");
        }

        Spacing(); Spacing(); Separator(); Spacing();
        TextDisabled("ADD MESH");
        Spacing();
        float halfW = (GetContentRegionAvail().x - 8.0f) * 0.5f;
        if (Button("+ Cube", ImVec2(halfW, 28))) {
            scene.push_back(CreateCube({0.0f, 0.0f, 4.0f}));
            sceneNames.push_back("Cube " + std::to_string(scene.size()));
            ed.selectedIndex = (int)scene.size() - 1;
            ed.terminalLog = "[Scene] Added Cube";
        }
        SameLine();
        if (Button("+ Pyramid", ImVec2(halfW, 28))) {
            scene.push_back(CreatePyramid({0.0f, 0.0f, 4.0f}));
            sceneNames.push_back("Pyramid " + std::to_string(scene.size()));
            ed.selectedIndex = (int)scene.size() - 1;
            ed.terminalLog = "[Scene] Added Pyramid";
        }

    Spacing();
    if (Button("+ Import .obj (Finder)", ImVec2(-1, 28))) {
        // Öffnet den nativen macOS Finder mit Filter für .obj Dateien
        auto selection = pfd::open_file("Select 3D Model (.obj)", ".",
                                        { "Wavefront OBJ (.obj)", "*.obj", "All Files", "*" }).result();

        if (!selection.empty()) {
            std::string objPath = selection[0];
            fs::path p(objPath);

            // Sucht automatisch nach einer gleichnamigen .mtl Datei im selben Ordner
            fs::path mtlPath = p;
            mtlPath.replace_extension(".mtl");
            std::string mtlString = fs::exists(mtlPath) ? mtlPath.string() : "";

            // Lädt das Modell über deinen bestehenden loadObj Loader
            obj importedMesh = loadObj(objPath, mtlString, {0.0f, 0.0f, 5.0f});

            importedMesh.pos = { 0.0f, 0.0f, 5.0f };

            scene.push_back(importedMesh);
            sceneNames.push_back(p.stem().string());
            ed.selectedIndex = (int)scene.size() - 1;
            ed.terminalLog = "[Import] Loaded " + p.filename().string() + (mtlString.empty() ? " (no .mtl)" : " + .mtl");
        }
    }

Spacing(); Spacing(); Separator(); Spacing();
TextDisabled("RENDER SETTINGS");
Spacing();
Checkbox("Show Hitboxes", &ed.showHitbox);
Checkbox("Auto-Rotate Cube", &ed.autorotate);
Spacing();
SetNextItemWidth(-1);
SliderFloat("##FOV", &ed.fov, 150.0f, 800.0f, "FOV: %.0f");
SetNextItemWidth(-1);
if (SliderInt("##MaxFPS", &ed.maxFps, 30, 240, "Max FPS: %d")) {
SetTargetFPS(ed.maxFps);
}
End();
}
// 5. Bottom Panel: Terminal (under Scene + Inspector)
inline void DrawTerminalPanel(EditorState& ed, const std::vector<obj>& scene, const Cam& cam, float x, float y, float w, float h) {
    using namespace ImGui;
    SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    SetNextWindowSize(ImVec2(w, h), ImGuiCond_Always);

    Begin("##Terminal", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
        DrawPanelHeader("[TERM]", "CONSOLE & STATS");
        TextColored(ImVec4(0.45f, 0.78f, 0.98f, 1.0f), "%s", ed.terminalLog.c_str());
        Spacing();
        TextDisabled("FPS: %d   |   Objects: %d   |   Camera: (%.2f, %.2f, %.2f)",
                     GetFPS(), (int)scene.size(), cam.x, cam.y, cam.z);
    End();
}

// Master UI layout with responsive font scaling and 8px card gaps
inline void DrawEditorUI(EditorState& ed, std::vector<obj>& scene, std::vector<std::string>& sceneNames, Cam& cam, RenderTexture2D& viewport, int sceneX, int sceneW, int sceneH, float toolbarH) {
    float gap = 8.0f;
    float screenW = (float)GetScreenWidth();
    float screenH = (float)GetScreenHeight();

    float uiScale = screenW / 1500.0f;
    if (uiScale < 0.75f) uiScale = 0.75f;
    if (uiScale > 1.35f) uiScale = 1.35f;
    ImGui::GetIO().FontGlobalScale = uiScale;

    float leftX = gap;
    float topY  = toolbarH + gap;
    float fullH = screenH - topY - gap;
    float leftW = (float)sceneX - (gap * 1.5f);

    float midX    = leftX + leftW + gap;
    float topH    = (float)sceneH - gap;
    float midW    = (float)sceneW - gap;
    float rightX  = midX + midW + gap;
    float rightW  = screenW - rightX - gap;

    float termY   = topY + topH + gap;
    float termW   = screenW - midX - gap;
    float termH   = screenH - termY - gap;

    DrawTopToolbar(ed, cam, screenW, toolbarH);
    DrawProjectFilesPanel(ed, scene, sceneNames, leftX, topY, leftW, fullH);
    DrawScenePanel(ed, viewport, midX, topY, midW, topH);
    DrawInspectorPanel(ed, scene, sceneNames, rightX, topY, rightW, topH);
    DrawTerminalPanel(ed, scene, cam, midX, termY, termW, termH);
}
