#include <raylib.h>
#include "EntityManager.hpp"
#include <cstdlib>

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "My Simple Raylib Engine");
    SetTargetFPS(60);

    EntityManager entityManager;
    entityManager.SpawnCircle({400, 300}, {150, -200}, 20.0f, BLUE);
    entityManager.SpawnCircle({200, 150}, {-100, 120}, 15.0f, RED);
    int activeEntities = 2;

    while(!WindowShouldClose()){
        float dt = GetFrameTime();

        // spawn balls when clicked left of the mouse
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();

            // generate random velocities everry frame
            float velX = static_cast<float>((std::rand() % 500) - 250);
            float velY = static_cast<float>((std::rand() % 500) - 250);
            float radius = static_cast<float>((std::rand() % 80) - 10);
            Color randomColor = ColorFromHSV(static_cast<float>(std::rand() % 360), 0.8f, 0.8f);

            entityManager.SpawnCircle(mouse, {velX, velY}, radius, randomColor);
            activeEntities++;
        }

        entityManager.UpdateSystems(dt, screenWidth, screenHeight);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        entityManager.RenderSystems();
        DrawText("Left Click Mouse to Spawn Random Moving Entities", 15, 15, 16, DARKGRAY);
        DrawText(TextFormat("Total Active Entities: %d", activeEntities), 15, 40, 14, MAROON); // Safety tracking text

        EndDrawing();
    }
    CloseWindow();
    return 0;
}