#include "EntityManager.hpp"

EntityManager::EntityManager() {}

EntityID EntityManager::SpawnCircle(Vector2 pos, Vector2 vel, float radius, Color col)
{
    EntityID id = nextEntityId++;

    entities.push_back(id);
    transforms.push_back(Engine::Transform{
        pos,
        vel,
        {1.0f, 1.0f}});
    renderables.push_back(Engine::Renderable{
        col, radius});
    return id;
}

void EntityManager::UpdateSystems(float dt, int windowWidth, int windowHeight)
{
    for (size_t i = 0; i < entities.size(); ++i)
    {
        Engine::Transform &transform = transforms[i];
        const Engine::Renderable &renderable = renderables[i];

        // apply basic physics
        transform.position.x += transform.velocity.x * dt;
        transform.position.y += transform.velocity.y * dt;

        // bounce horizantally
        if ((transform.position.x - renderable.radius < 0) ||
            (transform.position.x + renderable.radius > windowWidth))
        {
            transform.velocity.x *= -1.0f;
        }else if(transform.position.x + renderable.radius > windowWidth){
            transform.position.x = windowWidth - renderable.radius;
            transform.velocity.x *= -1.0f;
        }

        // bounce horizantally
        if ((transform.position.y - renderable.radius < 0) ||
            (transform.position.y + renderable.radius > windowWidth))
        {
            transform.velocity.y *= -1.0f;
        }
        else if (transform.position.y + renderable.radius > windowHeight)
        {
            transform.position.y = windowHeight - renderable.radius;
            transform.velocity.y *= -1.0f;
        }
    }

    for(size_t i = 0; i < entities.size(); ++i){
        for(size_t j = i + 1; j < entities.size(); ++j){
            Engine::Transform& tA = transforms[i];
            Engine::Transform& tB = transforms[j];

            const Engine::Renderable &rA = renderables[i];
            const Engine::Renderable &rB = renderables[j];

            float dx = tB.position.x - tA.position.x;
            float dy = tB.position.y - tA.position.y;
            float distance = std::sqrtf(dx * dx + dy * dy);

            float minDist = rA.radius + rB.radius;
            if(distance < minDist) {
                if(distance == 0.0f) continue;

                float overlap = minDist - distance;
                float nx = dx / distance;
                float ny = dy / distance;
                
                tA.position.x -= nx * (overlap * 0.5f);
                tA.position.y -= ny * (overlap * 0.5f);
                tB.position.x += nx * (overlap * 0.5f);
                tB.position.y += ny * (overlap * 0.5f);

                float kx = tA.velocity.x - tB.velocity.x;
                float ky = tA.velocity.y - tB.velocity.y;
                float p = 2.0f * (nx * kx + ny * ky) / 2.0f;

                tA.velocity.x -= p * nx;
                tA.velocity.y -= p * ny;
                tB.velocity.x += p * nx;
                tB.velocity.y += p * ny;
            }
        }
    }
}

void EntityManager::RenderSystems() {
    for(size_t i = 0; i < entities.size(); i++){
        const Engine::Transform& transform = transforms[i];
        const Engine::Renderable& render = renderables[i];

        // draw circles
        DrawCircleV(transform.position, render.radius, render.color);
    }
}
