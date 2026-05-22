#pragma once
#include "Ray.h"

class Sphere
{
public:
    Vec3 center;
    float radius;

    Sphere();

    bool Intersect(const Ray& ray, float& t);
};