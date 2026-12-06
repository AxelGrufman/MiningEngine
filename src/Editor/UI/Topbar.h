#pragma once

class PanelManager;
class EditorContext;

#include <string>

class Topbar
{
public:
    void draw(PanelManager& panelManager, EditorContext& context);
    
private:
    char sceneNameBuffer[128] = {};
    std::string scenePopupError;
    void drawScenePopups(EditorContext& context);
    
    
};