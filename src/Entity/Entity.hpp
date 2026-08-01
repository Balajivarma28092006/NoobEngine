#include <raylib.h>
#include <variant>
#include <optional>
#include <string>

using EntityId = unsigned int;

// Core information needed almost by any entity
struct TransformComponent {
    Vector2 position;
    Vector2 velocity;
    float rotation = 0.0f;
    Vector2 scale = {1.0f, 1.0f};
};

// For normall and small shapes
struct ShapeData {
    enum class Type { Circle, Rectangle, Triangle };
    Type type;
    Vector2 dimensions;
    Color color;
};

// Data structure for textures
struct TextureData {
    Texture2D texture;
    Rectangle sourceRect; // crop window
    Color tint = WHITE;
};

struct PolygonData {
    std::vector<Vector2> localPoints;
    Color color;
    float thickness = 1.0f;
};

// variant can hold exactly one of the among at a time
using RenderData = std::variant< ShapeData, TextureData, PolygonData>;

struct RenderComponent {
    RenderData data;
    int layer = 0; // Layer sorting 
};

struct Entity {
    EntityId id;

    std::optional<TransformComponent> transform;
    std::optional<RenderComponent> render;

    bool HasTransform() const { return transform.has_value(); }
    bool IsRenderable() const { return render.has_value(); }
};

