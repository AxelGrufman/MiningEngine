using System;
using System.IO;
using System.Reflection;

namespace MiningEngine.ScriptCore;

internal sealed class GameAssemblyLoader : IDisposable
{
    private GameLoadContext? loadContext;
    private Assembly? gameAssembly;
    internal Assembly Assembly => gameAssembly ?? throw new InvalidOperationException("Game assembly is not loaded.");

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

        loadContext?.Unload();
        loadContext = null;
    }
}