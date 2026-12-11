using System;
using System.IO;
using System.Reflection;
using System.Collections.Generic;

namespace MiningEngine.ScriptCore;

internal sealed class GameAssemblyLoader : IDisposable
{
    private GameLoadContext? loadContext;
    private Assembly? gameAssembly;
    internal Assembly Assembly => gameAssembly ?? throw new InvalidOperationException("Game assembly is not loaded.");
    private static readonly List<WeakReference> unloadingContexts = new();
    
    internal void Load(string assemblyPath)
    {
        if (loadContext != null)
        {
            throw new InvalidOperationException("Game assembly is already loaded.");
        }

        assemblyPath = Path.GetFullPath(assemblyPath);

        if (!File.Exists(assemblyPath))
        {
            throw new FileNotFoundException("Game assembly not found.", assemblyPath);
        }

        loadContext = new GameLoadContext(assemblyPath);

        try
        {
            gameAssembly = loadContext.LoadFromAssemblyPath(assemblyPath);
        }
        catch
        {
            Dispose();
            throw;
        }

        Debug.Log($"Loaded game assembly: {gameAssembly.GetName().Name}");
    }

    public void Dispose()
    {
        gameAssembly = null;

        if (loadContext == null)
            return;

        unloadingContexts.Add(new WeakReference(loadContext, trackResurrection: true));

        loadContext.Unload();
        loadContext = null;
    }
    
    internal static bool AreUnloadsComplete()
    {
        unloadingContexts.RemoveAll(reference => !reference.IsAlive);

        if (unloadingContexts.Count == 0)
            return true;

        GC.Collect();
        GC.WaitForPendingFinalizers();
        GC.Collect();

        unloadingContexts.RemoveAll(reference => !reference.IsAlive);

        return unloadingContexts.Count == 0;
    }
}