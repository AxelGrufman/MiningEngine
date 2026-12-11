#include "FileChangeTracker.h"

FileChangeTracker::FileChangeTracker(const std::filesystem::path& path) : filePath(path)
{
    std::error_code error;
    auto timestamp = std::filesystem::last_write_time(filePath, error);

    if (!error)
    {
        lastWriteTime = timestamp;
    }
}

bool FileChangeTracker::hasChanged()
{
    std::error_code error;
    auto timestamp = std::filesystem::last_write_time(filePath, error);
    std::optional<std::filesystem::file_time_type> currentWriteTime;

    if (!error)
    {
        currentWriteTime = timestamp;
    }

    if (currentWriteTime == lastWriteTime)
        return false;

    lastWriteTime = currentWriteTime;

    return true;
}