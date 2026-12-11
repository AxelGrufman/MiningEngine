#include "EditorEntityActions.h"

#include "Scene/Scene.h"
#include "Assets/MeshManager.h"
#include "Assets/MaterialManager.h"
#include "Assets/TextureManager.h"
#include "Scripting/ScriptTypeRegistry.h"
#include "ECS/Components/LevelObjectTag.h"
#include "ECS/Components/NameComponent.h"
#include "ECS/Components/PlayerComponent.h"
#include "ECS/Components/MeshComponent.h"
#include "ECS/Components/MaterialComponent.h"
#include "ECS/Components/ScriptComponent.h"

#include <algorithm>
#include <filesystem>

flecs::entity EditorEntityActions::createEmpty(Scene& scene, const std::string& name)
{
    flecs::entity entity = scene.createEntity(name);

    entity.add<LevelObjectTag>();

    return entity;
}

bool EditorEntityActions::deleteEntity(flecs::entity entity)
{
    if (entity.id() == 0 || !entity.is_alive())
        return false;

    if (!entity.has<LevelObjectTag>())
        return false;

    entity.destruct();

    return true;
}

bool EditorEntityActions::renameEntity(flecs::entity entity, const std::string& newName)
{
    if (entity.id() == 0 || !entity.is_alive())
        return false;

    if (!entity.has<LevelObjectTag>() || !entity.has<NameComponent>())
        return false;

    if (newName.empty())
        return false;

    entity.set<NameComponent>({newName});

    return true;
}

flecs::entity EditorEntityActions::duplicateEntity(flecs::entity entity)
{
    if (entity.id() == 0 || !entity.is_alive())
        return {};

    if (!entity.has<LevelObjectTag>())
        return {};

    if (entity.has<PlayerComponent>())
        return {};

    return entity.clone(true);
}

flecs::entity EditorEntityActions::createFromMesh(Scene& scene,MeshManager& meshManager, const std::string& meshPath)
{
    Mesh* mesh = meshManager.loadMesh(meshPath);

    if (!mesh)
        return {};

    std::string name = std::filesystem::path(meshPath).stem().string();
    flecs::entity entity = createEmpty(scene, name);

    MeshComponent meshComponent;
    meshComponent.mesh = mesh;

    entity.set<MeshComponent>(meshComponent);
    entity.set<MaterialComponent>({});

    return entity;
}

bool EditorEntityActions::assignMesh(flecs::entity entity, MeshManager& meshManager, const std::string& meshPath)
{
    if (entity.id() == 0 || !entity.is_alive() || !entity.has<LevelObjectTag>() || !entity.has<MeshComponent>() || meshPath.empty())
    {
        return false;
    }

    Mesh* mesh = meshManager.loadMesh(meshPath);

    if (!mesh)
        return false;

    entity.get_mut<MeshComponent>().mesh = mesh;

    return true;
}

bool EditorEntityActions::assignMaterial(flecs::entity entity, MaterialManager& materialManager, TextureManager& textureManager, const std::string& materialPath)
{
    if (entity.id() == 0 || !entity.is_alive() || !entity.has<LevelObjectTag>() || !entity.has<MaterialComponent>() || materialPath.empty())
    {
        return false;
    }

    Material* material = materialManager.loadMaterial(materialPath, textureManager);

    if (!material)
        return false;

    entity.get_mut<MaterialComponent>().material = material;

    return true;
}

bool EditorEntityActions::attachScript(flecs::entity entity, const std::string& scriptType)
{
    if (entity.id() == 0 || !entity.is_alive() || !entity.has<LevelObjectTag>() || scriptType.empty())
        return false;

    auto world = entity.world();
    auto scriptIdentity = ScriptTypeRegistry::getOrRegister(world, scriptType);

    if (!scriptIdentity.is_alive() || entity.has<ScriptComponent>(scriptIdentity.id()))
        return false;

    entity.add<ScriptComponent>(scriptIdentity.id());

    return true;
}

bool EditorEntityActions::removeScript(flecs::entity entity, const std::string& scriptType)
{
    if (entity.id() == 0 || !entity.is_alive() || !entity.has<LevelObjectTag>() || scriptType.empty())
        return false;

    auto world = entity.world();
    auto scriptIdentity = ScriptTypeRegistry::find(world, scriptType);

    if (!scriptIdentity.is_alive() || !entity.has<ScriptComponent>(scriptIdentity.id()))
        return false;

    entity.remove<ScriptComponent>(scriptIdentity.id());

    return true;
}