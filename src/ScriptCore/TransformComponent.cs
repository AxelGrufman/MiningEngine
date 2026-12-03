using System.Numerics;

namespace MiningEngine.ScriptCore;

public sealed class TransformComponent : Component
{
    internal TransformComponent(Entity entity) : base(entity)
    {
    }

    public Vector3 Position
    {
        get => NativeBridge.GetPosition(Entity.Handle);
        set => NativeBridge.SetPosition(Entity.Handle, value);
    }
    
    public Vector3 Rotation
    {
        get => NativeBridge.GetRotation(Entity.Handle);
        set => NativeBridge.SetRotation(Entity.Handle, value);
    }

    public Vector3 Scale
    {
        get => NativeBridge.GetScale(Entity.Handle);
        set => NativeBridge.SetScale(Entity.Handle, value);
    }
    
}