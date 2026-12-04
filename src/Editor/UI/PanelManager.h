#pragma once

#include "Panel.h"

#include <vector>
#include <memory>

class PanelManager
{
public:
    void draw(EditorContext& context);
    void shutdown();
    void removeClosedPanels();

    template<typename T> void createPanel()
    {
        panels.push_back(std::make_unique<T>(nextPanelID++));
    }
    
private:
    std::vector<std::unique_ptr<Panel>> panels;

    unsigned int nextPanelID = 1;
};