#include "Renderer.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

// stb_image_write is a single-header library.
// Defining STB_IMAGE_WRITE_IMPLEMENTATION in exactly one .cpp file creates
// the actual function bodies, including stbi_write_png.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../external/stb/stb_image_write.h"

// Convert a color channel from the ray tracer range [0,1] to PNG byte [0,255].
static int ToByte(float value)
{
    value = std::clamp(value, 0.0f, 1.0f);
    return static_cast<int>(value * 255.0f);
}

static float GetPlaneCheckerDiffuseCoefficient(const Object& object, const Vec3& hitPoint)
{
    // Bigger scale means smaller squares.
    // 2.0 gives a denser pattern than one world-unit square per tile.
    const float checkerScale = 2.0f;

    // Build two unit directions that lie on the plane.
    // This makes the checkerboard work for floors, walls, and tilted planes.
    Vec3 normal = object.plane.GetNormal();
    Vec3 referenceAxis = (std::fabs(normal.x) > 0.9f) ? Vec3(0, 1, 0) : Vec3(1, 0, 0);
    Vec3 tangent = referenceAxis.Cross(normal).Normalize();
    Vec3 bitangent = normal.Cross(tangent).Normalize();

    // Project the hit point onto the two plane directions.
    // floor() turns continuous coordinates into square indices.
    int squareU = static_cast<int>(std::floor(hitPoint.Dot(tangent) * checkerScale));
    int squareV = static_cast<int>(std::floor(hitPoint.Dot(bitangent) * checkerScale));
    bool darkSquare = ((squareU + squareV) & 1) != 0;

    // Assignment rule: dark checker squares reduce the diffuse coefficient.
    // We do not darken ambient/specular here, only the diffuse term.
    return darkSquare ? 0.5f : 1.0f;
}

static Vec3 GetObjectNormal(const Object& object, const Vec3& hitPoint)
{
    if (object.type == ObjectType::Sphere)
    {
        return (hitPoint - object.sphere.center).Normalize();
    }

    return object.plane.GetNormal();
}

static Vec3 GetDirectionToLight(const Light& light, const Vec3& hitPoint)
{
    if (light.type == LightType::Directional)
    {
        // Directional light direction describes the direction light travels.
        // Phong diffuse needs the direction from the surface point to the light,
        // so we flip it.
        return (light.direction * -1.0f).Normalize();
    }

    // Spotlight behaves like a point light for diffuse lighting.
    return (light.position - hitPoint).Normalize();
}

static bool IsPointInsideSpotlight(const Light& light, const Vec3& hitPoint)
{
    if (light.type != LightType::Spotlight)
    {
        return true;
    }

    // Spotlight direction points from the light into the scene.
    // This vector also points from the light to the surface point.
    // If their dot product is smaller than cutoff, the point is outside the cone.
    Vec3 directionFromLightToPoint = (hitPoint - light.position).Normalize();
    float coneAngleCosine = light.direction.Dot(directionFromLightToPoint);
    return coneAngleCosine >= light.cutoff;
}

static bool IsLightBlocked(
    const Scene& scene,
    const Light& light,
    const Vec3& hitPoint,
    const Object* objectToIgnore)
{
    Vec3 directionToLight = GetDirectionToLight(light, hitPoint);

    // Move the shadow ray origin slightly away from the surface.
    // Without this, floating point error can make the surface shadow itself.
    const float epsilon = 1e-4f;
    Ray shadowRay;
    shadowRay.origin = hitPoint + directionToLight * epsilon;
    shadowRay.direction = directionToLight;

    // Directional lights are infinitely far away, so any object hit in that
    // direction blocks the light. Spotlights have a real position, so only hits
    // before reaching the light position count as blockers.
    float maxShadowT = std::numeric_limits<float>::infinity();
    if (light.type == LightType::Spotlight)
    {
        maxShadowT = (light.position - hitPoint).Length() - epsilon;
    }

    for (const Object& object : scene.objects)
    {
        if (&object == objectToIgnore)
        {
            continue;
        }

        float t;
        bool didHit = false;

        if (object.type == ObjectType::Sphere)
        {
            didHit = object.sphere.Intersect(shadowRay, t);
        }
        else if (object.type == ObjectType::Plane)
        {
            didHit = object.plane.Intersect(shadowRay, t);
        }

        if (didHit && t > epsilon && t < maxShadowT)
        {
            return true;
        }
    }

    return false;
}

static Vec3 Reflect(const Vec3& vector, const Vec3& normal)
{
    // Reflect vector around normal.
    // Formula: R = V - 2 * (V dot N) * N
    return vector - normal * (2.0f * vector.Dot(normal));
}

Renderer::Renderer(int w, int h)
    : width(w)
    , height(h)
{
}

void Renderer::Render(const Scene& scene)
{
    // RGB byte buffer for stb_image_write.
    // Each pixel has 3 bytes: red, green, blue.
    std::vector<unsigned char> pixels(width * height * 3);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            // Step 1: shoot one ray from the camera through this pixel.
            Ray ray = scene.camera.GetRay(x, y, width, height);

            // Step 2: find the closest object hit by that ray.
            float nearestT = std::numeric_limits<float>::infinity();
            const Object* closestObject = nullptr;

            for (const Object& object : scene.objects)
            {
                float t;
                bool didHit = false;

                if (object.type == ObjectType::Sphere)
                {
                    didHit = object.sphere.Intersect(ray, t);
                }
                else if (object.type == ObjectType::Plane)
                {
                    didHit = object.plane.Intersect(ray, t);
                }

                if (didHit && t > 1e-4f && t < nearestT)
                {
                    // Smaller positive t means the object is closer to camera.
                    nearestT = t;
                    closestObject = &object;
                }
            }

            // Background is black. These values stay 0 if no object is hit.
            int r = 0, g = 0, b = 0;

            if (closestObject != nullptr)
            {
                Vec3 hitPoint = ray.origin + ray.direction * nearestT;
                Vec3 normal = GetObjectNormal(*closestObject, hitPoint);

                // Plane normals in the scene file are not guaranteed to face
                // the camera. If the normal points in the same direction as
                // the viewing ray, flip it so lighting uses the visible side.
                if (normal.Dot(ray.direction) > 0.0f)
                {
                    normal = normal * -1.0f;
                }

                Vec3 materialColor = closestObject->material.color;

                // Ambient is the base color that affects every visible point.
                Vec3 color = scene.ambient * materialColor;
                Vec3 specularColor(0.7f, 0.7f, 0.7f);
                float diffuseCoefficient = 1.0f;

                if (closestObject->type == ObjectType::Plane)
                {
                    diffuseCoefficient = GetPlaneCheckerDiffuseCoefficient(*closestObject, hitPoint);
                }

                // Add diffuse contribution from each light.
                // Diffuse = lightIntensity * materialColor * max(0, N dot L)
                // Specular = lightIntensity * Ks * pow(max(0, V dot R), shininess)
                for (const Light& light : scene.lights)
                {
                    if (!IsPointInsideSpotlight(light, hitPoint))
                    {
                        continue;
                    }

                    // Shadow term Si from the assignment:
                    // if another object blocks this light, skip this light's
                    // diffuse and specular terms. Ambient is not shadowed.
                    if (IsLightBlocked(scene, light, hitPoint, closestObject))
                    {
                        continue;
                    }

                    Vec3 directionToLight = GetDirectionToLight(light, hitPoint);
                    float diffuseStrength = std::max(0.0f, normal.Dot(directionToLight));
                    Vec3 diffuse = light.intensity * materialColor * diffuseStrength * diffuseCoefficient;

                    // V points from the surface point back toward the camera.
                    Vec3 viewDirection = (scene.camera.eye - hitPoint).Normalize();

                    // The light ray travels from the light toward the surface,
                    // which is the opposite of directionToLight.
                    // Reflecting that incoming direction around the normal gives R.
                    Vec3 incomingLightDirection = directionToLight * -1.0f;
                    Vec3 reflectionDirection = Reflect(incomingLightDirection, normal).Normalize();

                    float specularStrength = 0.0f;
                    if (diffuseStrength > 0.0f)
                    {
                        specularStrength = std::pow(
                            std::max(0.0f, viewDirection.Dot(reflectionDirection)),
                            closestObject->material.shininess);
                    }

                    Vec3 specular = light.intensity * specularColor * specularStrength;
                    color = color + diffuse + specular;
                }

                r = ToByte(color.x);
                g = ToByte(color.y);
                b = ToByte(color.z);
            }

            // Store this pixel in row-major order: row y, column x.
            int pixelIndex = (y * width + x) * 3;
            pixels[pixelIndex] = static_cast<unsigned char>(r);
            pixels[pixelIndex + 1] = static_cast<unsigned char>(g);
            pixels[pixelIndex + 2] = static_cast<unsigned char>(b);
        }
    }

    // Write final image directly as PNG.
    stbi_write_png("output.png", width, height, 3, pixels.data(), width * 3);
}
