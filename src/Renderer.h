#pragma once
#include "Scene.h"

class Renderer
{
private:
    // Output image size in pixels.
    int width;
    int height;

public:
    Renderer(int w, int h);

    // Render the loaded scene into output.png.
    void Render(const Scene& scene);
};
