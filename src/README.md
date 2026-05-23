# Source Folder

The main project README is located at:

```text
../README.md
```

This folder contains the ray tracer implementation:

* `main.cpp` - program entry point and scene file selection
* `Scene.*` - scene text parsing
* `Renderer.*` - ray casting, Phong lighting, shadows, PNG output
* `Camera.*` - camera ray generation
* `Sphere.*` and `Plane.*` - geometry intersection code
* `Light.h` - directional light and spotlight data
* `Vec3.h` and `Ray.h` - math helpers
