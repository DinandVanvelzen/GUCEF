if ( WIN32 )
  # Compile AssetWorkbench.rc directly so long C/C++ include lists never trigger rc.exe RC1107
  set( AW_RES_FILE "${CMAKE_CURRENT_BINARY_DIR}/AssetWorkbench.res" )
  add_custom_command(
    OUTPUT "${AW_RES_FILE}"
    COMMAND "${CMAKE_RC_COMPILER}" /nologo /fo "${AW_RES_FILE}" "${CMAKE_CURRENT_SOURCE_DIR}/src/mswin/AssetWorkbench.rc"
    DEPENDS
      "${CMAKE_CURRENT_SOURCE_DIR}/src/mswin/AssetWorkbench.rc"
      "${CMAKE_CURRENT_SOURCE_DIR}/resources/mswin/AssetWorkbench.ico"
    COMMENT "Compiling Windows resources for ${TARGETNAME}"
  )
  set_source_files_properties( "${AW_RES_FILE}" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE )
  target_sources( ${TARGETNAME} PRIVATE "${AW_RES_FILE}" )
endif()
