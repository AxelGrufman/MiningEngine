#pragma once

#include "ComponentDrawer.h"

class TransformDrawer : public ComponentDrawer
{
public:
    TransformDrawer();

protected:
    void drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID) override;
};