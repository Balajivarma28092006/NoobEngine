#include "Engine.hpp"

Engine::Engine(Scene& s, Renderer& r, Editor& e, Physics& p): scene(s), renderer(r), editor(e), physics(p){}

void Engine::Run(){
    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        
        physics.Update(scene, dt);

        BeginDrawing();
        DrawFPS(10, 10);
        ClearBackground(BLACK);
        
        renderer.Draw(scene);
        editor.Draw(scene);

        EndDrawing();
    }
}

void Engine::Init() {
    InitWindow(scene.GetSceneWidth(), scene.GetSceneHeight(), "testing");
    SetTargetFPS(60);
    rlImGuiSetup(true);
}

void Engine::ShutDown(){
    CloseWindow();
    rlImGuiShutdown();
}