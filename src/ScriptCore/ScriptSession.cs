using System;

namespace MiningEngine.ScriptCore;

internal sealed class ScriptSession
{
    private readonly GameAssemblyLoader assemblyLoader = new();
    private ScriptRegistry? registry;
    private readonly ScriptSystem scriptSystem = new();
    
    internal void Load(string assemblyPath)
    {
        assemblyLoader.Load(assemblyPath);

        registry = new ScriptRegistry(assemblyLoader.Assembly);
    }
    
    internal void AddScript(string typeName, EntityHandle handle)
    {
        if (registry == null)
        {
            throw new InvalidOperationException("Script session is not loaded.");
        }

        ScriptTypeInfo typeInfo = registry.Resolve(typeName);
        Entity entity = new Entity(handle);
        scriptSystem.AddScript(typeInfo, entity);
    }
    
    internal void Start()
    {
        scriptSystem.Start();
    }

    internal void Update(float deltaTime)
    {
        Time.DeltaTime = deltaTime;

        scriptSystem.Update();
    }
    
    internal void Stop()
    {
        try
        {
            scriptSystem.Destroy();
        }
        finally
        {
            registry = null;
            assemblyLoader.Dispose();
            Time.DeltaTime = 0.0f;
        }
    }
}