#include "GamePanel.h"

#include "../../EditorContext.h"
#include "Scene/Scene.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Components/NameComponent.h"
#include "ECS/Components/LevelObjectTag.h"
#include "ECS/Components/PlayerComponent.h"

#include <vector>
#include <string>
#include <imgui.h>
#include <glad/gl.h>

void GamePanel::draw(EditorContext& context)
{
    if (ImGui::Begin(windowName.c_str(), &open))
    {
        std::vector<flecs::entity> cameras;
        context.scene.getWorld().each([&](flecs::entity entity, const CameraComponent& camera, const TransformComponent& transform)
        {
            if (entity.has<LevelObjectTag>())
            {
                cameras.push_back(entity);
            }
        });

        if (!selectedCamera.is_alive() || !selectedCamera.has<CameraComponent>() || !selectedCamera.has<TransformComponent>() || !selectedCamera.has<LevelObjectTag>())
        {
            selectedCamera = cameras.empty() ? flecs::entity{} : cameras.front();

            if (selectedPlayerIndex.has_value())
            {
                for (auto camera : cameras)
                {
                    if (camera.has<PlayerComponent>() && camera.get<PlayerComponent>().playerIndex == *selectedPlayerIndex)
                    {
                        selectedCamera = camera;
                        break;
                    }
                }
            }
        }

        std::string selectedName = "No Camera";

        if (selectedCamera.is_alive() && selectedCamera.has<NameComponent>())
        {
            selectedName = selectedCamera.get<NameComponent>().name;
        }

        ImGui::SetNextItemWidth(-1.0f);

        if (ImGui::BeginCombo("##Camera", selectedName.c_str()))
        {
            for (auto entity : cameras)
            {
                std::string name = entity.has<NameComponent>() ? entity.get<NameComponent>().name : "Unnamed Camera";
                std::string label = name + "###Camera_" + std::to_string(entity.id());
                bool selected = entity == selectedCamera;

                if (ImGui::Selectable(label.c_str(), selected))
                {
                    selectedCamera = entity;
                }

                if (selected)
                    ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        
        if (selectedCamera.is_alive())
        {
            if (selectedCamera.has<PlayerComponent>())
            {
                selectedPlayerIndex = selectedCamera.get<PlayerComponent>().playerIndex;
            }
            else
            {
                selectedPlayerIndex.reset();
            }
        }
        
        ImGui::Separator();
        
        if (selectedCamera.is_alive())
        {
            ImVec2 availableSize = ImGui::GetContentRegionAvail();

            int width = static_cast<int>(availableSize.x);
            int height = static_cast<int>(availableSize.y);

            if (width > 0 && height > 0)
            {
                framebuffer.resize(width, height);
                framebuffer.bind();

                glClearColor(0.4f, 0.3f, 0.2f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

                if (context.renderGameScene)
                {
                    context.renderGameScene(selectedCamera, width, height);
                }

                framebuffer.unbind();
                ImGui::Image(static_cast<ImTextureID>(framebuffer.getColorTexture()), ImVec2(width, height), ImVec2(0, 1), ImVec2(1, 0));
             
                if (!context.canEditScene && ImGui::IsItemClicked(ImGuiMouseButton_Left))
                {
                    context.gameInputCaptureRequested = true;
                }
            }
        }
        else
        {
            ImGui::TextDisabled("No camera available in this scene.");
        }
    }
    ImGui::End();
}

void GamePanel::shutdown()
{
    framebuffer.destroy();
}