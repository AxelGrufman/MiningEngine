#pragma once

#include "ComponentDrawer.h"

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <utility>

struct ComponentEntry
{
    std::string name;

    std::unique_ptr<ComponentDrawer> drawer;

    std::function<std::vector<flecs::id>(flecs::entity)> getComponentIDs;
    std::function<std::vector<std::string>(EditorContext&, flecs::entity)> getAddableComponentNames;
    std::function<void(flecs::entity, const std::string&)> addComponent;
    std::function<void(flecs::entity, flecs::id)> removeComponent;

    bool removable = true;
};

class ComponentRegistry
{
public:
    const std::vector<ComponentEntry>& getEntries() const
    {
        return entries;
    }
    
    template<typename TComponent, typename TDrawer> void registerComponent(const std::string& name, bool removable = true)
    {
        ComponentEntry entry;

        entry.name = name;
        entry.drawer = std::make_unique<TDrawer>();
        entry.removable = removable;
        
        entry.getComponentIDs = [](flecs::entity entity) -> std::vector<flecs::id>
        {
            if (!entity.has<TComponent>())
                return {};

            return {entity.world().id<TComponent>()};
        };

        entry.getAddableComponentNames = [name](EditorContext&, flecs::entity entity) -> std::vector<std::string>
        {
            if (entity.has<TComponent>())
                return {};

            return {name};
        };

        entry.addComponent = [](flecs::entity entity, const std::string&)
        {
            if (!entity.has<TComponent>())
                entity.set<TComponent>(TComponent{});
        };

        entry.removeComponent = [removable](flecs::entity entity, flecs::id)
        {
            if (removable && entity.has<TComponent>())
                entity.remove<TComponent>();
        };

        entries.push_back(std::move(entry));
    }
    
    void registerScripts();

private:
    std::vector<ComponentEntry> entries;
};