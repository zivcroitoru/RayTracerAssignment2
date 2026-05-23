#include "Sphere.h"
#include <cmath>

Sphere::Sphere()
{
    center = Vec3(0, 0, -2);
    radius = 0.5f;
}

bool Sphere::Intersect(const Ray& ray, float& t) const
{
    // Ray equation: P(t) = origin + t * direction.
    // Sphere equation: (P - center) dot (P - center) = radius^2.
    // Substituting the ray into the sphere equation gives a quadratic.
    Vec3 oc = ray.origin - center;

    float a = ray.direction.Dot(ray.direction);
    float b = 2.0f * oc.Dot(ray.direction);
    float c = oc.Dot(oc) - radius * radius;

    // discriminant < 0 means the ray misses the sphere completely.
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;

    float sqrtD = std::sqrt(discriminant);

    float t1 = (-b - sqrtD) / (2 * a);
    float t2 = (-b + sqrtD) / (2 * a);

    // Prefer the closer hit. If it is behind the camera, try the farther one.
    t = (t1 > 0) ? t1 : t2;

    return t > 0;
}
