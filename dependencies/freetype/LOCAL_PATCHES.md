Local patches of FreeType in GUCEF
==================================

The vendored FreeType (2.3.7 according to `FREETYPE_MAJOR`, `FREETYPE_MINOR` and `FREETYPE_PATCH` in
`include/freetype/freetype.h`; `dependencies/README.txt` names 2.6.3) differs from upstream in this place, marked with a
`DV edit` comment:

1. **Windows FNT header API built in** (`src/base/ftbase.c`, after the `#include "ftutil.c"` line): `ftbase.c` includes
   `ftwinfnt.c` as well, so `FT_Get_WinFNT_Header()` is part of the library. MyGUI uses that function, and no other
   source file of the build compiled `ftwinfnt.c`, so modules linking MyGUI with this FreeType failed to link.
   Marker: `/* DV edit: the Windows FNT header API (FT_Get_WinFNT_Header), which MyGUI uses, is part of this library */`.

Users: the MyGUI modules (`dependencies/MyGui`) and the RmlUi font engine, which carries its own compatibility edit for
this FreeType version (see `dependencies/RmlUi/LOCAL_PATCHES.md`).
