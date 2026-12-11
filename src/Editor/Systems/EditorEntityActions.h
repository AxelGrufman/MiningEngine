#pragma once

#include <flecs.h>
#include <string>

class Scene;
class MeshManager;
class MaterialManager;
class TextureManager;

class EditorEntityActions
{
public:
    static flecs::entity createEmpty(Scene& scene, const std::string& name = "GameObject");
    static flecs::entity createFromMesh(Scene& scene, MeshManager& meshManager, const std::string& meshPath);
    static bool deleteEntity(flecs::entity entity);
    static bool renameEntity(flecs::entity entity, const std::string& newName);
    static flecs::entity duplicateEntity(flecs::entity entity);
    
    static bool assignMesh(flecs::entity entity, MeshManager& meshManager, const std::string& meshPath);
    static bool assignMaterial(flecs::entity entity, MaterialManager& materialManager, TextureManager& textureManager, const std::string& materialPath);

    static bool attachScript(flecs::entity entity, const std::string& scriptType);
    static bool removeScript(flecs::entity entity, const std::string& scriptType);
};