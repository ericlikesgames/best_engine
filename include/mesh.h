// Core 3D vector, triangle, and mesh structures


#pragma once
#include<vector>
#include "cam.h"
#include "triangles_functions.h"

struct obj {
    std::vector<Vec3> points;
    std::vector<Triangle> triangles;
    Vec3 pos;

};

Vec3 addPos(Vec3 p, Vec3 pos) {
    return {p.x + pos.x,p.y + pos.y,p.z + pos.z};
}

void drawMesh(obj &obj, Cam cam, float fov) {
    std::vector<Vec3> wp;
    for (Vec3 p  : obj.points) {
        wp.push_back(addPos(p, obj.pos));

    }
    for (int i = 0; i < obj.triangles.size(); i++) {
        for ( int j = i + 1;j < obj.triangles.size(); j++) {
            float z1 = toCameraSpace(wp[obj.triangles[i].a], cam).z
                     + toCameraSpace(wp[obj.triangles[i].b], cam).z
                     + toCameraSpace(wp[obj.triangles[i].c], cam).z;
            float z2 = toCameraSpace(wp[obj.triangles[j].a], cam).z
                     + toCameraSpace(wp[obj.triangles[j].b], cam).z
                     + toCameraSpace(wp[obj.triangles[j].c], cam).z;
            if (z1 < z2) {
                std::swap(obj.triangles[i], obj.triangles[j]);
            }
            }
        }
    for (const Triangle& t : obj.triangles) {
        if (toCameraSpace(wp[t.a], cam).z <= 0.2f ||
            toCameraSpace(wp[t.b], cam).z <= 0.2f ||
            toCameraSpace(wp[t.c], cam).z <= 0.2f) {
            continue;
            }

        DrawTriangle(project(wp[t.a], cam, fov), project(wp[t.b], cam, fov), project(wp[t.c], cam, fov), t.color);
    }
    }