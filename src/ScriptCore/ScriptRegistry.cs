using System;
using System.Collections.Generic;
using System.Reflection;

namespace MiningEngine.ScriptCore;

internal sealed class ScriptRegistry
{
    private readonly Assembly assembly;
    private readonly Dictionary<string, ScriptTypeInfo> scriptTypes = new();

    internal ScriptRegistry(Assembly assembly)
    {
        this.assembly = assembly;
    }

    internal ScriptTypeInfo  Resolve(string fullName)
    {
        if (scriptTypes.TryGetValue(fullName, out ScriptTypeInfo? cachedType))
        {
            return cachedType;
        }

        Type? type = assembly.GetType(fullName);

        if (type == null)
        {
            throw new InvalidOperationException($"Script '{fullName}' was not found.");
        }

        if (!type.IsClass || type.IsAbstract || type.ContainsGenericParameters || !typeof(Script).IsAssignableFrom(type))
        {
            throw new InvalidOperationException($"'{fullName}' is not a valid gameplay script.");
        }

        if (type.GetConstructor(Type.EmptyTypes) == null)
        {
            throw new InvalidOperationException($"'{fullName}' requires a public parameterless constructor.");
        }

        ScriptTypeInfo typeInfo = new ScriptTypeInfo(type);
        scriptTypes.Add(fullName, typeInfo);

        return typeInfo;
    }
    
    internal static MethodInfo? FindLifecycleCallback(Type scriptType, string name)
    {
        foreach (MethodInfo method in scriptType.GetMethods(BindingFlags.Instance | BindingFlags.Public | BindingFlags.NonPublic))
        {
            if (method.Name == name && method.ReturnType == typeof(void) && !method.IsGenericMethod && method.GetParameters().Length == 0)
            {
                return method;
            }
        }

        return null;
    }
    
    internal string[] DiscoverScripts()
    {
        List<string> discoveredScripts = new();

        foreach (Type type in assembly.GetTypes())
        {
            if (!type.IsClass || type.IsAbstract || type.ContainsGenericParameters || !typeof(Script).IsAssignableFrom(type))
                continue;

            if (type.GetConstructor(Type.EmptyTypes) == null)
                continue;

            if (type.FullName == null)
                continue;

            discoveredScripts.Add(type.FullName);
        }

        discoveredScripts.Sort(StringComparer.Ordinal);

        return discoveredScripts.ToArray();
    }
}