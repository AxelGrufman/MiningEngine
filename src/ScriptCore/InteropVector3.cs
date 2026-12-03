using System.Runtime.InteropServices;

namespace MiningEngine.ScriptCore;

[StructLayout(LayoutKind.Sequential)]
internal struct InteropVector3
{
    public float x;
    public float y;
    public float z;
}