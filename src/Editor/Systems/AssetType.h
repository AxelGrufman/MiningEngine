#pragma once

#include <filesystem>
#include <algorithm>
#include <cctype>
#include <string>

enum class AssetType
{
    Unknown,
    Mesh,
    Material,
    Texture,
    Scene
};

inline AssetType getAssetType(const std::filesystem::path& path)
{
    std::string extension = path.extension().string();

    std::transform(extension.begin(), extension.end(), extension.begin(), [](unsigned char c)
        {
            return std::tolower(c);
        });

    if (extension == ".obj")
        return AssetType::Mesh;

    if (extension == ".mat")
        return AssetType::Material;

    if (extension == ".png" || extension == ".jpg" || extension == ".jpeg")
        return AssetType::Texture;

    if (extension == ".mscene")
        return AssetType::Scene;

    return AssetType::Unknown;
}