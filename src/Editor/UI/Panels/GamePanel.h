#pragma once

#include "../Panel.h"
#include "Rendering/Framebuffer.h"
#include <flecs.h>

class GamePanel : public Panel
{
public:
    explicit GamePanel(unsigned int id) : Panel(id, "Game") {}

    void draw(EditorContext& context) override;
    void shutdown() override;

private:
    Framebuffer framebuffer;
    flecs::entity selectedCamera;
};