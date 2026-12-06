#pragma once

#include <string>

class Scene;
class MeshManager;
class MaterialManager;

class SceneSaver
{
public:
    static bool save(const Scene& scene,const std::string& filePath, const MeshManager& meshManager, const MaterialManager& materialManager);
};