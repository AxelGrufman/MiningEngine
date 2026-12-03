using System;
using System.Text;
using System.Numerics;

namespace MiningEngine.ScriptCore;

internal static unsafe class NativeBridge
{
    private static NativeAPI api;

    internal static void Initialize(NativeAPI nativeAPI)
    {
        api = nativeAPI;
    }
    
    internal static void Log(string message)
    {
        if (api.log == null)
            return;

        byte[] bytes = Encoding.UTF8.GetBytes(message + "\0");

        fixed (byte* pointer = bytes)
        {
            api.log(pointer);
        }
    }
    
    private static Vector3 ReadVector(EntityHandle entity, delegate* unmanaged<EntityHandle, InteropVector3*, int> getter)
    {
        InteropVector3 value = default;

        if (getter == null || getter(entity, &value) == 0)
        {
            throw new InvalidOperationException("Failed to read transform property.");
        }

        return new Vector3(value.x, value.y, value.z);
    }

    private static void WriteVector(EntityHandle entity, Vector3 value, delegate* unmanaged<EntityHandle, InteropVector3*, int> setter)
    {
        InteropVector3 nativeValue = new() { x = value.X, y = value.Y, z = value.Z };

        if (setter == null || setter(entity, &nativeValue) == 0)
        {
            throw new InvalidOperationException("Failed to write transform property.");
        }
    }

    internal static Vector3 GetPosition(EntityHandle entity) => ReadVector(entity, api.getPosition);
    internal static void SetPosition(EntityHandle entity, Vector3 value) => WriteVector(entity, value, api.setPosition);

    internal static Vector3 GetRotation(EntityHandle entity) => ReadVector(entity, api.getRotation);
    internal static void SetRotation(EntityHandle entity, Vector3 value) => WriteVector(entity, value, api.setRotation);

    internal static Vector3 GetScale(EntityHandle entity) => ReadVector(entity, api.getScale);
    internal static void SetScale(EntityHandle entity, Vector3 value) => WriteVector(entity, value, api.setScale);
}