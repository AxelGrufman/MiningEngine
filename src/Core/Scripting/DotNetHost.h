#pragma once

#include "ScriptInteropTypes.h"

class DotNetHost
{
public:
    bool initialize();
    void shutdown();
    
    DotNetHost() = default;

    DotNetHost(const DotNetHost&) = delete;
    DotNetHost& operator=(const DotNetHost&) = delete;
    
    ~DotNetHost();
    
    bool testEntity(EntityHandle entity);
    
private:
    void* hostfxrLibrary = nullptr;
};