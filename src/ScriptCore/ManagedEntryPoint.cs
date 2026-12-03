using System;
using System.Runtime.InteropServices;
using System.Numerics;

namespace MiningEngine.ScriptCore;

public static class ManagedEntryPoint
{
    private static NativeAPI nativeAPI;
    
    [UnmanagedCallersOnly]
    private static unsafe void Initialize(NativeAPI* api)
    {
        if (api == null)
            return;

        NativeBridge.Initialize(*api);

        Console.WriteLine("[ScriptCore] Managed runtime initialized!");

        Debug.Log("Hello from C#!");
    }
    
    [UnmanagedCallersOnly]
    private static int TestEntity(EntityHandle handle)
    {
        try
        {
            Entity entity = new Entity(handle);
            Debug.Log($"Original position: {entity.Transform.Position}");
            entity.Transform.Position = new Vector3(10, 5, 3);
            Debug.Log($"Updated position: {entity.Transform.Position}");

            entity.Transform.Rotation = new Vector3(0, MathF.PI / 2, 0);
            entity.Transform.Scale = new Vector3(2, 2, 2);

            Debug.Log($"Rotation: {entity.Transform.Rotation}");
            Debug.Log($"Scale: {entity.Transform.Scale}");
            return 1;
        }
        catch (Exception exception)
        {
            Debug.Log(exception.Message);
            return 0;
        }
    }
}