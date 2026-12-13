# Singularity

A simple 3D model viewer written in C++ with SDL2 and OpenGL.

## Building

You need CMake 3.20 or newer and a C++17 compiler. SDL2 and GLEW are used from
the system when installed, and otherwise downloaded and built automatically.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Optional system packages, for faster builds:

- **Ubuntu/Debian:** `sudo apt install libsdl2-dev libglew-dev libgl-dev`
- **macOS:** `brew install sdl2 glew`
- **Windows:** nothing needed; Visual Studio users can open the folder directly or run `cmake -S . -B build -G "Visual Studio 17 2022"`.

Pass `-DSINGULARITY_USE_SYSTEM_DEPS=OFF` to always build the dependencies from source.

The build copies `res/` next to the executable. Run it from that folder:

```sh
cd build && ./Singularity   # on Windows: build\Release\Singularity.exe
```
