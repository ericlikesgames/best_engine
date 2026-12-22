#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <cmath>
#include <algorithm>
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "triangles_functions.h"
#include "cam.h"
#include "mesh.h"
#include "objmesh.h"
#include "hitbox.h"

using namespace ImGui;
namespace fs = std::filesystem;

// Modern Unity-inspired dark theme with clean spacing and subtle borders
void ApplyModernUnityTheme() {
    ImGuiStyle& s = GetStyle();
    s.WindowRounding    = 0.0f;
    s.ChildRounding     = 6.0f;
    s.FrameRounding     = 5.0f;
    s.GrabRounding      = 4.0f;
    s.PopupRounding     = 6.0f;
    s.ScrollbarRounding = 6.0f;

    s.WindowPadding     = ImVec2(12.0f, 10.0f);
    s.FramePadding      = ImVec2(8.0f, 5.0f);
    s.ItemSpacing       = ImVec2(8.0f, 7.0f);
    s.WindowBorderSize  = 1.0f;
    s.FrameBorderSize   = 0.0f;

    ImVec4* c = s.Colors;
    c[ImGuiCol_Text]                 = ImVec4(0.88f, 0.89f, 0.91f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.52f, 0.55f, 1.00f);
    c[ImGuiCol_WindowBg]             = ImVec4(0.15f, 0.15f, 0.16f, 1.00f); // Calm dark gray
    c[ImGuiCol_ChildBg]              = ImVec4(0.12f, 0.12f, 0.13f, 1.00f);
    c[ImGuiCol_Border]               = ImVec4(0.08f, 0.08f, 0.09f, 1.00f);
    c[ImGuiCol_FrameBg]              = ImVec4(0.10f, 0.10f, 0.11f, 1.00f); // Input fields
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.18f, 0.19f, 0.21f, 1.00f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.22f, 0.23f, 0.26f, 1.00f);
    c[ImGuiCol_TitleBg]              = ImVec4(0.11f, 0.11f, 0.12f, 1.00f); // Panel title bar
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.11f, 0.11f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarBg]          = ImVec4(0.11f, 0.11f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarGrab]        = ImVec4(0.26f, 0.27f, 0.29f, 1.00f);
    c[ImGuiCol_CheckMark]            = ImVec4(0.26f, 0.59f, 0.98f, 1.00f); // Subtle blue accent
    c[ImGuiCol_SliderGrab]           = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_SliderGrabActive]     = ImVec4(0.36f, 0.66f, 1.00f, 1.00f);
    c[ImGuiCol_Button]               = ImVec4(0.21f, 0.22f, 0.24f, 1.00f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.28f, 0.29f, 0.32f, 1.00f);
    c[ImGuiCol_ButtonActive]         = ImVec4(0.22f, 0.49f, 0.82f, 1.00f);
    c[ImGuiCol_Header]               = ImVec4(0.20f, 0.42f, 0.68f, 0.85f); // Selection highlight
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.24f, 0.48f, 0.76f, 0.90f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_Separator]            = ImVec4(0.22f, 0.23f, 0.25f, 1.00f);
}

// Helper to create a built-in cube mesh
obj CreateCube(Vec3 pos) {
    return {
        {
            {-1.0f, -1.0f, -1.0f}, { 1.0f, -1.0f, -1.0f}, { 1.0f,  1.0f, -1.0f}, {-1.0f,  1.0f, -1.0f},
            {-1.0f, -1.0f,  1.0f}, { 1.0f, -1.0f,  1.0f}, { 1.0f,  1.0f,  1.0f}, {-1.0f,  1.0f,  1.0f}
        },
        {
            {0, 2, 1, RED},    {0, 3, 2, RED},
            {5, 7, 4, BLUE},   {5, 6, 7, BLUE},
            {4, 3, 0, GREEN},  {4, 7, 3, GREEN},
            {1, 6, 5, YELLOW}, {1, 2, 6, YELLOW},
            {4, 1, 5, ORANGE}, {4, 0, 1, ORANGE},
            {3, 6, 2, PURPLE}, {3, 7, 6, PURPLE}
        },
        pos
    };
}

// Helper to create a built-in pyramid mesh
obj CreatePyramid(Vec3 pos) {
    return {
        {
            { 0.0f, -1.0f,  0.0f},
            {-1.0f,  1.0f, -1.0f},
            { 1.0f,  1.0f, -1.0f},
            { 1.0f,  1.0f,  1.0f},
            {-1.0f,  1.0f,  1.0f}
        },
        {
            {0, 1, 2, GOLD},
            {0, 2, 3, ORANGE},
            {0, 3, 4, RED},
            {0, 4, 1, YELLOW}
        },
        pos
    };
}

int main() {
    float fov = 400.0f;
    bool isPlaying = true;
    bool autorotate = false;
    bool showHitbox = false;
    int selectedIndex = 0;
    Cam cam;
    float sensitivity = 0.003f;

    std::vector<obj> scene = { CreateCube({-3.5f, 0.0f, 0.0f}), CreatePyramid({3.5f, 0.0f, 0.0f}) };
    std::vector<std::string> sceneNames = { "Cube", "Pyramid" };

    bool showCodeEditor = false;
    std::string openedFilePath = "";
    char fileBuffer[32768] = "";
    std::string terminalLog = "[Prism Engine] Ready. Press TAB to lock/unlock cursor.";

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1500, 1000, "Prism Engine");
    SetTargetFPS(60);
    DisableCursor();

    rlImGuiSetup(true);
    GetIO().Fonts->Clear();
    // Load crisp macOS system font instead of blocky pixel font
    if (fs::exists("/System/Library/Fonts/Helvetica.ttc")) {
        GetIO().Fonts->AddFontFromFileTTF("/System/Library/Fonts/Helvetica.ttc", 17.0f);
    } else {
        GetIO().Fonts->AddFontDefaultBitmap();
    }
    ApplyModernUnityTheme();

    RenderTexture2D viewport = LoadRenderTexture(900, 640);

    while (!WindowShouldClose()) {
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        float toolbarH = 38.0f;
        int sceneW = (int)(screenW * 0.60f);
        int sceneH = (int)((screenH - toolbarH) * 0.68f);
        int sceneX = (screenW - sceneW) / 2;

        // Resize the off-screen render texture dynamically when the window changes size
        if (sceneW > 0 && sceneH > 0 && (sceneW != viewport.texture.width || sceneH != viewport.texture.height)) {
            UnloadRenderTexture(viewport);
            viewport = LoadRenderTexture(sceneW, sceneH);
        }

        // Optional rotation on the first scene object while playing
        if (isPlaying && autorotate && !scene.empty()) {
            for (Vec3 &p : scene[0].points) {
                p = rotateY(p, 0.02f);
                p = rotateX(p, 0.01f);
            }
        }

        // First-person camera movement and mouse look (only when cursor is locked)
        if (IsCursorHidden()) {
            float speed = 0.08f;
            if (IsKeyDown(KEY_LEFT_SHIFT)) speed += 0.03f;

            if (IsKeyDown(KEY_W)) { cam.x -= sin(cam.yaw) * speed; cam.z += cos(cam.yaw) * speed; }
            if (IsKeyDown(KEY_S)) { cam.x += sin(cam.yaw) * speed; cam.z -= cos(cam.yaw) * speed; }
            if (IsKeyDown(KEY_D)) { cam.x += cos(cam.yaw) * speed; cam.z += sin(cam.yaw) * speed; }
            if (IsKeyDown(KEY_A)) { cam.x -= cos(cam.yaw) * speed; cam.z -= sin(cam.yaw) * speed; }

            Vector2 mouseDelta = GetMouseDelta();
            cam.yaw -= mouseDelta.x * sensitivity;
            cam.pitch -= mouseDelta.y * sensitivity;
        }

        // Toggle cursor lock to interact with editor panels
        if (IsKeyPressed(KEY_TAB)) {
            if (IsCursorHidden()) EnableCursor();
            else DisableCursor();
        }

        // Jump and gravity physics while simulation is playing
        if (isPlaying) {
            if (IsKeyPressed(KEY_SPACE) && cam.isGrounded) {
                cam.isGrounded = false;
                cam.velocityY = -0.22f;
            }
            cam.velocityY += 0.012f;
            cam.y += cam.velocityY;
            if (cam.y > 0.0f) { cam.y = 0.0f; cam.velocityY = 0.0f; cam.isGrounded = true; }
        }

        // 1. Render 3D scene onto the off-screen viewport texture
        BeginTextureMode(viewport);
            ClearBackground({18, 19, 21, 255}); // Dark charcoal viewport background
            drawGrid(cam, fov);

            std::vector<int> drawOrder(scene.size());
            for (int i = 0; i < (int)scene.size(); i++) drawOrder[i] = i;
            std::sort(drawOrder.begin(), drawOrder.end(), [&](int a, int b) {
                return toCameraSpace(scene[a].pos, cam).z > toCameraSpace(scene[b].pos, cam).z;
            });

            for (int idx : drawOrder) {
                drawMesh(scene[idx], cam, fov);
                if (showHitbox && !scene[idx].points.empty()) {
                    drawHitbox(gethitbox(scene[idx]), cam, fov);
                }
            }
        EndTextureMode();

        // 2. Render Editor UI
        BeginDrawing();
            ClearBackground({24, 24, 26, 255});
            rlImGuiBegin();

            // --- TOP TOOLBAR (Play / Pause / Camera Reset) ---
            SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
            SetNextWindowSize(ImVec2((float)screenW, toolbarH), ImGuiCond_Always);
            PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10, 5));
            Begin("##Toolbar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
                TextDisabled("PRISM ENGINE");
                SameLine((screenW * 0.5f) - 70.0f);
                if (Button(isPlaying ? "Pause" : "Play", ImVec2(65, 26))) {
                    isPlaying = !isPlaying;
                    terminalLog = isPlaying ? "[Engine] Simulation resumed" : "[Engine] Simulation paused";
                }
                SameLine();
                if (Button("Reset Cam", ImVec2(85, 26))) {
                    cam = Cam();
                    terminalLog = "[Camera] Reset to origin";
                }
            End();
            PopStyleVar();

            // --- LEFT PANEL: Hierarchy & Project Files ---
            SetNextWindowPos(ImVec2(0.0f, toolbarH), ImGuiCond_Always);
            SetNextWindowSize(ImVec2((float)sceneX, (float)sceneH), ImGuiCond_Always);
            Begin("Hierarchy", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
                TextDisabled("SCENE OBJECTS");
                Spacing();
                for (int i = 0; i < (int)scene.size(); i++) {
                    if (Selectable(("  " + sceneNames[i] + "##obj" + std::to_string(i)).c_str(), selectedIndex == i)) {
                        selectedIndex = i;
                        showCodeEditor = false;
                    }
                }

                Spacing(); Spacing();
                Separator();
                Spacing();

                TextDisabled("PROJECT FILES");
                Spacing();
                if (fs::exists(".")) {
                    for (const auto& entry : fs::directory_iterator(".")) {
                        std::string fileName = entry.path().filename().string();
                        if (fileName[0] == '.' || entry.is_directory()) continue;

if (Selectable(("  " + fileName).c_str(), openedFilePath == entry.path().string() && showCodeEditor)) {
openedFilePath = entry.path().string();
std::ifstream inFile(openedFilePath);
std::stringstream ss;
ss << inFile.rdbuf();
std::string content = ss.str();
strncpy(fileBuffer, content.c_str(), sizeof(fileBuffer) - 1);
fileBuffer[sizeof(fileBuffer) - 1] = '\0';
showCodeEditor = true;
terminalLog = "[Editor] Opened " + fileName;
}
}
}
End();
// --- CENTER PANEL: 3D Viewport OR Code Editor ---
SetNextWindowPos(ImVec2((float)sceneX, toolbarH), ImGuiCond_Always);
SetNextWindowSize(ImVec2((float)sceneW, (float)sceneH), ImGuiCond_Always);
if (!showCodeEditor) {
PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
Begin("Scene", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
rlImGuiImageRenderTexture(&viewport);
End();
PopStyleVar();
} else {
Begin("Code Editor", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
Text("File: %s", openedFilePath.c_str());
SameLine();
if (Button("Save")) {
std::ofstream outFile(openedFilePath);
outFile << fileBuffer;
terminalLog = "[Editor] Saved " + openedFilePath;
}
SameLine();
if (Button("Close Editor")) {
showCodeEditor = false;
}
Separator();
InputTextMultiline("##source", fileBuffer, sizeof(fileBuffer), ImVec2(-1, -1));
End();
}
// --- RIGHT PANEL: Inspector ---
float rightX = (float)(sceneX + sceneW);
float rightW = (float)(screenW - (sceneX + sceneW));
SetNextWindowPos(ImVec2(rightX, toolbarH), ImGuiCond_Always);
SetNextWindowSize(ImVec2(rightW, (float)sceneH), ImGuiCond_Always);
Begin("Inspector", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
if (selectedIndex >= 0 && selectedIndex < (int)scene.size()) {
TextDisabled("TRANSFORM");
Spacing();
Text("Name:  %s", sceneNames[selectedIndex].c_str());
DragFloat3("Position", &scene[selectedIndex].pos.x, 0.1f);
}
Spacing(); Spacing();
Separator();
Spacing();
TextDisabled("CREATE OBJECT");
Spacing();
if (Button("+ Cube", ImVec2(95, 28))) {
scene.push_back(CreateCube({0.0f, 0.0f, 4.0f}));
sceneNames.push_back("Cube " + std::to_string(scene.size()));
selectedIndex = (int)scene.size() - 1;
terminalLog = "[Scene] Added Cube";
}
SameLine();
if (Button("+ Pyramid", ImVec2(105, 28))) {
scene.push_back(CreatePyramid({0.0f, 0.0f, 4.0f}));
sceneNames.push_back("Pyramid " + std::to_string(scene.size()));
selectedIndex = (int)scene.size() - 1;
terminalLog = "[Scene] Added Pyramid";
}
Spacing(); Spacing();
Separator();
Spacing();
TextDisabled("RENDER SETTINGS");
Spacing();
Checkbox("Show Hitboxes", &showHitbox);
Checkbox("Auto-Rotate Cube", &autorotate);
SliderFloat("FOV", &fov, 150.0f, 800.0f);
End();
// --- BOTTOM PANEL: Console ---
float bottomY = toolbarH + sceneH;
SetNextWindowPos(ImVec2(0.0f, bottomY), ImGuiCond_Always);
SetNextWindowSize(ImVec2((float)screenW, (float)(screenH - bottomY)), ImGuiCond_Always);
Begin("Console", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
TextColored(ImVec4(0.45f, 0.78f, 0.98f, 1.0f), "%s", terminalLog.c_str());
Spacing();
Separator();
Spacing();
TextDisabled("FPS: %d   |   Objects: %d   |   Camera: (%.2f, %.2f, %.2f)",
GetFPS(), (int)scene.size(), cam.x, cam.y, cam.z);
End();
rlImGuiEnd();
EndDrawing();
}
UnloadRenderTexture(viewport);
rlImGuiShutdown();
CloseWindow();
return 0;
}
