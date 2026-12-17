## Realtime raytracing

**[▶ Live Demo — Try in Browser](https://engilas.github.io/raytracing-opengl/)**

Implemented with OpenGL fragment shaders.

Scene setup in main.cpp source file.

### Features

Contains following geometric primititives:
- Sphere
- Box
- Ring
- Plane
- Torus
- Quadric surfaces:
  - Ellipsoid
  - Cone
  - Cylinder
  - Elliptic paraboloid
  - Hyperbolic paraboloid
  - Elliptic hyperboloid
  
Also:  
- SMAA antialiasing
- Texturing for sphere, box, ring
- Cubemaps
- Rotations with quaternions


### Controls:

Rotate camera with mouse

- F1 - settings menu
- Esc - close menu / exit

Movement:

- WASD
- Space - up
- Ctrl - down
- Shift (hold) - boost
- Alt (hold) - slowdown

### Requirements

* CMake (>= 3.10)
* GPU with OpenGL (>= 3.3) support
* GLM (included)
* GLFW, should be automatically found by CMake (win64 binaries included)

### Build
```sh
cmake -S . -B bin
cmake --build bin
```

With CMake 3.10 to 3.12, create the `bin` directory and run `cmake ..` and `cmake --build .` from inside it.

The executable finds assets using the absolute path to the source folder compiled into it.

#### GLFW for linux:
```sh
sudo apt install libglfw3-dev
```
#### GLFW for windows:
The bundled 64-bit GLFW works with MinGW-w64 (GCC) and Visual Studio 2019.

For MinGW-w64, add `-G "MinGW Makefiles"` when configuring.

```sh
cmake -S . -B bin -G "MinGW Makefiles"
cmake --build bin
```

### Screenshots

![](media/v2.png)
![](media/animation.gif)
