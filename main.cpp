#include <vector>
#include <cmath>
#include "raylib.h"
#include "triangles_functions.h"
#include "include/cam.h"
#include "include/hitbox.h"
#include "include/mesh.h"
#include "include/objmesh.h"

int main() {
    float fov = 400.0f;
    bool autorotate = false;
    Cam cam;
    float sensitivity = 0.003f;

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




    InitWindow(1500, 1200, "Triangles");
    SetTargetFPS(60);
    DisableCursor();
    obj meinModell = loadObj(
       "/Users/Eric/CLionProjects/engine/model.obj",
       "/Users/Eric/CLionProjects/engine/model.mtl",
       {0.0f, 0.0f, 4.0f}
   );



    while (!WindowShouldClose()) {
        for (Vec3 &p : cube.points) {
            if (autorotate) {
                p = rotateY(p, 0.02f);
                p = rotateX(p, 0.01f);
            }
        }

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

        if (cam.y > 0.0f) {
            cam.y = 0.0f;
            cam.velocityY = 0.0f;
            cam.isGrounded = true;
        }

        if (IsCursorHidden()) {
            Vector2 mouseDelta = GetMouseDelta();
            cam.yaw -= mouseDelta.x * sensitivity;
            cam.pitch -= mouseDelta.y * sensitivity;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        drawGrid(cam, fov);
        drawMesh(meinModell, cam, fov);
        drawHitbox(gethitbox(meinModell), cam, fov);
        drawHitbox(gethitbox(cube), cam, fov);
        drawHitbox(gethitbox(pyramid), cam, fov);

        TraceLog(LOG_INFO, "MODEL CHECK -> Punkte: %i | Dreiecke: %i", (int)meinModell.points.size(), (int)meinModell.triangles.size());
        if (!meinModell.points.empty()) {
            TraceLog(LOG_INFO, "Erster Punkt: x=%f y=%f z=%f", meinModell.points[0].x, meinModell.points[0].y, meinModell.points[0].z);
        }

        // 1. Alle deine Objekte in eine Szenen-Liste packen:
        vector<obj> scene = { cube, pyramid, meinModell };

        // 2. Vor dem Malen nach Abstand zur Kamera sortieren (weiteste zuerst!):
        sort(scene.begin(), scene.end(), [&](const obj& a, const obj& b) {
            return toCameraSpace(a.pos, cam).z > toCameraSpace(b.pos, cam).z;
        });

        // 3. Alle der Reihe nach malen:
        for (obj& o : scene) {
            drawMesh(o, cam, fov);
        }


        EndDrawing();
    }

    CloseWindow();
    return 0;
}
