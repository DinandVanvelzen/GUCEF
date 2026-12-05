# Agent Conventions

## Any repository

- Change only what the task names; leave other files, formatting and working code alone.
- Keep the style of the surrounding code: naming, braces, spacing, comment density, existing helpers.
- Comments and documents state what the code does, never its history: no "now", "no longer", "used to", "previously", no dates.
- Never edit generated files; change the inputs they come from instead.
- Never remove or weaken an assertion, a test or a try/catch block to make a check pass: a failing check reports a real problem.
- Make large changes as several small edits.
- Finish with a summary of at most 8 lines: what changed and what was not verified.

## C++ code of GUCEF and of repositories built on it

- File names: `gucefCORE_CClassName.h` and `gucefCORE_CClassName.cpp` (module prefix + class name); test files `TestClassName.cpp`. The headers of a module live in `platform/<module>/include`.
- Include guard:

```cpp
#ifndef GUCEF_CORE_CCLASSNAME_H
#define GUCEF_CORE_CCLASSNAME_H
// ... content ...
#endif /* GUCEF_CORE_CCLASSNAME_H ? */
```

- Include:

```cpp
#ifndef GUCEF_CORE_SOMEFILE_H
#include "gucefCORE_SomeFile.h"
#define GUCEF_CORE_SOMEFILE_H
#endif /* GUCEF_CORE_SOMEFILE_H ? */
```

- Namespaces: `namespace GUCEF {` then `namespace CORE {`, each closed with `};` and a comment naming it.
- Start every function body with `{GUCEF_TRACE;`.
- Log through the GUCEF macros (`GUCEF_LOG`, `GUCEF_DEBUG_LOG`, `GUCEF_ERROR_LOG`, `GUCEF_WARNING_LOG`), never `std::cout`.
- Write C++98 compatible code, with the compatibility macros of `gucef_cpp.h` where more is needed: guard move code with `#ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED`; use `GUCEF_MOVE( m )` for `std::move( m )`, `GUCEF_NOEXCEPT` for `noexcept`, `GUCEF_VIRTUAL_OVERRIDE` for `override`.
- Use the platform abstractions of gucefCORE and gucefMT (for example `CORE::SetEnv()`) rather than platform specific code or local `#if` workarounds.
- When changing an interface, check the platform subdirectories (`mswin/`, `linux/`, `android/`, `apple/`) under `src/` and `include/` and update every implementation, also those outside the current build.
- `CMakeLists.txt` next to a `ModuleInfo.xml`, `premake4.lua`, `premake5.lua`, `Android.mk` and everything under `projects/` are generated: change `ModuleInfo.xml` or `ProjectGenInstructions.xml` instead.
