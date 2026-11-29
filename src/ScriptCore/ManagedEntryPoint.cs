using System;
using System.Runtime.InteropServices;

namespace MiningEngine.ScriptCore;

public static class ManagedEntryPoint
{
    [UnmanagedCallersOnly]
    public static unsafe void Initialize(delegate* unmanaged<void> testCallback)
    {
        Console.WriteLine("[ScriptCore] Managed runtime initialized!");

        if (testCallback != null)
        {
            testCallback();
        }
    }
}