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

static Vec3 PlaneCheckerColor(const Object& object, const Vec3& hitPoint)
{
    // Checkerboard uses world-space x and z coordinates.
    // floor() turns continuous coordinates into square indices.
    int squareX = static_cast<int>(std::floor(hitPoint.x));
    int squareZ = static_cast<int>(std::floor(hitPoint.z));
    bool darkSquare = ((squareX + squareZ) & 1) != 0;

    // Assignment rule: dark checker squares reduce the diffuse coefficient.
    // Before lighting exists, we show that idea by darkening the flat color.
    float checkerCoefficient = darkSquare ? 0.5f : 1.0f;
    return object.material.color * checkerCoefficient;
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
                // For this checkpoint, color is just the material color.
                // Later this is where ambient/diffuse/specular lighting will go.
                Vec3 color = closestObject->material.color;

                if (closestObject->type == ObjectType::Plane)
                {
                    // We need the actual world-space hit point for checkerboard.
                    Vec3 hitPoint = ray.origin + ray.direction * nearestT;
                    color = PlaneCheckerColor(*closestObject, hitPoint);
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
