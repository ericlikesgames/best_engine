cmake_minimum_required(VERSION 3.20)
project(engine)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

# 1. Fetch and build raylib
set(RAYLIB_URL "https://github.com")
string(APPEND RAYLIB_URL "/raysan5/raylib/archive/refs/tags/5.5.tar.gz")

FetchContent_Declare(
        raylib
        URL ${RAYLIB_URL}
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

# 2. Fetch and build raygui
set(RAYGUI_URL "https://github.com")
string(APPEND RAYGUI_URL "/raysan5/raygui/archive/refs/tags/4.0.tar.gz")

FetchContent_Declare(
        raygui
        URL ${RAYGUI_URL}
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raygui)

# 3. Main executable: 3D Engine
add_executable(triangles
        main.cpp
        include/triangles_functions.h
        include/cam.h
        include/mesh.h
        include/objmesh.h
        include/hitbox.h
)
target_include_directories(triangles PRIVATE ${raygui_SOURCE_DIR}/src include)
target_link_libraries(triangles PRIVATE raylib "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
