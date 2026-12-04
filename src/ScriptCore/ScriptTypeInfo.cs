using System;
using System.Reflection;

namespace MiningEngine.ScriptCore;

internal sealed class ScriptTypeInfo
{
    internal Type Type { get; }

    internal MethodInfo? OnStart { get; }
    internal MethodInfo? OnUpdate { get; }
    internal MethodInfo? OnDestroy { get; }
    
    internal ScriptTypeInfo(Type type)
    {
        Type = type;

        OnStart = ScriptRegistry.FindLifecycleCallback(type, "OnStart");
        OnUpdate = ScriptRegistry.FindLifecycleCallback(type, "OnUpdate");
        OnDestroy = ScriptRegistry.FindLifecycleCallback(type, "OnDestroy");
    }
}