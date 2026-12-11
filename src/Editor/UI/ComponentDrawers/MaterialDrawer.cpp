#include "MaterialDrawer.h"

#include "../../EditorContext.h"
#include "ECS/Components/MaterialComponent.h"
#include "Assets/MaterialManager.h"
#include "../../Systems/EditorEntityActions.h"

#include <filesystem>
#include <imgui.h>

MaterialDrawer::MaterialDrawer() : ComponentDrawer("Material component", true, true){}

void MaterialDrawer::drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    ImGui::Text("Material");
    const auto& component = entity.get<MaterialComponent>();
    std::string materialPath = context.materialManager.getMaterialPath(component.material);
    std::string materialName = materialPath.empty() ? "None" : std::filesystem::path(materialPath).filename().string();
    ImGui::BeginDisabled(!context.canEditScene);
    ImGui::Button(materialName.c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0.0f));
    if (context.canEditScene && ImGui::BeginDragDropTarget())
    {
        if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("MATERIAL_ASSET"))
        {
            const char* path = static_cast<const char*>(payload->Data);
            EditorEntityActions::assignMaterial(entity, context.materialManager, context.textureManager, path);
        }

        ImGui::EndDragDropTarget();
    }
    ImGui::EndDisabled();
}