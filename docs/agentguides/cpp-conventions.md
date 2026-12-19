# C++ Conventions

## File Naming Conventions

- Header files: `gucefCORE_CClassName.h` (module prefix + class name)
- Source files: `gucefCORE_CClassName.cpp` (matching header name)
- Test files: `TestClassName.h` / `TestClassName.cpp`

## Include Guard Pattern

```cpp
#ifndef GUCEF_CORE_CCLASSNAME_H
#define GUCEF_CORE_CCLASSNAME_H
// ... content ...
#endif /* GUCEF_CORE_CCLASSNAME_H ? */
```

## Include Pattern

```cpp
#ifndef GUCEF_CORE_SOMEFILE_H
#include "gucefCORE_SomeFile.h"
#define GUCEF_CORE_SOMEFILE_H
#endif /* GUCEF_CORE_SOMEFILE_H ? */
```

## Namespace Pattern

```cpp
namespace GUCEF {
namespace CORE {
// ... content ...
}; /* namespace CORE */
}; /* namespace GUCEF */
```

## Tracing

- Add `{GUCEF_TRACE;` at the start of function bodies for tracing support

## Logging

- **Always use GUCEF logging macros**, not `std::cout` or other direct output
- The GUCEF logging system directs output to the appropriate logging outputs based on platform and application preferences
- Common logging macros (from `gucefCORE_Logging.h` / `gucefCORE_LoggingMacros.h`):
  - `GUCEF_LOG( logLevel, message )` - General logging
  - `GUCEF_DEBUG_LOG( logLevel, message )` - Debug-only logging
  - `GUCEF_ERROR_LOG( logLevel, message )` - Error logging
  - `GUCEF_WARNING_LOG( logLevel, message )` - Warning logging
- Log levels: `LOGLEVEL_CRITICAL`, `LOGLEVEL_NORMAL`, `LOGLEVEL_BELOW_NORMAL`, `LOGLEVEL_EVERYTHING`

## C++ Feature Compatibility Macros

The codebase supports older C++ compilers. Use these macros from `gucef_cpp.h`:

- **Move semantics**: Use `#ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED` to guard move constructors and move assignment operators
  - Use `GUCEF_MOVE( m )` instead of `std::move( m )` - it falls back gracefully on older compilers
  - Some older code may use `GUCEF_RVALUE_REFERENCES_SUPPORTED` (equivalent, but prefer `GUCEF_MOVE_SEMANTICS_SUPPORTED` for new code)
- **noexcept**: Use `GUCEF_NOEXCEPT` instead of `noexcept`
- **override**: Use `GUCEF_VIRTUAL_OVERRIDE` instead of `override`

Example:
```cpp
class MyClass
{
    #ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED
    MyClass( MyClass&& src ) GUCEF_NOEXCEPT;
    MyClass& operator=( MyClass&& src ) GUCEF_NOEXCEPT;
    #endif
};

// In implementation:
#ifdef GUCEF_MOVE_SEMANTICS_SUPPORTED
MyClass::MyClass( MyClass&& src ) GUCEF_NOEXCEPT
    : m_member( GUCEF_MOVE( src.m_member ) )
{GUCEF_TRACE;
}
#endif
```

## Platform Abstraction and Porting Rules

- **Reuse the existing platform abstractions.** Before writing any platform specific code (`#if` on the platform, `setenv`, `chmod`, `icacls`, WinAPI calls, ...), check whether GUCEF CORE / MT already offers an abstraction for it (for example `CORE::SetEnv()`/`GetEnv()` in `DVCPPOSWRAP.h`, `CORE::SetOwnerOnlyAccess()` in `dvcppfileutils.h`). If it exists, use it. If it has a bug, fix it there. If it needs to be expanded for a platform, expand it there. Do not add local per platform workarounds in modules, tools or tests.
- **C++ is the main implementation, C wraps C++.** The direction in the codebase is C functions mapping to C++ functions, not the other way around. Implement new helpers in C++ (`DVCPPOSWRAP`, `dvcppfileutils`, ...). Add a C function (`DVOSWRAP`) only as a thin wrapper over the C++ function, and only when the plugin C API needs it.
- **Windows macros: undefine, do not rename.** When a macro from the Windows headers (`near`, `far`, `STATUS_PENDING`, `GetMessage`, `INPUT`, ...) clashes with a GUCEF identifier, `#undef` it where the header exposes it. Do not rename GUCEF enums, members or variables to avoid it. Such macros should not leak into GUCEF headers to begin with.
- **Porting means it works, on every platform.** A fix for one platform must not break Linux or the other platforms. Getting a build to compile is not enough: the tests have to pass and no functionality may be removed or disabled to make them pass.
- **Check for a platform guard that runs too early.** `#if GUCEF_PLATFORM == ...` evaluated before any GUCEF header is included is true on every platform (both sides undefined). Include `gucef_platform.h` first.

## Changing an Interface

1. **Platform-specific implementations (IMPORTANT)**
   - Source and header files often have platform-specific implementations in subdirectories
   - When changing an interface, ALWAYS check platform subdirectories for implementations
   - Common platform subdirectories under `src/` and `include/`:
     - `mswin/` - Windows-specific code
     - `linux/` - Linux-specific code
     - `android/` - Android-specific code
     - `apple/` or `macos/` - macOS-specific code
   - Example: `platform/gucefCORE/src/mswin/CMSWinConsoleLogger.cpp`
   - Example: `platform/gucefCORE/include/android/gucefCORE_CAndroidSystemLogger.h`
   - These files may not be part of the current project build (e.g., Android files on Windows)
   - But they MUST be updated to maintain cross-platform compatibility

2. **Check tools/ folder when changing interfaces**
   - The `tools/` folder contains applications and libraries that may implement or use interfaces defined in `platform/`
   - When changing an interface in gucefCORE (e.g., CILogger), check for implementations in:
     - `tools/GucefLogServiceLib/` - Log service library with CILogSvcServerLogger interface
     - `tools/GucefLogServiceApp/` - Log service application
     - `tools/GucefLogServiceClientPlugin/` - Log service client plugin
     - Other tools that may depend on the changed interface
   - These may not be in the current Visual Studio solution but need to be updated for consistency
