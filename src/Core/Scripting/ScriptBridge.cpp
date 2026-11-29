#include "ScriptBridge.h"
#include <iostream>

void ScriptBridge::testCallback()
{
    std::cout << "[ScriptBridge] Called from C#!\n";
}