Local patches of libarchive in GUCEF
===================================

The vendored libarchive (3.8.9) differs from the release in these places, each marked with a `DV edit` comment. The
libarchive sources themselves are unchanged; the additions are the configuration headers that configure or CMake
generate. Of the optional third party libraries only zlib is used.

1. **Configuration selector** (`libarchive/config.h`, added file): GUCEF builds libarchive with the ProjectGenerator
   build files, without configure or CMake. The file picks the configuration of the platform: on Windows the Windows
   host configuration that libarchive ships for its Android NDK build (`contrib/android/config/windows_host.h`) with a
   few values adjusted and zlib enabled, on Android `contrib/android/config/android.h`, on Linux `config_linux.h`, on
   Apple platforms `config_macos.h`, and an `#error` elsewhere.
   Marker: `* DV edit: GUCEF builds libarchive with the project files made by ProjectGenerator, without running`
2. **Linux configuration** (`libarchive/config_linux.h`, added file): generated with libarchive's own CMake build
   (3.8.9) with `-DENABLE_ZLIB=ON -DENABLE_ICONV=ON -DENABLE_XATTR=ON -DENABLE_ACL=OFF` and all other optional third
   party libraries off. Marker: `* DV edit: configuration for Linux, generated with libarchive's own CMake build (3.8.9) using:`
3. **macOS configuration** (`libarchive/config_macos.h`, added file): the Linux configuration with what macOS does not
   have taken out, checked against the macOS SDK: the Linux only headers and functions, the extended attribute functions
   that act on the link itself (macOS has the options argument of `getxattr()` for that) and the file time fields that
   have other names on macOS.
   Marker: `* DV edit: configuration for macOS. It is the configuration for Linux (config_linux.h, generated with libarchive's own CMake build`

Users: `plugins/VFS/vfspluginLIBARCHIVE`, `plugins/VFS/vfspluginUNITYPACKAGE`.
