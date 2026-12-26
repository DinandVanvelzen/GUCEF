#-------------------------------------------------------------------
# This file is part of the CMake build system for GUCEF
#     (Galaxy Unlimited Framework)
# For the latest info, see http://www.VanvelzenSoftware.com/
#
# The contents of this file are placed in the public domain. Feel
# free to make use of it in any way you like.
#-------------------------------------------------------------------

# Configure settings and install targets

if (WIN32)
  set(GUCEF_RELEASE_PATH "/Release")
  set(GUCEF_RELWDBG_PATH "/RelWithDebInfo")
  set(GUCEF_MINSIZE_PATH "/MinSizeRel")
  set(GUCEF_DEBUG_PATH "/Debug")
  set(GUCEF_LIB_RELEASE_PATH "/Release")
  set(GUCEF_LIB_RELWDBG_PATH "/RelWithDebInfo")
  set(GUCEF_LIB_MINSIZE_PATH "/MinSizeRel")
  set(GUCEF_LIB_DEBUG_PATH "/Debug")
  set(GUCEF_PLUGIN_PATH "/opt")
elseif (UNIX)
  set(GUCEF_RELEASE_PATH "")
  set(GUCEF_RELWDBG_PATH "")
  set(GUCEF_MINSIZE_PATH "")
  set(GUCEF_DEBUG_PATH "/debug")
  set(GUCEF_LIB_RELEASE_PATH "")
  set(GUCEF_LIB_RELWDBG_PATH "")
  set(GUCEF_LIB_MINSIZE_PATH "")
  set(GUCEF_LIB_DEBUG_PATH "")
  set(GUCEF_PLUGIN_PATH "/GUCEF")
  set(LINUX "1")
  option(GUCEF_USE_CLANG "build with clang" OFF) # OFF is the default
endif ()

# Libraries carry the tag of the build settings that change their ABI (GUCEF_ABI_TAG, see ConfigureBuild.cmake). CMake
# refuses to link libraries with different tags, so a library built here cannot be mixed with a package built differently.
function(GUCEF_set_abi_tag TARGETNAME)
  if (NOT GUCEF_ABI_TAG)
    return()
  endif ()
  get_target_property(_type ${TARGETNAME} TYPE)
  if (_type STREQUAL "STATIC_LIBRARY" OR _type STREQUAL "SHARED_LIBRARY" OR _type STREQUAL "MODULE_LIBRARY")
    set_property(TARGET ${TARGETNAME} PROPERTY INTERFACE_GUCEF_ABI_TAG "${GUCEF_ABI_TAG}")
    set_property(TARGET ${TARGETNAME} APPEND PROPERTY COMPATIBLE_INTERFACE_STRING GUCEF_ABI_TAG)
  endif ()
endfunction(GUCEF_set_abi_tag)

# create vcproj.user file for Visual Studio to set debug working directory
function(GUCEF_create_vcproj_userfile TARGETNAME)
  if (MSVC)
    configure_file(
	  ${GUCEF_TEMPLATES_DIR}/VisualStudioUserFile.vcproj.user.in
	  ${CMAKE_CURRENT_BINARY_DIR}/${TARGETNAME}.vcproj.user
	  @ONLY
	)
  endif ()
endfunction(GUCEF_create_vcproj_userfile)

# install targets according to current build type
# Development files (headers, CMake package configuration) are only installed when asked for. By default an
# install holds what is needed to run the products. The generated module roots turn this on to build per module packages.
option(GUCEF_INSTALL_DEVELOPMENT_FILES "Install headers and CMake package configuration files" OFF)

function(GUCEF_install_target TARGETNAME SUFFIX)
  if (GUCEF_INSTALL_DEVELOPMENT_FILES)
    set_property(GLOBAL APPEND PROPERTY GUCEF_EXPORTABLE_TARGETS ${TARGETNAME})
    # A single rule which also adds the target to the export set of its package, see GUCEF_install_module_package()
    install(TARGETS ${TARGETNAME} EXPORT ${TARGETNAME}Targets
      RUNTIME DESTINATION "bin${SUFFIX}"
      LIBRARY DESTINATION "lib${SUFFIX}"
      ARCHIVE DESTINATION "lib${SUFFIX}"
      FRAMEWORK DESTINATION "bin"
    )
    return()
  endif ()
  install(TARGETS ${TARGETNAME}
    RUNTIME DESTINATION "bin${GUCEF_RELEASE_PATH}${SUFFIX}" CONFIGURATIONS Release None ""
    LIBRARY DESTINATION "lib${GUCEF_LIB_RELEASE_PATH}${SUFFIX}" CONFIGURATIONS Release None ""
    ARCHIVE DESTINATION "lib${GUCEF_LIB_RELEASE_PATH}${SUFFIX}" CONFIGURATIONS Release None ""
    FRAMEWORK DESTINATION "bin${GUCEF_RELEASE_PATH}" CONFIGURATIONS Release None ""
  )
  install(TARGETS ${TARGETNAME}
    RUNTIME DESTINATION "bin${GUCEF_RELWDBG_PATH}${SUFFIX}" CONFIGURATIONS RelWithDebInfo
    LIBRARY DESTINATION "lib${GUCEF_LIB_RELWDBG_PATH}${SUFFIX}" CONFIGURATIONS RelWithDebInfo
    ARCHIVE DESTINATION "lib${GUCEF_LIB_RELWDBG_PATH}${SUFFIX}" CONFIGURATIONS RelWithDebInfo
    FRAMEWORK DESTINATION "bin${GUCEF_RELWDBG_PATH}" CONFIGURATIONS RelWithDebInfo
  )
  install(TARGETS ${TARGETNAME}
    RUNTIME DESTINATION "bin${GUCEF_MINSIZE_PATH}${SUFFIX}" CONFIGURATIONS MinSizeRel
    LIBRARY DESTINATION "lib${GUCEF_LIB_MINSIZE_PATH}${SUFFIX}" CONFIGURATIONS MinSizeRel
    ARCHIVE DESTINATION "lib${GUCEF_LIB_MINSIZE_PATH}${SUFFIX}" CONFIGURATIONS MinSizeRel
    FRAMEWORK DESTINATION "bin${GUCEF_MINSIZE_PATH}" CONFIGURATIONS MinSizeRel
  )
  install(TARGETS ${TARGETNAME}
    RUNTIME DESTINATION "bin${GUCEF_DEBUG_PATH}${SUFFIX}" CONFIGURATIONS Debug
    LIBRARY DESTINATION "lib${GUCEF_LIB_DEBUG_PATH}${SUFFIX}" CONFIGURATIONS Debug
    ARCHIVE DESTINATION "lib${GUCEF_LIB_DEBUG_PATH}${SUFFIX}" CONFIGURATIONS Debug
    FRAMEWORK DESTINATION "bin${GUCEF_DEBUG_PATH}" CONFIGURATIONS Debug
  )
endfunction(GUCEF_install_target)

# setup common target settings
function(GUCEF_config_common TARGETNAME)
  set_target_properties(${TARGETNAME} PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${GUCEF_BINARY_DIR}/lib
    LIBRARY_OUTPUT_DIRECTORY ${GUCEF_BINARY_DIR}/lib
    RUNTIME_OUTPUT_DIRECTORY ${GUCEF_BINARY_DIR}/bin
  )
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")
  set(CMAKE_POSITION_INDEPENDENT_CODE ON)
  if(GUCEF_BUILD_PLATFORM_IPHONE)
    set_target_properties(${TARGETNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_THUMB_SUPPORT "NO")
    set_target_properties(${TARGETNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_UNROLL_LOOPS "YES")
    set_target_properties(${TARGETNAME} PROPERTIES XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer")
    set_target_properties(${TARGETNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_PRECOMPILE_PREFIX_HEADER "YES")
    set_target_properties(${TARGETNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_PREFIX_HEADER "${GUCEF_SOURCE_DIR}/GUCEFMain/include/GUCEFStableHeaders.h")
  endif(GUCEF_BUILD_PLATFORM_IPHONE)

  GUCEF_create_vcproj_userfile(${TARGETNAME})
  GUCEF_set_abi_tag(${TARGETNAME})

  if (MSVC)
    target_compile_definitions(${TARGETNAME} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:_CRT_SECURE_NO_WARNINGS>)
    target_compile_options(${TARGETNAME} PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/wd4251> $<$<COMPILE_LANGUAGE:C,CXX>:/nologo>)
  endif()

  # A module can carry build settings that its generated build file cannot express, such as an optional library: they are in
  # ModuleExtras.cmake in the root of the module, which is included here with TARGETNAME set
  if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/ModuleExtras.cmake")
    include("${CMAKE_CURRENT_SOURCE_DIR}/ModuleExtras.cmake")
  endif ()

endfunction(GUCEF_config_common)

# setup library build
function(GUCEF_config_lib LIBNAME)
  GUCEF_config_common(${LIBNAME})
  GUCEF_deploy_data_files(${LIBNAME})
  if (GUCEF_STATIC)
    # add static prefix, if compiling static version
    set_target_properties(${LIBNAME} PROPERTIES OUTPUT_NAME ${LIBNAME}Static)

    if(GUCEF_BUILD_PLATFORM_IPHONE)
      set_target_properties(${LIBNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_UNROLL_LOOPS "YES")
      set_target_properties(${LIBNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_THUMB_SUPPORT "NO")
      set_target_properties(${LIBNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_PRECOMPILE_PREFIX_HEADER "YES")
      set_target_properties(${LIBNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_PREFIX_HEADER "${GUCEF_SOURCE_DIR}/GUCEFMain/include/GUCEFStableHeaders.h")
    endif(GUCEF_BUILD_PLATFORM_IPHONE)
  else (GUCEF_STATIC)
    if (GUCEF_HIDDEN_VISIBILITY)
      # add the visibility flags of GCC and clang to shared library build
      set_target_properties(${LIBNAME} PROPERTIES COMPILE_FLAGS "${GUCEF_GCC_VISIBILITY_FLAGS}")
	endif (GUCEF_HIDDEN_VISIBILITY)

	# macOS builds produce regular libraries like every other platform, there is no framework bundle to assemble.
  endif (GUCEF_STATIC)
  GUCEF_install_target(${LIBNAME} "")

  if (GUCEF_INSTALL_PDB)
    # install debug pdb files
    if (GUCEF_STATIC)
	  install(FILES ${GUCEF_BINARY_DIR}/lib${GUCEF_LIB_DEBUG_PATH}/${LIBNAME}Static_d.pdb
	    DESTINATION lib${GUCEF_LIB_DEBUG_PATH}
		CONFIGURATIONS Debug
	  )
	  install(FILES ${GUCEF_BINARY_DIR}/lib${GUCEF_LIB_RELWDBG_PATH}/${LIBNAME}Static.pdb
	    DESTINATION lib${GUCEF_LIB_RELWDBG_PATH}
		CONFIGURATIONS RelWithDebInfo
	  )
	else ()
	  install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_DEBUG_PATH}/${LIBNAME}_d.pdb
	    DESTINATION bin${GUCEF_DEBUG_PATH}
		CONFIGURATIONS Debug
	  )
	  install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_RELWDBG_PATH}/${LIBNAME}.pdb
	    DESTINATION bin${GUCEF_RELWDBG_PATH}
		CONFIGURATIONS RelWithDebInfo
	  )
	endif ()
  endif ()
endfunction(GUCEF_config_lib)

# setup plugin build
function(GUCEF_config_plugin PLUGINNAME)
  GUCEF_config_common(${PLUGINNAME})
  GUCEF_deploy_data_files(${PLUGINNAME})
  if (GUCEF_STATIC)
    # add static prefix, if compiling static version
    set_target_properties(${PLUGINNAME} PROPERTIES OUTPUT_NAME ${PLUGINNAME}Static)

    if(GUCEF_BUILD_PLATFORM_IPHONE)
      set_target_properties(${PLUGINNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_THUMB_SUPPORT "NO")
      set_target_properties(${PLUGINNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_UNROLL_LOOPS "YES")
      set_target_properties(${PLUGINNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_PRECOMPILE_PREFIX_HEADER "YES")
      set_target_properties(${PLUGINNAME} PROPERTIES XCODE_ATTRIBUTE_GCC_PREFIX_HEADER "${GUCEF_SOURCE_DIR}/GUCEFMain/include/GUCEFStableHeaders.h")
    endif(GUCEF_BUILD_PLATFORM_IPHONE)
  else (GUCEF_STATIC)
    if (GUCEF_HIDDEN_VISIBILITY)
      # add the visibility flags of GCC and clang to shared library build
      set_target_properties(${PLUGINNAME} PROPERTIES COMPILE_FLAGS "${GUCEF_GCC_VISIBILITY_FLAGS}")
      # disable "lib" prefix on Unix
      set_target_properties(${PLUGINNAME} PROPERTIES PREFIX "")
	endif (GUCEF_HIDDEN_VISIBILITY)
  endif (GUCEF_STATIC)
  GUCEF_install_target(${PLUGINNAME} ${GUCEF_PLUGIN_PATH})

  if (GUCEF_INSTALL_PDB)
    # install debug pdb files
    if (GUCEF_STATIC)
	  install(FILES ${GUCEF_BINARY_DIR}/lib${GUCEF_LIB_DEBUG_PATH}/${PLUGINNAME}Static_d.pdb
	    DESTINATION lib${GUCEF_LIB_DEBUG_PATH}/opt
		CONFIGURATIONS Debug
	  )
	  install(FILES ${GUCEF_BINARY_DIR}/lib${GUCEF_LIB_RELWDBG_PATH}/${PLUGINNAME}Static.pdb
	    DESTINATION lib${GUCEF_LIB_RELWDBG_PATH}/opt
		CONFIGURATIONS RelWithDebInfo
	  )
	else ()
	  install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_DEBUG_PATH}/${PLUGINNAME}_d.pdb
	    DESTINATION bin${GUCEF_DEBUG_PATH}
		CONFIGURATIONS Debug
	  )
	  install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_RELWDBG_PATH}/${PLUGINNAME}.pdb
	    DESTINATION bin${GUCEF_RELWDBG_PATH}
		CONFIGURATIONS RelWithDebInfo
	  )
	endif ()
  endif ()
endfunction(GUCEF_config_plugin)

# setup GUCEF demo build
function(GUCEF_config_sample SAMPLENAME)
  # The PRODUCT_NAME target setting cannot contain underscores.  Just remove them
  # Known bug in Xcode CFBundleIdentifier processing rdar://6187020
  # Can cause an instant App Store rejection. Also, code signing will fail.
  #if (GUCEF_BUILD_PLATFORM_IPHONE)
#    string (REPLACE "_" "" SAMPLENAME ${SAMPLENAME})
  #endif()
  GUCEF_config_common(${SAMPLENAME})

  # set install RPATH for Unix systems
  if (UNIX AND GUCEF_FULL_RPATH)
    set_property(TARGET ${SAMPLENAME} APPEND PROPERTY
      INSTALL_RPATH ${CMAKE_INSTALL_PREFIX}/lib)
    set_property(TARGET ${SAMPLENAME} PROPERTY INSTALL_RPATH_USE_LINK_PATH TRUE)
  endif ()

  if (APPLE)
    # On OS X, create .app bundle
    set_property(TARGET ${SAMPLENAME} PROPERTY MACOSX_BUNDLE TRUE)

	if (GUCEF_BUILD_PLATFORM_IPHONE)
      set (GUCEF_SAMPLE_CONTENTS_PATH
        ${CMAKE_BINARY_DIR}/bin/$(CONFIGURATION)$(EFFECTIVE_PLATFORM_NAME)/$(PRODUCT_NAME).app)
      add_custom_command(TARGET ${SAMPLENAME} POST_BUILD
        COMMAND cp ARGS ${CMAKE_BINARY_DIR}/bin/*.cfg ${GUCEF_SAMPLE_CONTENTS_PATH}/
	    COMMAND /Developer/Library/PrivateFrameworks/DevToolsCore.framework/Resources/pbxcp -exclude .DS_Store -exclude CVS -exclude .svn -exclude 'CMakeLists.txt' -resolve-src-symlinks ${GUCEF_SOURCE_DIR}/Samples/Media ${GUCEF_SAMPLE_CONTENTS_PATH}/
	    COMMAND /Developer/Library/PrivateFrameworks/DevToolsCore.framework/Resources/pbxcp -exclude .DS_Store -exclude CVS -exclude .svn -exclude 'CMakeLists.txt' -resolve-src-symlinks ${GUCEF_SOURCE_DIR}/Samples/Common/misc/Icon.png ${GUCEF_SAMPLE_CONTENTS_PATH}/
	    COMMAND /Developer/Library/PrivateFrameworks/DevToolsCore.framework/Resources/pbxcp -exclude .DS_Store -exclude CVS -exclude .svn -exclude 'CMakeLists.txt' -resolve-src-symlinks ${GUCEF_SOURCE_DIR}/Samples/Common/misc/Default.png ${GUCEF_SAMPLE_CONTENTS_PATH}/
      )
	else ()
      # also, symlink frameworks so .app is standalone
      # NOTE: $(CONFIGURATION) is not resolvable at CMake run time, it's only
      # valid at build time (hence parenthesis rather than braces)
      set (GUCEF_SAMPLE_CONTENTS_PATH
        ${CMAKE_BINARY_DIR}/bin/$(CONFIGURATION)/${SAMPLENAME}.app/Contents)
      add_custom_command(TARGET ${SAMPLENAME} POST_BUILD
        COMMAND mkdir ARGS -p ${GUCEF_SAMPLE_CONTENTS_PATH}/Frameworks
        COMMAND ln ARGS -s -f ${CMAKE_BINARY_DIR}/lib/$(CONFIGURATION)/GUCEF.framework
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Frameworks/
        COMMAND ln ARGS -s -f ${CMAKE_SOURCE_DIR}/Dependencies/Cg.framework
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Frameworks/
        COMMAND ln ARGS -s -f ${CMAKE_SOURCE_DIR}/Dependencies/CEGUI.framework
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Frameworks/
      )
      # now cfg files
      add_custom_command(TARGET ${SAMPLENAME} POST_BUILD
        COMMAND mkdir ARGS -p ${GUCEF_SAMPLE_CONTENTS_PATH}/Resources
        COMMAND ln ARGS -s -f ${CMAKE_BINARY_DIR}/bin/plugins.cfg
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Resources/
        COMMAND ln ARGS -s -f ${CMAKE_BINARY_DIR}/bin/resources.cfg
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Resources/
        COMMAND ln ARGS -s -f ${CMAKE_BINARY_DIR}/bin/media.cfg
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Resources/
        COMMAND ln ARGS -s -f ${CMAKE_BINARY_DIR}/bin/quake3settings.cfg
          ${GUCEF_SAMPLE_CONTENTS_PATH}/Resources/
      )
    endif()
  endif (APPLE)

  if (GUCEF_INSTALL_SAMPLES)
    GUCEF_install_target(${SAMPLENAME} "")
    if (GUCEF_INSTALL_PDB)
      # install debug pdb files
      install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_DEBUG_PATH}/${SAMPLENAME}.pdb
        DESTINATION bin${GUCEF_DEBUG_PATH} CONFIGURATIONS Debug
        )
      install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_RELWDBG_PATH}/${SAMPLENAME}.pdb
        DESTINATION bin${GUCEF_RELWDBG_PATH} CONFIGURATIONS RelWithDebInfo
        )
    endif ()
  endif ()

endfunction(GUCEF_config_sample)

# The config files of an app or tool, <module dir>/config/<target>*.ini and <target>*.json, are copied next to its
# binary after each build: that is where the app looks for them ($MODULEDIR$). Other files in that dir, like examples
# in sub dirs, are left alone. A config file added later is picked up when CMake runs again
function(GUCEF_deploy_config_files TARGETNAME)
  file(GLOB _configFiles LIST_DIRECTORIES false
    "${CMAKE_CURRENT_SOURCE_DIR}/config/${TARGETNAME}*.ini"
    "${CMAKE_CURRENT_SOURCE_DIR}/config/${TARGETNAME}*.json"
    )
  if (_configFiles)
    add_custom_command(TARGET ${TARGETNAME} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_configFiles} $<TARGET_FILE_DIR:${TARGETNAME}>
      COMMENT "Copying the config files of ${TARGETNAME} next to it"
      VERBATIM
      )
  endif ()
endfunction(GUCEF_deploy_config_files)

# The dir the data files of the modules are copied to. A module finds them at run time at $MODULEDIR$/../data/<target>:
# next to the bin dir, <build dir>/data. A generator of several configurations (Visual Studio) puts the binaries one
# level deeper, in bin/<configuration>: there it is <build dir>/bin/data, which the configurations share
function(GUCEF_get_data_output_dir OUTPUTVAR)
  get_property(_isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
  if (_isMultiConfig)
    set(${OUTPUTVAR} "${GUCEF_BINARY_DIR}/bin/data" PARENT_SCOPE)
  else ()
    set(${OUTPUTVAR} "${GUCEF_BINARY_DIR}/data" PARENT_SCOPE)
  endif ()
endfunction(GUCEF_get_data_output_dir)

# The data files of a module, <module dir>/data, are copied to <data output dir>/<target>, see GUCEF_get_data_output_dir().
# The copy is a target of its own, <target>_DataFiles,
# that the module depends on and that depends on every data file: a change to a data file alone copies them again,
# without a rebuild of the module (a data file added or removed is found at build time, CONFIGURE_DEPENDS; the list of the
# files is a file of its own, as a removed file is not a change that a build tool sees)
function(GUCEF_deploy_data_files TARGETNAME)
  if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
    set_target_properties(${TARGETNAME} PROPERTIES GUCEF_DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
    file(GLOB_RECURSE _dataFiles LIST_DIRECTORIES false CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/data/*")
    GUCEF_get_data_output_dir(_dataOutputDir)
    set(_stamp "${CMAKE_CURRENT_BINARY_DIR}/${TARGETNAME}_DataFiles.stamp")
    set(_fileList "${CMAKE_CURRENT_BINARY_DIR}/${TARGETNAME}_DataFiles.txt")
    string(REPLACE ";" "\n" _fileListText "${_dataFiles}")
    file(GENERATE OUTPUT "${_fileList}" CONTENT "${_fileListText}\n")
    set(_deployScript "${GUCEF_SOURCE_DIR}/projects/CMake/Utils/GUCEFDeployDataFiles.cmake")
    add_custom_command(OUTPUT "${_stamp}"
      COMMAND ${CMAKE_COMMAND} "-DDATA_DIR=${CMAKE_CURRENT_SOURCE_DIR}/data" "-DOUTPUT_DIR=${_dataOutputDir}/${TARGETNAME}" -P "${_deployScript}"
      COMMAND ${CMAKE_COMMAND} -E touch "${_stamp}"
      DEPENDS ${_dataFiles} "${_fileList}" "${_deployScript}"
      COMMENT "Copying the data files of ${TARGETNAME} to the data dir"
      VERBATIM
      )
    add_custom_target(${TARGETNAME}_DataFiles DEPENDS "${_stamp}")
    add_dependencies(${TARGETNAME} ${TARGETNAME}_DataFiles)
    if (GUCEF_EXPORT_TARGET_PACKAGES)
      install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data/" DESTINATION "share/gucef/data/${TARGETNAME}")
    endif ()
  endif ()
endfunction(GUCEF_deploy_data_files)

# Collects the data dirs of a target and of the targets it links, directly or through others
function(GUCEF_collect_data_dirs TARGETNAME VISITEDVAR DATADIRSVAR)
  set(_visited ${${VISITEDVAR}})
  set(_dataDirs ${${DATADIRSVAR}})
  if (TARGET ${TARGETNAME} AND NOT "${TARGETNAME}" IN_LIST _visited)
    list(APPEND _visited ${TARGETNAME})
    get_target_property(_dataDir ${TARGETNAME} GUCEF_DATA_DIR)
    if (_dataDir)
      list(APPEND _dataDirs "${_dataDir}@/data/${TARGETNAME}")
    endif ()
    get_target_property(_linked ${TARGETNAME} LINK_LIBRARIES)
    if (_linked)
      foreach(_dependency ${_linked})
        GUCEF_collect_data_dirs(${_dependency} _visited _dataDirs)
      endforeach ()
    endif ()
  endif ()
  set(${VISITEDVAR} ${_visited} PARENT_SCOPE)
  set(${DATADIRSVAR} ${_dataDirs} PARENT_SCOPE)
endfunction(GUCEF_collect_data_dirs)

# A web app has no files next to it: the data of the modules it links is preloaded into its virtual file system at
# /data/<module>. Runs once every target is known, at the end of the configuration
function(GUCEF_preload_data_files TARGETNAME)
  set(_visited "")
  set(_dataDirs "")
  GUCEF_collect_data_dirs(${TARGETNAME} _visited _dataDirs)
  foreach(_dataDir ${_dataDirs})
    target_link_options(${TARGETNAME} PRIVATE "SHELL:--preload-file ${_dataDir}")
  endforeach ()
endfunction(GUCEF_preload_data_files)

# The data files an app or tool needs: those of the modules it links, on the web preloaded into the app. A web build that
# node runs (GUCEF_EMSCRIPTEN_LINK_NODE_FLAGS, the real file system) reads them where they are copied, as a native one does
function(GUCEF_deploy_app_data_files TARGETNAME)
  GUCEF_deploy_data_files(${TARGETNAME})
  if (EMSCRIPTEN AND NOT GUCEF_EMSCRIPTEN_LINK_NODE_FLAGS)
    # the arguments of a deferred call are evaluated when it runs: the target name is put in now
    cmake_language(EVAL CODE "cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]] CALL GUCEF_preload_data_files [[${TARGETNAME}]])")
  endif ()
endfunction(GUCEF_deploy_app_data_files)

# setup GUCEF tool build
function(GUCEF_config_tool TOOLNAME)
  GUCEF_config_common(${TOOLNAME})
  GUCEF_deploy_config_files(${TOOLNAME})
  GUCEF_deploy_app_data_files(${TOOLNAME})

  # set install RPATH for Unix systems
  if (UNIX AND GUCEF_FULL_RPATH)
    set_property(TARGET ${TOOLNAME} APPEND PROPERTY
      INSTALL_RPATH ${CMAKE_INSTALL_PREFIX}/lib)
    set_property(TARGET ${TOOLNAME} PROPERTY INSTALL_RPATH_USE_LINK_PATH TRUE)
  endif ()

  if (GUCEF_INSTALL_TOOLS)
    GUCEF_install_target(${TOOLNAME} "")
    if (GUCEF_INSTALL_PDB)
      # install debug pdb files
      install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_DEBUG_PATH}/${TOOLNAME}.pdb
        DESTINATION bin${GUCEF_DEBUG_PATH}
        CONFIGURATIONS Debug
        )
      install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_RELWDBG_PATH}/${TOOLNAME}.pdb
        DESTINATION bin${GUCEF_RELWDBG_PATH}
        CONFIGURATIONS RelWithDebInfo
        )
    endif ()
  endif ()

endfunction(GUCEF_config_tool)

# setup GUCEF tool build
function(GUCEF_config_app APPNAME)
  GUCEF_config_common(${APPNAME})
  GUCEF_deploy_config_files(${APPNAME})
  GUCEF_deploy_app_data_files(${APPNAME})

  # set install RPATH for Unix systems
  if (UNIX AND GUCEF_FULL_RPATH)
    set_property(TARGET ${APPNAME} APPEND PROPERTY
      INSTALL_RPATH ${CMAKE_INSTALL_PREFIX}/lib)
    set_property(TARGET ${APPNAME} PROPERTY INSTALL_RPATH_USE_LINK_PATH TRUE)
  endif ()

    GUCEF_install_target(${APPNAME} "")
    if (GUCEF_INSTALL_PDB)
      # install debug pdb files
      install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_DEBUG_PATH}/${APPNAME}.pdb
        DESTINATION bin${GUCEF_DEBUG_PATH}
        CONFIGURATIONS Debug
        )
      install(FILES ${GUCEF_BINARY_DIR}/bin${GUCEF_RELWDBG_PATH}/${APPNAME}.pdb
        DESTINATION bin${GUCEF_RELWDBG_PATH}
        CONFIGURATIONS RelWithDebInfo
        )
    endif ()

endfunction(GUCEF_config_app)

# Declares the include dirs a module offers to its dependents as usage requirements of its target, so they reach
# dependents in a build of the source tree and from an installed build alike. INCLUDE_DIRS are relative to BASE_DIR,
# which defaults to the current source dir, "." being BASE_DIR itself. With GUCEF_INSTALL_DEVELOPMENT_FILES the
# headers in these dirs are installed to include/<target>/<dir>, which is where the installed target points to.
function(GUCEF_module_usage TARGETNAME)
  cmake_parse_arguments(USAGE "" "BASE_DIR" "INCLUDE_DIRS" ${ARGN})
  if (NOT USAGE_BASE_DIR)
    set(USAGE_BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
  endif ()
  foreach (INCLUDE_DIR ${USAGE_INCLUDE_DIRS})
    if (INCLUDE_DIR STREQUAL ".")
      set(SOURCE_INCLUDE_DIR "${USAGE_BASE_DIR}")
      set(INSTALL_INCLUDE_DIR "include/${TARGETNAME}")
    else ()
      set(SOURCE_INCLUDE_DIR "${USAGE_BASE_DIR}/${INCLUDE_DIR}")
      set(INSTALL_INCLUDE_DIR "include/${TARGETNAME}/${INCLUDE_DIR}")
    endif ()
    target_include_directories(${TARGETNAME} INTERFACE
      $<BUILD_INTERFACE:${SOURCE_INCLUDE_DIR}>
      $<INSTALL_INTERFACE:${INSTALL_INCLUDE_DIR}>
    )
    if (GUCEF_INSTALL_DEVELOPMENT_FILES)
      install(DIRECTORY "${SOURCE_INCLUDE_DIR}/" DESTINATION "${INSTALL_INCLUDE_DIR}"
        FILES_MATCHING
          PATTERN "*.h" PATTERN "*.hh" PATTERN "*.hpp" PATTERN "*.hxx"
          PATTERN "*.inl" PATTERN "*.ipp" PATTERN "*.tcc" PATTERN "*.txx" PATTERN "*.inc"
      )
    endif ()
  endforeach ()
endfunction(GUCEF_module_usage)

# Connects a module to dependencies of which it only uses headers. HEADER_MODULES (modules of type
# HeaderIncludeLocation) become PUBLIC usage requirements. INCLUDE_ONLY_MODULES, library modules it does not link,
# lend it their include dirs PRIVATE. Only dependencies which are targets in this build are connected: in a build of
# the source tree a module already gets these include dirs through its include_directories, in a build of a single
# module the targets come from the packages of its dependencies.
function(GUCEF_module_uses TARGETNAME)
  cmake_parse_arguments(USES "" "" "HEADER_MODULES;INCLUDE_ONLY_MODULES" ${ARGN})
  if (USES_HEADER_MODULES)
    set_property(TARGET ${TARGETNAME} APPEND PROPERTY GUCEF_HEADER_MODULES ${USES_HEADER_MODULES})
  endif ()
  foreach (MODULE ${USES_HEADER_MODULES})
    if (TARGET ${MODULE})
      target_link_libraries(${TARGETNAME} PUBLIC ${MODULE})
    endif ()
  endforeach ()
  foreach (MODULE ${USES_INCLUDE_ONLY_MODULES})
    if (TARGET ${MODULE})
      target_include_directories(${TARGETNAME} PRIVATE $<TARGET_PROPERTY:${MODULE},INTERFACE_INCLUDE_DIRECTORIES>)
    endif ()
  endforeach ()
endfunction(GUCEF_module_uses)

# Installs the CMake package of a module: the export set of its target and a <target>Config.cmake which first finds
# the packages of the DEPENDENCIES and HEADER_DEPENDENCIES. HEADER_DEPENDENCIES are modules whose headers dependents
# need but which are no targets in this build: the config links their imported targets. Used by the generated module
# roots and by GUCEF_install_all_module_packages(), both with GUCEF_INSTALL_DEVELOPMENT_FILES.
function(GUCEF_install_module_package TARGETNAME)
  cmake_parse_arguments(PACKAGE "" "" "DEPENDENCIES;HEADER_DEPENDENCIES" ${ARGN})
  set_property(GLOBAL APPEND PROPERTY GUCEF_INSTALLED_PACKAGES ${TARGETNAME})
  set(CONFIG_CONTENT "include(CMakeFindDependencyMacro)\n")
  foreach (DEPENDENCY ${PACKAGE_DEPENDENCIES} ${PACKAGE_HEADER_DEPENDENCIES})
    string(APPEND CONFIG_CONTENT "find_dependency(${DEPENDENCY} CONFIG)\n")
  endforeach ()
  string(APPEND CONFIG_CONTENT "include(\"\${CMAKE_CURRENT_LIST_DIR}/${TARGETNAME}Targets.cmake\")\n")
  foreach (DEPENDENCY ${PACKAGE_HEADER_DEPENDENCIES})
    string(APPEND CONFIG_CONTENT "set_property(TARGET ${TARGETNAME} APPEND PROPERTY INTERFACE_LINK_LIBRARIES ${DEPENDENCY})\n")
  endforeach ()
  set(CONFIG_FILE "${CMAKE_CURRENT_BINARY_DIR}/gucef_packages/${TARGETNAME}Config.cmake")
  file(WRITE "${CONFIG_FILE}" "${CONFIG_CONTENT}")
  include(CMakePackageConfigHelpers)
  set(VERSION_FILE "${CMAKE_CURRENT_BINARY_DIR}/gucef_packages/${TARGETNAME}ConfigVersion.cmake")
  write_basic_package_version_file("${VERSION_FILE}" VERSION "${GUCEF_VERSION}" COMPATIBILITY SameMinorVersion)
  install(EXPORT ${TARGETNAME}Targets FILE ${TARGETNAME}Targets.cmake DESTINATION "lib/cmake/${TARGETNAME}")
  install(FILES "${CONFIG_FILE}" "${VERSION_FILE}" DESTINATION "lib/cmake/${TARGETNAME}")
  # the settings the packages were built with go with the common headers
  if (TARGETNAME STREQUAL "gucefHeaders" AND GUCEF_BUILDSETTINGS_HEADER)
    install(FILES "${GUCEF_BUILDSETTINGS_HEADER}" DESTINATION "include/${TARGETNAME}")
  endif ()
endfunction(GUCEF_install_module_package)

# Installs the CMake package of every library of a target build (GUCEF_EXPORT_TARGET_PACKAGES), so that the packages
# come from the same build as the binaries. Runs once every target is known, at the end of the configuration.
function(GUCEF_install_all_module_packages)
  get_property(_targets GLOBAL PROPERTY GUCEF_EXPORTABLE_TARGETS)
  get_property(_done GLOBAL PROPERTY GUCEF_INSTALLED_PACKAGES)
  if (NOT _targets)
    return()
  endif ()
  list(REMOVE_DUPLICATES _targets)
  set(_libraries "")
  foreach (_target ${_targets})
    get_target_property(_type ${_target} TYPE)
    if (NOT _type STREQUAL "EXECUTABLE")
      list(APPEND _libraries ${_target})
    endif ()
  endforeach ()
  foreach (_target ${_libraries})
    list(FIND _done ${_target} _found)
    if (NOT _found EQUAL -1)
      continue()
    endif ()
    get_target_property(_linked ${_target} LINK_LIBRARIES)
    get_target_property(_interface ${_target} INTERFACE_LINK_LIBRARIES)
    set(_dependencies "")
    foreach (_library ${_linked} ${_interface})
      list(FIND _libraries "${_library}" _found)
      if (NOT _found EQUAL -1 AND NOT _library STREQUAL _target)
        list(APPEND _dependencies ${_library})
      endif ()
    endforeach ()
    get_target_property(_headerModules ${_target} GUCEF_HEADER_MODULES)
    if (NOT _headerModules)
      set(_headerModules "")
    endif ()
    # every module has the common headers on its include path, see GUCEFBuildSetup.cmake
    set(_headerDependencies "")
    foreach (_module gucefHeaders ${_headerModules})
      if (NOT TARGET ${_module})
        list(APPEND _headerDependencies ${_module})
      endif ()
    endforeach ()
    list(REMOVE_DUPLICATES _headerDependencies)
    if (_dependencies)
      list(REMOVE_DUPLICATES _dependencies)
    endif ()
    GUCEF_install_module_package(${_target} DEPENDENCIES ${_dependencies} HEADER_DEPENDENCIES ${_headerDependencies})
  endforeach ()
endfunction(GUCEF_install_all_module_packages)

# Sets RESULT_VAR to TRUE when CMAKE_CXX_STANDARD asks for a C++ standard below MIN_CPP_STANDARD, else to FALSE.
# Standards are given by their short name: 98, 03, 11, 14, 17, 20, 23 ... Without CMAKE_CXX_STANDARD the compiler
# default is used and the result is FALSE.
function(GUCEF_cpp_standard_is_below MIN_CPP_STANDARD RESULT_VAR)
  set(${RESULT_VAR} FALSE PARENT_SCOPE)
  if (NOT CMAKE_CXX_STANDARD OR NOT MIN_CPP_STANDARD)
    return()
  endif ()
  foreach (STANDARD_VAR CMAKE_CXX_STANDARD MIN_CPP_STANDARD)
    set(STANDARD_YEAR "${${STANDARD_VAR}}")
    if (STANDARD_YEAR GREATER_EQUAL 90)
      math(EXPR STANDARD_YEAR "1900 + ${STANDARD_YEAR}")
    else ()
      math(EXPR STANDARD_YEAR "2000 + ${STANDARD_YEAR}")
    endif ()
    set(${STANDARD_VAR}_YEAR ${STANDARD_YEAR})
  endforeach ()
  if (CMAKE_CXX_STANDARD_YEAR LESS MIN_CPP_STANDARD_YEAR)
    set(${RESULT_VAR} TRUE PARENT_SCOPE)
  endif ()
endfunction(GUCEF_cpp_standard_is_below)

# Fails the configuration when CMAKE_CXX_STANDARD asks for a C++ standard below MIN_CPP_STANDARD, the minimum C++ standard
# the module and the modules it depends on need.
# Used by the generated module roots: a build for a given C++ standard should not silently build at a higher one.
function(GUCEF_check_min_cpp_standard TARGETNAME MIN_CPP_STANDARD)
  GUCEF_cpp_standard_is_below("${MIN_CPP_STANDARD}" STANDARD_TOO_LOW)
  if (STANDARD_TOO_LOW)
    message(FATAL_ERROR "${TARGETNAME} needs at least C++${MIN_CPP_STANDARD} but CMAKE_CXX_STANDARD is ${CMAKE_CXX_STANDARD}")
  endif ()
endfunction(GUCEF_check_min_cpp_standard)

# Stands in for a module which is not built because CMAKE_CXX_STANDARD is below MIN_CPP_STANDARD, the minimum C++
# standard the module and the modules it depends on need. The GUCEF modules of one build share an ABI which depends on
# the C++ standard, so the module is not built with a raised standard. The empty target keeps dependencies on the
# module as a runtime plugin resolvable; modules linking it have the same or a higher minimum and are skipped as well.
function(GUCEF_add_skipped_module TARGETNAME MIN_CPP_STANDARD)
  message(STATUS "Skipping ${TARGETNAME}: it needs at least C++${MIN_CPP_STANDARD} and CMAKE_CXX_STANDARD is ${CMAKE_CXX_STANDARD}")
  add_custom_target(${TARGETNAME})
  set_property(GLOBAL APPEND PROPERTY GUCEF_SKIPPED_MODULES ${TARGETNAME})
endfunction(GUCEF_add_skipped_module)

######################################################################
# Modules from source or from packages
#
# The targets of a repository that builds on GUCEF add their modules with GUCEF_add_module() and then call
# GUCEF_resolve_modules(). The cache variables below choose where each module of another repository comes from:
#   GUCEF_DEPENDENCIES    SOURCE: every module is built from source. PACKAGES: modules are imported from their
#                         packages (CMake config packages, found with GUCEF_PACKAGE_PREFIX or CMAKE_PREFIX_PATH)
#   GUCEF_SOURCE_MODULES  with PACKAGES: modules to build from source anyway. Every module that depends on one of
#                         them, directly or not, is built from source too, so that nothing compiled against other
#                         headers is linked
#   GUCEF_PACKAGE_PREFIX  the dirs the packages are unpacked in
######################################################################

# Include dirs of another module: those of its package when the module is imported from one, else the given source dirs.
# A module is imported from a package in a build of a target (GUCEF_PACKAGED_MODULES) and in a build of a single module
# (an imported target found with find_package). The include dirs of an imported target which is linked come as system
# include dirs, after the others: taking them here keeps them in the order of the modules, as in a build from source,
# where headers of modules with the same file name (md5.h) are found in that order
function(GUCEF_dependency_include_directories MODULE)
  get_property(_packaged GLOBAL PROPERTY GUCEF_PACKAGED_MODULES)
  list(FIND _packaged "${MODULE}" _found)
  set(_imported FALSE)
  if (NOT _found EQUAL -1)
    set(_imported TRUE)
  elseif (TARGET ${MODULE})
    get_target_property(_isImported ${MODULE} IMPORTED)
    if (_isImported)
      set(_imported TRUE)
    endif ()
  endif ()
  if (_imported)
    include_directories($<TARGET_PROPERTY:${MODULE},INTERFACE_INCLUDE_DIRECTORIES>)
    return()
  endif ()
  include_directories(${ARGN})
endfunction(GUCEF_dependency_include_directories)

# Declares a module of the target. LOCAL: a module of the repository of the target, always built from source.
# HEADERS: a module of headers only. DEPENDS: the modules it needs for building.
function(GUCEF_add_module MODULE MODULEDIR)
  cmake_parse_arguments(ARG "LOCAL;HEADERS" "" "DEPENDS" ${ARGN})
  set_property(GLOBAL APPEND PROPERTY GUCEF_DECLARED_MODULES ${MODULE})
  set_property(GLOBAL PROPERTY GUCEF_MODULE_${MODULE}_DIR "${MODULEDIR}")
  set_property(GLOBAL PROPERTY GUCEF_MODULE_${MODULE}_LOCAL ${ARG_LOCAL})
  set_property(GLOBAL PROPERTY GUCEF_MODULE_${MODULE}_HEADERS ${ARG_HEADERS})
  set_property(GLOBAL PROPERTY GUCEF_MODULE_${MODULE}_DEPENDS ${ARG_DEPENDS})
endfunction(GUCEF_add_module)

# Decides for every declared module whether it is built from source, into SOURCEVAR, or imported, into PACKAGEDVAR
function(GUCEF_plan_modules SOURCEVAR PACKAGEDVAR)
  get_property(_modules GLOBAL PROPERTY GUCEF_DECLARED_MODULES)
  if (_modules)
    list(REMOVE_DUPLICATES _modules)
  endif ()
  string(TOUPPER "${GUCEF_DEPENDENCIES}" _mode)
  if (_mode STREQUAL "SOURCE")
    set(${SOURCEVAR} ${_modules} PARENT_SCOPE)
    set(${PACKAGEDVAR} "" PARENT_SCOPE)
    return()
  endif ()
  if (NOT _mode STREQUAL "PACKAGES")
    message(FATAL_ERROR "GUCEF_DEPENDENCIES is '${GUCEF_DEPENDENCIES}', it has to be SOURCE or PACKAGES")
  endif ()

  # the modules of other repositories that are built from source: those asked for and everything depending on them
  set(_overridden "")
  foreach (_module ${GUCEF_SOURCE_MODULES})
    list(FIND _modules ${_module} _found)
    if (_found EQUAL -1)
      message(STATUS "GUCEF_SOURCE_MODULES: this target has no module ${_module}")
    else ()
      list(APPEND _overridden ${_module})
    endif ()
  endforeach ()
  set(_changed TRUE)
  while (_changed)
    set(_changed FALSE)
    foreach (_module ${_modules})
      get_property(_local GLOBAL PROPERTY GUCEF_MODULE_${_module}_LOCAL)
      list(FIND _overridden ${_module} _found)
      if (_found EQUAL -1 AND NOT _local)
        get_property(_depends GLOBAL PROPERTY GUCEF_MODULE_${_module}_DEPENDS)
        foreach (_dependency ${_depends})
          list(FIND _overridden ${_dependency} _found)
          if (NOT _found EQUAL -1)
            message(STATUS "GUCEF: ${_module} is built from source since it depends on ${_dependency}")
            list(APPEND _overridden ${_module})
            set(_changed TRUE)
            break()
          endif ()
        endforeach ()
      endif ()
    endforeach ()
  endwhile ()

  set(_source "")
  set(_packaged "")
  foreach (_module ${_modules})
    get_property(_local GLOBAL PROPERTY GUCEF_MODULE_${_module}_LOCAL)
    list(FIND _overridden ${_module} _found)
    if (_local OR NOT _found EQUAL -1)
      list(APPEND _source ${_module})
    else ()
      list(APPEND _packaged ${_module})
    endif ()
  endforeach ()
  set(${SOURCEVAR} ${_source} PARENT_SCOPE)
  set(${PACKAGEDVAR} ${_packaged} PARENT_SCOPE)
endfunction(GUCEF_plan_modules)

# Imports the modules that come from packages and records them in the GUCEF_PACKAGED_MODULES property
function(GUCEF_import_modules)
  # packages hold optimized builds with their debug symbols, they serve Debug builds as well
  set(CMAKE_MAP_IMPORTED_CONFIG_DEBUG "Debug;RelWithDebInfo;Release")
  set(CMAKE_MAP_IMPORTED_CONFIG_MINSIZEREL "MinSizeRel;RelWithDebInfo;Release")
  set(CMAKE_MAP_IMPORTED_CONFIG_RELEASE "Release;RelWithDebInfo")
  set(_searchArgs "")
  if (GUCEF_PACKAGE_PREFIX)
    list(INSERT CMAKE_PREFIX_PATH 0 ${GUCEF_PACKAGE_PREFIX})
    set(_searchArgs PATHS ${GUCEF_PACKAGE_PREFIX} NO_DEFAULT_PATH)
  endif ()

  # the find_dependency() calls of packaged modules have to bind to the module which is built here
  set(_redirects "${CMAKE_BINARY_DIR}/_gucef_redirects")
  foreach (_module ${ARGV})
    list(FIND GUCEF_PLAN_PACKAGED ${_module} _found)
    if (_found EQUAL -1)
      file(WRITE "${_redirects}/${_module}Config.cmake" "# ${_module} is built from source in this build\n")
      set(${_module}_DIR "${_redirects}" CACHE PATH "Built from source" FORCE)
    else ()
      unset(${_module}_DIR CACHE)
    endif ()
  endforeach ()

  set(_imported "")
  foreach (_module ${GUCEF_PLAN_PACKAGED})
    get_property(_headers GLOBAL PROPERTY GUCEF_MODULE_${_module}_HEADERS)
    get_property(_dir GLOBAL PROPERTY GUCEF_MODULE_${_module}_DIR)
    find_package(${_module} CONFIG QUIET ${_searchArgs})
    if (TARGET ${_module})
      list(APPEND _imported ${_module})
      get_target_property(_tag ${_module} INTERFACE_GUCEF_ABI_TAG)
      if (_tag AND GUCEF_ABI_TAG AND NOT _tag STREQUAL GUCEF_ABI_TAG)
        message(FATAL_ERROR "The package of ${_module} was built with other settings than this build (ABI tag ${_tag}, "
          "this build has ${GUCEF_ABI_TAG}: ${GUCEF_ABI_SETTINGS}). Use the same settings or GUCEF_DEPENDENCIES=SOURCE.")
      endif ()
      GUCEF_deploy_packaged_module(${_module})
    elseif (NOT _headers OR NOT EXISTS "${_dir}")
      # run it again to have CMake say why
      find_package(${_module} CONFIG ${_searchArgs})
      message(FATAL_ERROR "No usable package of ${_module}. Fetch the packages (see GUCEF_PACKAGE_PREFIX), "
        "or add it to GUCEF_SOURCE_MODULES to build it from source.")
    endif ()
  endforeach ()
  set_property(GLOBAL PROPERTY GUCEF_PACKAGED_MODULES ${_imported})
endfunction(GUCEF_import_modules)

# Puts what a module loads at runtime where a build from source has it: the binary in lib/ of the build dir, which is
# where plugins are looked for, and the data files where GUCEF_get_data_output_dir() says
function(GUCEF_deploy_packaged_module MODULE)
  get_target_property(_type ${MODULE} TYPE)
  if (UNIX AND (_type STREQUAL "SHARED_LIBRARY" OR _type STREQUAL "MODULE_LIBRARY"))
    get_target_property(_configurations ${MODULE} IMPORTED_CONFIGURATIONS)
    if (_configurations)
      list(GET _configurations 0 _configuration)
      get_target_property(_location ${MODULE} IMPORTED_LOCATION_${_configuration})
      if (_location AND EXISTS "${_location}")
        get_filename_component(_fileName "${_location}" NAME)
        # a versioned library is known by the name without the version too
        string(REGEX REPLACE "(\\.so)\\..*$" "\\1" _plainName "${_fileName}")
        file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
        file(CREATE_LINK "${_location}" "${CMAKE_BINARY_DIR}/lib/${_fileName}" SYMBOLIC)
        if (NOT _plainName STREQUAL _fileName)
          file(CREATE_LINK "${_location}" "${CMAKE_BINARY_DIR}/lib/${_plainName}" SYMBOLIC)
        endif ()
      endif ()
    endif ()
  endif ()
  # the config package is in <prefix>/lib/cmake/<module>
  if (${MODULE}_DIR)
    set(_data "${${MODULE}_DIR}/../../../share/gucef/data/${MODULE}")
    if (IS_DIRECTORY "${_data}")
      GUCEF_get_data_output_dir(_dataOutputDir)
      file(COPY "${_data}" DESTINATION "${_dataOutputDir}")
    endif ()
  endif ()
endfunction(GUCEF_deploy_packaged_module)

# Takes every declared module from source or from its package. A macro so that the modules built from source are added
# in the scope of the caller, as add_subdirectory() calls in the target would be.
macro(GUCEF_resolve_modules)
  GUCEF_plan_modules(GUCEF_PLAN_SOURCE GUCEF_PLAN_PACKAGED)
  if (GUCEF_PLAN_PACKAGED)
    GUCEF_import_modules(${GUCEF_PLAN_SOURCE} ${GUCEF_PLAN_PACKAGED})
  endif ()
  foreach (_gucef_module ${GUCEF_PLAN_SOURCE})
    get_property(_gucef_headers GLOBAL PROPERTY GUCEF_MODULE_${_gucef_module}_HEADERS)
    get_property(_gucef_dir GLOBAL PROPERTY GUCEF_MODULE_${_gucef_module}_DIR)
    if (NOT _gucef_headers)
      if (NOT EXISTS "${_gucef_dir}/CMakeLists.txt")
        message(FATAL_ERROR "${_gucef_module} has to be built from source but there is no source at ${_gucef_dir}. "
          "Set GUCEF_HOME to a GUCEF checkout.")
      endif ()
      add_subdirectory("${_gucef_dir}" "${CMAKE_BINARY_DIR}/${_gucef_module}")
    endif ()
  endforeach ()
endmacro(GUCEF_resolve_modules)
