#include "AssetReloadManager.h"

#include "Assets/AssetPaths.h"
#include "Assets/MeshManager.h"
#include "Assets/TextureManager.h"

void AssetReloadManager::update(MeshManager& meshManager, TextureManager& textureManager)
{
    updateAssets(meshManager.getLoadedMeshPaths(), meshTrackers, [&](const std::string& path)
    {
        return meshManager.reloadMesh(path);
    });

    updateAssets(textureManager.getLoadedTexturePaths(), textureTrackers, [&](const std::string& path)
    {
        return textureManager.reloadTexture(path);
    });
}

void AssetReloadManager::updateAssets(const std::vector<std::string>& paths, AssetTrackers& trackers, const std::function<bool(const std::string&)>& reloadAsset)
{
    for (const auto& path : paths)
    {
        auto it = trackers.find(path);

        if (it == trackers.end())
        {
            it = trackers.emplace(path, TrackedAsset{FileChangeTracker(AssetPaths::resolve(path))}).first;
        }

        auto& asset = it->second;

        if (asset.tracker.hasChanged())
        {
            asset.debounce.signal();
        }

        if (asset.debounce.isReady())
        {
            reloadAsset(path);
        }
    }
}