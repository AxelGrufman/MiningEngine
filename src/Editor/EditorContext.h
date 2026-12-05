#pragma once

#include <functional>
#include <flecs.h>
#include <vector>

class Scene;
class MeshManager;

class EditorContext
{
public:
    Scene& scene;
    MeshManager& meshManager;
    
    std::vector<flecs::entity> selectedEntities;
    std::function<void(int, int)> renderEditorScene;
    bool canEditScene = true;
    
    void validateSelection();
    void deleteSelection();
    void duplicateSelection();
};