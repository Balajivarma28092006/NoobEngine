#include "Engine/Engine.hpp"

int main() {
    Scene scene;
    Renderer renderer;
    Editor editor;
    Physics physics(scene);
    Engine engine(scene, renderer, editor, physics);
    engine.Init();
    engine.Run();
    engine.ShutDown();
}