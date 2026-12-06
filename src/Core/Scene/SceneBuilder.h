#pragma once

class Scene;
struct SceneData;
class MeshManager;
class TextureManager;
class MaterialManager;

class SceneBuilder
{
public:
    static void buildEntities(Scene& scene, const SceneData& data, MeshManager& meshManager, TextureManager& textureManager,     MaterialManager& materialManager);
};