namespace MiningEngine.ScriptCore;

public static class Debug
{
    public static void Log(string message)
    {
        NativeBridge.Log(message);
    }
}