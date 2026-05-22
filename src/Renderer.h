#pragma once
#include "Sphere.h"

class Renderer
{
private:
    int width;
    int height;

public:
    Renderer(int w, int h);

    void Render();
};