#pragma once

#include "ScriptInteropTypes.h"

#include <string>
#include <cstdint>
#include <filesystem>
#include <vector>

class DotNetHost;
class Scene;

class ScriptEngine
{
public:
    bool initialize(const DotNetHost& host);
    
    
    bool loadSession(const std::string& assemblyPath);
    bool startSession();
    bool updateSession(float deltaTime);
    void stopSession();
    bool isSessionStarted() const
    {
        return sessionStarted;
    }
    
    bool attachScript(EntityHandle entity, const std::string& typeName);
    
    bool areUnloadsComplete() const;
    bool canReuseAssemblyFiles() const;
    bool validateAssembly(const std::string& assemblyPath) const;
    
    bool startSceneSession(Scene& scene, const std::filesystem::path& assemblyPath);
    void stopSceneSession();
    
    bool discoverScripts(const std::filesystem::path& assemblyPath, std::vector<std::string>& scriptNames) const;
    
private:
    using LoadGameFn = std::int32_t(*)(std::intptr_t);
    using AddScriptFn = std::int32_t(*)(EntityHandle, std::intptr_t);
    using StartScriptsFn = std::int32_t(*)();
    using UpdateScriptsFn = std::int32_t(*)(float);
    using StopScriptsFn = std::int32_t(*)();
    using AreUnloadsCompleteFn = std::int32_t(*)();
    using ValidateAssemblyFn = std::int32_t(*)(std::intptr_t);
    using ScriptDiscoveryCallbackFn = void(*)(const char*);
    using DiscoverScriptsFn = std::int32_t(*)(std::intptr_t, ScriptDiscoveryCallbackFn);
    
    LoadGameFn loadGame = nullptr;
    AddScriptFn addScript = nullptr;
    StartScriptsFn startScripts = nullptr;
    UpdateScriptsFn updateScripts = nullptr;
    StopScriptsFn stopScripts = nullptr;
    AreUnloadsCompleteFn managedAreUnloadsComplete = nullptr;
    ValidateAssemblyFn managedValidateAssembly = nullptr;
    DiscoverScriptsFn managedDiscoverScripts = nullptr;
    
    bool sessionLoaded = false;
    bool sessionStarted = false;
};