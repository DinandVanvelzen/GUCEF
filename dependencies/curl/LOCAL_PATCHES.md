Local patches of curl in GUCEF
=============================

The vendored curl (release 8.23.0) differs from the release in these places, each marked with a `DV edit` comment. The
curl sources themselves are unchanged; the additions are the configuration that the curl build generates and build
instructions for ProjectGenerator.

1. **Linux configuration** (`lib/curl_config.h`, added file): the configuration that curl's own CMake build generates,
   made with `-DCURL_USE_OPENSSL=ON -DCURL_ZLIB=ON -DCURL_CA_BUNDLE=none -DCURL_CA_PATH=none -DCURL_CA_FALLBACK=ON
   -DCURL_DISABLE_LDAP=ON -DCURL_DISABLE_LDAPS=ON` and libpsl, libidn2, libssh, libssh2, nghttp2, brotli, zstd, c-ares,
   GSSAPI and librtmp off; CA certificates come from the default locations of the OpenSSL in use. The ProjectGenerator
   build files do not generate it; the module defines `HAVE_CONFIG_H` on Linux and macOS. On Apple platforms it includes
   `curl_config_macos.h` (item 2).
   Marker: `* DV edit: configuration for Linux, generated with curl's own CMake build (8.23.0) using:`
2. **macOS configuration** (`lib/curl_config_macos.h`, added file): made with the autotools configure script of curl on
   macOS (`--without-ssl --with-zlib`, the optional libraries off, LDAP off). macOS has no OpenSSL of its own and curl
   has no TLS backend that uses that of the system, so this build speaks plain HTTP only; what needs TLS goes through the
   TLS layer of the communication core. A build with an OpenSSL to use defines `USE_OPENSSL` and links ssl and crypto.
   Marker: `* DV edit: configuration for macOS, generated with the autotools configure script of curl (8.23.0) on macOS using:`
3. **`memset_explicit` only with a glibc that has it** (`lib/curl_config.h`, `HAVE_MEMSET_EXPLICIT`): defined only for
   glibc 2.43 or later, the first glibc that has the function. With an older glibc (Debian 13 has 2.41) a libcurl built
   with it would not load (undefined symbol).
   Marker: `/* DV edit: glibc has it from 2.43 on (Debian 13 has 2.41); with an older glibc libcurl would not load (undefined symbol) */`
4. **Header directories off the include path** (`ProjectGenInstructions.xml` in `include/curl`, `lib/curlx`,
   `lib/vauth`, `lib/vdns`, `lib/vquic`, `lib/vssh` and `lib/vtls`, added files): each excludes its own directory as an
   include directory (`<ITEM NAME="." TYPE="INCLUDEDIR" />`). curl includes these headers with the directory in the name
   (`<curl/name.h>`, `"vtls/name.h"`, ...), and on the include path their generic names (`header.h`, `options.h`,
   `system.h`, `schannel.h`) would hide other headers, system headers included.
   Markers: `<!-- DV edit: curl's headers are included as <curl/name.h>, keeping this directory itself off the include path`
   (`include/curl`) and `<!-- DV edit: curl includes the headers in this directory as "<dir>/name.h", keeping the directory itself off the include path`
   (the `lib` directories).

Users: `plugins/WEB/httpclientpluginCURL`, `plugins/COMCORE/comcorepluginGEOOSM`.
