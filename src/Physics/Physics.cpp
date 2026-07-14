#include "Physics.hpp"

Physics::Physics(Scene& s):scene(s){}

void Physics::Update(Scene& scene, float dt){
    if (dt > 0.1f)
        dt = 0.1f;
    const float GRAVITY = 980.0f;
    for (auto &entity : scene.GetEntities())
    {
        entity.velocity.y += GRAVITY * dt;
        if (entity.shape == ShapeType::Circle)
        {
            // integrate velocity
            entity.position.x += entity.velocity.x * dt;
            entity.position.y += entity.velocity.y * dt;

            // clamp to scene bounds (position for circle is its center)
            float h = scene.GetSceneHeight();
            float w = scene.GetSceneWidth();

            if (entity.position.x - entity.radius < 0.0f)
            {
                entity.position.x = entity.radius;
                entity.velocity.x *= -1.0f;
            }
            if (entity.position.x + entity.radius > w)
            {
                entity.position.x = w - entity.radius;
                entity.velocity.x *= -1.0f;
            }
            if (entity.position.y - entity.radius < 0.0f)
            {
                entity.position.y = entity.radius;
                entity.velocity.y *= -1.0f;
            }
            if (entity.position.y + entity.radius > h)
            {
                entity.position.y = h - entity.radius;
                entity.velocity.y *= -1.0f;
            }
            ResolveCircleCollisions(scene);
        }
        else if (entity.shape == ShapeType::Square)
        {
            // integrate velocity for square (position is top-left)
            entity.position.x += entity.velocity.x * dt;
            entity.position.y += entity.velocity.y * dt;

            float w = scene.GetSceneWidth();
            float h = scene.GetSceneHeight();

            // clamp to scene bounds using size (assume position is top-left)
            if (entity.position.x < 0.0f)
            {
                entity.position.x = 0.0f;
                entity.velocity.x *= -1.0f;
            }
            if (entity.position.x + entity.size.x > w)
            {
                entity.position.x = w - entity.size.x;
                entity.velocity.x *= -1.0f;
            }
            if (entity.position.y < 0.0f)
            {
                entity.position.y = 0.0f;
                entity.velocity.y *= -1.0f;
            }
            if (entity.position.y + entity.size.y > h)
            {
                entity.position.y = h - entity.size.y;
                entity.velocity.y *= -1.0f;
            }
        }
    }
}

Vector2 Vector2Normalize(Vector2 v, float length)
{
    if (length == 0.0f)
        return {1.0f, 0.0f}; // Default fallback direction
    return {v.x / length, v.y / length};
}

void Physics::ResolveCircleCollisions(Scene &scene)
{
    auto &entities = scene.GetEntities();

    // Start inner loop at i + 1 to avoid self-collision and duplicate checks
    for (size_t i = 0; i < entities.size(); ++i)
    {
        for (size_t j = i + 1; j < entities.size(); ++j)
        {
            auto &a = entities[i];
            auto &b = entities[j];

            if (a.shape != ShapeType::Circle || b.shape != ShapeType::Circle)
                continue;

            Vector2 diff = {
                b.position.x - a.position.x,
                b.position.y - a.position.y};

            float dist = Vector2Length(diff);
            float targetDist = a.radius + b.radius;

            if (dist < targetDist)
            {
                // Handle edge case where entities are exactly on top of each other
                if (dist == 0.0f)
                {
                    diff = {1.0f, 0.0f};
                    dist = 1.0f;
                }

                // 1. Calculate the Collision Normal (direction from A to B)
                Vector2 normal = Vector2Normalize(diff, dist);

                // 2. POSITIONAL CORRECTION (Push them apart so they don't stick)
                float overlap = targetDist - dist;

                // Separate them equally (0.5f each)
                a.position.x -= normal.x * overlap * 0.5f;
                a.position.y -= normal.y * overlap * 0.5f;
                b.position.x += normal.x * overlap * 0.5f;
                b.position.y += normal.y * overlap * 0.5f;

                // 3. VELOCITY RESOLUTION (Elastic Impulse)
                // Relative velocity between the two entities
                Vector2 relVel = {
                    b.velocity.x - a.velocity.x,
                    b.velocity.y - a.velocity.y};

                // Calculate relative velocity along the normal vector
                float velAlongNormal = relVel.x * normal.x + relVel.y * normal.y;

                // Do not resolve if velocities are already separating
                if (velAlongNormal < 0.0f)
                {
                    // Approximate mass using the area of the circles (r^2)
                    float massA = a.radius * a.radius;
                    float massB = b.radius * b.radius;

                    // Restitution (1.0f = perfect elastic bounce)
                    float restitution = 1.0f;

                    // Calculate impulse scalar
                    float impulseMagnitude = -(1.0f + restitution) * velAlongNormal;
                    impulseMagnitude /= (1 / massA + 1 / massB);

                    // Apply impulse vector to each entity based on its mass
                    a.velocity.x -= (impulseMagnitude / massA) * normal.x;
                    a.velocity.y -= (impulseMagnitude / massA) * normal.y;
                    b.velocity.x += (impulseMagnitude / massB) * normal.x;
                    b.velocity.y += (impulseMagnitude / massB) * normal.y;
                }
            }
        }
    }
}

float Physics::Vector2Length(Vector2 diff){
    return std::sqrtf(diff.x * diff.x + diff.y * diff.y);
}
