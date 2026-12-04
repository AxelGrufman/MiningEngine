#pragma once

#include "Rendering/Framebuffer.h"
#include "../Panel.h"

#include <functional>

class EditorPanel : public Panel
{
public:
    explicit EditorPanel(unsigned int id) : Panel(id, "Editor")
    {
    }
    
    void draw(EditorContext& context) override;
    void shutdown() override;

private:
    Framebuffer framebuffer;
};