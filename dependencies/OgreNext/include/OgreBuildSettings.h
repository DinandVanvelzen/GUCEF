#ifndef GUCEF_OGRENEXT_OGREBUILDSETTINGS_H
#define GUCEF_OGRENEXT_OGREBUILDSETTINGS_H

/* Build configuration of the OgreNext modules in this code base.
   This is the equivalent of the OgreBuildSettings.h which the upstream CMake build generates from
   CMake/Templates/OgreBuildSettings.h.in (OgreNext branch v3-0, commit 4c97d03a2c2b94281013d5ba6124dbd7ec375ebd).
   One file serves all platforms.

   OgrePlatform.h includes OgreConfig.h, which includes this file, before OGRE_PLATFORM is defined. The values that
   depend on the platform therefore test the macros of the compiler, as the Ogre 1.x counterpart of this file does.
   Module defines do not reach the modules that depend on a module, so every value that is part of the ABI cookie or of
   a class layout is set here and nowhere else. */

/* Every translation unit that includes an OgreNext header is compiled with the define Ogre=OgreNext: the preprocessor
   then turns every namespace Ogre and every Ogre:: into OgreNext, which keeps the C++ symbols of OgreNext apart from
   those of Ogre 1.x in one process. A module that includes an OgreNext header lists the define in its ModuleInfo.xml.
   The check below pastes the value of the define: GUCEF_OGRENEXT_LINE_CHECK_ followed by what Ogre expands to is 1 only
   for OgreNext. */
#define GUCEF_OGRENEXT_LINE_CHECK_OgreNext  1
#define GUCEF_OGRENEXT_LINE_PASTE( a, b )   a##b
#define GUCEF_OGRENEXT_LINE_XPASTE( a, b )  GUCEF_OGRENEXT_LINE_PASTE( a, b )
#ifndef Ogre
#   error "OgreNext headers need the define Ogre=OgreNext (see dependencies/README.txt)"
#elif GUCEF_OGRENEXT_LINE_XPASTE( GUCEF_OGRENEXT_LINE_CHECK_, Ogre ) != 1
#   error "OgreNext headers need the define Ogre=OgreNext, the define Ogre has another value (see dependencies/README.txt)"
#endif
#undef GUCEF_OGRENEXT_LINE_XPASTE
#undef GUCEF_OGRENEXT_LINE_PASTE
#undef GUCEF_OGRENEXT_LINE_CHECK_OgreNext

/* Static library builds are not used: OgreNextMain and its components are shared libraries on all platforms. */
/* #undef OGRE_STATIC_LIB */

#define OGRE_DEBUG_LEVEL_DEBUG 3
#define OGRE_DEBUG_LEVEL_RELEASE 0

/* Builds without NDEBUG are debug builds. Without this OgrePlatform.h derives the mode from _DEBUG and DEBUG, which the
   debug builds of GUCEF do not define on Linux. The value is part of the ABI cookie. */
#if !defined( NDEBUG )
#   define OGRE_DEBUG_MODE OGRE_DEBUG_LEVEL_DEBUG
#else
#   define OGRE_DEBUG_MODE OGRE_DEBUG_LEVEL_RELEASE
#endif

/* The render systems and plugins that are built. Informational for applications. */
#if defined( _WIN32 )
#   define OGRE_BUILD_RENDERSYSTEM_D3D11
#endif
#if !defined( __ANDROID__ )
#   define OGRE_BUILD_RENDERSYSTEM_GL3PLUS
#endif
/* #undef OGRE_BUILD_RENDERSYSTEM_GLES */
/* #undef OGRE_BUILD_RENDERSYSTEM_GLES2 */
#if defined( __APPLE__ )
#   define OGRE_BUILD_RENDERSYSTEM_METAL
#else
#   define OGRE_BUILD_RENDERSYSTEM_VULKAN
#endif
#define OGRE_BUILD_PLUGIN_PFX

/* The components that are built. OGRE_BUILD_COMPONENT_ATMOSPHERE changes the code of HlmsPbs.
   OGRE_BUILD_COMPONENT_PLANAR_REFLECTIONS changes the class layout of HlmsPbs and is not part of the ABI cookie, so it is
   defined for every build. OGRE_BUILD_COMPONENT_OVERLAY is informational. */
#define OGRE_BUILD_COMPONENT_ATMOSPHERE
#define OGRE_BUILD_COMPONENT_HLMS_PBS
#define OGRE_BUILD_COMPONENT_HLMS_UNLIT
/* #undef OGRE_BUILD_COMPONENT_PAGING */
#define OGRE_BUILD_COMPONENT_PLANAR_REFLECTIONS
#define OGRE_BUILD_COMPONENT_SCENE_FORMAT
#define OGRE_BUILD_COMPONENT_MESHLODGENERATOR
/* #undef OGRE_BUILD_COMPONENT_TERRAIN */
/* #undef OGRE_BUILD_COMPONENT_VOLUME */
/* #undef OGRE_BUILD_COMPONENT_PROPERTY */
#define OGRE_BUILD_COMPONENT_OVERLAY

/* All targets are little endian. */
#define OGRE_CONFIG_LITTLE_ENDIAN
/* #undef OGRE_CONFIG_BIG_ENDIAN */

/* GLX and the X11 window of the Vulkan render system are wanted on Linux. */
/* #undef OGRE_CONFIG_UNIX_NO_X11 */

/* #undef OGRE_PROFILING_TEXTURES */

/* Part of the ABI cookie (the size of IdString). */
/* #undef OGRE_IDSTRING_USE_128 */

#define OGRE_DOUBLE_PRECISION 0

#define OGRE_NODE_INHERIT_TRANSFORM 0

/* No memory allocator of OgreNext: 0 is OGRE_MEMORY_ALLOCATOR_NONE. */
#define OGRE_MEMORY_ALLOCATOR 0

#define OGRE_CONTAINERS_USE_CUSTOM_MEMORY_ALLOCATOR 0

#define OGRE_STRING_USE_CUSTOM_MEMORY_ALLOCATOR 0

#define OGRE_MEMORY_TRACKER_DEBUG_MODE 0

#define OGRE_MEMORY_TRACKER_RELEASE_MODE 0

/** There are three modes for handling asserts in OgreNext:
0 - STANDARD - Standard asserts in debug builds, nothing in release builds
1 - RELEASE_EXCEPTIONS - Standard asserts in debug builds, exceptions in release builds
2 - EXCEPTIONS - Exceptions in debug builds, exceptions in release builds
   OgreAssert throws in all builds with mode 2. Plain assert() calls stay in debug builds. Part of the ABI cookie. */
#define OGRE_ASSERT_MODE 2

/* OgreNext is built without threads of its own and without a thread library: its worker threads are started through
   Threads::CreateThread, and the application registers them with the thread listener of Threads. */
#define OGRE_THREAD_SUPPORT 0

#define OGRE_THREAD_PROVIDER 0

#define OGRE_NO_MESHLOD 0

/* Ordinary image formats are decoded by the GUCEF image codec plugin, not by FreeImage or STBI. */
#define OGRE_NO_FREEIMAGE 1

/* HLMS JSON materials and the scene format need the JSON parser (rapidjson.Includes). */
#define OGRE_NO_JSON 0

/* The codecs for the formats that go to the GPU as they are. */
#define OGRE_NO_DDS_CODEC 0

#define OGRE_NO_PVRTC_CODEC 1

#define OGRE_NO_ETC_CODEC 0

#define OGRE_NO_STBI_CODEC 1

#define OGRE_NO_ASTC_CODEC 0

/* No zlib and no zziplib: resources are read through gucefVFS. */
#define OGRE_NO_ZIP_ARCHIVE 1

/* The Vulkan window uses the viewport orientation mode for the pre-transform of the swap chain on Android. */
#if defined( __ANDROID__ )
#   define OGRE_NO_VIEWPORT_ORIENTATIONMODE 0
#else
#   define OGRE_NO_VIEWPORT_ORIENTATIONMODE 1
#endif

#define OGRE_NO_GLES2_GLSL_OPTIMISER 1

#define OGRE_NO_GLES2_VAO_SUPPORT 1

#define OGRE_NO_GL_STATE_CACHE_SUPPORT 1

#define OGRE_NO_GLES3_SUPPORT 1

#define OGRE_NO_RENDERDOC_INTEGRATION 1

#define OGRE_NO_TBB_SCHEDULER 1

#define OGRE_PROFILING 0

#define OGRE_PROFILING_EXHAUSTIVE 0

#define OGRE_NO_QUAD_BUFFER_STEREO 1

#define OGRE_NO_AMD_AGS 1

/* Changes the class layout of HlmsPbs and ForwardPlusBase and is not part of the ABI cookie. */
#define OGRE_NO_FINE_LIGHT_MASK_GRANULARITY 1

#define OGRE_ENABLE_LIGHT_OBB_RESTRAINT 0

/* SSE2 on x86 and x86-64, NEON on ARM. Part of the ABI cookie. */
#define OGRE_USE_SIMD 1

/* Part of the ABI cookie. Upstream turns it off on Android. */
#if defined( __ANDROID__ )
#   define OGRE_RESTRICT_ALIASING 0
#else
#   define OGRE_RESTRICT_ALIASING 1
#endif

#define OGRE_IDSTRING_ALWAYS_READABLE 0

/* DV edit: OgreNext does not read or write files by itself in this code base. The file system archive factory is not
   registered by Root, Root has no default plugin, configuration and log file names, the default log has no file, the
   HLMS does not dump shaders to the working directory and the mesh edge list logs have no file. Applications read
   through the GucefVFS archive factory. */
#ifndef GUCEF_OGRENEXT_NO_NATIVE_FILES
#   define GUCEF_OGRENEXT_NO_NATIVE_FILES
#endif

/* DV edit: no Athena based configuration dialog on Linux, so that OgreNextMain does not depend on Xaw, Xt and Xrandr.
   Only the file OgreMain/src/GLX/OgreConfigDialog.cpp tests it. */
#if defined( __linux__ ) && !defined( __ANDROID__ )
#   ifndef GUCEF_OGRENEXT_NO_X_DIALOG
#      define GUCEF_OGRENEXT_NO_X_DIALOG
#   endif
#endif

#endif /* GUCEF_OGRENEXT_OGREBUILDSETTINGS_H ? */
