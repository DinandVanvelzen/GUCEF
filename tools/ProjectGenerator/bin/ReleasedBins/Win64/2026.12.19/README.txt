ProjectGenerator - Windows x64 Release
======================================

This package contains ProjectGenerator, its runtime libraries, the Parsifal XML
codec, and all eight ProjectGen plugins. It requires 64-bit Windows and the
Microsoft Visual C++ x64 Redistributable for Visual Studio 2015 or later.

The binaries were built with MSVC v145, /O2 and whole-program optimization.
They target the standard x64 instruction set rather than requiring AVX2.
Their PE and filesystem timestamps were shifted back one day and do not
represent the actual build time. Git does not preserve filesystem timestamps.
Source: GUCEF commit e784d876057bc3bfac52b3e1cbabb67389bf6193 plus the
uncommitted ProjectGen changes in SOURCE_CHANGES.patch.

The included ProjectGenerator.ini scans and writes the current working
directory. Run the program only in a tree whose generated files may be changed.
Its CMake template is a minimal standalone starting point; projects with
custom build setup should provide their own templates and configuration.
For GUCEF itself, use the configuration and scripts in the repository's
projects directory instead; that configuration defines GUCEF-specific paths and
platforms. The scripts pass the config and bootstrap config explicitly.

The included ini loads all six package-provider plugins. The Visual Studio
importer and Depends filter are included but commented out because they alter
preprocessing; enable the corresponding ini sections only when needed.
Some providers invoke external tools. See ProjectGenerator-Guide.md for their
requirements, configuration, and supported generators.

LICENSE.txt contains the GUCEF license. SHA256SUMS.txt lists package checksums.
