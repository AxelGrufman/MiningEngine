#pragma once

#include "../Panel.h"

class HierarchyPanel : public Panel
{
public:
    explicit HierarchyPanel(unsigned int id) : Panel(id, "Hierarchy")
    {
    }
    
    void draw(EditorContext& context) override;
};