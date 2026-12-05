#include "EditorContext.h"

#include "EditorContext.h"
#include "Scene/Scene.h"
#include "Systems/EditorEntityActions.h"
#include "ECS/Components/LevelObjectTag.h"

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