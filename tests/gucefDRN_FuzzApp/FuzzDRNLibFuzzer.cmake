# Builds gucefDRN_FuzzApp as a libFuzzer program, with the address and undefined behaviour sanitizers in everything.
# Include it in a configuration of its own with clang, through CMAKE_PROJECT_INCLUDE: see README.md
# included after every project() of the configuration: once is enough
include_guard( GLOBAL )

if ( NOT CMAKE_CXX_COMPILER MATCHES "clang" )
    message( FATAL_ERROR "libFuzzer comes with clang: configure with -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++" )
endif()

add_compile_options( -g -fno-omit-frame-pointer -fsanitize=fuzzer-no-link,address,undefined -fno-sanitize-recover=undefined )
add_link_options( -fsanitize=address,undefined )

# the target exists once the directory of the whole configuration is read
function( gucef_drn_fuzzapp_use_libfuzzer )
    if ( TARGET gucefDRN_FuzzApp )
        target_link_options( gucefDRN_FuzzApp PRIVATE -fsanitize=fuzzer )
        target_compile_definitions( gucefDRN_FuzzApp PRIVATE GUCEF_DRN_FUZZAPP_LIBFUZZER GUCEF_DRN_FUZZAPP_ASAN )
    endif()
endfunction()
cmake_language( DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL gucef_drn_fuzzapp_use_libfuzzer )
