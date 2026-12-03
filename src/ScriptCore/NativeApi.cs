using System.Runtime.InteropServices;

namespace MiningEngine.ScriptCore;

[StructLayout(LayoutKind.Sequential)]
internal unsafe struct NativeAPI
{
    public delegate* unmanaged<byte*, void> log;
    
    public delegate* unmanaged<EntityHandle, InteropVector3*, int> getPosition;
    public delegate* unmanaged<EntityHandle, InteropVector3*, int> setPosition;
    
    public delegate* unmanaged<EntityHandle, InteropVector3*, int> getRotation;
    public delegate* unmanaged<EntityHandle, InteropVector3*, int> setRotation;

    public delegate* unmanaged<EntityHandle, InteropVector3*, int> getScale;
    public delegate* unmanaged<EntityHandle, InteropVector3*, int> setScale;
}