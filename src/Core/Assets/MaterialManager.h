#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "Material.h"

class TextureManager;

class MaterialManager
{
public:
    Material* loadMaterial(const std::string& assetPath, TextureManager& textureManager);
    std::string getMaterialPath(const Material* material) const;
    void destroy();

private:
    std::unordered_map<std::string, std::unique_ptr<Material>> materials;
};