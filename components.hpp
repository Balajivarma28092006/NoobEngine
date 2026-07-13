#pragma once
#include <raylib.h>

using EntityID = unsigned int;

namespace Engine
{

    struct Transform
    {
        Vector2 position;
        Vector2 velocity;
        Vector2 scale;
    };

    struct Renderable
    {
        Color color;
        float radius;
    };
}