# guidriverEmscripten

Window backend "Emscripten": the canvas of a web page with a WebGL 2 context.

## Main classes

`CEmscriptenWindowManagerImp`, `CEmscriptenWindowContext`.

## Dependencies and users

- Built as: static library for emscripten.
- Depends on: gucefMT, gucefCORE, gucefGUI.
- Loaded at run time through the plugin system by the application that wants it.
