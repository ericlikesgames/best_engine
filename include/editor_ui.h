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
#include "primitives.h"

namespace fs = std::filesystem;

struct EditorState {
    float fov = 400.0f;
    int maxFps = 60;
    bool isPlaying = true;
    bool autorotate = false;
    bool showHitbox = false;
    int selectedIndex = 0;

    bool showCodeEditor = false;
    std::string openedFilePath = "";
    char fileBuffer[32768] = "";
    std::string terminalLog = "[Prism Engine] Ready. Press TAB to lock/unlock mouse.";
};

inline void DrawEditorUI(EditorState& ed, std::vector<obj>& scene, std::vector<std::string>& sceneNames, Cam& cam, RenderTexture2D& viewport, int sceneX, int sceneW, int sceneH, float toolbarH) {
    using namespace ImGui;
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();
    float rightX = (float)(sceneX + sceneW);
    float rightW = (float)(screenW - (sceneX + sceneW));

    // --- TOP TOOLBAR ---
    SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    SetNextWindowSize(ImVec2((float)screenW, toolbarH), ImGuiCond_Always);
    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10, 5));
    Begin("##Toolbar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
        TextDisabled("PRISM ENGINE");
        SameLine((screenW * 0.5f) - 70.0f);
        if (Button(ed.isPlaying ? "Pause" : "Play", ImVec2(65, 26))) {
            ed.isPlaying = !ed.isPlaying;
            ed.terminalLog = ed.isPlaying ? "[Engine] Simulation resumed" : "[Engine] Simulation paused";
        }
        SameLine();
        if (Button("Reset Cam", ImVec2(85, 26))) {
            cam = Cam();
            ed.terminalLog = "[Camera] Reset to origin";
        }
    End();
    PopStyleVar();

    // --- LEFT PANEL: Hierarchy & Files ---
    SetNextWindowPos(ImVec2(0.0f, toolbarH), ImGuiCond_Always);
    SetNextWindowSize(ImVec2((float)sceneX, (float)sceneH), ImGuiCond_Always);
    Begin("Hierarchy", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
        TextDisabled("SCENE OBJECTS");
        Spacing();
        for (int i = 0; i < (int)scene.size(); i++) {
            if (Selectable(("  " + sceneNames[i] + "##obj" + std::to_string(i)).c_str(), ed.selectedIndex == i)) {
                ed.selectedIndex = i;
                ed.showCodeEditor = false;
            }
        }
        Spacing(); Spacing(); Separator(); Spacing();
        TextDisabled("PROJECT FILES");
        Spacing();
        if (fs::exists(".")) {
            for (const auto& entry : fs::directory_iterator(".")) {
                std::string fileName = entry.path().filename().string();
                if (fileName[0] == '.' || entry.is_directory()) continue;

                if (Selectable(("  " + fileName).c_str(), ed.openedFilePath == entry.path().string() && ed.showCodeEditor)) {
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

    // --- CENTER PANEL: 3D Scene OR Code Editor ---
    SetNextWindowPos(ImVec2((float)sceneX, toolbarH), ImGuiCond_Always);
    SetNextWindowSize(ImVec2((float)sceneW, (float)sceneH), ImGuiCond_Always);
    if (!ed.showCodeEditor) {
        PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        Begin("Scene", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
            rlImGuiImageRenderTexture(&viewport);
        End();
        PopStyleVar();
    } else {
        Begin("Code Editor", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
            Text("File: %s", ed.openedFilePath.c_str());
            SameLine();
            if (Button("Save")) {
                std::ofstream outFile(ed.openedFilePath);
                outFile << ed.fileBuffer;
                ed.terminalLog = "[Editor] Saved " + ed.openedFilePath;
            }
            SameLine();
            if (Button("Close Editor")) {
                ed.showCodeEditor = false;
            }
            Separator();
            InputTextMultiline("##source", ed.fileBuffer, sizeof(ed.fileBuffer), ImVec2(-1, -1));
        End();
    }

    // --- RIGHT PANEL: Inspector (full height down to bottom) ---
    SetNextWindowPos(ImVec2(rightX, toolbarH), ImGuiCond_Always);
    SetNextWindowSize(ImVec2(rightW, (float)(screenH - toolbarH)), ImGuiCond_Always);
    Begin("Inspector", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
        if (ed.selectedIndex >= 0 && ed.selectedIndex < (int)scene.size()) {
            TextDisabled("TRANSFORM");
            Spacing();
            Text("Name:  %s", sceneNames[ed.selectedIndex].c_str());
            DragFloat3("Position", &scene[ed.selectedIndex].pos.x, 0.1f);
        }
        Spacing(); Spacing(); Separator(); Spacing();
        TextDisabled("CREATE OBJECT");
        Spacing();
        if (Button("+ Cube", ImVec2(95, 28))) {
            scene.push_back(CreateCube({0.0f, 0.0f, 4.0f}));
            sceneNames.push_back("Cube " + std::to_string(scene.size()));
            ed.selectedIndex = (int)scene.size() - 1;
            ed.terminalLog = "[Scene] Added Cube";
        }
        SameLine();
        if (Button("+ Pyramid", ImVec2(105, 28))) {
            scene.push_back(CreatePyramid({0.0f, 0.0f, 4.0f}));
            sceneNames.push_back("Pyramid " + std::to_string(scene.size()));
            ed.selectedIndex = (int)scene.size() - 1;
            ed.terminalLog = "[Scene] Added Pyramid";
        }
        Spacing(); Spacing(); Separator(); Spacing();
        TextDisabled("RENDER SETTINGS");
        Spacing();
        Checkbox("Show Hitboxes", &ed.showHitbox);
        Checkbox("Auto-Rotate Cube", &ed.autorotate);
        SliderFloat("FOV", &ed.fov, 150.0f, 800.0f);
        Spacing();
        if (SliderInt("Max FPS", &ed.maxFps, 30, 240)) {
            SetTargetFPS(ed.maxFps);
        }
    End();

    // --- BOTTOM PANEL: Console ---
    float bottomY = toolbarH + sceneH;
    SetNextWindowPos(ImVec2(0.0f, bottomY), ImGuiCond_Always);
    SetNextWindowSize(ImVec2((float)screenW - rightW, (float)(screenH - bottomY)), ImGuiCond_Always);
    Begin("Console", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
        TextColored(ImVec4(0.45f, 0.78f, 0.98f, 1.0f), "%s", ed.terminalLog.c_str());
        Spacing(); Separator(); Spacing();
        TextDisabled("FPS: %d   |   Objects: %d   |   Camera: (%.2f, %.2f, %.2f)",
                     GetFPS(), (int)scene.size(), cam.x, cam.y, cam.z);
    End();
}
