#include "ScriptDrawer.h"

#include "../../EditorContext.h"

#include <imgui.h>
#include <algorithm>

ScriptDrawer::ScriptDrawer() : ComponentDrawer("Script", true, true){}

std::string ScriptDrawer::getDisplayName(flecs::id componentID) const
{
    auto scriptIdentity = componentID.second();

    return std::string(scriptIdentity.name().c_str()) + " (Script)";
}

void ScriptDrawer::drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    if (!context.scriptBuildManager)
    {
        ImGui::TextDisabled("No managed game project available");
        return;
    }

    const std::string scriptName = componentID.second().name().c_str();
    const auto& availableScripts = context.scriptBuildManager->getAvailableScripts();

    if (std::find(availableScripts.begin(), availableScripts.end(), scriptName) == availableScripts.end())
    {
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.3f, 1.0f), "Missing script");
    }
}