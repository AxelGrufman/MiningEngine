#pragma once

#include "ScriptInteropTypes.h"
#include <string>

class DotNetHost;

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
    
private:
    using LoadGameFn = std::int32_t(*)(std::intptr_t);
    using AddScriptFn = std::int32_t(*)(EntityHandle, std::intptr_t);
    using StartScriptsFn = std::int32_t(*)();
    using UpdateScriptsFn = std::int32_t(*)(float);
    using StopScriptsFn = std::int32_t(*)();
    
    LoadGameFn loadGame = nullptr;
    AddScriptFn addScript = nullptr;
    StartScriptsFn startScripts = nullptr;
    UpdateScriptsFn updateScripts = nullptr;
    StopScriptsFn stopScripts = nullptr;
    
    bool sessionLoaded = false;
    bool sessionStarted = false;
};