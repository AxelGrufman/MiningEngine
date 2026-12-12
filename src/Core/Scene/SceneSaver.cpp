#include "SceneSaver.h"

#include "Scene.h"
#include "Assets/AssetPaths.h"
#include "Assets/MeshManager.h"
#include "Assets/MaterialManager.h"

#include "ECS/Components/MeshComponent.h"
#include "ECS/Components/MaterialComponent.h"
#include "ECS/Components/NameComponent.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Components/LevelObjectTag.h"
#include "ECS/Components/PlayerComponent.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/GoalTag.h"
#include "ECS/Components/ScriptComponent.h"

#include <glm/trigonometric.hpp>
#include <iomanip>
#include <limits>
#include <fstream>
#include <iostream>
#include <sstream>

static void writeVec3(std::ostream& file, const std::string& key, const glm::vec3& value)
{
    file << key << " = " << value.x << ", " << value.y << ", " << value.z << '\n';
}

static std::string vec3ToString(const glm::vec3& value)
{
    std::ostringstream stream;
    stream << std::setprecision(std::numeric_limits<float>::max_digits10);
    stream << value.x << ", " << value.y << ", " << value.z;

    return stream.str();
}

static std::string floatToString(float value)
{
    std::ostringstream stream;
    stream << std::setprecision(std::numeric_limits<float>::max_digits10);
    stream << value;

    return stream.str();
}

SceneData SceneSaver::capture(const Scene& scene, const MeshManager& meshManager, const MaterialManager& materialManager)
{
    SceneData data;
    data.name = scene.getName();

    scene.getWorld().each([&](flecs::entity entity, const NameComponent& name, const TransformComponent& transform)
    {
        if (!entity.has<LevelObjectTag>())
            return;

        SceneEntityData entityData;
        entityData.name = name.name;

        SceneComponentData transformData;
        transformData.type = "TransformComponent";
        transformData.properties["position"] = vec3ToString(transform.position);
        transformData.properties["rotation"] = vec3ToString(glm::degrees(transform.rotation));
        transformData.properties["scale"] = vec3ToString(transform.scale);

        entityData.components.push_back(std::move(transformData));
        
        if (entity.has<MeshComponent>())
        {
            const auto& mesh = entity.get<MeshComponent>();

            SceneComponentData meshData;
            meshData.type = "MeshComponent";
            meshData.properties["path"] = meshManager.getMeshPath(mesh.mesh);
            meshData.properties["localScale"] = vec3ToString(mesh.localScale);
            meshData.properties["localRotation"] = vec3ToString(glm::degrees(mesh.localRotation));

            entityData.components.push_back(std::move(meshData));
        }

        if (entity.has<MaterialComponent>())
        {
            const auto& material = entity.get<MaterialComponent>();

            SceneComponentData materialData;
            materialData.type = "MaterialComponent";
            materialData.properties["path"] = materialManager.getMaterialPath(material.material);

            entityData.components.push_back(std::move(materialData));
        }
        
        if (entity.has<PlayerComponent>())
        {
            const auto& player = entity.get<PlayerComponent>();

            SceneComponentData playerData;
            playerData.type = "PlayerComponent";
            playerData.properties["playerIndex"] = std::to_string(player.playerIndex);

            entityData.components.push_back(std::move(playerData));
        }

        if (entity.has<CameraComponent>())
        {
            const auto& camera = entity.get<CameraComponent>();

            SceneComponentData cameraData;
            cameraData.type = "CameraComponent";
            cameraData.properties["projectionMode"] = camera.getProjectionMode() == CameraComponent::ProjectionMode::Perspective ? "Perspective" : "Orthographic";
            cameraData.properties["fieldOfView"] = floatToString(camera.getFieldOfView());
            cameraData.properties["orthographicSize"] = floatToString(camera.getOrthographicSize());
            cameraData.properties["nearPlane"] = floatToString(camera.getNearPlane());
            cameraData.properties["farPlane"] = floatToString(camera.getFarPlane());

            entityData.components.push_back(std::move(cameraData));
        }
        
        if (entity.has<GoalTag>())
        {
            SceneComponentData goalData;
            goalData.type = "GoalTag";

            entityData.components.push_back(std::move(goalData));
        }

        entity.each(entity.world().id<ScriptComponent>().raw_id(), flecs::Wildcard, [&](flecs::id componentID)
        {
            SceneComponentData scriptData;
            scriptData.type = "ScriptComponent";
            scriptData.properties["type"] = componentID.second().name().c_str();

            entityData.components.push_back(std::move(scriptData));
        });
        
        data.entities.push_back(std::move(entityData));
    });

    return data;
}

bool SceneSaver::save(const Scene& scene, const std::string& filePath, const MeshManager& meshManager, const MaterialManager& materialManager)
{
    if (filePath.empty())
        return false;

    std::ofstream file(AssetPaths::resolve(filePath));

    if (!file.is_open())
    {
        std::cerr << "[SceneSaver] Failed to open: " << filePath << '\n';
        return false;
    }

    SceneData data = capture(scene, meshManager, materialManager);

    file << "# MiningEngine Scene\n\n";
    file << "[scene]\n";
    file << "name = " << data.name << "\n\n";

    for (const auto& entityData : data.entities)
    {
        file << "[entity]\n";
        file << "name = " << entityData.name << "\n\n";

        for (const auto& componentData : entityData.components)
        {
            file << '{' << componentData.type << "}\n";

            for (const auto& [key, value] : componentData.properties)
            {
                file << key << " = " << value << '\n';
            }

            file << '\n';
        }
    }

    file.close();

    return !file.fail();
}