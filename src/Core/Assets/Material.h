#pragma once

#include <glm/glm.hpp>

class Texture;

struct Material
{
    glm::vec4 color{1.0f};
    Texture* texture = nullptr;
};