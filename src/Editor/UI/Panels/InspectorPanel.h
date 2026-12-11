#pragma once

#include "../Panel.h"

#include "../ComponentDrawers/ComponentRegistry.h"
#include "../ComponentDrawers/ScriptDrawer.h"

#include <flecs.h>
#include <vector>
#include <cstdint>

class InspectorPanel : public Panel
{
public:
    explicit InspectorPanel(unsigned int id);
    void draw(EditorContext& context) override;
    
private:
    void drawEntity(EditorContext& context, flecs::entity entity);    
    void drawHeader(EditorContext& context, flecs::entity entity);
    
    std::vector<char> nameBuffer;
    std::uint64_t inspectedEntityID = 0;
    bool nameInputActive = false;
    
    ComponentRegistry componentRegistry;
};
