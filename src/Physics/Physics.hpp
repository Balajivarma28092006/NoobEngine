#pragma once
#include "../Scene/Scene.hpp"
#include <cmath>

class Physics{
public:
    Physics (Scene &sceneRef);
    void Update(Scene& scene, float dt);
private:
    Scene& scene;
    void ResolveCollisions(Scene& scene);
};