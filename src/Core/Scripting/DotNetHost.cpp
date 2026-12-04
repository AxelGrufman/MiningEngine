#include "DotNetHost.h"

#include <nethost.h>
#include <Windows.h>
#include <iostream>
#include <hostfxr.h>
#include <coreclr_delegates.h>
#include <filesystem>
#include <iterator>

#include "ScriptBridge.h"

static hostfxr_initialize_for_runtime_config_fn initializeRuntime = nullptr;
static hostfxr_get_runtime_delegate_fn getRuntimeDelegate = nullptr;
static hostfxr_close_fn closeRuntimeContext = nullptr;
static load_assembly_and_get_function_pointer_fn loadAssembly = nullptr;

std::filesystem::path DotNetHost::getExecutableDirectory()
{
    wchar_t buffer[32768];
    DWORD length = GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));

    if (length == 0 || length >= std::size(buffer))
    {
        return {};
    }

    return std::filesystem::path(buffer).parent_path();
}

bool DotNetHost::initialize()
{
    char_t buffer[1024];
    size_t bufferSize = sizeof(buffer) / sizeof(char_t);
    int result = get_hostfxr_path(buffer, &bufferSize, nullptr);

    if (result != 0)
    {
        std::cerr << "[DotNetHost] Failed to locate HostFXR!\n";
        return false;
    }

    std::wcout << L"[DotNetHost] Found HostFXR: " << buffer << L'\n';

    hostfxrLibrary = LoadLibraryW(buffer);

    if (!hostfxrLibrary)
    {
        std::cerr << "[DotNetHost] Failed to load HostFXR!\n";
        return false;
    }

    std::cout << "[DotNetHost] HostFXR loaded successfully!\n";
    
    HMODULE library = static_cast<HMODULE>(hostfxrLibrary);

    initializeRuntime = reinterpret_cast<hostfxr_initialize_for_runtime_config_fn>(GetProcAddress(library, "hostfxr_initialize_for_runtime_config"));
    getRuntimeDelegate = reinterpret_cast<hostfxr_get_runtime_delegate_fn>(GetProcAddress(library, "hostfxr_get_runtime_delegate"));
    closeRuntimeContext = reinterpret_cast<hostfxr_close_fn>(GetProcAddress(library, "hostfxr_close"));
    
    if (!initializeRuntime || !getRuntimeDelegate || !closeRuntimeContext)
    {
        std::cerr << "[DotNetHost] Failed to resolve hosting functions!\n";

        FreeLibrary(library);
        hostfxrLibrary = nullptr;

        return false;
    }
    
    auto executableDir = getExecutableDirectory();

    if (executableDir.empty())
    {
        std::cerr << "[DotNetHost] Failed to locate executable!\n";
        return false;
    }
    auto scriptCoreDir = executableDir / "Managed" / "ScriptCore";
    auto configPath =scriptCoreDir / "MiningEngine.ScriptCore.runtimeconfig.json";
    
    hostfxr_handle runtimeContext = nullptr;

    result = initializeRuntime(configPath.c_str(), nullptr, &runtimeContext);

    if (result < 0 || !runtimeContext)
    {
        std::cerr << "[DotNetHost] Failed to initialize runtime context!\n";
        return false;
    }

    void* delegate = nullptr;
    result = getRuntimeDelegate(runtimeContext, hdt_load_assembly_and_get_function_pointer, &delegate);
    closeRuntimeContext(runtimeContext);

    if (result != 0 || !delegate)
    {
        std::cerr << "[DotNetHost] Failed to retrieve runtime delegate!\n";
        return false;
    }

    loadAssembly = reinterpret_cast<load_assembly_and_get_function_pointer_fn>(delegate);
    std::cout << "[DotNetHost] .NET runtime initialized!\n";
    
    auto assemblyPath = scriptCoreDir / "MiningEngine.ScriptCore.dll";
    void* managedFunction = nullptr;
    result = loadAssembly(assemblyPath.c_str(), L"MiningEngine.ScriptCore.ManagedEntryPoint, MiningEngine.ScriptCore", L"Initialize", UNMANAGEDCALLERSONLY_METHOD, nullptr, &managedFunction);

    if (result != 0 || !managedFunction)
    {
        std::cerr << "[DotNetHost] Failed to retrieve managed function! Error: " << result << '\n';

        return false;
    }
    
    using ManagedInitializeFn = void(*)(const NativeAPI*);
    auto managedInitialize = reinterpret_cast<ManagedInitializeFn>(managedFunction);
    NativeAPI api = ScriptBridge::createAPI();
    managedInitialize(&api);
    
    return true;
}

void DotNetHost::shutdown()
{
    initializeRuntime = nullptr;
    getRuntimeDelegate = nullptr;
    closeRuntimeContext = nullptr;
    loadAssembly = nullptr;

    if (hostfxrLibrary)
    {
        FreeLibrary(static_cast<HMODULE>(hostfxrLibrary));
        hostfxrLibrary = nullptr;
    }
}

DotNetHost::~DotNetHost()
{
    shutdown();
}

bool DotNetHost::testEntity(EntityHandle entity)
{
    if (!loadAssembly)
        return false;

    auto assemblyPath = getExecutableDirectory() / "Managed" / "ScriptCore" / "MiningEngine.ScriptCore.dll";
    void* managedFunction = nullptr;
    int result = loadAssembly( assemblyPath.c_str(),L"MiningEngine.ScriptCore.ManagedEntryPoint, MiningEngine.ScriptCore", L"TestEntity", UNMANAGEDCALLERSONLY_METHOD, nullptr, &managedFunction);

    if (result != 0 || !managedFunction)
    {
        std::cerr << "[DotNetHost] Failed to load TestEntity!\n";
        return false;
    }

    using TestEntityFn = std::int32_t(*)(EntityHandle);
    auto function = reinterpret_cast<TestEntityFn>(managedFunction);

    return function(entity) != 0;
}

void* DotNetHost::getManagedFunction(const wchar_t* methodName) const
{
    if (!loadAssembly || !hostfxrLibrary)
        return nullptr;

    auto executableDir = getExecutableDirectory();

    if (executableDir.empty())
        return nullptr;

    auto assemblyPath = executableDir / "Managed"/ "ScriptCore" / "MiningEngine.ScriptCore.dll";
    void* function = nullptr;
    int result = loadAssembly(assemblyPath.c_str(), L"MiningEngine.ScriptCore.ManagedEntryPoint, MiningEngine.ScriptCore", methodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, &function);

    if (result != 0 || !function)
    {
        std::wcerr << L"[DotNetHost] Failed to load function: "<< methodName << L'\n';

        return nullptr;
    }

    return function;
}