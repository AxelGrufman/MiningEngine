#pragma once

#include <array>

struct PrimitiveDefinition
{
    const char* name;
    const char* meshPath;
};

class PrimitiveCatalog
{
public:
    inline static constexpr std::array<PrimitiveDefinition, 6> primitives
 {{
     {"Cube",     "engine://Primitives/Cube.obj"},
     {"Sphere",   "engine://Primitives/Sphere.obj"},
     {"Cylinder", "engine://Primitives/Cylinder.obj"},
     {"Cone",     "engine://Primitives/Cone.obj"},
     {"Plane",    "engine://Primitives/Plane.obj"},
     {"Torus",    "engine://Primitives/Torus.obj"}
 }};
};