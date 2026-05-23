#include "Renderer.h"
#include "Scene.h"
#include <iostream>

int main(int argc, char** argv)
{
    // Default scene if the user does not pass a scene path.
    std::string sceneFile = "scenes/example_scene.txt";

    // Example:
    // ./src/raytracer scene1/scene1.txt
    if (argc > 1)
        sceneFile = argv[1];

    // Load all camera/object/material data from the text file.
    Scene scene;
    if (!scene.LoadFromFile(sceneFile))
    {
        std::cerr << "Failed to load scene file: " << sceneFile << "\n";
        return 1;
    }

    // Render an 800x800 image to output.png.
    Renderer renderer(800, 800);
    renderer.Render(scene);

    return 0;
}
