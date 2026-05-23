# RayTracerAssignment2

A simple CPU ray tracer for the Graphics Assignment 2 scene format.

The program reads a scene text file, shoots camera rays through the assignment
screen, finds the closest sphere/plane intersection, applies Phong lighting and
hard shadows, and writes the final image to `output.png`.

## Implemented Features

### Geometry

* Spheres
* Infinite planes
* Plane checkerboard pattern
* Black background
* Closest-hit ray casting

### Lighting

* Global ambient light
* Directional lights
* Spotlights
* Spotlight cutoff using cosine cutoff value
* Diffuse material color
* Specular highlights with `KS = (0.7, 0.7, 0.7)`
* Hard shadows

### Scene Input

The renderer supports the assignment scene tags:

```text
e x y z w              camera eye position, w ignored
a r g b w              global ambient light, w ignored
o x y z r              sphere if r > 0
o a b c d              plane if d <= 0, ax + by + cz + d = 0
c r g b shininess      material color and Phong shininess
d x y z 0.0            directional light direction
d x y z 1.0            spotlight direction
p x y z cutoffCos      spotlight position and cutoff cosine
i r g b w              light intensity, w ignored
```

Important ordering rules from the assignment:

* `c` lines match `o` lines by order.
* `i` lines match `d` lines by order.
* `p` lines match only spotlight `d` lines by order.

## Project Structure

```text
RayTracerAssignment2/
  README.md
  external/stb/stb_image_write.h
  scene1/
    scene1.txt ... scene5.txt
  src/
    main.cpp
    Vec3.h
    Ray.h
    Camera.h / Camera.cpp
    Material.h
    Object.h
    Sphere.h / Sphere.cpp
    Plane.h / Plane.cpp
    Light.h
    Scene.h / Scene.cpp
    Renderer.h / Renderer.cpp
```

## Build And Run

From WSL/Linux:

```bash
g++ src/*.cpp -o src/raytracer
./src/raytracer scene1/scene1.txt
```

From Windows PowerShell:

```powershell
g++ src\*.cpp -o src\raytracer.exe
.\src\raytracer.exe scene1\scene1.txt
```

The scene path is optional. If no scene path is passed, the program tries:

```text
scenes/example_scene.txt
```

Each run writes:

```text
output.png
```

## Rendering Pipeline

For each pixel:

1. Convert the pixel center to assignment screen coordinates on `z = 0`.
2. Shoot a ray from the camera eye through that screen point.
3. Test the ray against all scene objects.
4. Choose the nearest positive intersection.
5. Compute surface normal and material color.
6. Start with ambient lighting.
7. For each light:
   * check spotlight cutoff when relevant
   * shoot a shadow ray
   * add diffuse and specular terms if the light is visible
8. Clamp color channels to `[0, 1]`.
9. Save the RGB buffer as `output.png` using `stb_image_write`.

## Notes

* The assignment screen is fixed on the `z = 0` plane.
* Top-right screen corner is `(1, 1, 0)`.
* Bottom-left screen corner is `(-1, -1, 0)`.
* Plane normals from the input may be un-normalized.
* A small epsilon is used for shadow rays to avoid self-shadow artifacts.
* Plane checkerboard dark squares reduce the diffuse coefficient by `0.5`.
* Generated files such as `output.png`, `output.ppm`, and compiled binaries do
  not need to be submitted as source code.
