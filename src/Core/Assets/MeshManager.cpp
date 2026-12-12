#include "MeshManager.h"

#include "OBJLoader.h"
#include "Assets/TinyOBJLoader.h"
#include "AssetPaths.h"

#include <utility>
#include <iostream>
#include <filesystem>

static bool loadMeshData(const std::string& assetPath, Mesh& mesh)
{
    const std::string resolvedPath = AssetPaths::resolve(assetPath).string();

    MeshData data;
    bool useTinyOBJ = false;

    if (useTinyOBJ)
    {
        if (!TinyOBJLoader::load(resolvedPath, data))
            return false;
    }
    else
    {
        if (!OBJLoader::load(resolvedPath, data))
            return false;
    }

    if (data.vertices.empty() || data.indices.empty())
    {
        std::cerr << "OBJ contains no usable geometry: " << assetPath << '\n';
        return false;
    }

    return mesh.setupMesh(data.vertices, data.indices);
}

Mesh* MeshManager::loadMesh(const std::string& filepath)
{
    auto it = meshes.find(filepath);

    if (it != meshes.end())
        return it->second.get();

    auto mesh = std::make_unique<Mesh>();

    if (!loadMeshData(filepath, *mesh))
    {
        std::cerr << "Failed to load mesh: " << filepath << '\n';
        return nullptr;
    }

    Mesh* meshPtr = mesh.get();
    meshes.emplace(filepath, std::move(mesh));

    return meshPtr;
}

void MeshManager::destroy()
{
    for (auto& [filepath, mesh] : meshes)
    {
        mesh->destroy();
    }

    meshes.clear();
}

std::string MeshManager::getMeshPath(const Mesh* mesh) const
{
    if (!mesh)
        return {};

    for (const auto& [path, storedMesh] : meshes)
    {
        if (storedMesh.get() == mesh)
        {
            return path;
        }
    }

    return {};
}

bool MeshManager::reloadMesh(const std::string& assetPath)
{
    auto it = meshes.find(assetPath);

    if (it == meshes.end())
        return false;

    if (!loadMeshData(assetPath, *it->second))
    {
        std::cerr << "Failed to reload mesh: " << assetPath << '\n';
        return false;
    }

    std::cout << "Reloaded mesh: " << assetPath << '\n';
    return true;
}

std::vector<std::string> MeshManager::getLoadedMeshPaths() const
{
    std::vector<std::string> paths;
    paths.reserve(meshes.size());

    for (const auto& [path, mesh] : meshes)
    {
        paths.push_back(path);
    }

    return paths;
}