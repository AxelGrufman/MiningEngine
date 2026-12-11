#include "InspectorPanel.h"

#include "../../EditorContext.h"
#include "../../Systems/EditorEntityActions.h"
#include "ECS/Components/NameComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Components/MeshComponent.h"
#include "ECS/Components/MaterialComponent.h"
#include "ECS/Components/PlayerComponent.h"
#include "ECS/Components/CameraComponent.h"
#include "../ComponentDrawers/TransformDrawer.h"
#include "../ComponentDrawers/MeshDrawer.h"
#include "../ComponentDrawers/MaterialDrawer.h"
#include "../ComponentDrawers/PlayerDrawer.h"
#include "../ComponentDrawers/CameraDrawer.h"

#include <imgui.h>
#include <algorithm>

InspectorPanel::InspectorPanel(unsigned int id) : Panel(id, "Inspector")
{
    componentRegistry.registerComponent<TransformComponent, TransformDrawer>("Transform", false);
    componentRegistry.registerComponent<MeshComponent, MeshDrawer>("Mesh");
    componentRegistry.registerComponent<MaterialComponent, MaterialDrawer>("Material");
    componentRegistry.registerComponent<PlayerComponent, PlayerDrawer>("Player");
    componentRegistry.registerComponent<CameraComponent, CameraDrawer>("Camera");
    componentRegistry.registerScripts();
}

void InspectorPanel::draw(EditorContext& context)
{
    if (ImGui::Begin(windowName.c_str(), &open))
    {
        const auto& selection = context.selectedEntities;
        
        if (selection.empty())
        {
            ImGui::Text("No object selected");
        }
        else if (selection.size() > 1)
        {
            ImGui::TextDisabled( "%zu objects selected", selection.size());
        }
        else
        {
            drawEntity(context, selection.front());
        }
        
    }
    
    ImGui::End();
}

void InspectorPanel::drawEntity(EditorContext& context, flecs::entity entity)
{
    drawHeader(context, entity);

    ImGui::Separator();
    
    for (const auto& entry : componentRegistry.getEntries())
    {
        for (const auto& componentID : entry.getComponentIDs(entity))
        {
            if (entry.drawer->draw(context, entity, componentID) && context.canEditScene)
            {
                entry.removeComponent(entity, componentID);
            }
        }
    }
    
    ImGui::Spacing();

    ImGui::BeginDisabled(!context.canEditScene);

    if (ImGui::Button("Add Component",
        ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
    {
        ImGui::OpenPopup("AddComponentPopup");
    }

    if (ImGui::BeginPopup("AddComponentPopup"))
    {
        for (const auto& entry : componentRegistry.getEntries())
        {
            for (const auto& componentName : entry.getAddableComponentNames(context, entity))
            {
                if (ImGui::MenuItem(componentName.c_str()))
                {
                    entry.addComponent(entity, componentName);
                }
            }
        }

        ImGui::EndPopup();
    }

    ImGui::EndDisabled();
}

void InspectorPanel::drawHeader(EditorContext& context, flecs::entity entity)
{
    if (!entity.has<NameComponent>())
        return;

    const auto& name = entity.get<NameComponent>();
    
    if (inspectedEntityID != entity.id() || !nameInputActive)
    {
        inspectedEntityID = entity.id();
        nameBuffer.assign(name.name.begin(), name.name.end());
        nameBuffer.resize(std::max<std::size_t>(256, name.name.size() + 1), '\0');
        nameInputActive = false;
    }

    ImGui::Text("Name");
    ImGui::SameLine();
    ImGui::PushID(std::to_string(entity.id()).c_str());

    ImGui::BeginDisabled(!context.canEditScene);
    ImGui::SetNextItemWidth(-1.0f);

    bool confirmed = ImGui::InputText("##EntityName", nameBuffer.data(), nameBuffer.size(), ImGuiInputTextFlags_EnterReturnsTrue);
    nameInputActive = ImGui::IsItemActive();

    if (context.canEditScene && (confirmed || ImGui::IsItemDeactivatedAfterEdit()))
    {
        EditorEntityActions::renameEntity(entity,nameBuffer.data());
    }

    ImGui::EndDisabled();
    ImGui::PopID();
    
    ImGui::Text("Layer");
    ImGui::SameLine();
    ImGui::TextDisabled("Not implemented");

    ImGui::Text("Tags");
    ImGui::SameLine();
    ImGui::TextDisabled("Not implemented");
}