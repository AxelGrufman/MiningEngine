#include "PlayerDrawer.h"

#include "../../EditorContext.h"
#include "ECS/Components/PlayerComponent.h"

#include <imgui.h>

PlayerDrawer::PlayerDrawer() : ComponentDrawer("Player component", true, true){}

void PlayerDrawer::drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID)
{
    auto& player = entity.get_mut<PlayerComponent>();

    ImGui::BeginDisabled(!context.canEditScene);

    ImGui::Text("Player Index");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputInt("##PlayerIndex", &player.playerIndex);

    ImGui::EndDisabled();
}