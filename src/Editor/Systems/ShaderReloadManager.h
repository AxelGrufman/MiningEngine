#pragma once

#include "IO/FileChangeTracker.h"

#include <filesystem>
#include <unordered_map>
#include <vector>

class Shader;

class ShaderReloadManager
{
public:
    void registerShader(Shader& shader);
    void update();

private:
    struct SourceDependency
    {
        FileChangeTracker tracker;
        std::vector<Shader*> dependentShaders;
    };

    std::unordered_map<std::filesystem::path, SourceDependency> dependencies;
};