#include "PanelManager.h"

void PanelManager::draw(EditorContext& context)
{
    for (auto& panel : panels)
    {
        if (panel->isOpen())
        {
            panel->draw(context);
        }
    }
}

void PanelManager::shutdown()
{
    for (auto& panel : panels)
    {
        panel->shutdown();
    }

    panels.clear();
}

void PanelManager::removeClosedPanels()
{
    std::erase_if(panels, [](const auto& panel)
    {
        if (panel->isOpen())
            return false;

        panel->shutdown();

        return true;
    });
}