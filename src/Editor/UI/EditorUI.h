#pragma once

#include "PanelManager.h"
#include "Dockspace.h"
#include "Topbar.h"

#include <functional>

struct GLFWwindow;

class EditorUI
{
public:
    bool initialize(GLFWwindow* window);
    void shutdown();

    void beginFrame();
    void draw(const std::function<void(int, int)>& renderEditorScene);
    void endFrame();
    
private:
    PanelManager panelManager;
    Dockspace dockspace;
    Topbar topbar;
};