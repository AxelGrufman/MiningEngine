#include "CameraDrawer.h"

#include "../../EditorContext.h"
#include "ECS/Components/CameraComponent.h"

#include <imgui.h>

CameraDrawer::CameraDrawer(): ComponentDrawer("Camera component", true, true){}

void CameraDrawer::drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    auto& camera = entity.get_mut<CameraComponent>();

    ImGui::BeginDisabled(!context.canEditScene);

    const char* projectionModes[] =
    {
        "Perspective",
        "Orthographic"
    };

    int projectionMode = static_cast<int>(camera.getProjectionMode());

    ImGui::Text("Projection Mode");
    ImGui::SetNextItemWidth(-1.0f);

    if (ImGui::Combo("##ProjectionMode", &projectionMode, projectionModes, 2))
    {
        camera.setProjectionMode(static_cast<CameraComponent::ProjectionMode>(projectionMode));
    }
    
    if (camera.getProjectionMode() == CameraComponent::ProjectionMode::Perspective)
    {
        float fov = camera.getFieldOfView();

        ImGui::Text("Field of View");
        ImGui::SetNextItemWidth(-1.0f);

        if (ImGui::DragFloat("##FOV", &fov, 0.5f, 1.0f, 179.0f))
        {
            camera.setFieldOfView(fov);
        }
    }
    else
    {
        float size = camera.getOrthographicSize();

        ImGui::Text("Orthographic Size");
        ImGui::SetNextItemWidth(-1.0f);

        if (ImGui::DragFloat("##OrthoSize", &size, 0.1f, 0.01f))
        {
            camera.setOrthographicSize(size);
        }
    }
    
    float nearPlane = camera.getNearPlane();
    float farPlane = camera.getFarPlane();

    ImGui::Text("Near Clipping Plane");
    ImGui::SetNextItemWidth(-1.0f);

    if (ImGui::DragFloat("##NearPlane", &nearPlane, 0.01f))
    {
        camera.setNearPlane(nearPlane);
    }

    ImGui::Text("Far Clipping Plane");
    ImGui::SetNextItemWidth(-1.0f);

    if (ImGui::DragFloat("##FarPlane", &farPlane, 0.5f))
    {
        camera.setFarPlane(farPlane);
    }

    ImGui::EndDisabled();
}