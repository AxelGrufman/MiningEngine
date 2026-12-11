#pragma once

#include <filesystem>
#include <optional>

class FileChangeTracker
{
public:
    explicit FileChangeTracker(const std::filesystem::path& path);
    bool hasChanged();

private:
    std::filesystem::path filePath;
    std::optional<std::filesystem::file_time_type> lastWriteTime;
};