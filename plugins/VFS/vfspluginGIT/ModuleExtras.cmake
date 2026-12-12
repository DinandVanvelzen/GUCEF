# Optional libgit2 backend of vfspluginGIT, included by GUCEF_config_common() with TARGETNAME set to the module.
#
# The backend is built when libgit2 is found: with pkg-config (libgit2), as an installed CMake package, or with find_path and
# find_library in the usual places, CMAKE_PREFIX_PATH and VFSPLUGIN_GIT_LIBGIT2_ROOT. Without libgit2 the module has the backend
# that uses the git program only, which is the default backend in every build. Switch it off with -DVFSPLUGIN_GIT_USE_LIBGIT2=OFF.

option( VFSPLUGIN_GIT_USE_LIBGIT2 "Build the libgit2 backend of vfspluginGIT when libgit2 is found" ON )
set( VFSPLUGIN_GIT_LIBGIT2_ROOT "" CACHE PATH "A prefix that has libgit2 (include/git2.h and the library), for a libgit2 that is not installed in a standard place" )

if ( VFSPLUGIN_GIT_USE_LIBGIT2 )
  set( _vfsgit_l2_include "" )
  set( _vfsgit_l2_libs "" )

  find_package( PkgConfig QUIET )
  if ( PKG_CONFIG_FOUND )
    pkg_check_modules( VFSGIT_LIBGIT2 QUIET libgit2 )
    if ( VFSGIT_LIBGIT2_FOUND AND NOT VFSPLUGIN_GIT_LIBGIT2_ROOT )
      set( _vfsgit_l2_include ${VFSGIT_LIBGIT2_INCLUDE_DIRS} )
      if ( VFSGIT_LIBGIT2_LINK_LIBRARIES )
        set( _vfsgit_l2_libs ${VFSGIT_LIBGIT2_LINK_LIBRARIES} )
      else ()
        set( _vfsgit_l2_libs ${VFSGIT_LIBGIT2_LIBRARIES} )
      endif ()
    endif ()
  endif ()

  if ( NOT _vfsgit_l2_libs )
    find_path( VFSGIT_LIBGIT2_INCLUDE_DIR git2.h HINTS ${VFSPLUGIN_GIT_LIBGIT2_ROOT} PATH_SUFFIXES include )
    find_library( VFSGIT_LIBGIT2_LIBRARY NAMES git2 libgit2 HINTS ${VFSPLUGIN_GIT_LIBGIT2_ROOT} PATH_SUFFIXES lib )
    if ( VFSGIT_LIBGIT2_INCLUDE_DIR AND VFSGIT_LIBGIT2_LIBRARY )
      set( _vfsgit_l2_include ${VFSGIT_LIBGIT2_INCLUDE_DIR} )
      set( _vfsgit_l2_libs ${VFSGIT_LIBGIT2_LIBRARY} )
    endif ()
  endif ()

  if ( _vfsgit_l2_libs )
    message( STATUS "vfspluginGIT: libgit2 backend enabled (${_vfsgit_l2_libs})" )
    target_include_directories( ${TARGETNAME} PRIVATE ${_vfsgit_l2_include} )
    target_link_libraries( ${TARGETNAME} PRIVATE ${_vfsgit_l2_libs} )
    target_compile_definitions( ${TARGETNAME} PRIVATE GUCEF_VFSPLUGIN_GIT_USE_LIBGIT2 )
  else ()
    message( STATUS "vfspluginGIT: libgit2 not found, the git program is the only backend" )
  endif ()
endif ()
