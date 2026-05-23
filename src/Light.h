#pragma once

#include "Vec3.h"

enum class LightType
{
    Directional,
    Spotlight
};

struct Light
{
    LightType type;

    Vec3 direction;
    Vec3 position;
    Vec3 intensity;

    float cutoff = 0.0f;
};