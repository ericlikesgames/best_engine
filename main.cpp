#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <filesystem>
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "triangles_functions.h"
#include "cam.h"
#include "mesh.h"
#include "hitbox.h"
#include "primitives.h"
#include "editor_theme.h"
#include "editor_ui.h"

int main() {
    EditorState editor;
    Cam cam;
    float sensitivity = 0.003f;

    std::vector<obj> scene = { CreateCube({-3.5f, 0.0f, 0.0f}), CreatePyramid({3.5f, 0.0f, 0.0f}) };
    std::vector<std::string> sceneNames = { "Cube", "Pyramid" };

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1500, 1000, "Prism Engine");
    SetTargetFPS(editor.maxFps);
    DisableCursor();

    rlImGuiSetup(true);
    ImGui::GetIO().Fonts->Clear();
    if (std::filesystem::exists("/System/Library/Fonts/Helvetica.ttc")) {
        ImGui::GetIO().Fonts->AddFontFromFileTTF("/System/Library/Fonts/Helvetica.ttc", 17.0f);
    } else {
        ImGui::GetIO().Fonts->AddFontDefaultBitmap();
    }
    ApplyEditorTheme();

    RenderTexture2D viewport = LoadRenderTexture(900, 640);

    while (!WindowShouldClose()) {
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        float toolbarH = 38.0f;
        int sceneW = (int)(screenW * 0.60f);
        int sceneH = (int)((screenH - toolbarH) * 0.68f);
        int sceneX = (screenW - sceneW) / 2;

        if (sceneW > 0 && sceneH > 0 && (sceneW != viewport.texture.width || sceneH != viewport.texture.height)) {
            UnloadRenderTexture(viewport);
            viewport = LoadRenderTexture(sceneW, sceneH);
        }

        if (editor.isPlaying && editor.autorotate && !scene.empty()) {
            for (Vec3 &p : scene[0].points) {
                p = rotateY(p, 0.02f);
                p = rotateX(p, 0.01f);
            }
        }

        if (IsCursorHidden()) {
            float speed = 0.08f + (IsKeyDown(KEY_LEFT_SHIFT) ? 0.03f : 0.0f);
            if (IsKeyDown(KEY_W)) { cam.x -= sin(cam.yaw) * speed; cam.z += cos(cam.yaw) * speed; }
            if (IsKeyDown(KEY_S)) { cam.x += sin(cam.yaw) * speed; cam.z -= cos(cam.yaw) * speed; }
            if (IsKeyDown(KEY_D)) { cam.x += cos(cam.yaw) * speed; cam.z += sin(cam.yaw) * speed; }
            if (IsKeyDown(KEY_A)) { cam.x -= cos(cam.yaw) * speed; cam.z -= sin(cam.yaw) * speed; }

            Vector2 mouseDelta = GetMouseDelta();
            cam.yaw -= mouseDelta.x * sensitivity;
            cam.pitch -= mouseDelta.y * sensitivity;
        }

        if (IsKeyPressed(KEY_TAB)) {
            if (IsCursorHidden()) EnableCursor();
            else DisableCursor();
        }

        if (editor.isPlaying) {
            if (IsKeyPressed(KEY_SPACE) && cam.isGrounded) {
                cam.isGrounded = false;
                cam.velocityY = -0.22f;
            }
            cam.velocityY += 0.012f;
            cam.y += cam.velocityY;
            if (cam.y > 0.0f) { cam.y = 0.0f; cam.velocityY = 0.0f; cam.isGrounded = true; }
        }

        // 1. Render 3D Scene
        BeginTextureMode(viewport);
        ClearBackground({55, 57, 62, 255});
            drawGrid(cam, editor.fov);

            std::vector<int> drawOrder(scene.size());
            for (int i = 0; i < (int)scene.size(); i++) drawOrder[i] = i;
            std::sort(drawOrder.begin(), drawOrder.end(), [&](int a, int b) {
                return toCameraSpace(scene[a].pos, cam).z > toCameraSpace(scene[b].pos, cam).z;
            });

            for (int idx : drawOrder) {
                drawMesh(scene[idx], cam, editor.fov);
                if (editor.showHitbox && !scene[idx].points.empty()) {
                    drawHitbox(gethitbox(scene[idx]), cam, editor.fov);
                }
            }
        EndTextureMode();

        // 2. Render Editor UI
        // 2. Render Editor UI
        BeginDrawing();
        ClearBackground({68, 71, 78, 255}); // Helles Studio-Grau für deutliche Trennlinien
        rlImGuiBegin();
        DrawEditorUI(editor, scene, sceneNames, cam, viewport, sceneX, sceneW, sceneH, toolbarH);
        rlImGuiEnd();
        EndDrawing();

    }

    UnloadRenderTexture(viewport);
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
