#pragma once

#include "IO/FileChangeTracker.h"
#include "IO/DebounceTimer.h"

#include <chrono>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

class MeshManager;
class TextureManager;

class AssetReloadManager
{
public:
    void update(MeshManager& meshManager, TextureManager& textureManager);

private:
    struct TrackedAsset
    {
        FileChangeTracker tracker;
        DebounceTimer debounce{std::chrono::milliseconds(500)};
    };

    using AssetTrackers = std::unordered_map<std::string, TrackedAsset>;

    AssetTrackers meshTrackers;
    AssetTrackers textureTrackers;

    void updateAssets(const std::vector<std::string>& paths, AssetTrackers& trackers, const std::function<bool(const std::string&)>& reloadAsset);
};