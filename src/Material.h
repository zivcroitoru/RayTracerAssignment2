#pragma once

#include "Vec3.h"

// Material values that come from a scene file "c" line.
// For now we use only color for flat rendering.
// Later the same color will be used as ambient/diffuse material color,
// and shininess will be used in the Phong specular term.
struct Material
{
    Vec3 color{1.0f, 1.0f, 1.0f};
    float shininess = 1.0f;
};
