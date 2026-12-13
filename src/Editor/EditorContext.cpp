#include "EditorContext.h"

#include "EditorContext.h"
#include "Scene/Scene.h"
#include "Systems/EditorEntityActions.h"
#include "ECS/Components/LevelObjectTag.h"
#include "Scene/SceneLoader.h"
#include "Scene/SceneBuilder.h"
#include "Scene/SceneSaver.h"
#include "Assets/AssetPaths.h"

#include <filesystem>
#include <iostream>

void EditorContext::validateSelection()
{
    std::erase_if(selectedEntities, [&](const flecs::entity& entity)
    {
        return !scene.getWorld().is_alive(entity.id()) || !entity.has<LevelObjectTag>();
    });
}

void EditorContext::deleteSelection()
{
    if (!canEditScene)
        return;

    for (auto entity : selectedEntities)
    {
        EditorEntityActions::deleteEntity(entity);
    }

    validateSelection();
}

void EditorContext::duplicateSelection()
{
    if (!canEditScene)
        return;

    std::vector<flecs::entity> duplicates;

    for (auto entity : selectedEntities)
    {
        auto duplicate = EditorEntityActions::duplicateEntity(entity);

        if (duplicate.id() != 0 && duplicate.is_alive())
        {
            duplicates.push_back(duplicate);
        }
    }

    if (!duplicates.empty())
    {
        selectedEntities.swap(duplicates);
    }
}

bool EditorContext::loadScene(const std::string& scenePath)
{
    if (!canEditScene || scenePath.empty())
        return false;

    auto data = SceneLoader::load(scenePath);

    if (!data)
        return false;

    selectedEntities.clear();
    scene.clearLevelObjects();
    
    SceneBuilder::buildEntities(scene, *data, meshManager, textureManager, materialManager);

    currentScenePath = scenePath;

    std::cout << "Loaded scene: " << data->name << '\n';

    return true;
}

bool EditorContext::saveScene()
{
    if (!canEditScene || currentScenePath.empty())
        return false;

    if (!SceneSaver::save(scene, currentScenePath, meshManager, materialManager))
    {
        return false;
    }

    std::cout << "Saved scene: " << currentScenePath << '\n';
    return true;
}

bool EditorContext::reloadScene()
{
    return loadScene(currentScenePath);
}

bool EditorContext::createScene(const std::string& sceneName)
{
    if (!canEditScene || sceneName.empty())
        return false;

    if (sceneName.find_first_not_of("abcdefghijklmnopqrstuvwxyz" "ABCDEFGHIJKLMNOPQRSTUVWXYZ" "0123456789 _-") != std::string::npos)
    {
        return false;
    }

    if (sceneName.front() == ' ' || sceneName.back() == ' ')
        return false;

    std::string scenePath = "game://Scenes/" + sceneName + ".mscene";

    std::error_code error;

    if (std::filesystem::exists(AssetPaths::resolve(scenePath), error) || error)
    {
        std::cerr << "Cannot create scene: " << scenePath << '\n';
        return false;
    }

    Scene emptyScene; 
    emptyScene.setName(sceneName);

    if (!SceneSaver::save(emptyScene, scenePath, meshManager, materialManager))
    {
        return false;
    }

    return loadScene(scenePath);
}

void EditorContext::saveState()
{
    savedState = SceneSaver::capture(scene, meshManager, materialManager);

    std::cout << "Saved scene state!\n";
}

bool EditorContext::restoreState()
{
    if (!savedState.has_value())
        return false;

    restoreState(*savedState);

    return true;
}

void EditorContext::restoreState(const SceneData& state)
{
    selectedEntities.clear();
    scene.clearLevelObjects();

    SceneBuilder::buildEntities(scene, state, meshManager, textureManager, materialManager);

    std::cout << "Restored scene state!\n";
}