using MiningEngine.ScriptCore;
using System.Numerics;

namespace MiningGame;

public class PlayerController : Script
{
    private void OnStart()  
    {
        Debug.Log("PlayerController started!");

        Transform.Position = new Vector3(10, 5, 3);
    } 

    private void OnUpdate()
    {
        Debug.Log("PlayerController update!");
    }
    
    private void OnDestroy()
    {
        Debug.Log("PlayerController destroyed!");
    }
}