# guidriverOgreNext

GUCEF window backend `OgreNext`: OgreNext windows on the platform window drivers. It registers beside the backend `Ogre` of `guidriverOgre`, and the application chooses the backend per window.

## Platform backends and render systems

| Platform window backend | Render systems | Parameters of the OgreNext window |
|---|---|---|
| `XWinGL` (Linux) | GL3Plus, Vulkan | GL3Plus: `parentWindowHandle`; Vulkan: `SDL2x11` (display and X11 window of the platform window) |
| `Win32` | D3D11, GL3Plus, Vulkan | `externalWindowHandle` |
| `AndroidGLES` | Vulkan | `ANativeWindow` |
| `Offscreen` | GL3Plus (headless EGL), Vulkan (null window) | none |
| `Wayland`, `Emscripten`, macOS windows | none | refused with a logged reason; under a Wayland session use `XWinGL` on XWayland |

## Colours

The GUI blends in the values of the display, as in the other backends. A texture of an sRGB format is decoded by the GPU when it is read, so its
colours are encoded again for a window without an sRGB format: a picture shows the values that are stored in it.

## Operating system packages

Package names are those of Debian and Ubuntu (apt).

| Needed for | Packages |
|---|---|
| Building (Linux) | `libx11-dev`, `libxcb1-dev`, `libx11-xcb-dev`, `libegl-dev`, `libgl-dev` |
| Running (Linux) | `libx11-6`, `libxcb1`, `libegl1`, `libgl1`, an X server |
| Headless tests (optional) | `xvfb`, `libegl-mesa0`, `libgl1-mesa-dri`, `mesa-vulkan-drivers` |
