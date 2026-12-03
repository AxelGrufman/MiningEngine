using System.Runtime.InteropServices;

namespace MiningEngine.ScriptCore;

[StructLayout(LayoutKind.Sequential)]
internal struct EntityHandle
{
    public ulong id;
    public ulong session;
}