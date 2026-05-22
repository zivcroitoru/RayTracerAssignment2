#include "Sphere.h"
#include <cmath>

Sphere::Sphere()
{
    center = Vec3(0, 0, -2);
    radius = 0.5f;
}

bool Sphere::Intersect(const Ray& ray, float& t)
{
    Vec3 oc = ray.origin - center;

    float a = ray.direction.Dot(ray.direction);
    float b = 2.0f * oc.Dot(ray.direction);
    float c = oc.Dot(oc) - radius * radius;

    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
        return false;

    float sqrtD = std::sqrt(discriminant);

    float t1 = (-b - sqrtD) / (2 * a);
    float t2 = (-b + sqrtD) / (2 * a);

    t = (t1 > 0) ? t1 : t2;

    return t > 0;
}