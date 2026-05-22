#include "Renderer.h"
#include <fstream>
#include <algorithm>

Renderer::Renderer(int w, int h)
{
    width = w;
    height = h;
}

void Renderer::Render()
{
    std::ofstream image("output.ppm");

    image << "P3\n";
    image << width << " " << height << "\n";
    image << "255\n";

    Vec3 eye(0, 0, 4);

    Sphere sphere;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            float px = -1.0f + (x + 0.5f) * (2.0f / width);
            float py = 1.0f - (y + 0.5f) * (2.0f / height);

            Vec3 pixel(px, py, 0);

            Ray ray;
            ray.origin = eye;
            ray.direction = (pixel - eye).Normalize();

            float t;

            if (sphere.Intersect(ray, t))
            {
                image << "255 0 0 ";
            }
            else
            {
                image << "0 0 0 ";
            }
        }

        image << "\n";
    }

    image.close();
}