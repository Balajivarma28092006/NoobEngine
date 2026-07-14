#pragma once
#include "../Scene/Scene.hpp"
#include <cmath>

class Physics{
public:
    Physics(Scene& scene);
    void Update(Scene& scene, float dt);
private:
    Scene& scene;
    // for now only circles
    void ResolveCircleCollisions(Scene& scene);
    float Vector2Length(Vector2 diff);
};