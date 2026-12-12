Local patches of aws-crt-cpp in GUCEF
=====================================

The vendored aws-crt-cpp (with its bundled C libraries under `crt/`) differs from upstream in these places, each marked
with a `DV edit` comment. `dependencies/README.txt` does not state the version.

1. **Software CRC32C in unoptimized GCC builds** (`crt/aws-checksums/source/intel/asm/crc32c_sse42_asm.c`, the `#if`
   that selects the inline assembly implementation): upstream uses the SSE4.2 inline assembly on x86-64 except in GCC
   builds that define `DEBUG_BUILD`, which the GUCEF build files do not define. GCC fails to compile the inline assembly
   without optimization (impossible constraints), so the condition also takes the software implementation when GCC
   compiles without `__OPTIMIZE__`. Clang keeps the assembly in every build.
   Marker: `* DV edit: upstream relies on the build defining DEBUG_BUILD for debug builds, our build files do not. GCC fails`
2. **Default visibility on GCC and Clang** (`include/aws/crt/Exports.h`, the branch for builds without Windows DLL
   semantics): `#pragma GCC visibility push(default)` before the definition of `AWS_CRT_CPP_API`. Upstream builds with
   the default symbol visibility; GUCEF compiles with `-fvisibility=hidden`. The header has no matching `pop`, so the
   default visibility holds for the rest of every translation unit that includes it (the same edit as in the
   aws-cpp-sdk export headers). Marker: `/* DV edit: upstream builds with default symbol visibility, ours hides symbols by default */`

Users: aws-cpp-sdk-core and aws-cpp-sdk-s3, and through them the AWS plugins.
