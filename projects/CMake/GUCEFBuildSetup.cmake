#-------------------------------------------------------------------
# This file is part of the CMake build system for GUCEF
#     (Galaxy Unlimited Framework)
# For the latest info, see http://www.VanvelzenSoftware.com/
#
# The contents of this file are placed in the public domain. Feel
# free to make use of it in any way you like.
#-------------------------------------------------------------------

# Build setup shared by every GUCEF CMake root: the generated target roots and the generated module roots.
# Include it right after project(). It expects GUCEF_SOURCE_DIR and GUCEF_BINARY_DIR to be set.

# The platform is known once project() has loaded the toolchain (cross builds) and found the compiler (pointer size)
if ( NOT DEFINED GUCEF_SYSTEM_NAME )
  if ( DEFINED CMAKE_SYSTEM_NAME )
    set( GUCEF_SYSTEM_NAME ${CMAKE_SYSTEM_NAME} )
  else()
    set( GUCEF_SYSTEM_NAME ${CMAKE_HOST_SYSTEM_NAME} )
  endif()
endif()

if ( GUCEF_SYSTEM_NAME STREQUAL "Linux" )
  if ( CMAKE_SIZEOF_VOID_P EQUAL 8 )
    set( LINUX64 TRUE )
    set( GUCEF_TARGET_PLATFORM "LINUX64" )
    message(STATUS "Determined that pointer size is 8 bytes so this is a 64bit system")
  else ()
    set( LINUX32 TRUE )
    set( GUCEF_TARGET_PLATFORM "LINUX32" )
    message(STATUS "Determined that pointer size is 4 bytes so this is a 32bit system")
  endif()
endif()

if ( GUCEF_SYSTEM_NAME STREQUAL "Darwin" )
  # The ProjectGenerator platform for macOS is named 'osx' (aliases: mac, macos, macosx), the generated
  # files test for OSX. MACOSX is set as well since some generated platform blocks use that spelling.
  set( OSX TRUE )
  set( MACOSX TRUE )
  set( GUCEF_TARGET_PLATFORM "OSX" )

  # Sources that are Objective-C++ (.mm), listed through ProjectGenInstructions.xml, are compiled by the OBJCXX language
  enable_language( OBJCXX )

  # Apple clang defaults to C++98 where GCC on Linux defaults to a modern standard: the modules need C++11 to C++17,
  # so unless a standard was asked for we ask for C++17
  if ( NOT CMAKE_CXX_STANDARD )
    set( CMAKE_CXX_STANDARD 17 )
    set( CMAKE_CXX_STANDARD_REQUIRED ON )
    message(STATUS "No CMAKE_CXX_STANDARD given: using C++17 on macOS")
  endif()
  if ( NOT CMAKE_OBJCXX_STANDARD )
    set( CMAKE_OBJCXX_STANDARD ${CMAKE_CXX_STANDARD} )
  endif()

  if ( CMAKE_SIZEOF_VOID_P EQUAL 8 )
    message(STATUS "Determined that pointer size is 8 bytes so this is a 64bit macOS system")
  else ()
    message(STATUS "Determined that pointer size is 4 bytes so this is a 32bit macOS system")
  endif()
endif()

if ( GUCEF_SYSTEM_NAME STREQUAL "Android" )
  if ( CMAKE_SIZEOF_VOID_P EQUAL 8 )
    set( ANDROID64 TRUE )
    set( GUCEF_TARGET_PLATFORM "ANDROID64" )
    message(STATUS "Determined that pointer size is 8 bytes so this is a 64bit Android system")
  else ()
    set( ANDROID32 TRUE )
    set( GUCEF_TARGET_PLATFORM "ANDROID32" )
    message(STATUS "Determined that pointer size is 4 bytes so this is a 32bit Android system")
  endif()
endif()

if ( GUCEF_SYSTEM_NAME STREQUAL "Emscripten" )
  if ( CMAKE_SIZEOF_VOID_P EQUAL 8 )
    set( EMSCRIPTEN64 TRUE )
    set( GUCEF_TARGET_PLATFORM "EMSCRIPTEN64" )
    message(STATUS "Determined that pointer size is 8 bytes so this is a 64bit WebAssembly (Emscripten) system")
  else ()
    set( EMSCRIPTEN32 TRUE )
    set( GUCEF_TARGET_PLATFORM "EMSCRIPTEN32" )
    message(STATUS "Determined that pointer size is 4 bytes so this is a 32bit WebAssembly (Emscripten) system")
  endif()
endif()

message(STATUS "CMAKE_SYSTEM_NAME: ${CMAKE_SYSTEM_NAME}" )
message(STATUS "GUCEF_TARGET_PLATFORM: ${GUCEF_TARGET_PLATFORM}" )

# Include necessary submodules
set(CMAKE_MODULE_PATH
  "${GUCEF_SOURCE_DIR}/projects/CMake"
  "${GUCEF_SOURCE_DIR}/projects/CMake/Utils"
  "${GUCEF_SOURCE_DIR}/projects/CMake/Packages"
)
include(CMakeDependentOption)
include(MacroLogFeature)
include(GUCEFConfigTargets)
include(GUCEFTargetCpu)
include(PreprocessorUtils)
set(GUCEF_TEMPLATES_DIR "${GUCEF_SOURCE_DIR}/projects/CMake/Templates")
set(GUCEF_WORK_DIR ${GUCEF_BINARY_DIR})

#####################################################################
# Roots of projects
#####################################################################

# The root of the GUCEF project, by the variable name every project root has: PROJECT_ROOT_<NAME>
if ( NOT DEFINED PROJECT_ROOT_GUCEF )
  set( PROJECT_ROOT_GUCEF "${GUCEF_SOURCE_DIR}" )
endif()
set( ENV{PROJECT_ROOT_GUCEF} "${PROJECT_ROOT_GUCEF}" )

# How deep below the parent dir of a project GUCEF_project_root() looks for the projects it depends on
if ( NOT DEFINED GUCEF_PROJECT_SEARCH_DEPTH )
  set( GUCEF_PROJECT_SEARCH_DEPTH 3 )
endif()

# The name in a Project.xml, read from the start of the file
function( GUCEF_read_project_xml_name projectXml resultVar )
  file( READ "${projectXml}" head LIMIT 4096 )
  string( REGEX MATCH "<Project[ \t\r\n][^>]*[ \t\r\n]Name=\"([^\"]*)\"" match "${head}" )
  set( ${resultVar} "${CMAKE_MATCH_1}" PARENT_SCOPE )
endfunction()

# Sets PROJECT_ROOT_<NAME> to the root of the project with that name, a project the calling project depends on.
# In the order: the variable -DPROJECT_ROOT_<NAME>, the environment variables PROJECT_ROOT_<NAME> and <NAME>_HOME,
# the dirs below the parent dir of the calling project (the first dir up from the calling file with a Project.xml)
# down to GUCEF_PROJECT_SEARCH_DEPTH with a Project.xml of that name, the fetched packages (PACKAGES_ROOT_PROJECT_ROOT_<NAME>).
# The generated ModuleDirs and ModuleRoot files call it for each project dependency.
function( GUCEF_project_root projectName )
  string( TOUPPER "${projectName}" upperName )
  string( REGEX REPLACE "[^A-Z0-9]" "_" upperName "${upperName}" )
  set( rootVar "PROJECT_ROOT_${upperName}" )
  set( homeVar "${upperName}_HOME" )

  set( root "" )
  if ( DEFINED ${rootVar} AND NOT "${${rootVar}}" STREQUAL "" )
    set( root "${${rootVar}}" )
  elseif ( DEFINED ENV{${rootVar}} AND NOT "$ENV{${rootVar}}" STREQUAL "" )
    set( root "$ENV{${rootVar}}" )
  elseif ( DEFINED ENV{${homeVar}} AND NOT "$ENV{${homeVar}}" STREQUAL "" )
    set( root "$ENV{${homeVar}}" )
  endif()

  if ( root STREQUAL "" )
    # The root of the calling project: the first dir up from the calling file that has a Project.xml
    set( callerRoot "${CMAKE_CURRENT_LIST_DIR}" )
    while ( NOT EXISTS "${callerRoot}/Project.xml" )
      get_filename_component( parentDir "${callerRoot}" DIRECTORY )
      if ( parentDir STREQUAL callerRoot )
        set( callerRoot "" )
        break()
      endif()
      set( callerRoot "${parentDir}" )
    endwhile()

    if ( NOT callerRoot STREQUAL "" )
      get_filename_component( searchDir "${callerRoot}" DIRECTORY )
      set( level "${searchDir}" )
      foreach( depth RANGE 1 ${GUCEF_PROJECT_SEARCH_DEPTH} )
        set( nextLevel "" )
        foreach( dir IN LISTS level )
          file( GLOB children LIST_DIRECTORIES true "${dir}/*" )
          foreach( child IN LISTS children )
            get_filename_component( childName "${child}" NAME )
            if ( IS_DIRECTORY "${child}" AND NOT childName MATCHES "^\\." )
              list( APPEND nextLevel "${child}" )
            endif()
          endforeach()
        endforeach()
        set( matches "" )
        foreach( dir IN LISTS nextLevel )
          if ( EXISTS "${dir}/Project.xml" )
            GUCEF_read_project_xml_name( "${dir}/Project.xml" nameInFile )
            if ( nameInFile STREQUAL projectName )
              list( APPEND matches "${dir}" )
            endif()
          endif()
        endforeach()
        list( LENGTH matches matchCount )
        if ( matchCount GREATER 1 )
          message( FATAL_ERROR "Project ${projectName} has a Project.xml in several dirs: ${matches}. Set ${rootVar} to the one to use" )
        endif()
        if ( matchCount EQUAL 1 )
          set( root "${matches}" )
          break()
        endif()
        set( level "${nextLevel}" )
      endforeach()
    endif()
  endif()

  if ( root STREQUAL "" AND DEFINED PACKAGES_ROOT_${rootVar} )
    set( root "${PACKAGES_ROOT_${rootVar}}" )
  endif()

  if ( root STREQUAL "" )
    message( FATAL_ERROR "No root for project ${projectName}: set the environment variable ${rootVar} (or ${homeVar}) to its checkout (or fetch its packages)" )
  endif()

  get_filename_component( root "${root}" ABSOLUTE )
  set( ${rootVar} "${root}" CACHE PATH "Root of project ${projectName}" FORCE )
  set( ${rootVar} "${root}" PARENT_SCOPE )
  set( ENV{${rootVar}} "${root}" )
endfunction()


#####################################################################
# Set up the basic build environment
#####################################################################

if (CMAKE_BUILD_TYPE STREQUAL "")
  # CMake defaults to leaving CMAKE_BUILD_TYPE empty. This screws up
  # differentiation between debug and release builds.
  set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Choose the type of build, options are: None (CMAKE_CXX_FLAGS or CMAKE_C_FLAGS used) Debug Release RelWithDebInfo MinSizeRel." FORCE)
endif ()

# determine ${PROJECT_NAME} version numbers
include(GUCEFGetVersion)
GUCEF_get_version(${GUCEF_SOURCE_DIR}/common/include/gucef_prerequisites.h)
message(STATUS "Configuring ${PROJECT_NAME} ${GUCEF_VERSION}")

if (NOT APPLE AND NOT ANDROID)
  # Create debug libraries with _d postfix. Not on Android: an APK holds the libraries of one build type, and the
  # manifest, the glue and the plugin loading name them without a postfix
  set(CMAKE_DEBUG_POSTFIX "_d")
endif ()

# ---- SIMD Options ----
option(USE_SIMD "Enable SIMD optimizations (SSE/NEON/WASM)" ON)
option(TUNE_FOR_LOCAL "Tune for local CPU (may reduce portability)" OFF)

include(CheckCXXCompilerFlag)

if (USE_SIMD)
  if (MSVC)
    # Not /fp:fast: it lets the compiler assume there are no NaNs and infinities which GUCEF code checks for
    add_compile_options(/fp:precise)

  elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR
          CMAKE_CXX_COMPILER_ID STREQUAL "Clang")

    if (CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
      # WebAssembly SIMD
      check_cxx_compiler_flag("-msimd128" HAS_WASM_SIMD)
      if (HAS_WASM_SIMD)
        message(STATUS "Enabling WebAssembly SIMD")
        add_compile_options(-msimd128)
        add_definitions(-DHAVE_WASM_SIMD)
      endif()

    elseif (CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|i.86")
      # x86/x64 SSE
      check_cxx_compiler_flag("-msse" HAS_SSE)
      if (HAS_SSE)
        message(STATUS "Enabling SSE on x86/x64")
        add_compile_options(-msse)
        add_definitions(-DHAVE_SSE)
      endif()

    elseif (CMAKE_SYSTEM_PROCESSOR MATCHES "armv7")
      # 32-bit ARM NEON
      check_cxx_compiler_flag("-mfpu=neon" HAS_NEON)
      if (HAS_NEON)
        message(STATUS "Enabling NEON on 32-bit ARM")
        add_compile_options(-mfpu=neon)
        add_definitions(-DHAVE_NEON)
      endif()

    elseif (CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64")
      # 64-bit ARM (NEON is mandatory)
      message(STATUS "AArch64: NEON always available")
      add_compile_options(-march=armv8-a)
      add_definitions(-DHAVE_NEON)

      if (TUNE_FOR_LOCAL)
        # Optional tuning for your local board (e.g. Rockchip RK3588S big cores)
        check_cxx_compiler_flag("-mcpu=cortex-a76" HAS_A76)
        if (HAS_A76)
          message(STATUS "Tuning for Cortex-A76 (local build)")
          add_compile_options(-mcpu=cortex-a76)
        endif()
      endif()
    endif()

  endif()
else()
  message(STATUS "SIMD optimizations disabled")
endif()

# GCC 12.0 to 12.3 miscompile at -O2 and higher: when the SLP vectorizer turns adjacent double -> float -> double
# conversions into vector conversions, a later pass folds the pair into a plain copy, so the value is not rounded to float
if ( CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
     NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS "12" AND
     CMAKE_CXX_COMPILER_VERSION VERSION_LESS "12.4" )
  message(STATUS "Disabling SLP vectorization: g++ ${CMAKE_CXX_COMPILER_VERSION} drops float rounding in vectorized conversions")
  add_compile_options(-fno-tree-slp-vectorize)
endif()

# GCC and clang, also Apple clang, hide the symbols of a library that are not marked as exported. clang with the command line
# of Visual C++ has no such flags: a DLL exports only what is marked. GUCEF_HIDDEN_VISIBILITY tells GUCEF_config_lib and
# GUCEF_config_plugin that the flags are set.
set(GUCEF_HIDDEN_VISIBILITY FALSE)
if (CMAKE_COMPILER_IS_GNUCXX OR (CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND NOT MSVC))
  # Test for the visibility flags, which clang has under the same names as GCC
  include(CheckCXXCompilerFlag)
  check_cxx_compiler_flag(-fvisibility=hidden GUCEF_GCC_VISIBILITY)
  if (GUCEF_GCC_VISIBILITY)
    message(STATUS "Enabling visibility flags for ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
    set(GUCEF_HIDDEN_VISIBILITY TRUE)
    set(GUCEF_GCC_VISIBILITY_FLAGS "-DGUCEF_GCC_VISIBILITY -fvisibility=hidden")

    # check if we can safely add -fvisibility-inlines-hidden
    string(TOLOWER "${CMAKE_BUILD_TYPE}" GUCEF_BUILD_TYPE)
    if (CMAKE_COMPILER_IS_GNUCXX AND GUCEF_BUILD_TYPE STREQUAL "debug" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS "4.2")
      message(STATUS "Skipping -fvisibility-inlines-hidden due to possible bug in g++ < 4.2")
    else ()
      set(GUCEF_GCC_VISIBILITY_FLAGS "${GUCEF_GCC_VISIBILITY_FLAGS} -fvisibility-inlines-hidden")
    endif ()
  endif (GUCEF_GCC_VISIBILITY)
endif ()

# determine system endianess
include(TestBigEndian)
test_big_endian(GUCEF_TEST_BIG_ENDIAN)

# Add common include path
include_directories("${GUCEF_SOURCE_DIR}/common/include")

# Specify build paths
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${GUCEF_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${GUCEF_BINARY_DIR}/lib")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${GUCEF_BINARY_DIR}/bin")

# Set up iPhone overrides.
if (GUCEF_BUILD_PLATFORM_IPHONE)
  # Force gcc <= 4.2 on iPhone
  include(CMakeForceCompiler)
  CMAKE_FORCE_C_COMPILER(gcc-4.2 GNU)
  CMAKE_FORCE_CXX_COMPILER(gcc-4.2 GNU)

  # Set build variables
  set(CMAKE_OSX_SYSROOT iphoneos3.0)
  set(CMAKE_OSX_ARCHITECTURES "$(ARCHS_UNIVERSAL_IPHONE_OS)")
  set(CMAKE_EXE_LINKER_FLAGS "-framework Foundation -framework CoreGraphics -framework QuartzCore -framework UIKit ${GUCEF_SOURCE_DIR}/iPhoneDependencies/lib/release/libboost_date_time.a ${GUCEF_SOURCE_DIR}/iPhoneDependencies/lib/release/libboost_thread.a")
  set(XCODE_ATTRIBUTE_SDKROOT iphoneos3.0)
  set(GUCEF_BUILD_RENDERSYSTEM_GLES TRUE CACHE BOOL "Forcing OpenGL ES RenderSystem for iPhone" FORCE)
  set(GUCEF_STATIC TRUE CACHE BOOL "Forcing static build for iPhone" FORCE)
  set(GUCEF_SET_USE_BOOST TRUE CACHE BOOL "Forcing use of Boost libraries for iPhone" FORCE)
  set(GUCEF_USE_BOOST TRUE CACHE BOOL "Forcing use of Boost libraries for iPhone" FORCE)
  set(Boost_FOUND TRUE CACHE BOOL "Forcing use of Boost libraries for iPhone" FORCE)
  set(MACOSX_BUNDLE_GUI_IDENTIFIER "com.yourcompany.\${PRODUCT_NAME:rfc1034identifier}")

  add_definitions(-fno-regmove)
  remove_definitions(-msse)
elseif (APPLE AND NOT GUCEF_BUILD_PLATFORM_IPHONE)
  # macOS: the compiler and SDK that CMake finds (Apple clang) are used as they are
endif ()

######################################################################
# Provide user options to customise the build process
######################################################################

# Customise what to build
option(GUCEF_STATIC "Static build" FALSE)
set(GUCEF_ALLOCATOR_TYPE 1 CACHE STRING
"The memory allocator, see GUCEF_ALLOCATOR_TYPE in gucef_config.h. Possible values:
  1 - Standard allocator
  2 - Platform diagnostic allocator"
)
option(GUCEF_CONFIG_MEMTRACK_DEBUG "Enable GUCEF's memory tracker in debug mode" FALSE)
option(GUCEF_CONFIG_MEMTRACK_RELEASE "Enable GUCEF's memory tracker in release mode" FALSE)


###################################################################
# configure global build settings based on selected build options
###################################################################

include(ConfigureBuild)

# Where modules of other repositories come from, see GUCEF_resolve_modules() in GUCEFConfigTargets.cmake
set(GUCEF_DEPENDENCIES "SOURCE" CACHE STRING "Where modules of other repositories come from: SOURCE or PACKAGES")
set_property(CACHE GUCEF_DEPENDENCIES PROPERTY STRINGS SOURCE PACKAGES)
set(GUCEF_SOURCE_MODULES "" CACHE STRING "With GUCEF_DEPENDENCIES=PACKAGES: modules to build from source anyway")
set(GUCEF_PACKAGE_PREFIX "" CACHE STRING "The dirs the module packages are unpacked in")

# A target build which also installs the packages of its libraries, for packaging them from the same build
option(GUCEF_EXPORT_TARGET_PACKAGES "Install headers and CMake packages of all libraries of the target" OFF)
if (GUCEF_EXPORT_TARGET_PACKAGES)
  set(GUCEF_INSTALL_DEVELOPMENT_FILES ON)
  cmake_language(EVAL CODE "cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]] CALL GUCEF_install_all_module_packages)")
endif ()
