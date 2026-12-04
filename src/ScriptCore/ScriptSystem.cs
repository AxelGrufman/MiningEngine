using System;
using System.Collections.Generic;

namespace MiningEngine.ScriptCore;

internal sealed class ScriptSystem
{
    private readonly List<ScriptInstance> instances = new();
    
    internal void AddScript(ScriptTypeInfo typeInfo, Entity entity)
    {
        ScriptInstance instance = new ScriptInstance(typeInfo, entity);

        instances.Add(instance);
    }
    
    internal void Start()
    {
        foreach (ScriptInstance instance in instances)
        {
            instance.Start();
        }
    }
    
    internal void Update()
    {
        foreach (ScriptInstance instance in instances)
        {
            instance.Update();
        }
    }
    
    internal void Destroy()
    {
        foreach (ScriptInstance instance in instances)
        {
            try
            {
                instance.Destroy();
            }
            catch (Exception exception)
            {
                Debug.Log($"Error in {instance.TypeInfo.Type.Name}.OnDestroy(): " + exception.GetBaseException().Message);
            }
        }
        instances.Clear();
    }
    
    
}