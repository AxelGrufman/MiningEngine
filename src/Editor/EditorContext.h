#pragma once

#include "Scripting/ScriptBuildManager.h"
#include "Systems/ShaderReloadManager.h"
#include "Systems/AssetReloadManager.h"
#include "Scene/SceneData.h"
#include "Input/InputRecorder.h"

#include <optional>
#include <functional>
#include <flecs.h>
#include <vector>
#include <string>

class Scene;
class MeshManager;
class MaterialManager;
class TextureManager;

class EditorContext
{
public:
    Scene& scene;
    MeshManager& meshManager;
    MaterialManager& materialManager;
    TextureManager& textureManager;
    const InputRecorder& inputRecorder;
    
    std::vector<flecs::entity> selectedEntities;
    std::function<void(int, int)> renderEditorScene;
    std::function<void(flecs::entity, int, int)> renderGameScene;
    bool canEditScene = true;
    bool toggleRecordingRequested = false;

    
    void validateSelection();
    void deleteSelection();
    void duplicateSelection();
    
    bool loadScene(const std::string& scenePath);
    std::string currentScenePath;
    
    bool saveScene();
    bool reloadScene();
    bool createScene(const std::string& sceneName);
    
    std::optional<ScriptBuildManager> scriptBuildManager;
    ShaderReloadManager shaderReloadManager;
    AssetReloadManager assetReloadManager;
    
    void saveState();
    bool restoreState();
    void restoreState(const SceneData& state);
    std::optional<SceneData> savedState;
    bool restoreStateRequested = false;
    bool gameInputCaptureRequested = false;
    bool togglePlaybackRequested = false;
};