#include "Topbar.h"

#include "PanelManager.h"
#include "Panels/HierarchyPanel.h"
#include "Panels/EditorPanel.h"
#include "Panels/InspectorPanel.h"
#include "Panels/ContentDrawerPanel.h"
#include "Panels/GamePanel.h"
#include "../EditorContext.h"
#include "Assets/AssetPaths.h"
#include "../Systems/AssetType.h"

#include <filesystem>
#include <imgui.h>

void Topbar::draw(PanelManager& panelManager, EditorContext& context)
{
    if (ImGui::BeginMainMenuBar())
    {
        bool openCreateScene = false;
        bool openLoadScene = false;
        
        if (ImGui::BeginMenu("File"))
        {
            bool hasScene = context.canEditScene && !context.currentScenePath.empty();

            if (ImGui::MenuItem("Create Scene", nullptr, false, context.canEditScene))
            {
                openCreateScene = true;
            }

            if (ImGui::MenuItem("Load Scene", nullptr, false, context.canEditScene))
            {
                openLoadScene = true;
            }

            ImGui::Separator();

            if (ImGui::MenuItem("Save Scene", nullptr, false, hasScene))
            {
                context.saveScene();
            }

            if (ImGui::MenuItem("Reload Scene", nullptr, false, hasScene))
            {
                context.reloadScene();
            }

            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Window"))
        {
            if (ImGui::MenuItem("New Hierarchy"))
            {
                panelManager.createPanel<HierarchyPanel>();
            }

            if (ImGui::MenuItem("New Editor"))
            {
                panelManager.createPanel<EditorPanel>();
            }
            
            if (ImGui::MenuItem("New Inspector"))
            {
                panelManager.createPanel<InspectorPanel>();
            }
            
            if (ImGui::MenuItem("New Content Drawer"))
            {
                panelManager.createPanel<ContentDrawerPanel>();
            }
            
            if (ImGui::MenuItem("New Game"))
            {
                panelManager.createPanel<GamePanel>();
            }

            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Debug"))
        {
            if (ImGui::MenuItem("Save State"))
            {
                context.saveState();
            }

            if (ImGui::MenuItem("Restore State", nullptr, false, context.savedState.has_value() && !context.inputRecorder.isRecording() && !context.inputRecorder.isPlayingBack()))
            {
                context.restoreStateRequested = true;
            }

            ImGui::Separator();

            if (ImGui::MenuItem(context.inputRecorder.isRecording() ? "Stop Recording" : "Start Recording", nullptr, false, !context.canEditScene && !context.inputRecorder.isPlayingBack()))
            {
                context.toggleRecordingRequested = true;
            }

            if (ImGui::MenuItem(context.inputRecorder.isPlayingBack() ? "Stop Playback" : "Start Playback", nullptr, false, !context.canEditScene && context.inputRecorder.hasRecording() && !context.inputRecorder.isRecording()))
            {
                context.togglePlaybackRequested = true;
            }

            ImGui::EndMenu();
        }

        if (openCreateScene)
        {
            sceneNameBuffer[0] = '\0';
            scenePopupError.clear();
            ImGui::OpenPopup("Create Scene");
        }

        if (openLoadScene)
        {
            scenePopupError.clear();
            ImGui::OpenPopup("Load Scene");
        }

        drawScenePopups(context);
        ImGui::EndMainMenuBar();
    }
}

void Topbar::drawScenePopups(EditorContext& context)
{
    if (ImGui::BeginPopupModal("Create Scene", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Scene Name");
        ImGui::InputText("##SceneName", sceneNameBuffer, sizeof(sceneNameBuffer));
        ImGui::BeginDisabled(!context.canEditScene);

        if (ImGui::Button("Create"))
        {
            if (context.createScene(sceneNameBuffer))
            {
                ImGui::CloseCurrentPopup();
            }
            else
            {
                scenePopupError = "Invalid name, existing scene or file error.";
            }
        }

        ImGui::EndDisabled();
        ImGui::SameLine();

        if (ImGui::Button("Cancel"))
        {
            ImGui::CloseCurrentPopup();
        }
        if (!scenePopupError.empty())
        {
            ImGui::TextUnformatted(scenePopupError.c_str());
        }
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopupModal("Load Scene", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Available Scenes");
        ImGui::Separator();

        auto directory = AssetPaths::getGameRoot() / "Scenes";
        std::error_code error;
        ImGui::BeginDisabled(!context.canEditScene);

        for (std::filesystem::directory_iterator it(directory, error), end; !error && it != end; it.increment(error))
        {
            const auto& entry = *it;

            if (!entry.is_regular_file(error))
                continue;

            if (getAssetType(entry.path()) != AssetType::Scene)
                continue;

            std::string filename = entry.path().filename().string();

            if (ImGui::Selectable(filename.c_str()))
            {
                if (context.loadScene("game://Scenes/" + filename))
                {
                    ImGui::CloseCurrentPopup();
                    break;
                }
                scenePopupError = "Failed to load scene.";
            }
        }

        ImGui::EndDisabled();

        if (error)
        {
            ImGui::Text("Could not read scene directory.");
        }

        if (!scenePopupError.empty())
        {
            ImGui::TextUnformatted(scenePopupError.c_str());
        }

        ImGui::Separator();

        if (ImGui::Button("Cancel"))
        {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}