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
     {"Cube",     "assets/models/Editormodels/Primitives/Cube.obj"},
     {"Sphere",   "assets/models/Editormodels/Primitives/Sphere.obj"},
     {"Cylinder", "assets/models/Editormodels/Primitives/Cylinder.obj"},
     {"Cone",     "assets/models/Editormodels/Primitives/Cone.obj"},
     {"Plane",    "assets/models/Editormodels/Primitives/Plane.obj"},
     {"Torus",    "assets/models/Editormodels/Primitives/Torus.obj"}
 }};
};