# Singularity

A simple 3D model viewer written in C++ with SDL2 and OpenGL 3.3.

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

The build copies `res/` next to the executable, so it can be started from any folder.

## Usage

```sh
./build/Singularity [model] [texture]
```

Supported model formats: Wavefront OBJ, STL (ASCII and binary), PLY (ASCII and
binary), and glTF 2.0 (`.gltf` and `.glb`, including embedded base colour textures).

With no arguments it shows the bundled cube with a UV-grid texture. Sample
models live in `Singularity/res/models/` (`cube.obj`, `sphere.obj`, `torus.obj`).
If the texture can't be loaded the model is drawn plain white.

The control panel switches shading modes, adjusts the light, material and
background, frames or resets the camera, and opens other models and textures.
You can also drop a model or an image file onto the window.

| Control | Action |
| --- | --- |
| Left drag | Orbit around the model |
| Right or middle drag, Shift + left drag | Pan |
| Mouse wheel | Zoom |
| F | Frame the model |
| R | Reset the view |
| 1 / 2 / 3 / 4 | Wireframe / flat / smooth / textured shading |
| W | Toggle wireframe overlay |
| H | Show or hide the control panel |
| Arrow keys | Move the light |
| [ / ] | Light intensity down / up |
| Esc | Quit |

On Windows the executable is in `build\Release\`.

## Tests

```sh
ctest --test-dir build -C Release
```
