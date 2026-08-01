#pragma once

#include <raylib.h>
#include "../Scene/Scene.hpp"

// the main thing happens here the rendering logic happens here it takes the entities and renders them
// them here
class Renderer{
public:

    void Draw( Scene& scene);
    void Update(Scene& Scene, float dt);
};