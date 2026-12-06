#include "MaterialManager.h"

#include "TextureManager.h"
#include "AssetPaths.h"

#include <fstream>
#include <sstream>
#include <filesystem>
#include <iostream>
#include <utility>

static bool parseColor(const std::string& text, glm::vec4& color)
{
    std::istringstream stream(text);
    char comma1, comma2, comma3;
    if (!(stream >> color.r >> comma1 >> color.g >> comma2 >> color.b >> comma3 >> color.a))
    {
        return false;
    }

    return comma1 == ',' && comma2 == ',' && comma3 == ',' && (stream >> std::ws).eof();
}

Material* MaterialManager::loadMaterial(const std::string& assetPath, TextureManager& textureManager)
{
    if (assetPath.empty())
        return nullptr;



    std::filesystem::path resolvedPath = AssetPaths::resolve(assetPath);
    auto it = materials.find(assetPath);

    if (it != materials.end())
    {
        return it->second.get();
    }

    std::ifstream file(resolvedPath);

    if (!file.is_open())
    {
        std::cerr << "Failed to open material: " << resolvedPath << '\n';
        return nullptr;
    }

    auto material = std::make_unique<Material>();

    std::string texturePath;
    std::string line;

    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        auto separator = line.find('=');

        if (separator == std::string::npos)
            continue;

        std::string key = line.substr(0, separator);
        std::string value = line.substr(separator + 1);

        if (key == "color")
        {
            glm::vec4 color;

            if (!parseColor(value, color))
            {
                std::cerr << "Invalid material color: " << resolvedPath << '\n';
                return nullptr;
            }

            material->color = glm::clamp(color, 0.0f, 1.0f);
        }
        else if (key == "texture")
        {
            texturePath = value;
        }
    }

    if (!texturePath.empty())
    {
        material->texture = textureManager.loadTexture(texturePath);

        if (!material->texture)
        {
            std::cerr << "Failed to load material texture: " << texturePath << '\n';

            return nullptr;
        }
    }

    Material* materialPtr = material.get();
    materials.emplace(assetPath, std::move(material));

    return materialPtr;
}

std::string MaterialManager::getMaterialPath(const Material* material) const
{
    if (!material)
        return {};

    for (const auto& [path, storedMaterial] : materials)
    {
        if (storedMaterial.get() == material)
        {
            return path;
        }
    }

    return {};
}

void MaterialManager::destroy()
{
    materials.clear();
}