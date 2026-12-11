#pragma once

#include "ComponentDrawer.h"

class PlayerDrawer : public ComponentDrawer
{
public:
    PlayerDrawer();

protected:
    void drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID) override;
};