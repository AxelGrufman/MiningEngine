#pragma once

#include "ComponentDrawer.h"

class MeshDrawer : public ComponentDrawer
{
public:
    MeshDrawer();

protected:
    void drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID) override;
};