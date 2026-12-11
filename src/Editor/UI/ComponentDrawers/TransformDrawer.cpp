#include "TransformDrawer.h"

#include "../../EditorContext.h"
#include "ECS/Components/TransformComponent.h"

#include <glm/gtc/type_ptr.hpp>
#include <glm/trigonometric.hpp>
#include <imgui.h>

TransformDrawer::TransformDrawer() : ComponentDrawer("Transform component", false, false){}

void TransformDrawer::drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    auto& transform = entity.get_mut<TransformComponent>();

    ImGui::BeginDisabled(!context.canEditScene);
    ImGui::Text("Position");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::DragFloat3("##Position", glm::value_ptr(transform.position), 0.1f);

    ImGui::Text("Rotation");
    ImGui::SetNextItemWidth(-1.0f);
    glm::vec3 rotationDegrees = glm::degrees(transform.rotation);
    if (ImGui::DragFloat3("##Rotation", glm::value_ptr(rotationDegrees), 0.5f))
    {
        transform.rotation = glm::radians(rotationDegrees);
    }

    ImGui::Text("Scale");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::DragFloat3("##Scale", glm::value_ptr(transform.scale), 0.1f);
    ImGui::EndDisabled();
}