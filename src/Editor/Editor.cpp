#include "Editor.hpp"
#include "imgui.h"
#include "rlImGui.h"

void Editor::Draw(Scene &scene)
{
    // Note: Removed rlImGuiBegin() and End() from here since Engine::Run() handles them globally!

    ImGui::Begin("Universal Spawner Platform");

    // 1. Trigger System for Procedural Geometric Circle Fallbacks
    if (ImGui::Button("Spawn Circle Shape"))
    {
        RenderComponent circleConfig;
        circleConfig.data = ShapeData{
            ShapeData::Type::Circle,
            Vector2{20.0f, 0.0f}, // Sets x dimension as a 20px radius
            GREEN};
        circleConfig.layer = 0;

        scene.SpawnEntity(circleConfig);
    }

    ImGui::SameLine();

    // 2. Trigger System for Procedural Geometric Rectangle Blocks
    if (ImGui::Button("Spawn Square Shape"))
    {
        RenderComponent rectConfig;
        rectConfig.data = ShapeData{
            ShapeData::Type::Rectangle,
            Vector2{40.0f, 40.0f}, // Width and Height bounds
            BLUE};
        rectConfig.layer = 0;

        scene.SpawnEntity(rectConfig);
    }

    ImGui::Separator();
    ImGui::Text("PNG Sprite Operations:");

    // 3. Trigger System for loading custom PNG Asset Entities
    // In a fully built project, you would query your AssetManager for these handles!
    static char texturePathBuffer[256] = "assets/enemy.png";
    ImGui::InputText("PNG File Path", texturePathBuffer, sizeof(texturePathBuffer));

    if (ImGui::Button("Spawn Loaded PNG Sprite"))
    {
        // Safe check to verify if the file or texture reference is valid via Raylib
        Texture2D loadedTex = LoadTexture(texturePathBuffer);

        if (loadedTex.id > 0)
        {
            RenderComponent textureConfig;
            textureConfig.data = TextureData{
                loadedTex,
                Rectangle{0.0f, 0.0f, static_cast<float>(loadedTex.width), static_cast<float>(loadedTex.height)},
                WHITE // Default clear color tint filter
            };
            textureConfig.layer = 0;

            scene.SpawnEntity(textureConfig);
        }
        else
        {
            // Fallback warning if pathing breaks
            ImGui::OpenPopup("Asset Error");
        }
    }

    // Modal alerting developers of missing root file assets
    if (ImGui::BeginPopupModal("Asset Error", NULL, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Could not locate or load the designated PNG asset file!\nCheck your working path directories.");
        if (ImGui::Button("Close", ImVec2(120, 0)))
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    ImGui::Separator();

    // 4. Cleanup System to pop items out of the database memory stack
    if (ImGui::Button("Delete Last Entity", ImVec2(-1, 0)))
    {
        scene.RemoveEntity();
    }

    ImGui::Spacing();
    ImGui::Text("Active Scene Database Load: %zu Elements", scene.GetEntities().size());

    ImGui::End();
}
