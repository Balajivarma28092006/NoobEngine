cmake_minimum_required(VERSION 3.15)

project(NoobEngine)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib REQUIRED)

add_executable(NoobEngine
    src/main.cpp
    vendors/imgui/imgui.cpp
    vendors/imgui/imgui_draw.cpp
    vendors/imgui/imgui_tables.cpp
    vendors/imgui/imgui_widgets.cpp
    vendors/imgui/imgui_demo.cpp
    vendors/rlImGui/rlImGui.cpp
    src/Engine/Engine.cpp
    src/Editor/Editor.cpp
    src/Renderer/Renderer.cpp
    src/Scene/Scene.cpp
    src/Physics/Physics.cpp
)

target_include_directories(NoobEngine PRIVATE 
    vendors/imgui
    vendors/imgui/backends
    vendors/rlImGui
)

target_link_libraries(NoobEngine
    raylib
)