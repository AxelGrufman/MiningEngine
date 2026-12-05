#include "HierarchyPanel.h"

#include "../../EditorContext.h"
#include "Scene/Scene.h"
#include "ECS/Components/NameComponent.h"
#include "ECS/Components/LevelObjectTag.h"

#include "../../Systems/EditorEntityActions.h"
#include "../../Systems/PrimitiveCatalog.h"

#include <imgui.h>
#include <algorithm>

void HierarchyPanel::draw(EditorContext& context)
{
    if (renamingEntityID != 0)
    {
        if (!context.canEditScene || !context.scene.getWorld().is_alive(renamingEntityID))
        {
            renamingEntityID = 0;
            renameBuffer.clear();
            focusRenameInput = false;
        }
    }
    
    if (ImGui::Begin(windowName.c_str(), &open))
    {
        searchFilter.Draw("##HierarchySearch", -1.0f);
        ImGui::Separator();
        
        bool openEntityMenu = false;
        flecs::entity renameTarget;
        bool finishRename = false;
        bool cancelRename = false;
        
        context.scene.getWorld().each([&](flecs::entity entity, const NameComponent& name)
        {
            if (!entity.has<LevelObjectTag>())
                return;
            
            if (renamingEntityID != entity.id() && !searchFilter.PassFilter(name.name.c_str()))
            {
                return;
            }
            
            if (renamingEntityID == entity.id())
            {
                if (focusRenameInput)
                {
                    ImGui::SetKeyboardFocusHere();
                    focusRenameInput = false;
                }

                ImGui::SetNextItemWidth(-1.0f);

                bool escapePressed = ImGui::IsKeyPressed(ImGuiKey_Escape, false);
                bool enterPressed = ImGui::InputText("##Rename", renameBuffer.data(), renameBuffer.size(), ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);

                if (escapePressed)
                {
                    cancelRename = true;
                    finishRename = true;
                }
                else if (enterPressed || ImGui::IsItemDeactivated())
                {
                    renameTarget = entity;
                    finishRename = true;
                }

                return;
            }

                std::string label = name.name + "###Entity_" + std::to_string(entity.id());
                auto& selection = context.selectedEntities;
                auto it = std::find(selection.begin(), selection.end(), entity);
                bool isSelected = it != selection.end();

                if (ImGui::Selectable(label.c_str(), isSelected))
                {
                    if (ImGui::GetIO().KeyShift)
                    {
                        if (isSelected)
                        {
                            selection.erase(it);
                        }
                        else
                        {
                            selection.push_back(entity); 
                        }
                    }
                    else
                    {
                        selection.clear();
                        selection.push_back(entity);
                    }
                }
            
                if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right))
                {
                    if (!isSelected)
                   {
                        selection.clear();
                        selection.push_back(entity);
                   }
                    openEntityMenu = true;
                }
            }
        );
        
        if (finishRename)
        {
            if (!cancelRename && context.canEditScene)
            {
                EditorEntityActions::renameEntity(renameTarget, renameBuffer.data());
            }

            renamingEntityID = 0;
            renameBuffer.clear();
            focusRenameInput = false;
        }
        
        if (openEntityMenu)
        {
            ImGui::OpenPopup("EntityContextMenu");
        }
        else if (ImGui::IsWindowHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right) && !ImGui::IsAnyItemHovered())
        {
            ImGui::OpenPopup("HierarchyContextMenu");
        }
        
        if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered())
        {
            context.selectedEntities.clear();
        }
        
        drawContextMenu(context);
        drawEntityContextMenu(context);
    }

    ImGui::End();
}

void HierarchyPanel::drawContextMenu(EditorContext& context)
{
    if (ImGui::BeginPopup("HierarchyContextMenu"))
    {
        if (ImGui::BeginMenu("Add GameObject", context.canEditScene))
        {
            if (ImGui::MenuItem("Empty GameObject"))
            {
                auto entity = EditorEntityActions::createEmpty(context.scene);

                context.selectedEntities.clear();
                context.selectedEntities.push_back(entity);
            }
            ImGui::Separator();

            for (const auto& primitive : PrimitiveCatalog::primitives)
            {
                if (ImGui::MenuItem(primitive.name))
                {
                    auto entity = EditorEntityActions::createFromMesh(context.scene, context.meshManager, primitive.meshPath);

                    if (entity.id() != 0 && entity.is_alive())
                    {
                        context.selectedEntities.clear();
                        context.selectedEntities.push_back(entity);
                    }
                }
            }

            ImGui::EndMenu();
        }

        ImGui::EndPopup();
    }
}

void HierarchyPanel::drawEntityContextMenu(EditorContext& context)
{
    if (ImGui::BeginPopup("EntityContextMenu"))
    {
        if (ImGui::MenuItem("Rename", nullptr, false, context.canEditScene && context.selectedEntities.size() == 1))
        {
            auto entity = context.selectedEntities.front();
            const auto& name = entity.get<NameComponent>().name;

            renamingEntityID = entity.id();
            renameBuffer.assign(name.begin(), name.end());
            renameBuffer.resize(std::max<std::size_t>(256, name.size() + 1), '\0');

            focusRenameInput = true;
        }
        
        if (ImGui::MenuItem("Duplicate", nullptr, false, context.canEditScene && !context.selectedEntities.empty()))
        {
            context.duplicateSelection();
        }
        
        ImGui::Separator();
        
        if (ImGui::MenuItem("Delete", nullptr, false, context.canEditScene && !context.selectedEntities.empty()))
        {
            context.deleteSelection();
        }
        ImGui::EndPopup();
    }
}