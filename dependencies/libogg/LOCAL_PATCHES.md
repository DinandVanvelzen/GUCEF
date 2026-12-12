Local patches of libogg in GUCEF
===============================

The vendored libogg (1.3.6, only the library sources and public headers) differs from upstream in this place, marked
with a `DV edit` comment:

1. **Hand written `config_types.h`** (`include/ogg/config_types.h`, added file): upstream generates this header from
   `config_types.h.in` with configure or CMake. GUCEF builds libogg with the ProjectGenerator build files and runs
   neither, so the header is written by hand with the values of a platform with C99 `<stdint.h>` (Linux, Android,
   Emscripten). `os_types.h` defines the types itself for Windows and Apple platforms and does not include this file
   there. Marker: `* DV edit: GUCEF builds libogg with the project files made by ProjectGenerator, without running`

Users: libvorbis and `plugins/AUDIO/audiocodecpluginOGG`.
