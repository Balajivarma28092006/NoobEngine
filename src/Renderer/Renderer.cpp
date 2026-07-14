#include "Renderer.hpp"

void Renderer::Draw(Scene &scene)
{
    for (auto &entity : scene.GetEntities())
    {
        if (entity.shape == ShapeType::Circle)
        {
            DrawCircleV(entity.position, entity.radius, entity.color);
        }
        else if (entity.shape == ShapeType::Square)
        {
            DrawRectangle(entity.position.x, entity.position.y, entity.size.x, entity.size.y, entity.color);
        }
    }
}

