#pragma once

#include <filesystem>
#include <string>

class AssetPaths
{
public:
    static void initialize(const std::filesystem::path& engineRoot, const std::filesystem::path& gameRoo);
    static std::filesystem::path resolve(const std::string& path);

    static const std::filesystem::path& getEngineRoot();
    static const std::filesystem::path& getGameRoot();

private:
    static std::filesystem::path engineAssetRoot;
    static std::filesystem::path gameAssetRoot;
};