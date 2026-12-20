# AssetWorkbench

Executable of the asset workbench: content browser and model, texture, material and scene views over the VFS, with headless contact sheet capture. The logic is in AssetWorkbenchLib.

## Running without a screen

| Way | For |
|---|---|
| `--capture`, `--photobooth` | pictures of assets; no window is shown |
| `--offscreen` | the whole workbench on the offscreen surface of the render system, no X server needed |
| an X server without a screen (`Xvfb`) | input of the platform window |

With Vulkan on an NVIDIA GPU a frame on `Xvfb` takes several times as long as with OpenGL or with `--offscreen`: the X server has no
DRI3, so the driver copies every presented picture from the GPU and sends it through the connection of the X server
(`vkQueuePresentKHR` to `PutImage`). The time grows with the size of the window.

## Dependencies and users

- Built as: executable for mswin, linux.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefAUDIO, gucefINPUT, gucefGUI, gucefCOMCORE, gucefAUTHGUI, gucefASSETSTORE, AssetConverterLib, AssetStoreConverterHook, pluginglueOGRECOMMON, Ogre.CommonInclude, AssetWorkbenchLib.
- Used by: a program run on its own.
