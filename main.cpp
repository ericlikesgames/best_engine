#include <vector>
#include <cmath>
#include <algorithm>
#include "raylib.h"
#include "triangles_functions.h"
#include "cam.h"
#include "mesh.h"
#include "objmesh.h"
#include "hitbox.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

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
        { 0.0f, 0.0f, 0.0f }
    };

    InitWindow(1500, 1200, "Best Engine - 3D Renderer");
    SetTargetFPS(60);
    DisableCursor();

    // Load external .obj and .mtl model
    obj customModel = loadObj(
        "model/model.obj",
        "model/model.mtl",
        {0.0f, 0.0f, 4.0f}
    );

    TraceLog(LOG_INFO, "MODEL CHECK -> Vertices: %i | Triangles: %i",
             (int)customModel.points.size(), (int)customModel.triangles.size());

    while (!WindowShouldClose()) {
        // Optional cube auto-rotation
        for (Vec3 &p : cube.points) {
            if (autorotate) {
                p = rotateY(p, 0.02f);
                p = rotateX(p, 0.01f);
            }
        }

        // First-person movement (WASD + Shift sprint)
        float speed = 0.08f;
        if (IsKeyDown(KEY_LEFT_SHIFT)) {
            speed += 0.03f;
        }

        if (IsKeyDown(KEY_W)) {
            cam.x -= sin(cam.yaw) * speed;
            cam.z += cos(cam.yaw) * speed;
        }
        if (IsKeyDown(KEY_S)) {
            cam.x += sin(cam.yaw) * speed;
            cam.z -= cos(cam.yaw) * speed;
        }
        if (IsKeyDown(KEY_D)) {
            cam.x += cos(cam.yaw) * speed;
            cam.z += sin(cam.yaw) * speed;
        }
        if (IsKeyDown(KEY_A)) {
            cam.x -= cos(cam.yaw) * speed;
            cam.z -= sin(cam.yaw) * speed;
        }

        // Toggle cursor lock to interact with UI buttons
        if (IsKeyPressed(KEY_TAB)) {
            if (IsCursorHidden()) EnableCursor();
            else DisableCursor();
        }

        // Jump and gravity physics
        if (IsKeyPressed(KEY_SPACE) && cam.isGrounded) {
            cam.isGrounded = false;
            cam.velocityY = -0.22f;
        }

        cam.velocityY += 0.012f;
        cam.y += cam.velocityY;

        if (cam.y > 0.0f) {
            cam.y = 0.0f;
            cam.velocityY = 0.0f;
            cam.isGrounded = true;
        }

        // Mouse look when cursor is locked
        if (IsCursorHidden()) {
            Vector2 mouseDelta = GetMouseDelta();
            cam.yaw -= mouseDelta.x * sensitivity;
            cam.pitch -= mouseDelta.y * sensitivity;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        drawGrid(cam, fov);

        // Collect scene objects and sort back-to-front (Painter's Algorithm)
        std::vector<obj> scene = { cube, pyramid, customModel };
        std::sort(scene.begin(), scene.end(), [&](const obj& a, const obj& b) {
            return toCameraSpace(a.pos, cam).z > toCameraSpace(b.pos, cam).z;
        });

        // Render meshes and optional debug hitboxes
        for (obj& o : scene) {
            drawMesh(o, cam, fov);
            if (showHitbox) {
                drawHitbox(gethitbox(o), cam, fov);
            }
        }

        // Debug UI button
        if (GuiButton({20, 20, 150, 35}, showHitbox ? "Disable Hitbox" : "Enable Hitbox")) {
            showHitbox = !showHitbox;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
