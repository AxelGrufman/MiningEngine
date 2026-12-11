#include "ComponentRegistry.h"

#include "ScriptDrawer.h"
#include "../../EditorContext.h"
#include "../../Systems/EditorEntityActions.h"
#include "ECS/Components/ScriptComponent.h"
#include "Scripting/ScriptTypeRegistry.h"

void ComponentRegistry::registerScripts()
{
    ComponentEntry entry;

    entry.name = "Scripts";
    entry.drawer = std::make_unique<ScriptDrawer>();

    entry.getComponentIDs = [](flecs::entity entity)
    {
        std::vector<flecs::id> componentIDs;

        entity.each(entity.world().id<ScriptComponent>().raw_id(), flecs::Wildcard, [&](flecs::id componentID)
        {
            componentIDs.push_back(componentID);
        });

        return componentIDs;
    };

    entry.getAddableComponentNames = [](EditorContext& context, flecs::entity entity)
    {
        std::vector<std::string> availableScripts;

        if (!context.scriptBuildManager)
            return availableScripts;

        auto world = entity.world();

        for (const auto& scriptName : context.scriptBuildManager->getAvailableScripts())
        {
            auto scriptIdentity = ScriptTypeRegistry::find(world, scriptName);

            if (!scriptIdentity.is_alive() || !entity.has<ScriptComponent>(scriptIdentity.id()))
                availableScripts.push_back(scriptName);
        }

        return availableScripts;
    };

    entry.addComponent = [](flecs::entity entity, const std::string& componentName)
    {
        EditorEntityActions::attachScript(entity, componentName);
    };

    entry.removeComponent = [](flecs::entity entity, flecs::id componentID)
    {
        EditorEntityActions::removeScript(entity, componentID.second().name().c_str());
    };

    entries.push_back(std::move(entry));
}