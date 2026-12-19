#pragma once

#include "raylib.h"
#include <vector>
#include "mesh.h"
#include "triangles_functions.h"

// Axis-aligned bounding box in world space
struct hitbox {
  Vec3 min;
  Vec3 max;
};

// Compute the world-space bounding box from all vertices of an object
hitbox gethitbox(obj &o) {
  hitbox box;
  box.min = o.points[0];
  box.max = o.points[0];

  for (Vec3 p : o.points) {
    if (p.x < box.min.x) box.min.x = p.x;
    if (p.x > box.max.x) box.max.x = p.x;

    if (p.y < box.min.y) box.min.y = p.y;
    if (p.y > box.max.y) box.max.y = p.y;

    if (p.z < box.min.z) box.min.z = p.z;
    if (p.z > box.max.z) box.max.z = p.z;
  }

  box.min = addPos(box.min, o.pos);
  box.max = addPos(box.max, o.pos);
  return box;
}

// Draw all 12 edges of the hitbox using the 8 corner vertices
void drawHitbox(hitbox box, Cam cam, float fov) {
  // Bottom corners (y = min.y)
  Vec3 u1 = {box.min.x, box.min.y, box.min.z};
  Vec3 u2 = {box.max.x, box.min.y, box.min.z};
  Vec3 u3 = {box.max.x, box.min.y, box.max.z};
  Vec3 u4 = {box.min.x, box.min.y, box.max.z};

  // Top corners (y = max.y)
  Vec3 o1 = {box.min.x, box.max.y, box.min.z};
  Vec3 o2 = {box.max.x, box.max.y, box.min.z};
  Vec3 o3 = {box.max.x, box.max.y, box.max.z};
  Vec3 o4 = {box.min.x, box.max.y, box.max.z};

  // Bottom edges
  DrawLine3d(u1, u2, cam, fov, GREEN);
  DrawLine3d(u2, u3, cam, fov, GREEN);
  DrawLine3d(u3, u4, cam, fov, GREEN);
  DrawLine3d(u4, u1, cam, fov, GREEN);

  // Top edges
  DrawLine3d(o1, o2, cam, fov, GREEN);
  DrawLine3d(o2, o3, cam, fov, GREEN);
  DrawLine3d(o3, o4, cam, fov, GREEN);
  DrawLine3d(o4, o1, cam, fov, GREEN);

  // Vertical pillars
  DrawLine3d(u1, o1, cam, fov, GREEN);
  DrawLine3d(u2, o2, cam, fov, GREEN);
  DrawLine3d(u3, o3, cam, fov, GREEN);
  DrawLine3d(u4, o4, cam, fov, GREEN);
}
