# Computer Graphics Lab Archive (CSE 333 IIIT Delhi)

An archive of C++ and OpenGL/GLSL laboratory assignments completed during the Monsoon 2026 Computer Graphics course.

## Labs

### Lab 2 OpenGL & ImGui Pipeline Setup
Built an interactive C++ OpenGL rendering application with custom vertex/fragment shaders and a Dear ImGui interface.
![Lab 2 Output 1](lab2/Screenshot%202026-09-08%20131007.png)
![Lab 2 Output 2](lab2/Screenshot%202026-09-08%20131018.png)

### Lab 3 Interactive Shader Rendering
Extended the OpenGL and Dear ImGui rendering pipeline with updated shader logic and interactive scene controls.
![Lab 3 Output 1](lab3/Screenshot%202026-09-11%20132523.png)
![Lab 3 Output 2](lab3/Screenshot%202026-09-11%20132540.png)

### Lab 4 3D Matrix Transformations & GLM
Integrated GLM matrix math into the OpenGL/ImGui pipeline to handle 3D geometric transformations and camera/object manipulation (Orthographic and Perspective Views).
![Lab 4 Output 1](lab4/Screenshot%202026-09-18%20134742.png)
![Lab 4 Output 2](lab4/Screenshot%202026-09-18%20134839.png)

### Lab 5 Custom GLSL Shading & Lighting
Implemented expanded vertex and fragment shaders in GLSL alongside Dear ImGui controls to render surface lighting and material effects (Phong and Gourard Shading).
![Lab 5 Output 1](lab5/Screenshot%202026-10-09%20132654.png)
![Lab 5 Output 2](lab5/Screenshot%202026-10-09%20133103.png)

### Lab 6 Ray Tracing
Implemented a C++ ray tracer supporting ray-shape intersections (`ray.h`, `shape.h`) and rendered shaded 3D scenes displayed via OpenGL/ImGui.
![Lab 6 Output 1](lab6/Screenshot%202026-10-16%20133243.png)
![Lab 6 Output 2](lab6/Screenshot%202026-10-16%20133326.png)

### Lab 7 Advanced Scene & Shader Techniques
Developed a C++ OpenGL and Dear ImGui graphics application implementing interactive scene rendering and shader-based visual effects.
![Lab 7 Output 1](lab7/Screenshot%202026-10-23%20133914.png)
![Lab 7 Output 2](lab7/Screenshot%202026-10-23%20133939.png)

### Lab 9 Procedural Perlin Noise & Cloud Synthesis
Implemented 2D Perlin noise (`perlin.h`) across multiple frequency octaves to synthesize base noise patterns and procedural cloud textures exported as `.bmp` images.
![Lab 9 Base Noise](lab9/output/demo_base_noise.bmp)
![Lab 9 Clouds](lab9/output/exercise1_clouds.bmp)

---

## How to Build & Run

1. **Prerequisites:** Ensure you have a C++ compiler (`g++`/`clang++`), `cmake` (≥ 3.28), `make`, and OpenGL/GLFW development libraries installed (Linux/WSL recommended; remove pre-compiled `build/` folders before rebuilding).
2. **Configure & Compile:** Navigate into any lab directory and run an out-of-source CMake build:
   ```bash
   cd labX
   rm -rf build && mkdir build && cd build
   cmake ..
   make
