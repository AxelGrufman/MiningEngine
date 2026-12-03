namespace MiningEngine.ScriptCore;

public sealed class Entity
{
    internal EntityHandle Handle { get; }

    internal Entity(EntityHandle handle)
    {
        Handle = handle;
        Transform = new TransformComponent(this);
    }

    public TransformComponent Transform { get; }
}