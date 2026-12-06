#include "AssetPaths.h"

std::filesystem::path AssetPaths::engineAssetRoot;
std::filesystem::path AssetPaths::gameAssetRoot;

void AssetPaths::initialize(const std::filesystem::path& engineRoot, const std::filesystem::path& gameRoot)
{
    engineAssetRoot = std::filesystem::absolute(engineRoot).lexically_normal();
    gameAssetRoot = std::filesystem::absolute(gameRoot).lexically_normal();
}

std::filesystem::path AssetPaths::resolve(const std::string& path)
{
    if (path.empty())
        return {};

    if (path.starts_with("engine://"))
    {
        return (engineAssetRoot / path.substr(9)).lexically_normal();
    }

    if (path.starts_with("game://"))
    {
        return (gameAssetRoot / path.substr(7)).lexically_normal();
    }

    return std::filesystem::path(path).lexically_normal();
}

const std::filesystem::path& AssetPaths::getEngineRoot()
{
    return engineAssetRoot;
}

const std::filesystem::path& AssetPaths::getGameRoot()
{
    return gameAssetRoot;
}