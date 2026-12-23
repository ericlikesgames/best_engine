#pragma once
#include "mesh.h"

inline obj CreateCube(Vec3 pos) {
    Color topShade   = {215, 218, 224, 255}; // Helles Studio-Grau (oben)
    Color frontShade = {175, 178, 185, 255}; // Mittleres Grau (vorne/hinten)
    Color sideShade  = {140, 144, 152, 255}; // Etwas dunkleres Grau (links/rechts)
    Color botShade   = {105, 108, 115, 255}; // Schatten-Grau (unten)

    return {
        {
            {-1.0f, -1.0f, -1.0f}, { 1.0f, -1.0f, -1.0f}, { 1.0f,  1.0f, -1.0f}, {-1.0f,  1.0f, -1.0f},
            {-1.0f, -1.0f,  1.0f}, { 1.0f, -1.0f,  1.0f}, { 1.0f,  1.0f,  1.0f}, {-1.0f,  1.0f,  1.0f}
        },
        {
                {0, 2, 1, frontShade}, {0, 3, 2, frontShade}, // Front
                {5, 7, 4, frontShade}, {5, 6, 7, frontShade}, // Back
                {4, 3, 0, sideShade},  {4, 7, 3, sideShade},  // Left
                {1, 6, 5, sideShade},  {1, 2, 6, sideShade},  // Right
                {4, 1, 5, topShade},   {4, 0, 1, topShade},   // Top
                {3, 6, 2, botShade},   {3, 7, 6, botShade}    // Bottom
        },
        pos
    };
}

inline obj CreatePyramid(Vec3 pos) {
    Color c1 = {205, 208, 215, 255};
    Color c2 = {175, 178, 185, 255};
    Color c3 = {145, 148, 155, 255};
    Color c4 = {120, 124, 132, 255};

    return {
        {
            { 0.0f, -1.0f,  0.0f},
            {-1.0f,  1.0f, -1.0f},
            { 1.0f,  1.0f, -1.0f},
            { 1.0f,  1.0f,  1.0f},
            {-1.0f,  1.0f,  1.0f}
        },
        {
                {0, 1, 2, c1},
                {0, 2, 3, c2},
                {0, 3, 4, c3},
                {0, 4, 1, c4}
        },
        pos
    };
}
