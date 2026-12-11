#pragma once

#include <filesystem>

class ScriptCompiler
{
public:
    bool compile(const std::filesystem::path& projectPath, const std::filesystem::path& outputDirectory, bool debugBuild = true);
};