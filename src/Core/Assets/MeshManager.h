#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "Rendering/mesh.h"

class MeshManager
{
public:
    Mesh* loadMesh(const std::string& filepath);
    void destroy();
    
    std::string getMeshPath(const Mesh* mesh) const;  
    
    bool reloadMesh(const std::string& assetPath);
    std::vector<std::string> getLoadedMeshPaths() const;
    
private:
    std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;
};