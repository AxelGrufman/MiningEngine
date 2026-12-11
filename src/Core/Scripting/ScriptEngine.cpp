#include "ScriptEngine.h"

#include "DotNetHost.h"
#include "ScriptBridge.h"
#include "Scene/Scene.h"
#include "ECS/Components/ScriptComponent.h"

#include <vector>
#include <utility>
#include <iostream>

namespace
{
    struct ScriptDiscoveryResult
    {
        std::vector<std::string> names;
        bool failed = false;
    };

    thread_local ScriptDiscoveryResult* activeDiscovery = nullptr;

    void receiveScriptName(const char* name)
    {
        if (!activeDiscovery || activeDiscovery->failed)
            return;

        if (!name)
        {
            activeDiscovery->failed = true;
            return;
        }

        try
        {
            activeDiscovery->names.emplace_back(name);
        }
        catch (...)
        {
            activeDiscovery->failed = true;
        }
    }
}

bool ScriptEngine::initialize(const DotNetHost& host)
{
    loadGame = reinterpret_cast<LoadGameFn>(host.getManagedFunction(L"LoadGame"));
    addScript = reinterpret_cast<AddScriptFn>(host.getManagedFunction(L"AddScript"));
    startScripts = reinterpret_cast<StartScriptsFn>(host.getManagedFunction(L"StartScripts"));
    updateScripts = reinterpret_cast<UpdateScriptsFn>(host.getManagedFunction(L"UpdateScripts"));
    stopScripts = reinterpret_cast<StopScriptsFn>(host.getManagedFunction(L"StopScripts"));
    managedAreUnloadsComplete = reinterpret_cast<AreUnloadsCompleteFn>(host.getManagedFunction(L"AreUnloadsComplete"));
    managedValidateAssembly = reinterpret_cast<ValidateAssemblyFn>(host.getManagedFunction(L"ValidateAssembly"));
    managedDiscoverScripts = reinterpret_cast<DiscoverScriptsFn>(host.getManagedFunction(L"DiscoverScripts"));
    
    if (!loadGame || !addScript || !startScripts || !updateScripts || !stopScripts || !managedAreUnloadsComplete || !managedValidateAssembly || !managedDiscoverScripts)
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

bool ScriptEngine::areUnloadsComplete() const
{
    if (!managedAreUnloadsComplete)
        return false;

    return managedAreUnloadsComplete() != 0;
}

bool ScriptEngine::canReuseAssemblyFiles() const
{
    return !sessionLoaded && areUnloadsComplete();
}

bool ScriptEngine::validateAssembly(const std::string& assemblyPath) const
{
    if (!managedValidateAssembly || assemblyPath.empty() || sessionLoaded)
        return false;

    return managedValidateAssembly(reinterpret_cast<std::intptr_t>(assemblyPath.c_str())) != 0;
}

bool ScriptEngine::startSceneSession(Scene& scene, const std::filesystem::path& assemblyPath)
{
    if (sessionLoaded)
        return false;

    std::vector<std::pair<std::uint64_t, std::string>> attachments;

    auto scriptQuery = scene.getWorld().query_builder().with<ScriptComponent>(flecs::Wildcard).build();

    scriptQuery.each([&](flecs::iter& it, size_t index)
    {
        auto entity = it.entity(index);
        auto scriptIdentity = it.pair(0).second();

        attachments.emplace_back(entity.id(), scriptIdentity.name().c_str());
    });

    if (attachments.empty())
        return true;

    if (assemblyPath.empty())
        return false;

    ScriptBridge::setScene(&scene);

    auto utf8Path = assemblyPath.u8string();
    std::string path(utf8Path.begin(), utf8Path.end());

    if (!loadSession(path))
    {
        stopSceneSession();
        return false;
    }

    for (const auto& [entityID, typeName] : attachments)
    {
        EntityHandle handle = ScriptBridge::createEntityHandle(entityID);

        if (!attachScript(handle, typeName))
        {
            std::cerr << "[ScriptEngine] Failed to attach script: " << typeName << '\n';

            stopSceneSession();
            return false;
        }
    }

    if (!startSession())
    {
        stopSceneSession();
        return false;
    }

    return true;
}

void ScriptEngine::stopSceneSession()
{
    stopSession();
    ScriptBridge::setScene(nullptr);
}

bool ScriptEngine::discoverScripts(const std::filesystem::path& assemblyPath, std::vector<std::string>& scriptNames) const
{
    if (!managedDiscoverScripts || assemblyPath.empty() || sessionLoaded || activeDiscovery)
        return false;

    auto utf8Path = assemblyPath.u8string();
    std::string path(utf8Path.begin(), utf8Path.end());

    ScriptDiscoveryResult result;

    activeDiscovery = &result;

    bool success = managedDiscoverScripts(reinterpret_cast<std::intptr_t>(path.c_str()), &receiveScriptName) != 0;

    activeDiscovery = nullptr;

    if (!success || result.failed)
        return false;

    scriptNames.swap(result.names);

    return true;
}