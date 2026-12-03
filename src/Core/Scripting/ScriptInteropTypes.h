#pragma once

#include <cstdint>

struct EntityHandle
{
    std::uint64_t id;
    std::uint64_t session;
};

struct InteropVector3
{
    float x;
    float y;
    float z;
};

struct NativeAPI
{
    void (*log)(const char* message);

    std::int32_t (*getPosition)(EntityHandle entity, InteropVector3* position);
    std::int32_t (*setPosition)(EntityHandle entity, const InteropVector3* position);
    
    std::int32_t (*getRotation)(EntityHandle entity, InteropVector3* rotation);
    std::int32_t (*setRotation)(EntityHandle entity, const InteropVector3* rotation);

    std::int32_t (*getScale)(EntityHandle entity, InteropVector3* scale);
    std::int32_t (*setScale)(EntityHandle entity, const InteropVector3* scale);
};