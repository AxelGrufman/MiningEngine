#include "HierarchyPanel.h"

#include <imgui.h>

void HierarchyPanel::draw(EditorContext& context)
{
    ImGui::Begin(windowName.c_str(), &open);

    ImGui::Text("MiningEngine Level Editor");

    ImGui::End();
}