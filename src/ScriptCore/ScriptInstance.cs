using System;

namespace MiningEngine.ScriptCore;

internal sealed class ScriptInstance
{
    internal ScriptTypeInfo TypeInfo { get; }
    internal Script Instance { get; }
    internal Entity Entity { get; }
    
    internal ScriptInstance(ScriptTypeInfo typeInfo, Entity entity)
    {
        TypeInfo = typeInfo;
        Entity = entity;

        Instance = (Script)Activator.CreateInstance(typeInfo.Type)!;
        Instance.Attach(entity);
    }
    
    internal void Start()
    {
        TypeInfo.OnStart?.Invoke(Instance, null);
    }

    internal void Update()
    {
        TypeInfo.OnUpdate?.Invoke(Instance, null);
    }

    internal void Destroy()
    {
        TypeInfo.OnDestroy?.Invoke(Instance, null);
    }
    
    
}