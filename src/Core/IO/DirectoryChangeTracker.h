#pragma once

#include <filesystem>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <optional>

#include "FileChangeTracker.h"

class DirectoryChangeTracker
{
public:
    DirectoryChangeTracker(const std::filesystem::path& directory, const std::unordered_set<std::string>& extensions, const std::unordered_set<std::string>& excludedDirectories = {});
    bool hasChanged();

private:
    std::filesystem::path directory;
    std::unordered_set<std::string> extensions;
    std::unordered_map<std::filesystem::path, FileChangeTracker> trackedFiles;
    
    std::unordered_set<std::string> excludedDirectories;
    std::optional<std::unordered_set<std::filesystem::path>> discoverFiles() const;
};