#pragma once

#include <raylib.h>
#include <vector>
#include <iostream>

#include "../Entity/Entity.hpp"

// the scene have whatever entites int the screen
class Scene {
public:
    void SpawnEntity(RenderComponent renderConfig);
    void RemoveEntity();
    int GetSceneHeight() const;
    int GetSceneWidth() const;
    std::vector<Entity>& GetEntities();
private:
    std::vector<Entity> entites;
    const int sceneHeight = 800;
    const int sceneWidth = 1000;
};