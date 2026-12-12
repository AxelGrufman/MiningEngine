#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "Rendering/Texture.h"

class TextureManager
{
public:
    Texture* loadTexture(const std::string& path);
    bool reloadTexture(const std::string& path);
    void destroy();
    std::vector<std::string> getLoadedTexturePaths() const;

private:
    std::unordered_map<std::string, std::unique_ptr<Texture>> textures;
};