using System.Reflection;
using System.Runtime.Loader;

namespace MiningEngine.ScriptCore;

internal sealed class GameLoadContext : AssemblyLoadContext
{
    private readonly AssemblyDependencyResolver resolver;

    internal GameLoadContext(string assemblyPath)
        : base("MiningGame", isCollectible: true)
    {
        resolver = new AssemblyDependencyResolver(assemblyPath);
    }

    protected override Assembly? Load(AssemblyName assemblyName)
    {
        Assembly scriptCore = typeof(Script).Assembly;

        if (assemblyName.Name == scriptCore.GetName().Name)
        {
            return scriptCore;
        }

        string? path =
            resolver.ResolveAssemblyToPath(assemblyName);

        if (path != null)
        {
            return LoadFromAssemblyPath(path);
        }

        return null;
    }
}