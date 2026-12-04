#include "ScriptEngine.h"

#include "DotNetHost.h"

#include <iostream>

bool ScriptEngine::initialize(const DotNetHost& host)
{
    loadGame = reinterpret_cast<LoadGameFn>(host.getManagedFunction(L"LoadGame"));
    addScript = reinterpret_cast<AddScriptFn>(host.getManagedFunction(L"AddScript"));
    startScripts = reinterpret_cast<StartScriptsFn>(host.getManagedFunction(L"StartScripts"));
    updateScripts = reinterpret_cast<UpdateScriptsFn>(host.getManagedFunction(L"UpdateScripts"));
    stopScripts = reinterpret_cast<StopScriptsFn>(host.getManagedFunction(L"StopScripts"));

    if (!loadGame || !addScript || !startScripts || !updateScripts || !stopScripts)
    {
        std::cerr << "[ScriptEngine] Failed to load managed functions!\n";
        return false;
    }

    return true;
}

bool ScriptEngine::loadSession(const std::string& assemblyPath)
{
    if (sessionLoaded || !loadGame || !stopScripts)
        return false;

    if (loadGame(reinterpret_cast<std::intptr_t>(assemblyPath.c_str())) == 0)
    {
        std::cerr << "[ScriptEngine] Failed to load scripting session!\n";
        stopScripts();
        return false;
    }

    sessionLoaded = true;
    return true;
}

bool ScriptEngine::attachScript(EntityHandle entity, const std::string& typeName)
{
    if (!sessionLoaded || !addScript || entity.id == 0)
        return false;

    return addScript(entity, reinterpret_cast<std::intptr_t>(typeName.c_str())) != 0;
}

bool ScriptEngine::startSession()
{
    if (!sessionLoaded || sessionStarted || !startScripts)
        return false;

    if (startScripts() == 0)
    {
        std::cerr << "[ScriptEngine] Failed to start scripts!\n";
        return false;
    }

    sessionStarted = true;

    return true;
}

bool ScriptEngine::updateSession(float deltaTime)
{
    if (!sessionLoaded || !sessionStarted || !updateScripts)
        return false;

    if (updateScripts(deltaTime) == 0)
    {
        std::cerr << "[ScriptEngine] Failed to update scripts!\n";
        return false;
    }

    return true;
}

void ScriptEngine::stopSession()
{
    if (sessionLoaded && stopScripts)
    {
        if (stopScripts() == 0)
        {
            std::cerr << "[ScriptEngine] Error during session cleanup!\n";
        }
    }

    sessionStarted = false;
    sessionLoaded = false;
}