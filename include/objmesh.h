#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include "mesh.h"
using namespace std;

map<string, Color> loadMtl(string filename) {
    map<string, Color> farben;
    ifstream file(filename);
    string line;
    string aktuellerName;

    while (getline(file, line)) {
        stringstream ss(line);
        string prefix;
        ss >> prefix;

        if (prefix == "newmtl") {
            ss >> aktuellerName;
        }
        else if (prefix == "Kd") {
            float r, g, b;
            if (ss >> r >> g >> b) {
                farben[aktuellerName] = {
                    (unsigned char)(r * 255),
                    (unsigned char)(g * 255),
                    (unsigned char)(b * 255),
                    255
                };
            }
        }
    }
    return farben; // <--- DIESES return verhindert SIGILL!
}

obj loadObj(string objPath, string mtlPath, Vec3 pos) {
    obj neuesObjekt;
    neuesObjekt.pos = pos;

    map<string, Color> farben = loadMtl(mtlPath);
    Color aktuellerPinsel = WHITE;

    ifstream file(objPath);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string prefix;
        ss >> prefix;

        if (prefix == "v") {
            float x, y, z;
            if (ss >> x >> y >> z) {
                neuesObjekt.points.push_back({x, -y, z});
            }
        }
        else if (prefix == "usemtl") {
            string matName;
            if (ss >> matName && farben.count(matName)) {
                aktuellerPinsel = farben[matName];
            }
        }
        else if (prefix == "f") {
            string s1, s2, s3;
            if (ss >> s1 >> s2 >> s3) {
                try {
                    int a = stoi(s1) - 1;
                    int b = stoi(s2) - 1;
                    int c = stoi(s3) - 1;

                    
                    neuesObjekt.triangles.push_back({a, c, b, aktuellerPinsel});
                } catch (...) {}
            }
        }
    }

    return neuesObjekt;
}
