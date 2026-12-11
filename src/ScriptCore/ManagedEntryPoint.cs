using System;
using System.Runtime.InteropServices;
using System.Numerics;
using System.IO;
using System.Reflection;

namespace MiningEngine.ScriptCore;

public static class ManagedEntryPoint
{
    private static ScriptSession? session;
    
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
            
            string scriptCoreDirectory = Path.GetDirectoryName(typeof(Script).Assembly.Location)!;
            string gameAssemblyPath = Path.GetFullPath(Path.Combine(scriptCoreDirectory, "..", "Game", "MiningGame.dll"));

            using var loader = new GameAssemblyLoader();
            loader.Load(gameAssemblyPath);

            var registry = new ScriptRegistry(loader.Assembly);
            ScriptTypeInfo typeInfo = registry.Resolve("MiningGame.PlayerController");
            Type scriptType = typeInfo.Type;

            Debug.Log($"Discovered script: {scriptType.FullName}");
            MethodInfo? onStart = typeInfo.OnStart;
            Debug.Log($"OnStart discovered: {onStart != null}");
            
            ScriptSystem scriptSystem = new ScriptSystem();

            scriptSystem.AddScript(typeInfo, entity);

            scriptSystem.Start();
            scriptSystem.Update();
            scriptSystem.Destroy();
            
            return 1;
        }
        catch (Exception exception)
        {
            Debug.Log(exception.Message);
            return 0;
        }
    }

    private static int ExecuteSafely(Action action)
    {
        try
        {
            action();
            return 1;
        }
        catch (Exception exception)
        {
            Debug.Log($"[Script Error] {exception}");
            return 0;
        }
    }
    
    private static ScriptSession RequireSession()
    {
        return session ?? throw new InvalidOperationException("No active scripting session.");
    }
    
    [UnmanagedCallersOnly]
    private static int LoadGame(nint assemblyPath)
    {
        return ExecuteSafely(() =>
        {
            if (session != null)
            {
                throw new InvalidOperationException("A scripting session is already active.");
            }

            string path = Marshal.PtrToStringUTF8(assemblyPath) ?? throw new ArgumentException("Invalid assembly path.");
            session = new ScriptSession();
            session.Load(path);
        });
    }
    
    [UnmanagedCallersOnly]
    private static int AddScript(EntityHandle handle, nint typeName)
    {
        return ExecuteSafely(() =>
        {
            string name = Marshal.PtrToStringUTF8(typeName) ?? throw new ArgumentException("Invalid script type name.");
            RequireSession().AddScript(name, handle);
        });
    }
    
    [UnmanagedCallersOnly]
    private static int StartScripts()
    {
        return ExecuteSafely(() => RequireSession().Start());
    }

    [UnmanagedCallersOnly]
    private static int UpdateScripts(float deltaTime)
    {
        return ExecuteSafely(() => RequireSession().Update(deltaTime));
    }

    [UnmanagedCallersOnly]
    private static int StopScripts()
    {
        return ExecuteSafely(() =>
        {
            try
            {
                session?.Stop();
            }
            finally
            {
                session = null;
            }
        });
    }
    
    [UnmanagedCallersOnly]
    private static int AreUnloadsComplete()
    {
        try
        {
            return GameAssemblyLoader.AreUnloadsComplete() ? 1 : 0;
        }
        catch (Exception exception)
        {
            Debug.Log($"[Script Error] {exception}");
            return 0;
        }
    }
    
    [UnmanagedCallersOnly]
    private static int ValidateAssembly(nint assemblyPath)
    {
        return ExecuteSafely(() =>
        {
            string path = Marshal.PtrToStringUTF8(assemblyPath) ?? throw new ArgumentException("Invalid assembly path.");

            using var loader = new GameAssemblyLoader();

            loader.Load(path);

            loader.Assembly.GetTypes();
        });
    }
    
    [UnmanagedCallersOnly]
    private static unsafe int DiscoverScripts(nint assemblyPath, delegate* unmanaged<byte*, void> callback)
    {
        if (callback == null)
            return 0;

        return ExecuteSafely(() =>
        {
            string path = Marshal.PtrToStringUTF8(assemblyPath) ?? throw new ArgumentException("Invalid assembly path.");

            using var loader = new GameAssemblyLoader();

            loader.Load(path);

            ScriptRegistry registry = new ScriptRegistry(loader.Assembly);

            foreach (string scriptName in registry.DiscoverScripts())
            {
                byte[] bytes = System.Text.Encoding.UTF8.GetBytes(scriptName + "\0");

                fixed (byte* pointer = bytes)
                {
                    callback(pointer);
                }
            }
        });
    }
}

