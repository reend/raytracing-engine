# Raytracing Engine

A lightweight CPU-based rendering engine written from scratch in modern C++20. The project implements two independent rendering techniques: **Raycasting** and **Raytracing**, sharing a common application framework, mathematical utilities, and framebuffer.

The main goal of this project is to explore computer graphics fundamentals, understand the mathematics behind rendering algorithms, and implement them without relying on existing graphics engines or external mathematics libraries.

SDL3 is used for window management, input handling, and displaying the rendered framebuffer. All scene rendering calculations are performed on the CPU.

## Features

### Raycasting

- Grid-based world representation
- DDA (Digital Differential Analyzer) ray traversal
- First-person movement and rotation
- Wall collision detection
- Perspective projection
- Fish-eye distortion correction
- Distance-based shading
- Colored walls
- Real-time 2D minimap with ray visualization

### Raytracing

- Perspective camera
- Ray-sphere and ray-plane intersections
- Multiple objects within a 3D scene
- Surface normal calculation
- Ambient and diffuse lighting
- Phong specular highlights
- Hard shadows using shadow rays
- Recursive mirror reflections
- Configurable reflection depth

## Architecture

The project follows a modular architecture that separates rendering algorithms, platform-specific functionality, mathematical operations, and application logic.

```text
raytracing-engine/
├── CMakeLists.txt
├── Makefile
└── src/
    ├── main.cpp
    ├── app/
    │   ├── Application.hpp
    │   └── Application.cpp
    ├── core/
    │   ├── Color.hpp
    │   ├── Framebuffer.hpp
    │   ├── Framebuffer.cpp
    │   ├── Vec2.hpp
    │   └── Vec3.hpp
    ├── platform/
    │   ├── Window.hpp
    │   ├── Window.cpp
    │   ├── Input.hpp
    │   ├── Input.cpp
    │   ├── Timer.hpp
    │   └── Timer.cpp
    ├── raycasting/
    │   ├── Raycasting.hpp
    │   ├── Raycasting.cpp
    │   ├── Map.hpp
    │   ├── Map.cpp
    │   ├── Player.hpp
    │   ├── Player.cpp
    │   ├── Ray.hpp
    │   └── Ray.cpp
    └── raytracing/
        ├── Raytracing.hpp
        ├── Raytracing.cpp
        ├── Camera.hpp
        ├── Camera.cpp
        ├── Ray.hpp
        ├── Sphere.hpp
        ├── Sphere.cpp
        ├── Plane.hpp
        ├── Plane.cpp
        └── Light.hpp
```

### Application Layer

Manages the main application loop, coordinates input processing, frame timing, rendering, and switching between the two rendering modes.

### Core Layer

Provides shared, platform-independent functionality:

- CPU-side framebuffer
- Pixel, line, and rectangle drawing
- RGBA color packing, shading, and blending
- Custom 2D and 3D vector mathematics
- Vector normalization, dot products, and reflection calculations

### Platform Layer

Encapsulates SDL3-specific functionality:

- Window and renderer management
- Texture creation and framebuffer presentation
- Keyboard input and event processing
- Delta time calculation

### Raycasting Module

An independent rendering module responsible for grid traversal, player movement, collision detection, wall projection, shading, and minimap rendering.

### Raytracing Module

An independent rendering module responsible for camera ray generation, geometric intersections, surface lighting, shadow detection, and recursive reflections.

Both rendering modules write directly into the same CPU-side framebuffer without depending on each other.

## Rendering Pipeline

```text
                Application
                     │
            Input and Frame Timing
                     │
            Rendering Mode Selection
                     │
          ┌──────────┴──────────┐
          │                     │
      Raycasting            Raytracing
          │                     │
          └──────────┬──────────┘
                     │
              CPU Framebuffer
                     │
                SDL3 Texture
                     │
               Window Display
```

The scene is rendered entirely on the CPU. SDL3 transfers the resulting pixel buffer to a texture and presents it on the screen.

## Technologies

- C++20
- SDL3
- CMake
- Ninja
- GNU Make
- Linux

No external graphics engine, mathematics library, or direct OpenGL/Vulkan programming is required.

## Building and Running

### Dependencies

On Fedora:

```bash
sudo dnf install gcc-c++ cmake ninja-build SDL3-devel make
```

### Build and Run

```bash
make run
```

### Build Only

```bash
make build
```

### Clean

```bash
make clean
```

## Controls

| Key | Action |
|---|---|
| W | Move forward |
| S | Move backward |
| A | Rotate left |
| D | Rotate right |
| Tab | Switch between Raycasting and Raytracing |

Movement and rotation are available in Raycasting mode.

## Project Philosophy

This is an educational computer graphics project focused on understanding rather than abstraction.

Rendering algorithms, geometric intersections, vector mathematics, lighting calculations, and framebuffer operations are implemented manually to demonstrate how images can be generated from mathematical descriptions of a scene.

The project prioritizes simplicity, readability, modularity, and a clear separation of responsibilities over advanced rendering techniques and performance optimizations.