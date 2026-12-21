Prism Engine

Hello fellow game developers! I proudly present Prism, my own 3D game engine and editor built from scratch in C++ and raylib.
It’s still a work in progress—so if you want to follow the journey of building a 3D engine and custom editor from the ground up, feel free to check out the project and try the app!

Features

• Custom 3D Software Renderer (Perspective projection, camera space transforms, painter's algorithm depth sorting, and 2D cross-product backface culling)
• Custom Editor UI powered by Dear ImGui & rlImGui with a responsive 3D Viewport
• First-Person Camera Controller (WASD movement, sprint, jump & gravity physics, mouse look)
• Wavefront .obj & .mtl Model Loader with material dictionary and height-based shading
• 3D Bounding Boxes (Hitbox) for collision and debug visualization

How to Download & Run


Option 1: macOS Desktop App (No Coding Required)

1. Go to the Releases section on the right side of this page and download Prism_macOS.zip.
2. Extract the ZIP archive.
3. Right-click Prism.app and select Open on the first launch (required by macOS for unsigned indie apps).

Option 2: Build from Source

1. Click the green <> Code button at the top of this page and select Download ZIP (or clone the repository).
2. Open the folder in CLion (or any C++20 IDE with CMake).
3. Build and run the BestEngine / Prism target—CMake will automatically fetch raylib, Dear ImGui, and rlImGui.

Copyright & Usage Restrictions

Copyright © 2026 Eric. All Rights Reserved.
You are welcome to view the source code and download the app for personal learning and inspiration only.
Strictly prohibited without explicit written permission from the author:
• Copying, redistributing, or re-uploading this source code or the compiled application.
• Publishing modified versions or claiming this work as your own.
• Any commercial use of this software or its source code.
