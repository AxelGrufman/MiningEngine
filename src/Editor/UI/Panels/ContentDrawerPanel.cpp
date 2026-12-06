#include "ContentDrawerPanel.h"

#include "Assets/AssetPaths.h"
#include "../../Systems/AssetType.h"

#include <imgui.h>

ContentDrawerPanel::ContentDrawerPanel(unsigned int id) : Panel(id, "Content Drawer"), currentDirectory(AssetPaths::getGameRoot()){}

void ContentDrawerPanel::draw(EditorContext& context)
{    
    if (ImGui::Begin(windowName.c_str(), &open))
    {
        ImGui::BeginDisabled(currentDirectory == AssetPaths::getGameRoot());

        if (ImGui::Button("Back"))
        {
            currentDirectory = currentDirectory.parent_path();
        }

        ImGui::EndDisabled();
        ImGui::SameLine();
        
        std::filesystem::path relativePath = currentDirectory.lexically_relative(AssetPaths::getGameRoot());
        std::string displayPath = "GameAssets/";

        if (relativePath != ".")
        {
            displayPath += relativePath.generic_string();
        }

        ImGui::TextUnformatted(displayPath.c_str());

        ImGui::Separator();

        for (const auto& entry : std::filesystem::directory_iterator(currentDirectory))
        {
            std::string name = entry.path().filename().string();

            if (entry.is_directory())
            {
                name = "[Folder] " + name;
            }

            if (ImGui::Selectable(name.c_str(), false, ImGuiSelectableFlags_AllowDoubleClick))
            {
                if (entry.is_directory() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                {
                    currentDirectory = entry.path();
                    break;
                }
            }
            
            if (!entry.is_directory())
            {
                AssetType type = getAssetType(entry.path());
                const char* payloadType = nullptr;

                switch (type)
                {
                    case AssetType::Mesh:
                        payloadType = "MESH_ASSET";
                        break;
                    case AssetType::Material:
                        payloadType = "MATERIAL_ASSET";
                        break;
                    case AssetType::Texture:
                        payloadType = "TEXTURE_ASSET";
                        break;
                    default:
                        break;
                }

                if (payloadType && ImGui::BeginDragDropSource())
                {
                    std::string assetPath = "game://" + entry.path().lexically_relative(AssetPaths::getGameRoot()).generic_string();
                    ImGui::SetDragDropPayload(payloadType, assetPath.c_str(), assetPath.size() + 1);
                    ImGui::TextUnformatted(name.c_str());
                    ImGui::EndDragDropSource();
                }
            }
        }

        ImGui::End();
    }
}