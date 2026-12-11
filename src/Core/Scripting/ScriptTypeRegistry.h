#pragma once

#include <flecs.h>
#include <string>

class ScriptTypeRegistry
{
public:
    static flecs::entity getOrRegister(flecs::world& world, const std::string& fullName);
    static flecs::entity find(flecs::world& world, const std::string& fullName);
};