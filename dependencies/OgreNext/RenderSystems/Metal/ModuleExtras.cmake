# The compiler settings of the Objective-C++ sources of the Metal render system, included by GUCEF_config_common() with TARGETNAME set to
# the module. The flags of ModuleInfo.xml are for C and C++ only. The sources stop the compile without automatic reference counting.

if ( APPLE )
  target_compile_options( ${TARGETNAME} PRIVATE $<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc> $<$<COMPILE_LANGUAGE:OBJCXX>:-fvisibility=hidden> $<$<COMPILE_LANGUAGE:OBJCXX>:-fvisibility-inlines-hidden> )
  target_link_options( ${TARGETNAME} PRIVATE -fobjc-arc )
endif ()
