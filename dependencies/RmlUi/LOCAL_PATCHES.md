Local patches of RmlUi in GUCEF
==============================

The vendored RmlUi (6.2) differs from upstream in these places. Items 1, 3 and 4 are marked with a `DV edit` comment;
the renames of item 2 have no marker at the include lines.

1. **Windows headers** (`Include/RmlUi/Core/Header.h`, after `#include "Platform.h"`): on `RMLUI_PLATFORM_WIN32`
   the header defines `WIN32_LEAN_AND_MEAN` and `NOMINMAX` and includes `<math.h>` and `<cmath>`, to fix compilation
   errors on Windows. The marker does not name the errors, and the commit that added it does not either.
   Marker: `/* DV edit: Fix compilation errors on Windows */`
2. **`Math.h` and `Traits.h` renamed** (`Include/RmlUi/Core/Math.h` is `RmlUiMath.h`, `Include/RmlUi/Core/Traits.h` is
   `RmlUiTraits.h`, `Source/Core/Math.cpp` is `RmlUiMath.cpp`): every include of these headers in RmlUi (`Core.h`,
   `Matrix4.h`, `Vector2.h`, `Vector3.h`, `Vector4.h` and about 35 other headers and sources) and the source list of
   `Source/Core/CMakeLists.txt` use the new names. The commit that made the renames does not state the reason, and
   `dependencies/README.txt` only says that `Matrix4.h`, `Vector2.h` and `Vector4.h` include the renamed `RmlUiMath.h`.
   On an upgrade make the same renames and update the includes.
3. **Order of the includes of the math header** (`Include/RmlUi/Core/RmlUiMath.h`): `Types.h` is included after the
   declarations of the header instead of before them. `Types.h` includes the vector and matrix headers, whose templates
   use what the math header declares; a compiler that checks templates when they are defined (GCC 15), instead of when
   they are used, needs that to be declared first.
   Marker: `// DV edit: the types header includes the vector and matrix headers, which use what is declared below. A compiler that checks`
4. **Older FreeType** (`Source/Core/FontEngineDefault/FreeTypeInterface.cpp`, after the FreeType includes): the FreeType
   of this code base (2.3.7, see `dependencies/freetype/LOCAL_PATCHES.md`) predates color fonts and the upper case table
   names. For FreeType before 2.5 the file defines `FT_LOAD_COLOR` as 0, `FT_PIXEL_MODE_BGRA` as 7 and `FT_SFNT_OS2` as
   `ft_sfnt_os2` when they are missing.
   Marker: `// DV edit: the FreeType that is part of this code base is version 2.3.7 which predates color fonts and the upper case table names`

Users: `plugins/GUI/guidriverRmlUI`, `guidriverRmlUIOpenGL` and `guidriverRmlUIOgre`; `tests/guidriverRmlUIOgre_TestApp`.
