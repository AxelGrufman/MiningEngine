#include "ShaderReloadManager.h"

#include "Rendering/Shader.h"
#include "Assets/AssetPaths.h"

#include <algorithm>

void ShaderReloadManager::registerShader(Shader& shader)
{
    for (const auto& sourcePath : shader.getSourcePaths())
    {
        if (sourcePath.empty())
            continue;

        auto path = AssetPaths::resolve(sourcePath);
        auto it = dependencies.find(path);

        if (it == dependencies.end())
        {
            it = dependencies.emplace(path, SourceDependency{FileChangeTracker(path), {}}).first;
        }

        auto& dependentShaders = it->second.dependentShaders;

        if (std::find(dependentShaders.begin(), dependentShaders.end(), &shader) == dependentShaders.end())
        {
            dependentShaders.push_back(&shader);
        }
    }
}

void ShaderReloadManager::update()
{
    for (auto& [path,dependency] : dependencies)
    {
        if (dependency.tracker.hasChanged())
        {
            for (Shader* shader : dependency.dependentShaders)
            {
                shader->markDirty();
            }
        }
    }

    for (auto& [path,dependency] : dependencies)
    {
        for (Shader* shader : dependency.dependentShaders)
        {
            shader->reloadIfDirty();
        }
    }
}