// Camera state, projection, and 3D line helpers


#pragma once
#include "triangles_functions.h"

struct Cam {
    float x = 0.0f;
    float y = 0.0f;
    float z = -4.0f;
    float yaw = 0.0f;
    float pitch = 0.0f;
    float velocityY = 0.0f;
    bool isGrounded = true;
};

Vec3 toCameraSpace(Vec3 p, Cam cam) {
    Vec3 rel = { p.x - cam.x, p.y - cam.y, p.z - cam.z };
    rel =  rotateY(rel, -cam.yaw);
    rel =  rotateX(rel, -cam.pitch);
    return rel;
}

Vector2 project(Vec3 p, Cam cam, float fov) {
    Vec3 rel = toCameraSpace(p, cam);

    if (rel.z <= 0.1f) return {-1000, -1000};
    float screenX = (rel.x / rel.z) * fov + 750.0f;
    float screenY = (rel.y / rel.z) * fov + 600.0f;
    return {screenX, screenY};
}
void DrawLine3d(Vec3 a, Vec3 b, Cam cam, float fov, Color color) {
    if (toCameraSpace(a, cam).z <= 0.2f || toCameraSpace(b, cam).z <= 0.2f) {
        return;
    }
    DrawLineV(project(a, cam, fov), project(b, cam, fov), color);
}
void drawGrid(Cam cam, float fov) {
    float floorY = 1.0f;

    for (int x = -50; x < 10; x++) {
        for (int z = -50; z < 10; z++) {
            DrawLine3d({(float)x, floorY, (float)z}, {(float)x, floorY, (float)(z + 1)}, cam, fov, DARKGRAY);
            DrawLine3d({(float)x, floorY, (float)z}, {(float)(x + 1), floorY, (float)z}, cam, fov, DARKGRAY);
        }
    }
}
