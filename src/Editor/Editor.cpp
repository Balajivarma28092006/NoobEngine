#include "Editor.hpp"

#include "imgui.h"
#include "rlImGui.h"

void Editor::Draw(Scene& scene){
    rlImGuiBegin();

    ImGui::Begin("Spawner");

    if(ImGui::Button("Spawn Circle")){
        scene.SpawnEntity(ShapeType::Circle);
    }else if(ImGui::Button("Spawn Square")){
        scene.SpawnEntity(ShapeType::Square);
    }else if(ImGui::Button("Delete Entity")){
        scene.RemoveEntity();
    }

    ImGui::Text("Entities: %d", scene.GetEntities().size());
    ImGui::End();
    rlImGuiEnd();
}