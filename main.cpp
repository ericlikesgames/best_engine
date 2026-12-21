#include <vector>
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

int main() {
    float fov = 400.0f;
    bool autorotate = false;
    bool showHitbox = false;
    Cam cam;
    float sensitivity = 0.003f;

    // Define built-in pyramid mesh
    obj pyramid = {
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
        { 3.5f, 0.0f, 0.0f }
    };

    // Define built-in cube mesh
    obj cube = {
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
        { -3.5f, 0.0f, 0.0f }
    };

    // Allow window resizing and macOS fullscreen button
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1500, 1000, "Best Engine - Editor");
    SetTargetFPS(60);
    DisableCursor();

    // Initialize ImGui (with Retina font fix for macOS)
    rlImGuiSetup(true);
    GetIO().Fonts->Clear();
    GetIO().Fonts->AddFontDefaultBitmap();

    RenderTexture2D viewport = LoadRenderTexture(900, 680);

    while (!WindowShouldClose()) {
        // Calculate dynamic top-center Scene size (60% width, 68% height)
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        int sceneW = (int)(screenW * 0.60f);
        int sceneH = (int)(screenH * 0.68f);
        int sceneX = (screenW - sceneW) / 2;

        // Resize the 3D render texture automatically when the window resizes
        if (sceneW > 0 && sceneH > 0 && (sceneW != viewport.texture.width || sceneH != viewport.texture.height)) {
            UnloadRenderTexture(viewport);
            viewport = LoadRenderTexture(sceneW, sceneH);
        }

        // Optional cube auto-rotation
        for (Vec3 &p : cube.points) {
            if (autorotate) {
                p = rotateY(p, 0.02f);
                p = rotateX(p, 0.01f);
            }
        }

        // First-person movement (WASD + Shift sprint)
        float speed = 0.08f;
        if (IsKeyDown(KEY_LEFT_SHIFT)) speed += 0.03f;

        if (IsKeyDown(KEY_W)) { cam.x -= sin(cam.yaw) * speed; cam.z += cos(cam.yaw) * speed; }
        if (IsKeyDown(KEY_S)) { cam.x += sin(cam.yaw) * speed; cam.z -= cos(cam.yaw) * speed; }
        if (IsKeyDown(KEY_D)) { cam.x += cos(cam.yaw) * speed; cam.z += sin(cam.yaw) * speed; }
        if (IsKeyDown(KEY_A)) { cam.x -= cos(cam.yaw) * speed; cam.z -= sin(cam.yaw) * speed; }

        if (IsKeyPressed(KEY_TAB)) {
            if (IsCursorHidden()) EnableCursor();
            else DisableCursor();
        }

        if (IsKeyPressed(KEY_SPACE) && cam.isGrounded) {
            cam.isGrounded = false;
            cam.velocityY = -0.22f;
        }
        cam.velocityY += 0.012f;
        cam.y += cam.velocityY;
        if (cam.y > 0.0f) { cam.y = 0.0f; cam.velocityY = 0.0f; cam.isGrounded = true; }

        if (IsCursorHidden()) {
            Vector2 mouseDelta = GetMouseDelta();
            cam.yaw -= mouseDelta.x * sensitivity;
            cam.pitch -= mouseDelta.y * sensitivity;
        }

        // 1. Render 3D scene onto the virtual viewport canvas
        BeginTextureMode(viewport);
            ClearBackground(BLACK);
            drawGrid(cam, fov);

            std::vector<obj> scene = { cube, pyramid };
            std::sort(scene.begin(), scene.end(), [&](const obj& a, const obj& b) {
                return toCameraSpace(a.pos, cam).z > toCameraSpace(b.pos, cam).z;
            });

            for (obj& o : scene) {
                drawMesh(o, cam, fov);
                if (showHitbox && !o.points.empty()) {
                    drawHitbox(gethitbox(o), cam, fov);
                }
            }
        EndTextureMode();

        // 2. Render Editor background + responsive top-center Scene
        BeginDrawing();
            ClearBackground({28, 28, 30, 255});
            rlImGuiBegin();

            SetNextWindowPos(ImVec2((float)sceneX, 0.0f), ImGuiCond_Always);
            SetNextWindowSize(ImVec2((float)sceneW, (float)sceneH), ImGuiCond_Always);

            PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
            PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
            Begin("Scene", nullptr,
                  ImGuiWindowFlags_NoTitleBar |
                  ImGuiWindowFlags_NoResize |
                  ImGuiWindowFlags_NoMove |
                  ImGuiWindowFlags_NoCollapse |
                  ImGuiWindowFlags_NoScrollbar |
                  ImGuiWindowFlags_NoScrollWithMouse);

                rlImGuiImageRenderTexture(&viewport);

            End();
            PopStyleVar(2);

            rlImGuiEnd();
        EndDrawing();
    }

    UnloadRenderTexture(viewport);
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
