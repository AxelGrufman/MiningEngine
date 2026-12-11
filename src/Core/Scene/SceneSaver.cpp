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

static void writeVec3(std::ostream& file, const std::string& key, const glm::vec3& value)
{
    file << key << " = " << value.x << ", " << value.y << ", " << value.z << '\n';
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

    file << "# MiningEngine Scene\n\n";
    file << "[scene]\n";
    file << "name = " << scene.getName() << "\n\n";

    file << std::setprecision(
    std::numeric_limits<float>::max_digits10);

    scene.getWorld().each([&](flecs::entity entity, const NameComponent& name, const TransformComponent& transform)
    {
        if (!entity.has<LevelObjectTag>())
            return;

        file << "[entity]\n";
        file << "name = " << name.name << "\n\n";

        file << "{TransformComponent}\n";

        writeVec3(file, "position", transform.position);
        writeVec3(file, "rotation", glm::degrees(transform.rotation));
        writeVec3(file, "scale", transform.scale);

        file << '\n';
        
        if (entity.has<MeshComponent>())
        {
            const auto& mesh = entity.get<MeshComponent>();

            file << "{MeshComponent}\n";
            file << "path = "  << meshManager.getMeshPath(mesh.mesh) << '\n';

            writeVec3(file, "localScale", mesh.localScale);
            writeVec3(file, "localRotation", glm::degrees(mesh.localRotation));

            file << '\n';
        }
        
        if (entity.has<MaterialComponent>())
        {
            const auto& material = entity.get<MaterialComponent>();

            file << "{MaterialComponent}\n";
            file << "path = " << materialManager.getMaterialPath(material.material) << '\n';

            file << '\n';
        }
        
        if (entity.has<PlayerComponent>())
        {
            const auto& player = entity.get<PlayerComponent>();

            file << "{PlayerComponent}\n";
            file << "playerIndex = " << player.playerIndex << "\n\n";
        }
        
        if (entity.has<CameraComponent>())
        {
            const auto& camera = entity.get<CameraComponent>();

            file << "{CameraComponent}\n";
            file << "projectionMode = " << (camera.getProjectionMode() == CameraComponent::ProjectionMode::Perspective ? "Perspective" : "Orthographic") << '\n';
            file << "fieldOfView = " << camera.getFieldOfView() << '\n';
            file << "orthographicSize = " << camera.getOrthographicSize() << '\n';
            file << "nearPlane = " << camera.getNearPlane() << '\n';
            file << "farPlane = " << camera.getFarPlane() << "\n\n";
        }
        
        if (entity.has<GoalTag>())
        {
            file << "{GoalTag}\n\n";
        }
        
        entity.each(entity.world().id<ScriptComponent>().raw_id(), flecs::Wildcard, [&](flecs::id componentID)
        {
            auto scriptIdentity = componentID.second();

             file << "{ScriptComponent}\n";
             file << "type = " << scriptIdentity.name().c_str() << "\n\n";
        });
    });
    
    
    
    file.close();

    return !file.fail();
}

