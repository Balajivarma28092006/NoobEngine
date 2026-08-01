#include "Renderer.hpp"

void Renderer::Draw(Scene& scene) {
    const auto& entities = scene.GetEntities();

    for (const auto& entity: entities){
        if(!entity.IsRenderable() || !entity.HasTransform()) continue;

        const auto &t = *entity.transform;
        const auto &r = *entity.render;

        if (std::holds_alternative<ShapeData>(r.data))
        {
            const auto &shape = std::get<ShapeData>(r.data);
            if (shape.type == ShapeData::Type::Circle)
            {
                DrawCircleV(t.position, shape.dimensions.x, shape.color);
            }
            else if (shape.type == ShapeData::Type::Rectangle)
            {
                DrawRectangleV({t.position.x - shape.dimensions.x / 2, t.position.y - shape.dimensions.y / 2}, shape.dimensions, shape.color);
            }
        } else if (std::holds_alternative<TextureData>(r.data)) {
            const auto& tex = std::get<TextureData>(r.data);
            Rectangle destRect = {
                t.position.x,
                t.position.y,
                tex.sourceRect.width * t.scale.x,
                tex.sourceRect.height * t.scale.y
            };

            Vector2 origin = {destRect.width / 2.0f, destRect.height / 2.0f};
            DrawTexturePro(tex.texture, tex.sourceRect, destRect, origin, t.rotation, tex.tint);
        }
    }
}