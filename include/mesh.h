// Core 3D vector, triangle, and mesh structures
#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include "cam.h"
#include "triangles_functions.h"

struct obj {
    std::vector<Vec3> points;
    std::vector<Triangle> triangles;
    Vec3 pos;
};

struct RenderTri {
    int a, b, c;
    float avgZ;
    Color color;
};

inline Vec3 addPos(Vec3 p, Vec3 pos) {
    return {p.x + pos.x, p.y + pos.y, p.z + pos.z};
}

inline void drawMesh(obj &obj, Cam cam, float fov) {
    int nPoints = (int)obj.points.size();
    std::vector<Vec3> cp(nPoints);
    std::vector<Vector2> sp(nPoints);

    // 1. Project every vertex once
    for (int i = 0; i < nPoints; i++) {
        Vec3 wp = addPos(obj.points[i], obj.pos);
        cp[i] = toCameraSpace(wp, cam);
        if (cp[i].z > 0.2f) {
            sp[i] = project(wp, cam, fov);
        }
    }

    // Normalized sunlight direction (coming from top-front-right; -Y is UP in this engine)
    Vec3 lightDir = { 0.41f, -0.82f, -0.41f };

    // 2. Filter visible front-facing triangles & compute 3D lighting
    std::vector<RenderTri> visible;
    visible.reserve(obj.triangles.size());

    for (const Triangle& t : obj.triangles) {
        if (cp[t.a].z <= 0.2f || cp[t.b].z <= 0.2f || cp[t.c].z <= 0.2f) {
            continue;
        }
        Vector2 p1 = sp[t.a];
        Vector2 p2 = sp[t.b];
        Vector2 p3 = sp[t.c];

        float cross = (p2.x - p1.x) * (p3.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
        if (cross >= 0.0f) continue;

        // Calculate outward 3D surface normal
        Vec3 v1 = obj.points[t.a];
        Vec3 v2 = obj.points[t.b];
        Vec3 v3 = obj.points[t.c];

        Vec3 edge1 = { v2.x - v1.x, v2.y - v1.y, v2.z - v1.z };
        Vec3 edge2 = { v3.x - v1.x, v3.y - v1.y, v3.z - v1.z };

        Vec3 normal = {
            edge2.y * edge1.z - edge2.z * edge1.y,
            edge2.z * edge1.x - edge2.x * edge1.z,
            edge2.x * edge1.y - edge2.y * edge1.x
        };

        float len = std::sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
        if (len > 0.0001f) {
            normal.x /= len;
            normal.y /= len;
            normal.z /= len;
        }

        // Lambertian diffuse shading + 22% ambient shadow floor
        float dot = normal.x * lightDir.x + normal.y * lightDir.y + normal.z * lightDir.z;
        float intensity = std::max(0.22f, dot);

        Color shadedColor = {
            (unsigned char)(t.color.r * intensity),
            (unsigned char)(t.color.g * intensity),
            (unsigned char)(t.color.b * intensity),
            t.color.a
        };

        float avgZ = cp[t.a].z + cp[t.b].z + cp[t.c].z;
        visible.push_back({t.a, t.b, t.c, avgZ, shadedColor});
    }

    // 3. Sort visible triangles back-to-front
    std::sort(visible.begin(), visible.end(), [](const RenderTri& t1, const RenderTri& t2) {
        return t1.avgZ > t2.avgZ;
    });

    // 4. Draw all surviving triangles
    for (const RenderTri& t : visible) {
        DrawTriangle(sp[t.a], sp[t.b], sp[t.c], t.color);
    }
}
