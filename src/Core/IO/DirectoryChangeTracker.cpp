#include "DirectoryChangeTracker.h"

DirectoryChangeTracker::DirectoryChangeTracker(const std::filesystem::path& directory, const std::unordered_set<std::string>& extensions, const std::unordered_set<std::string>& excludedDirectories) : directory(directory), extensions(extensions), excludedDirectories(excludedDirectories)
{
    auto files = discoverFiles();

    if (!files)
        return;

    for (const auto& path : *files)
    {
        trackedFiles.try_emplace(path, path);
    }
}

bool DirectoryChangeTracker::hasChanged()
{
    auto files = discoverFiles();

    if (!files)
        return false;

    bool changed = false;

    for (const auto& path : *files)
    {
        auto [it, inserted] = trackedFiles.try_emplace(path, path);

        if (inserted)
        {
            changed = true;
        }
        else if (it->second.hasChanged())
        {
            changed = true;
        }
    }

    auto removedCount = std::erase_if(trackedFiles, [&](const auto& entry)
    {
        return !files->contains(entry.first);
    });

    if (removedCount > 0)
    {
        changed = true;
    }

    return changed;
}

std::optional<std::unordered_set<std::filesystem::path>> DirectoryChangeTracker::discoverFiles() const
{
    std::unordered_set<std::filesystem::path> files;
    std::error_code error;

    for (std::filesystem::recursive_directory_iterator it(directory, error), end; !error && it != end; it.increment(error))
    {
        const auto& entry = *it;

        if (entry.is_directory(error))
        {
            if (excludedDirectories.contains(entry.path().filename().string()))
            {
                it.disable_recursion_pending();
            }
        }
        else if (!error && entry.is_regular_file(error))
        {
            if (extensions.contains(entry.path().extension().string()))
            {
                files.insert(entry.path());
            }
        }

        if (error)
            return std::nullopt;
    }

    if (error)
        return std::nullopt;

    return files;
}