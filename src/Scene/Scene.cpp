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
void Scene::SpawnEntity(ShapeType shape)
{
    Entity e;
    e.shape = shape;

    if (shape == ShapeType::Circle)
    {
        e.radius = static_cast<float>(GetRandomValue(10, 50));
        e.position = {
            static_cast<float>(GetRandomValue(e.radius, GetSceneWidth() - e.radius)),
            static_cast<float>(GetRandomValue(e.radius, GetSceneHeight() - e.radius))};
    }
    else
    {
        e.size = {
            static_cast<float>(GetRandomValue(20, 80)),
            static_cast<float>(GetRandomValue(20, 80))};
        e.position = {
            static_cast<float>(GetRandomValue(0, GetSceneWidth() - e.size.x)),
            static_cast<float>(GetRandomValue(0, GetSceneHeight() - e.size.y))};
    }

    e.velocity = {
        static_cast<float>(GetRandomValue(-200, 200)),
        static_cast<float>(GetRandomValue(100, 300))};

    e.color = ColorFromHSV((float)GetRandomValue(0, 360), 1.0f, 1.0f);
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
