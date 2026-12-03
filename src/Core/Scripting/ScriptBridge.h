#pragma once

#include "ScriptInteropTypes.h"

class Scene;

class ScriptBridge
{
public:
    static NativeAPI createAPI();

    static void setScene(Scene* scene);
    static EntityHandle createEntityHandle(std::uint64_t id);

    static void log(const char* message);

    static std::int32_t getPosition(EntityHandle entity, InteropVector3* position);
    static std::int32_t setPosition(EntityHandle entity, const InteropVector3* position);
    
    static std::int32_t getRotation(EntityHandle entity, InteropVector3* rotation);
    static std::int32_t setRotation(EntityHandle entity, const InteropVector3* rotation);

    static std::int32_t getScale(EntityHandle entity, InteropVector3* scale);
    static std::int32_t setScale(EntityHandle entity, const InteropVector3* scale);
};