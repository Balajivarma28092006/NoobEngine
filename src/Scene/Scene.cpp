#include "Scene.hpp"

int Scene::GetSceneHeight() const
{
    return sceneHeight;
}

int Scene::GetSceneWidth() const
{
    return sceneWidth;
}

std::vector<Entity> &Scene::GetEntities()
{
    return entites;
}

// for spawning a say an entity them we need basically get shape type and random values and assign them
void Scene::SpawnEntity(RenderComponent renderConfig)
{
    Entity e;
    e.id = static_cast<EntityId>(entites.size() + 1);

    TransformComponent tComp;
    ShapeData sData;

    tComp.velocity = {
        static_cast<float>(GetRandomValue(-200, 200)),
        static_cast<float>(GetRandomValue(100, 300))};
    tComp.rotation = 0.0f;
    tComp.scale = {1.0f, 1.0f};

    // Generate a random procedural HSV tint mapping configuration
    Color randomColor = ColorFromHSV(static_cast<float>(GetRandomValue(0, 360)), 1.0f, 1.0f);
    
    Vector2 spawnDimensions = {32.0f, 32.0f};
    if (std::holds_alternative<ShapeData>(renderConfig.data))
    {
        const auto &shape = std::get<ShapeData>(renderConfig.data);
        if (shape.type == ShapeData::Type::Circle)
        {
            // Circle radius is stored in dimensions.x
            spawnDimensions = {shape.dimensions.x * 2, shape.dimensions.x * 2};
        }
        else
        {
            spawnDimensions = shape.dimensions;
        }
    }
    else if (std::holds_alternative<TextureData>(renderConfig.data))
    {
        const auto &tex = std::get<TextureData>(renderConfig.data);
        // Match boundary restrictions against the pixel dimensions of the PNG
        spawnDimensions = {tex.sourceRect.width, tex.sourceRect.height};
    }

    // Safely position the entity completely inside the active viewport space
    tComp.position = {
        static_cast<float>(GetRandomValue(0, static_cast<int>(GetSceneWidth() - spawnDimensions.x))),
        static_cast<float>(GetRandomValue(0, static_cast<int>(GetSceneHeight() - spawnDimensions.y)))};

    // Attach components to the entity container
    e.transform = tComp;
    e.render = renderConfig;

    entites.push_back(e);
}

void Scene::RemoveEntity()
{
    if (!entites.empty())
        entites.pop_back();
    else
    {
        std::cerr << "Error not entities spawned" << std::endl;
        return;
    }
}
