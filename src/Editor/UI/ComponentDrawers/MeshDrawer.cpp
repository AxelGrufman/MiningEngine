#include "MeshDrawer.h"

#include "../../EditorContext.h"
#include "ECS/Components/MeshComponent.h"
#include "Assets/MeshManager.h"
#include "../../Systems/EditorEntityActions.h"

#include <filesystem>
#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>
#include <imgui.h>


MeshDrawer::MeshDrawer() : ComponentDrawer("Mesh component", true, true){}

void MeshDrawer::drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    auto& mesh = entity.get_mut<MeshComponent>();

    ImGui::BeginDisabled(!context.canEditScene);
    
    ImGui::Text("Mesh");
    std::string meshPath = context.meshManager.getMeshPath(mesh.mesh);
    std::string meshName = meshPath.empty() ? "None" : std::filesystem::path(meshPath).filename().string();
    ImGui::Button(meshName.c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0.0f));
    if (context.canEditScene && ImGui::BeginDragDropTarget())
    {
        if (const ImGuiPayload* payload =ImGui::AcceptDragDropPayload("MESH_ASSET"))
        {
            const char* path = static_cast<const char*>(payload->Data);
            EditorEntityActions::assignMesh(entity, context.meshManager, path);
        }

        ImGui::EndDragDropTarget();
    }
    
    ImGui::Text("Local Rotation");
    ImGui::SetNextItemWidth(-1.0f);
    glm::vec3 rotationDegrees = glm::degrees(mesh.localRotation);
    if (ImGui::DragFloat3("##LocalRotation",
        glm::value_ptr(rotationDegrees), 0.5f))
    {
        mesh.localRotation = glm::radians(rotationDegrees);
    }
    
    ImGui::Text("Local Scale");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::DragFloat3("##LocalScale", glm::value_ptr(mesh.localScale), 0.1f);

    ImGui::EndDisabled();
}