# A build target of a repository that builds on GUCEF with the modules of GUCEF taken from packages, the way the
# generated targets do it with GUCEF_DEPENDENCIES=PACKAGES. test_cross_provider.sh copies this dir to a scratch dir and
# configures it with -DPACKAGES_CMAKE=<Packages.cmake of the packages dir>.
cmake_minimum_required( VERSION 3.15 )
project( pkgconsumer_target )

# Packages.cmake of the packages dir says where the packages are: PACKAGES_PREFIX_PATH and, as the feed names the source root
# variable GUCEF_SOURCE_DIR, PACKAGES_ROOT_GUCEF_SOURCE_DIR: the build files that came with the packages
if ( PACKAGES_CMAKE )
  include( "${PACKAGES_CMAKE}" )
  set( GUCEF_SOURCE_DIR "${PACKAGES_ROOT_GUCEF_SOURCE_DIR}" )
  set( GUCEF_PACKAGE_PREFIX "${PACKAGES_PREFIX_PATH}" CACHE STRING "" FORCE )
  # packages that are unpacked each in a prefix of their own (cargo) have their libraries in several dirs
  # (a RUNPATH is not searched for the libraries of libraries, an RPATH is)
  set( CMAKE_BUILD_RPATH ${PACKAGES_LIBRARY_DIRS} )
  if ( UNIX AND NOT APPLE )
    string( APPEND CMAKE_EXE_LINKER_FLAGS " -Wl,--disable-new-dtags" )
  endif ()
endif ()
if ( NOT DEFINED GUCEF_SOURCE_DIR OR NOT EXISTS "${GUCEF_SOURCE_DIR}/projects/CMake/GUCEFBuildSetup.cmake" )
  message( FATAL_ERROR "Set PACKAGES_CMAKE to the Packages.cmake of the fetched packages, or GUCEF_SOURCE_DIR to their build files" )
endif ()
set( GUCEF_BINARY_DIR "${CMAKE_BINARY_DIR}" )
set( CMAKE_INSTALL_PREFIX "${GUCEF_BINARY_DIR}/dist" CACHE PATH "" FORCE )
set( GUCEF_DEPENDENCIES "PACKAGES" CACHE STRING "" FORCE )

include( "${GUCEF_SOURCE_DIR}/projects/CMake/GUCEFBuildSetup.cmake" )

GUCEF_add_module( gucefHeaders "${GUCEF_SOURCE_DIR}/common" HEADERS )
GUCEF_add_module( gucefMT "${GUCEF_SOURCE_DIR}/platform/gucefMT" DEPENDS gucefHeaders )
GUCEF_add_module( gucefCORE "${GUCEF_SOURCE_DIR}/platform/gucefCORE" DEPENDS gucefHeaders gucefMT )
GUCEF_add_module( pkgconsumer "${CMAKE_CURRENT_SOURCE_DIR}/pkgconsumer" LOCAL DEPENDS gucefHeaders gucefMT gucefCORE )
GUCEF_resolve_modules()
