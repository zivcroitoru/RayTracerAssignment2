#pragma once
#include "Ray.h"
#include "Vec3.h"

class Plane
{
public:
    // Plane equation from the assignment:
    // normal.x*x + normal.y*y + normal.z*z + d = 0
    Vec3 normal;
    float d;

    Plane();
    Plane(const Vec3& normalVector, float dValue);

    // Returns true if the ray hits the plane.
    // t is the distance along the ray to the hit point.
    bool Intersect(const Ray& ray, float& t) const;

    // Lighting later needs a unit-length normal.
    Vec3 GetNormal() const;
};
