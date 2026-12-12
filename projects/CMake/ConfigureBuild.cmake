#-------------------------------------------------------------------
# This file is part of the CMake build system for GUCEF
#     (Object-oriented Graphics Rendering Engine)
# For the latest info, see http://www.VanvelzenSoftware.com/
#
# The contents of this file are placed in the public domain. Feel
# free to make use of it in any way you like.
#-------------------------------------------------------------------

#######################################################################
# This file takes care of configuring GUCEF to build with the settings
# given in CMake. It creates the necessary config.h file and will 
# also prepare package files for pkg-config and CMake.
#######################################################################

if (GUCEF_BUILD_PLATFORM_IPHONE)
  set(GUCEF_SET_BUILD_PLATFORM_IPHONE 1)
  set(GUCEF_STATIC 1)
  set(GUCEF_STATIC_LIB 1)
endif()

# should we build static libs?
if (GUCEF_STATIC)
  set(GUCEF_LIB_TYPE STATIC)
else ()
  set(GUCEF_LIB_TYPE SHARED)
endif ()

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# GameActivity with GameTextInput and the native app glue of AGDK (see dependencies/AOSP/games-activity), as the library
# that the glue of the Android apps links
if ( ( ANDROID32 OR ANDROID64 OR ANDROID ) AND NOT TARGET gucef_gameactivity )
  set( GUCEF_GAMEACTIVITY_DIR "${GUCEF_SOURCE_DIR}/dependencies/AOSP/games-activity" )
  if ( EXISTS "${GUCEF_GAMEACTIVITY_DIR}/lib/${ANDROID_ABI}/libgame-activity.a" )
    add_library( gucef_gameactivity STATIC IMPORTED GLOBAL )
    set_target_properties( gucef_gameactivity PROPERTIES IMPORTED_LOCATION "${GUCEF_GAMEACTIVITY_DIR}/lib/${ANDROID_ABI}/libgame-activity.a"
                                                          INTERFACE_INCLUDE_DIRECTORIES "${GUCEF_GAMEACTIVITY_DIR}/include" )
  endif ()
endif ()

# determine config values depending on build options 
set(GUCEF_SET_MEMTRACK_DEBUG 0)
set(GUCEF_SET_MEMTRACK_RELEASE 0)
set(GUCEF_STATIC_LIB 0)
if (GUCEF_CONFIG_CONTAINERS_USE_CUSTOM_ALLOCATOR)
  set(GUCEF_SET_CONTAINERS_USE_ALLOCATOR 1)
endif ()
if (GUCEF_CONFIG_STRING_USE_CUSTOM_ALLOCATOR)
  set(GUCEF_SET_STRING_USE_ALLOCATOR 1)
endif ()
if (GUCEF_CONFIG_MEMTRACK_DEBUG)
  set(GUCEF_SET_MEMTRACK_DEBUG 1)
endif()
if (GUCEF_CONFIG_MEMTRACK_RELEASE)
  set(GUCEF_SET_MEMTRACK_RELEASE 1)
endif()
if (GUCEF_STATIC)
  set(GUCEF_STATIC_LIB 1)
endif()
add_definitions(-DHAVE_GUCEF_BUILDSETTINGS_H)

if (GUCEF_TEST_BIG_ENDIAN)
  set(GUCEF_CONFIG_BIG_ENDIAN 1)
else ()
  set(GUCEF_CONFIG_LITTLE_ENDIAN 1)
endif ()

# The settings which change the ABI of the modules. Libraries are tagged with their hash (GUCEF_set_abi_tag) so that
# a library built with other settings, for example one from a package, cannot be linked in by mistake
set(GUCEF_ABI_SETTINGS "system=${CMAKE_SYSTEM_NAME} pointer=${CMAKE_SIZEOF_VOID_P} bigendian=${GUCEF_TEST_BIG_ENDIAN} static=${GUCEF_STATIC_LIB} allocator=${GUCEF_ALLOCATOR_TYPE} memtrackdebug=${GUCEF_SET_MEMTRACK_DEBUG} memtrackrelease=${GUCEF_SET_MEMTRACK_RELEASE}")
string(SHA256 GUCEF_ABI_TAG "${GUCEF_ABI_SETTINGS}")
string(SUBSTRING "${GUCEF_ABI_TAG}" 0 16 GUCEF_ABI_TAG)

# The settings as a header, included by gucef_config.h
set(GUCEF_BUILDSETTINGS_HEADER "${CMAKE_BINARY_DIR}/gucef_generated/gucef_buildsettings.h")
configure_file("${GUCEF_SOURCE_DIR}/common/include/gucef_buildsettings.h.in" "${GUCEF_BUILDSETTINGS_HEADER}" @ONLY)
include_directories(BEFORE "${CMAKE_BINARY_DIR}/gucef_generated")

# Create the pkg-config package files on Unix systems
if (UNIX)
  set(GUCEF_LIB_SUFFIX "")
  set(GUCEF_PLUGIN_PREFIX "")
  set(GUCEF_PLUGIN_EXT ".so")
  if (GUCEF_STATIC)
    set(GUCEF_LIB_SUFFIX "${GUCEF_LIB_SUFFIX}Static")
    set(GUCEF_PLUGIN_PREFIX "lib")
    set(GUCEF_PLUGIN_EXT ".a")
  endif ()
  string(TOLOWER "${CMAKE_BUILD_TYPE}" GUCEF_BUILD_TYPE)
  if (GUCEF_BUILD_TYPE STREQUAL "debug")
    set(GUCEF_LIB_SUFFIX "${GUCEF_LIB_SUFFIX}_d")
  endif ()

  set(GUCEF_ADDITIONAL_LIBS "")
  set(GUCEF_CFLAGS "")
  set(GUCEF_PREFIX_PATH ${CMAKE_INSTALL_PREFIX})
  if (GUCEF_CONFIG_THREADS GREATER 0)
    set(GUCEF_CFLAGS "-pthread")
    set(GUCEF_ADDITIONAL_LIBS "${GUCEF_ADDITIONAL_LIBS} -lpthread")
  endif ()
  #if (GUCEF_STATIC)
  #  configure_file(${GUCEF_TEMPLATES_DIR}/GUCEFStatic.pc.in ${GUCEF_BINARY_DIR}/pkgconfig/GUCEF${GUCEF_LIB_SUFFIX}.pc @ONLY)
  #else ()
  #  configure_file(${GUCEF_TEMPLATES_DIR}/GUCEF.pc.in ${GUCEF_BINARY_DIR}/pkgconfig/GUCEF${GUCEF_LIB_SUFFIX}.pc @ONLY)
  #endif ()
  #install(FILES ${GUCEF_BINARY_DIR}/pkgconfig/GUCEF${GUCEF_LIB_SUFFIX}.pc DESTINATION lib/pkgconfig)

  # configure additional packages
  
endif ()

if (GUCEF_STANDALONE_BUILD)
  set(CMAKE_USE_RELATIVE_PATHS true)
  set(CMAKE_SUPPRESS_REGENERATION true)
endif()

if (MSVC)
  # Enable intrinsics on MSVC in debug mode
  # Not actually necessary in release mode since /O2 implies /Oi but can't easily add this per build type?
  add_definitions(/Oi)
  
  add_compile_options(-bigobj)
endif (MSVC)

if (EMSCRIPTEN)
    # The Emscripten toolchain file (Emscripten.toolchain.cmake) sets up everything specific to the platform:
    # compiler flags, link flags, executable suffix and the optional pthread support.
    # There is nothing to add here, in particular we do not ask for any ports like SDL, that is up to the application.
    message(STATUS "Building with Emscripten")
endif()
