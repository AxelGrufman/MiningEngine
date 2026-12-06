#pragma once

#include <functional>
#include <flecs.h>
#include <vector>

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
    
    std::vector<flecs::entity> selectedEntities;
    std::function<void(int, int)> renderEditorScene;
    bool canEditScene = true;
    
    void validateSelection();
    void deleteSelection();
    void duplicateSelection();
};