#include "Plane.h"
#include <cmath>

Plane::Plane()
    : normal(0, 1, 0)
    , d(0.0f)
{
}

Plane::Plane(const Vec3& normalVector, float dValue)
    : normal(normalVector)
    , d(dValue)
{
}

bool Plane::Intersect(const Ray& ray, float& t) const
{
    // Insert the ray P(t)=origin+t*direction into the plane equation:
    // normal dot (origin + t*direction) + d = 0
    // Solve for t:
    // t = -(normal dot origin + d) / (normal dot direction)
    float denom = normal.Dot(ray.direction);

    // If denom is close to zero, ray and plane are parallel.
    if (std::fabs(denom) < 1e-6f)
    {
        return false;
    }

    float numer = normal.Dot(ray.origin) + d;
    t = -numer / denom;

    return t > 0.0f;
}

Vec3 Plane::GetNormal() const
{
    // The input plane normal may be un-normalized, so normalize before use.
    return normal.Normalize();
}
