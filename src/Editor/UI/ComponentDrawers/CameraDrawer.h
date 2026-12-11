#pragma once

#include "ComponentDrawer.h"

class CameraDrawer : public ComponentDrawer
{
public:
    CameraDrawer();
    
protected:
    void drawContent(EditorContext& context, flecs::entity entity, flecs::id componentID) override;
};
