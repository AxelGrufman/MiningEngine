#pragma once

#include "ComponentDrawer.h"

class ScriptDrawer : public ComponentDrawer
{
public:
    ScriptDrawer();

protected:
    std::string getDisplayName(flecs::id componentID) const override;
    void drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID) override;
};