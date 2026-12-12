#include "TextureManager.h"

#include "AssetPaths.h"

#include <iostream>

Texture* TextureManager::loadTexture(const std::string& path)
{
    if (path.empty() || path == "none")
        return nullptr;

    auto it = textures.find(path);

    if (it != textures.end())
        return it->second.get();

    auto texture = std::make_unique<Texture>();

    if (!texture->load(AssetPaths::resolve(path).string()))
    {
        std::cerr << "[TextureManager] Warning: Failed to load " << path << '\n';
        return nullptr;
    }

    Texture* result = texture.get();

    textures.emplace(path, std::move(texture));

    return result;
}

bool TextureManager::reloadTexture(const std::string& path)
{
    auto it = textures.find(path);

    if (it == textures.end())
        return false;

    if (!it->second->load(AssetPaths::resolve(path).string()))
    {
        std::cerr << "Failed to reload texture: " << path << '\n';
        return false;
    }

    std::cout << "Reloaded texture: " << path << '\n';
    return true;
}

void TextureManager::destroy()
{
    for (auto& [path, texture] : textures)
    {
        texture->destroy();
    }

    textures.clear();
}

std::vector<std::string> TextureManager::getLoadedTexturePaths() const
{
    std::vector<std::string> paths;
    paths.reserve(textures.size());

    for (const auto& [path, texture] : textures)
    {
        paths.push_back(path);
    }

    return paths;
}