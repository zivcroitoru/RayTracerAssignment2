# RayTracerAssignment2

A simple CPU-based ray tracer implementation for Assignment 2.

This project renders 3D scenes by shooting rays from a virtual camera through screen pixels and calculating intersections with scene objects such as spheres and planes.

The renderer supports:

* Spheres
* Planes
* Ambient lighting
* Diffuse lighting
* Specular lighting
* Directional lights
* Spotlights
* Hard shadows
* Phong shading model

---

# Features

## Geometry

* Sphere intersection
* Infinite plane intersection
* Checkerboard planes
* Multiple objects

## Lighting

* Global ambient light
* Directional lights
* Spotlights
* Phong illumination model

## Rendering

* Ray casting
* Hard shadows
* Closest-hit detection
* Black background
* Recursive-ready structure

---

# Project Structure

```text
RayTracerAssignment2/
├── README.md
├── scenes/
│   └── example_scene.txt
├── src/
│   ├── main.cpp
│   ├── Vec3.h
│   ├── Ray.h
│   ├── Sphere.h
│   ├── Sphere.cpp
│   ├── Renderer.h
│   └── Renderer.cpp
└── output/
```

---

# How It Works

For every pixel on the screen:

1. A ray is generated from the camera
2. The ray is tested against all scene objects
3. The closest intersection is selected
4. Lighting is calculated using the Phong model
5. The final color is written to the image

---

# Screen Space

The screen is located on:

```text
z = 0
```

Corners:

```text
Top Right     = ( 1,  1, 0)
Bottom Left   = (-1, -1, 0)
```

---

# Supported Scene Objects

## Sphere

Defined by:

```text
(x, y, z, radius)
```

## Plane

Defined by:

```text
(ax + by + cz + d = 0)
```

---

# Scene File Format

## Camera

```text
e x y z w
```

Example:

```text
e 0.0 0.0 4.0 1.0
```

---

## Ambient Light

```text
a r g b w
```

---

## Object

Sphere:

```text
o x y z radius
```

Plane:

```text
o a b c d
```

---

## Material

```text
c r g b shininess
```

---

## Directional Light

```text
d x y z 0.0
```

---

## Spotlight

Position:

```text
p x y z cutoffCos
```

Direction:

```text
d x y z 1.0
```

---

## Light Intensity

```text
i r g b 1.0
```

---

# Example Scene

```text
e 0.0 0.0 4.0 1.0
a 0.1 0.1 0.1 1.0

o 0.0 0.0 -2.0 0.5
c 1.0 0.0 0.0 10.0

d 1.0 -1.0 -1.0 0.0
i 1.0 1.0 1.0 1.0
```

---

# Build

## Visual Studio

Open the solution and run:

```text
Ctrl + F5
```

---

## g++

```bash
g++ src/*.cpp -o RayTracer
```

Run:

```bash
./RayTracer
```

---

# Output

The renderer generates an image inside:

```text
output/
```

---

# Rendering Pipeline

```text
Camera
   ↓
Generate Rays
   ↓
Find Closest Intersection
   ↓
Calculate Lighting
   ↓
Apply Shadows
   ↓
Write Pixel Color
```

---

# Current Development Order

* [x] Vector math
* [x] Ray generation
* [x] Sphere intersection
* [ ] Plane intersection
* [ ] Scene parser
* [ ] Ambient lighting
* [ ] Diffuse lighting
* [ ] Specular lighting
* [ ] Shadows
* [ ] Spotlights

---

# Notes

* Colors are clamped to range:

```text
0 → 1
```

* Normals and directions must always be normalized.
* Small epsilon offsets are used to prevent self-shadowing artifacts.

---

# Assignment Reference

This implementation follows the requirements described in the assignment document including:

* Geometric primitives
* Phong shading
* Hard shadows
* Directional and spot lights
* Scene definition parsing

