#pragma once

#include <vector>
#include <string>
#include "Light.h"
#include "Vec3.h"
#include "Object.h"
#include "Camera.h"

class Scene
{
public:
    Scene() = default;
    ~Scene() = default;

    // Load scene data from a text file. Returns true if the file was opened.
    bool LoadFromFile(const std::string& filename);

    // Ordered scene objects. This order matters because the assignment says:
    // "c order corresponds to o order".
    std::vector<Object> objects;

    // Ordered scene lights. This order matters because:
    // "i" order corresponds to "d" order, and "p" order corresponds
    // to only the spotlight "d" lines.
    std::vector<Light> lights;

    // Camera position comes from the scene file "e" line.
    Camera camera;

    // Global ambient light comes from the scene file "a" line.
    // This is used as the ambient part of the Phong model.
    Vec3 ambient{0,0,0};
};
