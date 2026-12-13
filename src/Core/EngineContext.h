#pragma once

#include <GLFW/glfw3.h>

#include "Rendering/Renderer.h"
#include "Rendering/Shader.h"
#include "Assets/MeshManager.h"
#include "Input/InputSystem.h"
#include "Input/InputMappingManager.h"
#include "Assets/TextureManager.h"
#include "Assets/MaterialManager.h"
#include "Scripting/DotNetHost.h"
#include "Scripting/ScriptEngine.h"
#include "Input/InputRecorder.h"

struct EngineContext
{
    GLFWwindow* window = nullptr;

    Renderer renderer;
    Shader shader;
    MeshManager meshManager;
    TextureManager textureManager;
    MaterialManager materialManager;
    InputSystem input;
    InputMappingManager inputMappings;
    DotNetHost dotNetHost;
    ScriptEngine scriptEngine;
    InputRecorder inputRecorder;

};