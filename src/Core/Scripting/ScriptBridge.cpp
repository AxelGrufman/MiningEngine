#include "ScriptBridge.h"

#include "Scene/Scene.h"
#include "ECS/Components/TransformComponent.h"

#include <iostream>

namespace
{
    Scene* activeScene = nullptr;
    std::uint64_t activeSession = 0;

    bool isValidEntity(EntityHandle handle)
    {
        return activeScene != nullptr && handle.id != 0 && handle.session == activeSession && activeScene->getWorld().is_alive(handle.id);
    }
    
    std::int32_t readTransformVector(EntityHandle handle, InteropVector3* result, glm::vec3 TransformComponent::* member)
    {
        if (!result || !isValidEntity(handle))
            return 0;

        auto entity = activeScene->getWorld().entity(handle.id);

        if (!entity.has<TransformComponent>())
            return 0;

        const auto& transform = entity.get<TransformComponent>();
        const auto& value = transform.*member;

        *result = {value.x, value.y, value.z};

        return 1;
    }

    std::int32_t writeTransformVector(EntityHandle handle, const InteropVector3* value, glm::vec3 TransformComponent::* member)
    {
        if (!value || !isValidEntity(handle))
            return 0;

        auto entity = activeScene->getWorld().entity(handle.id);

        if (!entity.has<TransformComponent>())
            return 0;

        auto& transform = entity.get_mut<TransformComponent>();
        transform.*member = glm::vec3(value->x, value->y, value->z);

        entity.modified<TransformComponent>();

        return 1;
    }
}

NativeAPI ScriptBridge::createAPI()
{
    NativeAPI api{};

    api.log = &ScriptBridge::log;
    
    api.getPosition = &ScriptBridge::getPosition;
    api.setPosition = &ScriptBridge::setPosition;
    
    api.getRotation = &ScriptBridge::getRotation;
    api.setRotation = &ScriptBridge::setRotation;

    api.getScale = &ScriptBridge::getScale;
    api.setScale = &ScriptBridge::setScale;

    return api;
}

void ScriptBridge::log(const char* message)
{
    if (!message)
        return;

    std::cout << "[Script] " << message << '\n';
}

void ScriptBridge::setScene(Scene* scene)
{
    activeScene = scene;
    ++activeSession;
}

EntityHandle ScriptBridge::createEntityHandle(std::uint64_t id)
{
    EntityHandle handle{id, activeSession};

    if (!isValidEntity(handle))
        return {};

    return handle;
}

std::int32_t ScriptBridge::getPosition(EntityHandle entity, InteropVector3* value)
{
    return readTransformVector(entity, value, &TransformComponent::position);
}

std::int32_t ScriptBridge::setPosition(EntityHandle entity, const InteropVector3* value)
{
    return writeTransformVector(entity, value, &TransformComponent::position);
}

std::int32_t ScriptBridge::getRotation(EntityHandle entity, InteropVector3* value)
{
    return readTransformVector(entity, value, &TransformComponent::rotation);
}

std::int32_t ScriptBridge::setRotation(EntityHandle entity, const InteropVector3* value)
{
    return writeTransformVector(entity, value, &TransformComponent::rotation);
}

std::int32_t ScriptBridge::getScale(EntityHandle entity, InteropVector3* value)
{
    return readTransformVector(entity, value, &TransformComponent::scale);
}

std::int32_t ScriptBridge::setScale(EntityHandle entity, const InteropVector3* value)
{
    return writeTransformVector(entity, value, &TransformComponent::scale);
}