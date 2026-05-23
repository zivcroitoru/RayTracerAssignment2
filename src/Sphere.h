#pragma once
#include "Ray.h"

class Sphere
{
public:
    // Sphere definition from the assignment: center point and radius.
    Vec3 center;
    float radius;

    Sphere();

    // Returns true if the ray hits the sphere.
    // t is the distance along the ray to the nearest positive hit.
    bool Intersect(const Ray& ray, float& t) const;
};
