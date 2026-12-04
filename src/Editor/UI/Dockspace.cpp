#include "Dockspace.h"

#include <imgui.h>

void Dockspace::draw()
{
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
}