# Solar / Atlas — Solar System Simulator

A compatibility-profile OpenGL solar-system explorer written in C++17. It presents the Sun, all eight planets, selected natural satellites, orbital paths, a modest asteroid belt, and an interactive information/control panel.

## Features

- Animated Sun-centered system with axial spin, orbital motion, eight planets, and eight modeled satellites.
- Generated indexed sphere, Saturn ring, and faceted asteroid meshes.
- Earth, Mars, Moon, and Saturn image maps (JPEG and PNG) with graceful base-color fallback if an image cannot be opened.
- Point-source sunlight plus a directional fill light; flat and smooth fixed-function shading.
- Orbit camera, wheel/keyboard zoom, Shift-drag panning, perspective/orthographic projection.
- Planet selection and descriptive HUD, pause/reset, and 0x–4x simulation speed control.
- Translucent Saturn rings and a subtle additive solar glow.

## Technologies and prerequisites

- C++17 compiler (Visual Studio 2022 recommended).
- CMake 3.20 or newer.
- OpenGL and GLU development libraries.
- FreeGLUT, GLEW, and GLM development packages.
- `stb_image.h` (single-header image decoder, included under `include/`).

On Windows, install dependencies with vcpkg:

```powershell
vcpkg install freeglut glew glm --triplet x64-windows-static
```

Texture images are included in `textures/`. The project requests OpenGL 2.1; contexts predating OpenGL's profile system expose the compatibility API used by this assignment.

## Configure, build, and run in VS Code

1. Install the **CMake Tools** and **C/C++** extensions.
2. Open the `SolarSystemSimulator` folder in VS Code.
3. Configure with the vcpkg toolchain (adjust the path to your vcpkg installation):

   ```powershell
   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
   cmake --build build --config Release
   ```

4. Run `build\Release\SolarSystemSimulator.exe` (or `build\SolarSystemSimulator.exe` for a single-configuration generator).

If dependencies are installed through another package manager, ensure their CMake package configs and import libraries are discoverable by CMake.

## Controls

| Input | Action |
|---|---|
| Click a planet row or press `1`–`8` | Select Mercury through Neptune |
| Left-drag in the 3D view | Orbit camera |
| Shift + left-drag | Pan camera |
| Mouse wheel or Up/Down | Zoom |
| Left/Right arrows | Orbit camera horizontally |
| Space | Pause/resume |
| `R` | Reset time, camera, speed, and selection |
| `+` / `-`, `F` / `S` | Adjust simulation rate |
| `P` | Switch perspective/orthographic |
| `G` | Switch smooth/flat shading |
| Escape | Exit |

The on-screen speed slider and buttons perform the same primary actions.

## Requirements map (R1–R9)

| Requirement | Implementation |
|---|---|
| **R1 — 3D polygon meshes** | `Mesh::makeSphere`, `makeRing`, and `makeAsteroid` generate indexed vertex/index data in `src/Mesh.cpp`. Planets, moons, and Sun reuse the sphere; Saturn and the belt use their own meshes. |
| **R2 — 2D graphics algorithms** | `src/Algorithms2D.cpp` implements integer Bresenham line rasterization, midpoint-circle rasterization, and polygon scan-line filling. The HUD uses those functions and GL points, not OpenGL line/circle primitives. |
| **R3 — transforms and animation** | `SolarSystem::update` updates orbital, axial, and satellite angles. `drawPlanet` uses nested matrix stacks for hierarchical planet/moon transforms; the scene has multiple independent animation rates and a speed scale. |
| **R4 — camera and projection** | `Camera` constructs GLM view and perspective/orthographic projection matrices. Mouse and keyboard control the synthetic orbit camera; `SolarSystem::render` sets the 3D viewport. |
| **R5 — lighting and shading** | `Lighting` configures a positional Sun light and directional fill light, material diffuse/specular response, normal normalization, and `GL_SMOOTH`/`GL_FLAT` switching. Mesh vertices carry normals. |
| **R6 — textures** | `Texture` uses `stb_image` to load `earth.jpg`, `mars.jpg`, `moon.png`, and `saturn.png`, then uploads UV-mapped textures. JPEG is compact for opaque, photographic-like maps; PNG provides lossless support for small maps and alpha-capable images. |
| **R7 — interaction** | `Interface` and `main.cpp` provide keyboard/mouse events, panel controls/help, pause/resume, reset, exit, speed changes, selection, zoom, and camera controls. |
| **R8 — structure and depth** | Source and headers are separated by role; the renderer enables depth buffering. Indexed vertex arrays with `glDrawElements` are used. Immediate mode submits vertices state-by-state at draw time; retained/array-based rendering stores mesh data and submits it for reuse, as this project does for its meshes. |
| **R9 — state and blending** | Rendering scopes relevant fixed-function state using `glPushAttrib`/`glPopAttrib`. Alpha blending renders Saturn's rings and orbit paths; additive blending creates the solar halo. |

## Graphics implementation notes

- **Raster algorithms:** Bresenham chooses the next pixel by an integer error accumulator; the midpoint circle algorithm plots eight symmetric points per step; the scan-line fill computes and sorts polygon edge intersections before filling spans. Their HUD output consists of `GL_POINTS` only.
- **Transforms:** Planet meshes are scaled, rotated, and translated through the fixed-function matrix stack. A planet's local coordinate frame is inherited by its moons. Time increments are bounded per frame to avoid large jumps after pauses or window stalls.
- **Lighting and normals:** Vertex normals are generated for the sphere and face normals for the faceted asteroid. The fixed-function pipeline uses normalized normals, material response, a point light at the origin, and a low-intensity directional fill.
- **Texture coordinates and formats:** Sphere UVs span longitude and latitude. stb_image decodes JPEG and PNG assets; missing assets are reported on stderr and the corresponding untextured planet color remains available.
- **Rendering style:** Mesh geometry is retained in indexed arrays; small HUD primitives use the legacy immediate-mode point submission for clarity and algorithm demonstration.

## Technical report outline

1. **Abstract and objectives** — assignment scope, goals, and summary of the finished simulator.
2. **Requirements and design** — architecture, data structures, coordinate systems, and module responsibilities.
3. **Mesh generation (R1)** — sphere parameterization, UV coordinates, ring mesh, asteroid mesh, index layout.
4. **2D raster algorithms (R2)** — Bresenham derivation, midpoint-circle decision variable, scan-line edge intersections, HUD examples.
5. **Transformations and animation (R3)** — model/view/projection pipeline, homogeneous transforms, hierarchy, timing and speed control.
6. **Camera and projection (R4)** — orbit-camera controls, perspective versus orthographic view volume, viewport mapping.
7. **Lighting and shading (R5)** — point and directional lights, normals, materials, flat/smooth comparison.
8. **Texture mapping (R6)** — image decoding, UV mapping, JPEG/PNG format tradeoffs, missing-file fallback.
9. **Interaction and interface (R7)** — controls, selection, information panel, and usability.
10. **Application and state management (R8–R9)** — depth buffer, retained mesh arrays versus immediate mode, OpenGL state scopes, transparency.
11. **Testing and results** — build environment, test cases, screenshots, observed behavior, limitations.
12. **Conclusion and future work** — summary and possible improvements (higher-resolution ephemerides, physically scaled distances, shader pipeline).
13. **References and appendices** — library references, build instructions, control summary, and source listing.

## Notes

The visual sizes and orbital periods are art-directed for legibility rather than true scale. The project deliberately requests an OpenGL 2.1 compatibility context because its course demonstrations use legacy fixed-function operations and matrix stacks.
