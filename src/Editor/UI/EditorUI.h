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
    void draw(EditorContext& context);
    void endFrame();
    
    bool wantsKeyboardInput() const;
    
private:
    PanelManager panelManager;
    Dockspace dockspace;
    Topbar topbar;
};