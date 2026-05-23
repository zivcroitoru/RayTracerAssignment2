#pragma once

#include "Ray.h"
#include "Vec3.h"

class Camera
{
public:
    // The camera position. In the assignment this comes from the "e" line.
    Vec3 eye;

    // Currently target/up are kept for future extension. The assignment camera
    // looks from eye toward the center of the screen at z=0.
    Vec3 target;
    Vec3 up;

    Camera();
    Camera(const Vec3& eyePosition);
    Camera(const Vec3& eyePosition, const Vec3& targetPosition, const Vec3& upDirection);

    // Builds the ray that starts at the camera eye and passes through
    // the center of pixel (px, py) on the screen.
    Ray GetRay(int px, int py, int width, int height) const;
};
