#include "Physics.hpp"
#include "../Scene/Scene.hpp"
#include <cmath>
#include <algorithm>

Physics::Physics(Scene &sceneRef) : scene(sceneRef) {}
float Vector2Length(Vector2 diff) { return std::sqrtf(diff.x * diff.x + diff.y * diff.y); }
// Helper to determine bounding box dimensions
Vector2 GetEntityPhysicalSize(const Entity &entity)
{
    if (!entity.IsRenderable())
        return {32.0f, 32.0f};
    const auto &renderConfig = *entity.render;

    if (std::holds_alternative<ShapeData>(renderConfig.data))
    {
        const auto &shape = std::get<ShapeData>(renderConfig.data);
        if (shape.type == ShapeData::Type::Circle)
        {
            float diameter = shape.dimensions.x * 2.0f;
            return {diameter, diameter};
        }
        return shape.dimensions;
    }
    else if (std::holds_alternative<TextureData>(renderConfig.data))
    {
        const auto &tex = std::get<TextureData>(renderConfig.data);
        float scaleX = entity.HasTransform() ? entity.transform->scale.x : 1.0f;
        float scaleY = entity.HasTransform() ? entity.transform->scale.y : 1.0f;
        return {tex.sourceRect.width * scaleX, tex.sourceRect.height * scaleY};
    }
    return {32.0f, 32.0f};
}

// Struct to represent a standard axis-aligned bounding box
struct AABB
{
    float minX, minY, maxX, maxY;
};

// Quick helper to fetch the precise geometry type of an entity
enum class PhysicsShape
{
    Circle,
    Box
};
PhysicsShape GetPhysicsShapeType(const Entity &entity)
{
    if (entity.IsRenderable() && std::holds_alternative<ShapeData>(entity.render->data))
    {
        if (std::get<ShapeData>(entity.render->data).type == ShapeData::Type::Circle)
        {
            return PhysicsShape::Circle;
        }
    }
    return PhysicsShape::Box; // Default for Rectangles, Textures, and Sprites
}

void Physics::Update(Scene &scene, float dt)
{
    if (dt > 0.1f)
        dt = 0.1f;
    const float GRAVITY = 980.0f;

    auto &entities = scene.GetEntities();
    float screenW = static_cast<float>(scene.GetSceneWidth());
    float screenH = static_cast<float>(scene.GetSceneHeight());

    // 1. Movement and Screen Boundary Clamping
    for (auto &entity : entities)
    {
        if (!entity.HasTransform())
            continue;
        auto &transform = *entity.transform;

        transform.velocity.y += GRAVITY * dt;
        transform.position.x += transform.velocity.x * dt;
        transform.position.y += transform.velocity.y * dt;

        Vector2 size = GetEntityPhysicalSize(entity);
        PhysicsShape shapeType = GetPhysicsShapeType(entity);

        if (shapeType == PhysicsShape::Circle)
        {
            float radius = size.x / 2.0f;
            if (transform.position.x - radius < 0.0f)
            {
                transform.position.x = radius;
                transform.velocity.x *= -1.0f;
            }
            if (transform.position.x + radius > screenW)
            {
                transform.position.x = screenW - radius;
                transform.velocity.x *= -1.0f;
            }
            if (transform.position.y - radius < 0.0f)
            {
                transform.position.y = radius;
                transform.velocity.y *= -1.0f;
            }
            if (transform.position.y + radius > screenH)
            {
                transform.position.y = screenH - radius;
                transform.velocity.y *= -1.0f;
            }
        }
        else
        { // Boxes / PNG Textures
            if (transform.position.x < 0.0f)
            {
                transform.position.x = 0.0f;
                transform.velocity.x *= -1.0f;
            }
            if (transform.position.x + size.x > screenW)
            {
                transform.position.x = screenW - size.x;
                transform.velocity.x *= -1.0f;
            }
            if (transform.position.y < 0.0f)
            {
                transform.position.y = 0.0f;
                transform.velocity.y *= -1.0f;
            }
            if (transform.position.y + size.y > screenH)
            {
                transform.position.y = screenH - size.y;
                transform.velocity.y *= -1.0f;
            }
        }
    }

    // 2. Global Universal Dynamic Inter-Entity Resolution Pass
    ResolveCollisions(scene);
}

Vector2 Vector2Normalize(Vector2 v, float length)
{
    if (length == 0.0f)
        return {1.0f, 0.0f};
    return {v.x / length, v.y / length};
}

void Physics::ResolveCollisions(Scene &scene)
{
    auto &entities = scene.GetEntities();

    for (size_t i = 0; i < entities.size(); ++i)
    {
        for (size_t j = i + 1; j < entities.size(); ++j)
        {
            auto &a = entities[i];
            auto &b = entities[j];

            if (!a.HasTransform() || !b.HasTransform())
                continue;

            auto &transA = *a.transform;
            auto &transB = *b.transform;

            Vector2 sizeA = GetEntityPhysicalSize(a);
            Vector2 sizeB = GetEntityPhysicalSize(b);

            PhysicsShape typeA = GetPhysicsShapeType(a);
            PhysicsShape typeB = GetPhysicsShapeType(b);

            bool collided = false;
            Vector2 normal = {0.0f, 0.0f};
            float overlap = 0.0f;

            // ----------------------------------------------------
            // CASE 1: CIRCLE VS CIRCLE
            // ----------------------------------------------------
            if (typeA == PhysicsShape::Circle && typeB == PhysicsShape::Circle)
            {
                float radA = sizeA.x / 2.0f;
                float radB = sizeB.x / 2.0f;
                Vector2 diff = {transB.position.x - transA.position.x, transB.position.y - transA.position.y};
                float dist = Vector2Length(diff);
                float targetDist = radA + radB;

                if (dist < targetDist)
                {
                    collided = true;
                    if (dist == 0.0f)
                    {
                        diff = {1.0f, 0.0f};
                        dist = 1.0f;
                    }
                    normal = Vector2Normalize(diff, dist);
                    overlap = targetDist - dist;
                }
            }
            // ----------------------------------------------------
            // CASE 2: BOX VS BOX (Rectangles or PNG Textures)
            // ----------------------------------------------------
            else if (typeA == PhysicsShape::Box && typeB == PhysicsShape::Box)
            {
                float overlapX = std::min(transA.position.x + sizeA.x, transB.position.x + sizeB.x) - std::max(transA.position.x, transB.position.x);
                float overlapY = std::min(transA.position.y + sizeA.y, transB.position.y + sizeB.y) - std::max(transA.position.y, transB.position.y);

                if (overlapX > 0 && overlapY > 0)
                {
                    collided = true;
                    // Resolve along the shallowest axis penetration
                    if (overlapX < overlapY)
                    {
                        overlap = overlapX;
                        normal = {(transB.position.x > transA.position.x) ? 1.0f : -1.0f, 0.0f};
                    }
                    else
                    {
                        overlap = overlapY;
                        normal = {0.0f, (transB.position.y > transA.position.y) ? 1.0f : -1.0f};
                    }
                }
            }
            // ----------------------------------------------------
            // CASE 3: MIXED MODES (CIRCLE VS BOX)
            // ----------------------------------------------------
            else
            {
                // Pinpoint exactly which entity is the circle and which is the box
                Entity &circle = (typeA == PhysicsShape::Circle) ? a : b;
                Entity &box = (typeA == PhysicsShape::Box) ? a : b;
                Vector2 boxSize = (typeA == PhysicsShape::Box) ? sizeA : sizeB;
                float radius = (typeA == PhysicsShape::Circle) ? (sizeA.x / 2.0f) : (sizeB.x / 2.0f);

                // Find the closest point on the box edge to the circle center coordinate
                float closestX = std::max(box.transform->position.x, std::min(circle.transform->position.x, box.transform->position.x + boxSize.x));
                float closestY = std::max(box.transform->position.y, std::min(circle.transform->position.y, box.transform->position.y + boxSize.y));

                Vector2 diff = {circle.transform->position.x - closestX, circle.transform->position.y - closestY};
                float dist = Vector2Length(diff);

                if (dist < radius)
                {
                    collided = true;
                    overlap = radius - dist;

                    if (dist == 0.0f)
                    {
                        // Circle center is entirely buried inside the box
                        normal = {(circle.transform->position.x > box.transform->position.x + boxSize.x / 2.0f) ? 1.0f : -1.0f, 0.0f};
                        overlap = radius;
                    }
                    else
                    {
                        normal = Vector2Normalize(diff, dist);
                    }

                    // Ensure our dynamic collision normal vector always points from Entity A to Entity B
                    if (typeA == PhysicsShape::Circle)
                    {
                        normal = {-normal.x, -normal.y};
                    }
                }
            }

            // ----------------------------------------------------
            // COLLISION EXECUTION PIPELINE (Universal Response)
            // ----------------------------------------------------
            if (collided)
            {
                // 1. Positional Separation Correction (Stops entities sticking)
                transA.position.x -= normal.x * overlap * 0.5f;
                transA.position.y -= normal.y * overlap * 0.5f;
                transB.position.x += normal.x * overlap * 0.5f;
                transB.position.y += normal.y * overlap * 0.5f;

                // 2. Elastic Impulse Calculations
                Vector2 relVel = {transB.velocity.x - transA.velocity.x, transB.velocity.y - transA.velocity.y};
                float velAlongNormal = relVel.x * normal.x + relVel.y * normal.y;

                if (velAlongNormal < 0.0f)
                {
                    // Approximate dynamic mass values using bounding box surface areas
                    float massA = sizeA.x * sizeA.y;
                    float massB = sizeB.x * sizeB.y;
                    float restitution = 0.8f; // Slightly lowered from 1.0f for more stable physics stacks

                    float impulseMagnitude = -(1.0f + restitution) * velAlongNormal;
                    impulseMagnitude /= (1.0f / massA + 1.0f / massB);
                    transA.velocity.x -= (impulseMagnitude / massA) * normal.x;
                    transA.velocity.y -= (impulseMagnitude / massA) * normal.y;
                    transB.velocity.x += (impulseMagnitude / massB) * normal.x;
                    transB.velocity.y += (impulseMagnitude / massB) * normal.y;
                }
            }
        }
    }
}

