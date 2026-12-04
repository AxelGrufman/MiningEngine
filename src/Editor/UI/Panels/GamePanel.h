#pragma once

#include "Rendering/Framebuffer.h"

#include <functional>

class GamePanel
{
public:
    void draw(const std::function<void(int, int)>& renderScene);
    void shutdown();

private:
    Framebuffer framebuffer;
};


