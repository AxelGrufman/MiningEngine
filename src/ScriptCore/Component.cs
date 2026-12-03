namespace MiningEngine.ScriptCore;

public abstract class Component
{
    public Entity Entity { get; }

    internal Component(Entity entity)
    {
        Entity = entity;
    }
}