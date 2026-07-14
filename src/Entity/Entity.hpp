#include <raylib.h>

using EntityId = unsigned int;

enum class ShapeType {
    Circle,
    Square
};

struct Entity{
    ShapeType shape;

    Vector2 position;
    Vector2 velocity;

    float radius;
    Vector2 size;

    Color color;
};