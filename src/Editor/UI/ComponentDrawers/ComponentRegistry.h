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

    std::function<bool(flecs::entity)> hasComponent;
    std::function<void(flecs::entity)> addComponent;
    std::function<void(flecs::entity)> removeComponent;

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

        entry.hasComponent = [](flecs::entity entity)
        {
            return entity.has<TComponent>();
        };

        entry.addComponent = [](flecs::entity entity)
        {
            if (!entity.has<TComponent>())
                entity.set<TComponent>(TComponent{});
        };

        entry.removeComponent = [removable](flecs::entity entity)
        {
            if (removable && entity.has<TComponent>())
                entity.remove<TComponent>();
        };

        entries.push_back(std::move(entry));
    }

private:
    std::vector<ComponentEntry> entries;
};