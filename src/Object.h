#pragma once

#include "Material.h"
#include "Plane.h"
#include "Sphere.h"

// The assignment uses one "o" tag for two different shapes:
// d > 0 means sphere radius, d <= 0 means plane equation coefficient.
// This enum remembers which kind of object we parsed.
enum class ObjectType
{
    Sphere,
    Plane
};

// Object is a small wrapper around Sphere and Plane.
// We keep Sphere/Plane classes because their intersection math is different,
// but Scene stores one ordered vector<Object> so material "c" lines can match
// object "o" lines exactly by order.
struct Object
{
    ObjectType type;
    Sphere sphere;
    Plane plane;
    Material material;
};
