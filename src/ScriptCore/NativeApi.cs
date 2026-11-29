using System.Runtime.InteropServices;

namespace MiningEngine.ScriptCore;

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct NativeAPI
{
    public delegate* unmanaged<void> testCallback;
}