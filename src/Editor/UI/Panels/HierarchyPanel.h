#pragma once

#include "../Panel.h"

#include <cstdint>
#include <vector>
#include <imgui.h>

class HierarchyPanel : public Panel
{
public:
    explicit HierarchyPanel(unsigned int id) : Panel(id, "Hierarchy")
    {
    }
    
    void draw(EditorContext& context) override;
    
private:
    void drawContextMenu(EditorContext& context);
    void drawEntityContextMenu(EditorContext& context);
    
    std::uint64_t renamingEntityID = 0;
    std::vector<char> renameBuffer;
    bool focusRenameInput = false;
    
    ImGuiTextFilter searchFilter;
};