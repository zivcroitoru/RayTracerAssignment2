#include "Camera.h"

Camera::Camera()
    : eye(0, 0, 4)
    , target(0, 0, 0)
    , up(0, 1, 0)
{
}

Camera::Camera(const Vec3& eyePosition)
    : eye(eyePosition)
    , target(0, 0, 0)
    , up(0, 1, 0)
{
}

Camera::Camera(const Vec3& eyePosition, const Vec3& targetPosition, const Vec3& upDirection)
    : eye(eyePosition)
    , target(targetPosition)
    , up(upDirection)
{
}

Ray Camera::GetRay(int px, int py, int width, int height) const
{
    // Convert pixel coordinates into assignment screen coordinates.
    // Screen x goes from -1 to +1.
    // Screen y goes from +1 to -1 because image row 0 is the top row.
    float screenX = -1.0f + (px + 0.5f) * (2.0f / width);
    float screenY = 1.0f - (py + 0.5f) * (2.0f / height);

    // The assignment screen is the XY plane at z=0.
    Vec3 pixel(screenX, screenY, 0.0f);

    // A ray is: P(t) = origin + t * direction.
    // Here it starts at the eye and points through this screen pixel.
    Ray ray;
    ray.origin = eye;
    ray.direction = (pixel - eye).Normalize();
    return ray;
}
