#include "ScriptTypeRegistry.h"

flecs::entity ScriptTypeRegistry::find(flecs::world& world, const std::string& fullName)
{
    if (fullName.empty())
        return {};

    std::string path = "::ManagedScriptTypes::" + fullName;

    return world.lookup(path.c_str());
}

flecs::entity ScriptTypeRegistry::getOrRegister(flecs::world& world, const std::string& fullName)
{
    if (fullName.empty())
        return {};

    auto existing = find(world, fullName);

    if (existing.is_alive())
        return existing;

    std::string path = "::ManagedScriptTypes::" + fullName;

    return world.entity(path.c_str());
}