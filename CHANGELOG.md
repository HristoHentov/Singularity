# Changelog

## 1.0.1

### Fixed
- macOS release build: the bundled GLEW no longer links the AGL framework, which current macOS SDKs no longer ship.

## 1.0.0

First complete release.

### Added
- Cross-platform CMake build for Windows, Linux and macOS; SDL2 and GLEW are used from the system or built automatically.
- Orbit camera: left drag to orbit, right/middle or Shift + left drag to pan, wheel to zoom, F to frame the model, R to reset.
- Wireframe, flat, smooth and textured shading modes, and a wireframe overlay.
- Blinn-Phong directional lighting with adjustable direction, colour, intensity and ambient, and material settings.
- Dear ImGui control panel for all display, light, material and camera settings.
- Loading models and textures from the command line, from the panel, or by dropping files onto the window.
- Model formats: OBJ, STL, PLY and glTF 2.0 (including embedded base colour textures).
- Sample cube, sphere and torus models.
- Unit tests for the math library, camera and model loaders.
- CI builds on all three platforms, and release packages for tagged versions.

### Fixed
- Matrix math: look-at rotation, arbitrary-axis rotation, perspective projection and matrix-vector multiplication.
- Normals are transformed with a proper normal matrix.
- Progressive JPEG textures load, and texture orientation matches OBJ UVs.
- OBJ vertices are de-duplicated correctly.
