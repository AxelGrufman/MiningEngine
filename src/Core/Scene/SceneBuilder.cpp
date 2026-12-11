#include "SceneBuilder.h"

#include "Scene.h"
#include "SceneData.h"
#include "Assets/MeshManager.h"
#include "Assets/TextureManager.h"
#include "Assets/MaterialManager.h"
#include "Scripting/ScriptTypeRegistry.h"
#include "ECS/Components/TransformComponent.h"
#include "ECS/Components/MeshComponent.h"
#include "ECS/Components/LevelObjectTag.h"
#include "ECS/Components/CameraComponent.h"
#include "ECS/Components/PlayerComponent.h"
#include "ECS/Components/GoalTag.h"
#include "ECS/Components/MaterialComponent.h"
#include "ECS/Components/ScriptComponent.h"


#include <glm/trigonometric.hpp>
#include <iostream>
#include <sstream>

static bool parseVec3(const std::string& text, glm::vec3& result)
{
    std::istringstream stream(text);
    char comma1, comma2;

    if (!(stream >> result.x >> comma1 >> result.y >> comma2 >> result.z))
        return false;

    if (comma1 != ',' || comma2 != ',')
        return false;

    stream >> std::ws;
    return stream.eof();
}

static glm::vec3 readVec3Property(const SceneComponentData& componentData, const std::string& key, glm::vec3 defaultValue)
{
    auto it = componentData.properties.find(key);

    if (it == componentData.properties.end())
        return defaultValue;

    glm::vec3 result{0.0f};

    if (!parseVec3(it->second, result))
    {
        std::cerr << "[SceneBuilder] Invalid property: " << componentData.type << "." << key << '\n';

        return defaultValue;
    }

    return result;
}

static float readFloatProperty(const SceneComponentData& componentData, const std::string& key, float defaultValue)
{
    auto it = componentData.properties.find(key);

    if (it == componentData.properties.end())
        return defaultValue;

    std::istringstream stream(it->second);
    float value;

    if ((stream >> value) && (stream >> std::ws).eof())
        return value;

    return defaultValue;
}

void SceneBuilder::buildEntities(Scene& scene, const SceneData& data, MeshManager& meshManager, TextureManager& textureManager, MaterialManager& materialManager)
{
    scene.setName(data.name);
    for (const SceneEntityData& entityData : data.entities)
    {
        flecs::entity entity = scene.createEntity(entityData.name);
        
        entity.add<LevelObjectTag>();
        
        for (const SceneComponentData& componentData : entityData.components)
        {
            if (componentData.type == "TransformComponent")
            {
                auto& transform = entity.get_mut<TransformComponent>();

                transform.position = readVec3Property(componentData, "position", glm::vec3{0.0f});
                transform.rotation = glm::radians(readVec3Property(componentData, "rotation", glm::vec3{0.0f}));
                transform.scale = readVec3Property(componentData, "scale", glm::vec3{1.0f});
            }
            else if (componentData.type == "MeshComponent")
            {
                MeshComponent meshComponent;
                auto it = componentData.properties.find("path");

                if (it != componentData.properties.end() && !it->second.empty())
                {
                    meshComponent.mesh = meshManager.loadMesh(it->second);
                }

                meshComponent.localScale = readVec3Property(componentData, "localScale", glm::vec3{1.0f});
                meshComponent.localRotation = glm::radians(readVec3Property(componentData, "localRotation", glm::vec3{0.0f}));

                entity.set<MeshComponent>(meshComponent);
            }
            else if (componentData.type == "MaterialComponent")
            {
                auto it = componentData.properties.find("path");
                
                if (it == componentData.properties.end() || it->second.empty())
                {
                    entity.set<MaterialComponent>({});
                    continue;
                }
                
                Material* material = materialManager.loadMaterial(it->second, textureManager);
                
                if (material)
                {
                    entity.set<MaterialComponent>({material});
                }
            }
            else if (componentData.type == "PlayerComponent")
            {
                PlayerComponent player;
                auto it = componentData.properties.find("playerIndex");

                if (it != componentData.properties.end())
                {
                    std::istringstream stream(it->second);
                    int playerIndex;

                    if ((stream >> playerIndex) && (stream >> std::ws).eof() && playerIndex >= 0)
                    {
                        player.playerIndex = playerIndex;
                    }
                    else
                    {
                        std::cerr << "[SceneBuilder] Invalid player index!\n";
                    }
                }
                entity.set<PlayerComponent>(player);
            }
            else if (componentData.type == "CameraComponent")
            {
                CameraComponent camera;

                auto it = componentData.properties.find("projectionMode");
                if (it != componentData.properties.end() && it->second == "Orthographic")
                {
                    camera.setProjectionMode(CameraComponent::ProjectionMode::Orthographic);
                }

                camera.setFieldOfView(readFloatProperty(componentData, "fieldOfView", camera.getFieldOfView()));
                camera.setOrthographicSize(readFloatProperty(componentData, "orthographicSize", camera.getOrthographicSize()));
                float nearPlane = readFloatProperty(componentData, "nearPlane", camera.getNearPlane());
                float farPlane = readFloatProperty(componentData, "farPlane", camera.getFarPlane());

                if (nearPlane > 0.0f && farPlane > nearPlane)
                {
                    if (farPlane <= camera.getNearPlane())
                    {
                        camera.setNearPlane(nearPlane);
                        camera.setFarPlane(farPlane);
                    }
                    else
                    {
                        camera.setFarPlane(farPlane);
                        camera.setNearPlane(nearPlane);
                    }
                }
                entity.set<CameraComponent>(camera);
            }
            else if (componentData.type == "GoalTag")
            {
                entity.add<GoalTag>();
            }
            else if (componentData.type == "ScriptComponent")
            {
                auto it = componentData.properties.find("type");

                if (it == componentData.properties.end() || it->second.empty())
                {
                    std::cerr << "[SceneBuilder] Missing script type!\n";
                    continue;
                }

                auto scriptIdentity = ScriptTypeRegistry::getOrRegister(scene.getWorld(), it->second);

                entity.add<ScriptComponent>(scriptIdentity.id());
            }
            else
            {
                std::cerr << "[SceneBuilder] Unknown component: " << componentData.type << '\n';
            }            
        }
    }
}