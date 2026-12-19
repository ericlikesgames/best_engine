// Core 3D vector, triangle, and mesh structures
#pragma once
#include <vector>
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

Vec3 addPos(Vec3 p, Vec3 pos) {
    return {p.x + pos.x, p.y + pos.y, p.z + pos.z};
}

void drawMesh(obj &obj, Cam cam, float fov) {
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
    } // <-- Diese Klammer schliesst die erste Schleife sauber ab!

    // 2. Filter visible front-facing triangles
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

        float avgZ = cp[t.a].z + cp[t.b].z + cp[t.c].z;
        visible.push_back({t.a, t.b, t.c, avgZ, t.color});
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
