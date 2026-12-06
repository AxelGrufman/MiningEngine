#pragma once

#include <flecs.h>
#include <string>

class Scene
{
public:
    void clearLevelObjects();
    flecs::world& getWorld();
    const flecs::world& getWorld() const;
    flecs::entity createEntity(const std::string& name = "Unnamed Entity");
    
    void setName(const std::string& name);
    const std::string& getName() const;
private:
    flecs::world world;
    std::string name = "Untitled Scene";
};