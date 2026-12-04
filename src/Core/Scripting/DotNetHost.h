#pragma once

#include "ScriptInteropTypes.h"

#include <filesystem>

class DotNetHost
{
public:
    bool initialize();
    void shutdown();
    
    DotNetHost() = default;
    DotNetHost(const DotNetHost&) = delete;
    DotNetHost& operator=(const DotNetHost&) = delete;
    ~DotNetHost();
    
    void* getManagedFunction(const wchar_t* methodName) const;
    
    bool testEntity(EntityHandle entity);
    
    static std::filesystem::path getExecutableDirectory();
    
    
private:
    void* hostfxrLibrary = nullptr;
};