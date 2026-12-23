#pragma once
#include "mesh.h"

inline obj CreateCube(Vec3 pos) {
    return {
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
        pos
    };
}

inline obj CreatePyramid(Vec3 pos) {
    return {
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
        pos
    };
}
