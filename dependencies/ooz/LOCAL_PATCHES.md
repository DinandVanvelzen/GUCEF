Local patches of ooz in GUCEF
=============================

The vendored ooz (commit 05038060aa68f9187ae9923b2388ca8db40e58d1 of https://github.com/powzix/ooz, GPL-3.0-or-later,
built as the separate executable `ooz_extract`) differs from upstream in these places, each marked with a `DV edit`
comment. `README.txt` of this directory lists the same changes in its section "DV edit: changes to the upstream files",
with the sha256 of the upstream and vendored files in `dependencies/README.txt`. The decoding logic is unchanged apart
from item 3.

1. **Platforms other than Windows** (`src/stdafx.h`): the platform and the CPU are detected with the macros of the GUCEF
   platform header (`GUCEF_PLATFORM`, `GUCEF_CPU_ARCHITECTURE`); on a CPU other than x86 and x86-64 the build stops with
   an `#error`. The original content is the Windows branch. The added branch for other platforms includes the system
   headers, defines the same type names and `__forceinline`, takes the byte swaps from the GUCEF endian header, and
   defines the MSVC intrinsics `_BitScanReverse`, `_BitScanForward` and `_rotl` with the GCC and Clang builtins (the bit
   scans store 0 for an input of 0, which the MSVC intrinsics leave undefined).
   Markers: `// DV edit: the original content of this header is used on Windows (the part before #else); the part`,
   `#else /* DV edit: not Windows */`, `// DV edit: the byte swaps come from the GUCEF endian header (header only, its functions are inline)`,
   `// DV edit: the MSVC intrinsics used by the decoder that GUCEF does not offer, in terms of the GCC/Clang`
2. **Original command line tool left out** (`src/kraken.cpp`, the part after `Kraken_Decompress`): the command line
   parsing, the loader of the vendor library and `main` are inside `#ifndef OOZ_EXTRACT_NO_MAIN`, which the module
   defines; the wrapper `src/ooz_extract.cpp` provides `main`.
   Markers: `// DV edit: the original command line tool (and the loader of the vendor library it can also use) below is`
   and `#endif // DV edit: OOZ_EXTRACT_NO_MAIN`
3. **8 byte copies through memcpy** (`src/kraken.cpp`, `COPY_64` and the 8 byte loop of `Kraken_CopyWholeMatch`): the
   copies go through `memcpy` instead of a `uint64` pointer dereference. The pointers of a match are not 8 byte aligned
   and a match may overlap its own output at any distance of 8 bytes or more. The dereference claims 8 byte alignment,
   and the loop vectorizer of GCC (seen with GCC 14 and 15 at -O3, the release build) then copied 32 bytes per step
   where the distance was 25 to 31 bytes, which corrupted the output without an error. Upstream has the dereference.
   Markers: `// DV edit: the 8 byte copies go through memcpy instead of a uint64 dereference. Match sources and destinations are not`
   and `COPY_64(dst + i, src + i); // DV edit: was a uint64 dereference, see COPY_64`
4. **Compiler flags** (`ModuleInfo.xml`, a GUCEF file): `-fno-strict-aliasing` and `-msse2` for GCC and Clang, and
   `-fno-aggressive-loop-optimizations` for GCC only, Clang refuses that option (see `README.txt`).

Tests: `test/run_tests.sh` (it decodes hand made LZ quanta with matches at the distances of item 3).
