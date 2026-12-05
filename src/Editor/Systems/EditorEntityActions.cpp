#include "EditorEntityActions.h"

#include "Scene/Scene.h"
#include "Assets/MeshManager.h"
#include <filesystem>
#include "ECS/Components/LevelObjectTag.h"
#include "ECS/Components/NameComponent.h"
#include "ECS/Components/PlayerComponent.h"
#include "ECS/Components/MeshComponent.h"
#include "ECS/Components/TextureComponent.h"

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
    entity.set<TextureComponent>({});

    return entity;
}