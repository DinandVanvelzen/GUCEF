#-------------------------------------------------------------------
# This file is part of the CMake build system for GUCEF
#     (Galaxy Unlimited Framework)
# For the latest info, see http://www.VanvelzenSoftware.com/
#
# The contents of this file are placed in the public domain. Feel
# free to make use of it in any way you like.
#-------------------------------------------------------------------

# The CPU architectures the build is for, and the source files that are for certain architectures only.
# The names are those of the GUCEF_CPU_ARCHITECTURE_ defines of gucef_platform.h in lowercase, plus mips and mips64.
# ProjectGenerator uses the same names: the CPU attribute in ProjectGenInstructions.xml.

# GUCEF_get_cpu_name( <processor> <result variable> )
# The name of the architecture for the name a toolchain has for a processor, empty for one that is not known
function(GUCEF_get_cpu_name PROCESSOR RESULTVAR)
  string(TOLOWER "${PROCESSOR}" _processor)
  set(_cpu "")
  if (_processor MATCHES "^(x86_64|amd64|x64|em64t)")
    set(_cpu "amd64")
  elseif (_processor MATCHES "^(i[3-6]86|x86|win32)$")
    set(_cpu "x86")
  elseif (_processor MATCHES "^(aarch64|arm64|armv8-|armv9)")
    set(_cpu "arm64")
  elseif (_processor MATCHES "^arm")
    set(_cpu "arm")
  elseif (_processor MATCHES "^mips(isa)?64")
    set(_cpu "mips64")
  elseif (_processor MATCHES "^mips")
    set(_cpu "mips")
  elseif (_processor MATCHES "^wasm")
    set(_cpu "wasm")
  endif ()
  set(${RESULTVAR} "${_cpu}" PARENT_SCOPE)
endfunction()

# GUCEF_detect_target_cpus( <result variable> )
# A list: a build for macOS can be for several architectures at once
function(GUCEF_detect_target_cpus RESULTVAR)
  set(_cpus "")
  if (APPLE AND CMAKE_OSX_ARCHITECTURES)
    foreach (_architecture IN LISTS CMAKE_OSX_ARCHITECTURES)
      GUCEF_get_cpu_name("${_architecture}" _cpu)
      if (_cpu)
        list(APPEND _cpus ${_cpu})
      endif ()
    endforeach ()
  endif ()

  if (NOT _cpus)
    set(_cpu "")
    if (EMSCRIPTEN)
      # its toolchain file sets the processor to x86
      set(_cpu "wasm")
    elseif (MSVC)
      # the processor is the one of the machine CMake runs on, the compiler knows what it compiles for
      GUCEF_get_cpu_name("${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}" _cpu)
    endif ()
    if (NOT _cpu)
      GUCEF_get_cpu_name("${CMAKE_SYSTEM_PROCESSOR}" _cpu)

      # A 64 bit machine building for 32 bit, and the reverse, has the processor name of the machine
      if (CMAKE_SIZEOF_VOID_P EQUAL 4)
        if (_cpu STREQUAL "amd64")
          set(_cpu "x86")
        elseif (_cpu STREQUAL "arm64")
          set(_cpu "arm")
        endif ()
      elseif (CMAKE_SIZEOF_VOID_P EQUAL 8 AND _cpu STREQUAL "x86")
        set(_cpu "amd64")
      endif ()
    endif ()
    set(_cpus "${_cpu}")
  endif ()

  if (_cpus)
    list(REMOVE_DUPLICATES _cpus)
  endif ()
  set(${RESULTVAR} "${_cpus}" PARENT_SCOPE)
endfunction()

# GUCEF_add_cpu_sources( <variable> ONLY|EXCEPT <cpu>... FILES <file>... )
# Appends the files to the variable if the build is for at least one CPU architecture they are for: one of the listed
# architectures (ONLY), or one that is not listed (EXCEPT). A CPU that is not known is one that is not listed
function(GUCEF_add_cpu_sources VARIABLE)
  cmake_parse_arguments(_sources "" "" "ONLY;EXCEPT;FILES" ${ARGN})

  set(_isNeeded FALSE)
  if (NOT GUCEF_TARGET_CPUS AND _sources_EXCEPT)
    set(_isNeeded TRUE)
  endif ()
  foreach (_cpu IN LISTS GUCEF_TARGET_CPUS)
    if (_sources_EXCEPT)
      list(FIND _sources_EXCEPT "${_cpu}" _index)
      if (_index EQUAL -1)
        set(_isNeeded TRUE)
      endif ()
    else ()
      list(FIND _sources_ONLY "${_cpu}" _index)
      if (NOT _index EQUAL -1)
        set(_isNeeded TRUE)
      endif ()
    endif ()
  endforeach ()

  if (_isNeeded)
    set(${VARIABLE} ${${VARIABLE}} ${_sources_FILES} PARENT_SCOPE)
  endif ()
endfunction()

# Set GUCEF_TARGET_CPUS for a toolchain whose processor name is not recognized
if (NOT DEFINED GUCEF_TARGET_CPUS)
  GUCEF_detect_target_cpus(GUCEF_TARGET_CPUS)
endif ()
message(STATUS "GUCEF_TARGET_CPUS: ${GUCEF_TARGET_CPUS}")
