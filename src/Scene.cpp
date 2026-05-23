#include "Scene.h"

#include <fstream>
#include <sstream>
#include <iostream>

bool Scene::LoadFromFile(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in)
    {
        return false;
    }

    std::string line;

    // The file can list all objects first and all colors afterward.
    // This index tells us which object should receive the next "c" material.
    size_t nextMaterialIndex = 0;

    while (std::getline(in, line))
    {
        std::istringstream iss(line);
        std::string tag;
        if (!(iss >> tag))
            continue;

        if (tag == "e")
        {
            // e x y z w
            // w is ignored by the assignment, so only x/y/z become the eye.
            float x, y, z, w;
            iss >> x >> y >> z >> w;
            camera.eye = Vec3(x, y, z);
        }
        else if (tag == "a")
        {
            // a r g b w
            // w is always 1 and can be ignored.
            float r, g, b, w;
            iss >> r >> g >> b >> w;
            ambient = Vec3(r, g, b);
        }
        else if (tag == "o")
        {
            // o a b c d
            // If d > 0 this is a sphere: center=(a,b,c), radius=d.
            // Otherwise this is a plane: ax + by + cz + d = 0.
            float a, b, c, d;
            iss >> a >> b >> c >> d;

            if (d > 0.0f)
            {
                Object object;
                object.type = ObjectType::Sphere;
                object.sphere.center = Vec3(a, b, c);
                object.sphere.radius = d;
                objects.push_back(object);
            }
            else
            {
                Object object;
                object.type = ObjectType::Plane;
                object.plane = Plane(Vec3(a, b, c), d);
                objects.push_back(object);
            }
        }
        else if (tag == "c")
        {
            // c r g b shininess
            // Attach this material to the next object in the original o-order.
            float r, g, b, shininess;
            iss >> r >> g >> b >> shininess;

            if (nextMaterialIndex < objects.size())
            {
                objects[nextMaterialIndex].material.color = Vec3(r, g, b);
                objects[nextMaterialIndex].material.shininess = shininess;
                ++nextMaterialIndex;
            }
        }
        else
        {
            // ignore other tags for now
        }
    }

    return true;
}
