using System;

namespace MiningEngine.ScriptCore;

public abstract class Script
{
    private Entity? entity;
    public Entity Entity => entity ?? throw new InvalidOperationException("Script is not attached to an entity.");
    public TransformComponent Transform => Entity.Transform;

    internal void Attach(Entity owner)
    {
        entity = owner;
    }
}