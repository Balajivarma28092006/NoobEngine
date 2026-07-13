#pragma once
#include "components.hpp"
#include <vector>
#include <cmath>

class EntityManager
{
public:
    EntityManager();

    EntityID SpawnCircle(Vector2 pos, Vector2 vel, float radius, Color col);
    void UpdateSystems(float dt, int windowEidth, int windowHeight);
    void RenderSystems();

private:
    EntityID nextEntityId = 0;

    std::vector<EntityID> entities;
    std::vector<Engine::Transform> transforms;
    std::vector<Engine::Renderable> renderables;
};