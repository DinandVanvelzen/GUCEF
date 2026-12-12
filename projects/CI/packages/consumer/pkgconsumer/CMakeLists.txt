# The module that consumes gucefCORE: a program that prints which GUCEF libraries it has loaded
set( MODULE_NAME pkgconsumer )
add_executable( ${MODULE_NAME} main.cpp )
target_link_libraries( ${MODULE_NAME} PUBLIC gucefCORE gucefMT )
add_dependencies( ${MODULE_NAME} gucefCORE gucefMT )
GUCEF_dependency_include_directories( gucefHeaders ../../common/include )
GUCEF_dependency_include_directories( gucefCORE ../gucefCORE/include ../gucefCORE/include/c_api ../gucefCORE/include/linux )
GUCEF_dependency_include_directories( gucefMT ../gucefMT/include )
GUCEF_config_tool( ${MODULE_NAME} )
