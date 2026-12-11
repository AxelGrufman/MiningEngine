#pragma once

#include "IO/DirectoryChangeTracker.h"
#include "IO/DebounceTimer.h"
#include "ScriptCompiler.h"

#include <filesystem>
#include <chrono>
#include <vector>
#include <string>

class ScriptEngine;

class ScriptBuildManager
{
public:
    ScriptBuildManager(const std::filesystem::path& projectPath, const std::filesystem::path& buildRoot, const std::filesystem::path& initialAssemblyPath);
    bool initialize(const ScriptEngine& scriptEngine);
    
    void update(const ScriptEngine& scriptEngine);
    const std::filesystem::path& getActiveAssemblyPath() const;
    
    const std::vector<std::string>& getAvailableScripts() const;
    
private:
    ScriptCompiler compiler;

    std::filesystem::path projectPath;
    std::filesystem::path buildRoot;
    std::filesystem::path activeAssemblyPath;
    
    DirectoryChangeTracker scriptTracker;
    DebounceTimer scriptDebounce;

    std::chrono::steady_clock::time_point lastScanTime;
    
    bool compile(const ScriptEngine& scriptEngine);
    bool compilationPending = false;
    
    std::vector<std::string> availableScripts;
};