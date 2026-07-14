#pragma once

#include <raylib.h>
#include "../Scene/Scene.hpp"
#include "../Renderer/Renderer.hpp"
#include "../Editor/Editor.hpp"
#include "../Physics/Physics.hpp"
#include "rlImGui.h"

class Engine {
public:
    Engine(Scene& scene, Renderer& renderer, Editor& editor, Physics& physics);
    void Run();
    void Init();
    void ShutDown();
private:
    Scene& scene;
    Renderer& renderer;
    Editor& editor;
    Physics& physics;
};