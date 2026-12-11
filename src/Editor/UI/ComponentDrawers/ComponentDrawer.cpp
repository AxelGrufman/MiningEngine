#include "ComponentDrawer.h"

#include <imgui.h>
#include "../../EditorContext.h"

ComponentDrawer::ComponentDrawer(const std::string& displayName, bool removable,  bool disableable) : displayName(displayName),removable(removable),disableable(disableable){}

bool ComponentDrawer::draw(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    bool removeRequested = false;
    
    const float rightEdge = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
    const std::string componentKey = std::to_string(entity.id()) + ":" + std::to_string(componentID.raw_id());
    ImGui::PushID(componentKey.c_str());
    ImGui::BeginGroup();
    ImGui::TextUnformatted(getDisplayName(componentID).c_str());
    
    if (removable)
    {
        ImGui::SameLine(rightEdge - ImGui::GetWindowPos().x - ImGui::CalcTextSize("X").x - ImGui::GetStyle().FramePadding.x * 2.0f);
        ImGui::BeginDisabled(!context.canEditScene);
        removeRequested = ImGui::SmallButton("X");
        ImGui::EndDisabled();
    }
    ImGui::Separator();

    drawContent(context, entity, componentID);

    ImGui::EndGroup();
    
    ImVec2 min = ImGui::GetItemRectMin();
    ImVec2 max = ImGui::GetItemRectMax();

    min.x -= 4.0f;
    min.y -= 4.0f;

    max.x = rightEdge;
    max.y += 4.0f;

    ImGui::GetWindowDrawList()->AddRect(min, max, ImGui::GetColorU32(ImGuiCol_Border),4.0f);
    ImGui::PopID();
    ImGui::Dummy(ImVec2(0.0f, 8.0f));
    
    return removeRequested;
}