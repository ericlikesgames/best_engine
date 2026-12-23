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

# 2. Fetch Dear ImGui (docking branch)
set(IMGUI_REPO "https://github.com")
string(APPEND IMGUI_REPO "/ocornut/imgui.git")

FetchContent_Declare(
        imgui
        GIT_REPOSITORY ${IMGUI_REPO}
        GIT_TAG docking
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# 3. Fetch rlImGui (connects raylib with Dear ImGui)
set(RLIMGUI_REPO "https://github.com")
string(APPEND RLIMGUI_REPO "/raylib-extras/rlImGui.git")

FetchContent_Declare(
        rlimgui
        GIT_REPOSITORY ${RLIMGUI_REPO}
        GIT_TAG main
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(rlimgui)

# 4. Portable File Dialogs (native macOS Finder / Windows Explorer)
set(PFD_REPO "https://github.com")
string(APPEND PFD_REPO "/samhocevar/portable-file-dialogs.git")

FetchContent_Declare(
        pfd
        GIT_REPOSITORY ${PFD_REPO}
        GIT_TAG main
        GIT_SHALLOW TRUE
        SOURCE_SUBDIR none
)
FetchContent_MakeAvailable(pfd)


# 4. Main executable: Prism Engine + Editor (as macOS Desktop App)
add_executable(BestEngine MACOSX_BUNDLE
        main.cpp
        include/triangles_functions.h
        include/cam.h
        include/mesh.h
        include/objmesh.h
        include/hitbox.h
        include/primitives.h
        include/editor_theme.h
        include/editor_ui.h
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)

target_include_directories(BestEngine PRIVATE
        ${imgui_SOURCE_DIR}
        ${rlimgui_SOURCE_DIR}
        ${pfd_SOURCE_DIR}
        include
)


target_link_libraries(BestEngine PRIVATE raylib)

if(APPLE)
    target_link_libraries(BestEngine PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()
