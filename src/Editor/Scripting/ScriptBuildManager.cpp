#include "ScriptBuildManager.h"

#include "Scripting/ScriptEngine.h"

#include <iostream>

ScriptBuildManager::ScriptBuildManager(const std::filesystem::path& projectPath, const std::filesystem::path& buildRoot, const std::filesystem::path& initialAssemblyPath)
    : projectPath(projectPath),
      buildRoot(buildRoot),
      activeAssemblyPath(initialAssemblyPath),
      scriptTracker(projectPath.parent_path(), {".cs", ".csproj"}, {"bin", "obj"}),
      scriptDebounce(std::chrono::milliseconds(500)),
      lastScanTime(std::chrono::steady_clock::now())
{}

bool ScriptBuildManager::initialize(const ScriptEngine& scriptEngine)
{
    if (!scriptEngine.discoverScripts(activeAssemblyPath, availableScripts))
    {
        std::cerr << "[ScriptBuildManager] Initial script discovery failed!\n";
        return false;
    }
    
    for (const auto& scriptName : availableScripts)
    {
        std::cout << "[ScriptBuildManager] Discovered script: " << scriptName << '\n';
    }

    return true;
}

const std::filesystem::path& ScriptBuildManager::getActiveAssemblyPath() const
{
    return activeAssemblyPath;
}

bool ScriptBuildManager::compile(const ScriptEngine& scriptEngine)
{
    auto directoryA = buildRoot / "A";
    auto directoryB = buildRoot / "B";

    auto buildDirectory = activeAssemblyPath.parent_path() == directoryA ? directoryB : directoryA;

    std::error_code error;

    std::filesystem::remove_all(buildDirectory, error);

    if (error)
    {
        std::cerr << "[ScriptBuildManager] Failed to clear build directory!\n";
        return false;
    }

    std::filesystem::create_directories(buildDirectory, error);

    if (error)
        return false;

    if (!compiler.compile(projectPath, buildDirectory))
    {
        std::filesystem::remove_all(buildDirectory, error);
        return false;
    }

    auto assemblyPath = buildDirectory / activeAssemblyPath.filename();

    if (!std::filesystem::is_regular_file(assemblyPath, error))
        return false;
    
    std::vector<std::string> discoveredScripts;

    if (!scriptEngine.discoverScripts(assemblyPath, discoveredScripts))
    {
        std::cerr << "[ScriptBuildManager] Script discovery failed!\n";
        return false;
    }

    auto previousBuildDirectory = activeAssemblyPath.parent_path();

    activeAssemblyPath = assemblyPath;
    availableScripts.swap(discoveredScripts);

    if ((previousBuildDirectory == directoryA || previousBuildDirectory == directoryB) && scriptEngine.canReuseAssemblyFiles())
    {
        std::filesystem::remove_all(previousBuildDirectory, error);

        if (error)
        {
            std::cerr << "[ScriptBuildManager] Failed to remove previous build directory!\n";
        }
    }

    return true;
}

void ScriptBuildManager::update(const ScriptEngine& scriptEngine)
{
    auto now = std::chrono::steady_clock::now();

    if (now - lastScanTime < std::chrono::milliseconds(250))
        return;

    lastScanTime = now;

    if (scriptTracker.hasChanged())
    {
        scriptDebounce.signal();
        compilationPending = false;
    }

    if (scriptDebounce.isReady())
    {
        compilationPending = true;
    }

    if (!compilationPending || !scriptEngine.canReuseAssemblyFiles())
        return;

    compilationPending = false;

    if (compile(scriptEngine))
    {
        std::cout << "[ScriptBuildManager] Compilation successful!\n";
    }
    else
    {
        std::cerr << "[ScriptBuildManager] Compilation failed!\n";
    }
}

const std::vector<std::string>& ScriptBuildManager::getAvailableScripts() const
{
    return availableScripts;
}