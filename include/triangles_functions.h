 // Math transforms, grid rendering, and scene drawing utilities



#pragma once
#include <cmath>
#include "raylib.h"

struct Vec3 {
    float x, y, z;
};

struct Triangle {
    int a, b, c;
    Color color;
};

Vec3 rotateY(Vec3 p, float angle) {
    float newX = p.x * cos(angle) - p.z * sin(angle);
    float newZ = p.x * sin(angle) + p.z * cos(angle);
    return {newX, p.y, newZ};
}

Vec3 rotateX(Vec3 p, float angle) {
    float newY = p.y * cos(angle) - p.z * sin(angle);
    float newZ = p.y * sin(angle) + p.z * cos(angle);
    return {p.x, newY, newZ};
}
