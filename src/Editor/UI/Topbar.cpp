#include "Topbar.h"

#include "PanelManager.h"
#include "Panels/HierarchyPanel.h"
#include "Panels/EditorPanel.h"
#include "Panels/InspectorPanel.h"
#include "Panels/ContentDrawerPanel.h"

#include <imgui.h>

void Topbar::draw(PanelManager& panelManager)
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            ImGui::MenuItem("Save Scene", nullptr, false, false);
            ImGui::MenuItem("Reload Scene", nullptr, false, false);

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

            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}