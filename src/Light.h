#pragma once

#include "Vec3.h"

// The scene file uses "d" lines for both directional lights and spotlights.
// The 4th value on the "d" line tells us which type it is:
// 0.0 -> directional light, 1.0 -> spotlight.
enum class LightType
{
    Directional,
    Spotlight
};

// Stores all data needed for one light source.
// Directional lights use direction + intensity.
// Spotlights use direction + position + cutoff + intensity.
struct Light
{
    LightType type;

    // For directional lights: direction the light rays travel.
    // For spotlights: direction the cone points.
    Vec3 direction;

    // Used only by spotlights. It comes from the matching "p" line.
    Vec3 position;

    // Light color/intensity. It comes from the matching "i" line.
    Vec3 intensity;

    // Used only by spotlights. This is already cosine(cutoffAngle),
    // so we compare it directly against a dot product.
    float cutoff = 0.0f;
};
