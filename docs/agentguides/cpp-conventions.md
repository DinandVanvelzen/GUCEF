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

## Member Variable Naming

- **All data members of `class C*` (private, protected, and public) MUST be prefixed with `m_`** (for example `m_hits`, `m_total`, `m_resultKind`).
- Plain C/POD `struct S*` and `T*` aggregates do not use the `m_` prefix.

## Class, Not Struct

- **Use `class` with a constructor, not `struct`.**
- A `struct` is allowed only at C ABI / file / wire / GPU layout boundaries or for super-simple paperclip aggregates akin to `std::pair`. Annotate justified C++ `struct` definitions with `// GUCEF_STRUCT_JUSTIFIED: <reason>`.

## Memory Allocation Policy & Switchable Memory Management

- **Avoid dynamic allocations unless strictly unavoidable.** Performance-sensitive paths must not allocate on the heap when stack storage, value members, `LinkTo()`, `TransferOwnershipTo()` / `TransferOwnershipFrom()`, `PreAllocateDynamicMemory()`, or reusable buffers can be used.
- **NEVER use raw `new` or `delete` in GUCEF C++ code.** All libraries must preserve switchable memory management. Avoid raw `malloc` / `calloc` / `realloc` / `free` in C++ code as well.
- **Prefer `gucef_allocator` and allocator-aware containers** (`GUCEF::vector`, `GUCEF::map`, `GUCEF::set`, `CORE::CString`, `CDynamicBuffer`, `CVariantStream`) rather than raw `std::` containers (`std::vector`, `std::map`, `std::set`, `std::string`, `std::stringstream`) or direct `GUCEF_NEW`.
- **`GUCEF_NEW` / `GUCEF_DELETE` are restricted** to memory-management classes, string classes, polymorphic factories/plugins, and `CICloneable::Clone()`. Any other direct use must justify why the class manages heap memory itself with `// GUCEF_ALLOC_JUSTIFIED: <reason>`.
- For unavoidable raw `std::` interop at external API boundaries, annotate with `// GUCEF_STL_INTEROP_JUSTIFIED: <reason>`.
- **Verify performance-sensitive cleanups with tests and benchmarks** (for example `gucefCORE`, `gucefDRN`, and `gucefDRNUTILS`) to confirm latency, throughput, wire overhead, and allocation counts do not regress.

## Byte Order (Little Endian by Default)

- **All first-party GUCEF wire protocols, binary serialization formats, and in-memory packed representations MUST default to little endian** (matching x86/x64, ARM64/ARM32, RISC-V, WebAssembly, `CORE::CBinaryWireWriter`, and `CVariantBinarySerializer`) to avoid needless byte-swapping on mainstream platforms.
- Use **big endian** only when an external standard, RFC, file format, or cryptographic specification explicitly mandates it (for example IP/TCP/UDP/DNS/mDNS/NAT-PMP, RSA/SHA/JWK big-endian octet strings, or PNG), or when handling externally supplied big-endian data on demand (such as `CVariant` storing and converting non-native-endian values only when requested).
- **Reuse `CORE::CBinaryWireWriter` / `CORE::CBinaryWireReader`** rather than creating module-specific binary wire writers/readers.

## Local Functions and Helper Classes

- **Do NOT add anonymous `namespace { ... }` blocks or file-local unattached `static` free functions in `.cpp` files.** Unless the code is genuinely exotic and specific to that file (or implementing a C ABI callback), there is zero reason for a local unattached function.
- Before writing any helper, check existing GUCEF classes (`CVariant`, `CString`, `CDynamicBuffer`, `dvcppfileutils`, `dvcppstringutils`, `gucefMT`, `gucefIMAGE`, etc.). If new logic is needed, add it as a member or `static` method on the owning class.
- Annotate rare justified file-local helpers with `// GUCEF_LOCAL_HELPER_JUSTIFIED: <reason>`.
- **Do NOT invent single-use local RAII/reference wrapper classes** (such as `CThreadPoolRef`) when existing GUCEF ownership/lifecycle mechanisms (`CIDynamicDestructorBase`, `CTBasicSharedPtr`, `CTWeakPtr`, `CScopeMutex`) already provide the hook.

## Pre-Commit Checks

- Automated checks live in `scripts/git-hooks/gucef_pre_commit_check.py`.
- Install the hook once per clone with `scripts/git-hooks/install_hooks.bat` (Windows) or `scripts/git-hooks/install_hooks.sh` (Linux/macOS).
- Run manually with `python scripts/git-hooks/gucef_pre_commit_check.py --staged` (or `--files <paths...>` / `--diff <rev-range>`).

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
