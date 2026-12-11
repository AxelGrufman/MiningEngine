#pragma once

#include "ComponentDrawer.h"

class MaterialDrawer : public ComponentDrawer
{
public:
    MaterialDrawer();

protected:
    void drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID) override;
};