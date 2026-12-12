#pragma once

#include <string>
#include "SceneData.h"

class Scene;
class MeshManager;
class MaterialManager;

class SceneSaver
{
public:
    static bool save(const Scene& scene,const std::string& filePath, const MeshManager& meshManager, const MaterialManager& materialManager);
    static SceneData capture(const Scene& scene, const MeshManager& meshManager, const MaterialManager& materialManager);
};