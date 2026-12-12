# Android.cmake - Thin wrapper delegating to the NDK's official toolchain
#
# The NDK is taken from, in this order: ANDROID_NDK_ROOT (CMake variable or environment), ANDROID_NDK_HOME
# (environment), $ANDROID_HOME/ndk/<ndkVersion> where ndkVersion is the one pinned in projects/Android/versions.properties.
# projects/Android/install-android-sdk.sh installs it and writes the environment file the scripts of that directory use.
#
# Set ANDROID_ABI, ANDROID_PLATFORM and ANDROID_STL before including, or rely on the defaults set here
# (arm64-v8a, android-26 and c++_shared). The CMake preset (_comp-Android-*) sets these for you.

if(NOT DEFINED ANDROID_NDK_ROOT)
    if(DEFINED ENV{ANDROID_NDK_ROOT})
        set(ANDROID_NDK_ROOT "$ENV{ANDROID_NDK_ROOT}")
    elseif(DEFINED ENV{ANDROID_NDK_HOME})
        set(ANDROID_NDK_ROOT "$ENV{ANDROID_NDK_HOME}")
    else()
        set(_gucef_android_home "")
        if(DEFINED ENV{ANDROID_HOME})
            set(_gucef_android_home "$ENV{ANDROID_HOME}")
        elseif(DEFINED ENV{HOME})
            set(_gucef_android_home "$ENV{HOME}/Android/Sdk")
        endif()
        set(_gucef_versions_file "${CMAKE_CURRENT_LIST_DIR}/../Android/versions.properties")
        if(_gucef_android_home AND EXISTS "${_gucef_versions_file}")
            file(STRINGS "${_gucef_versions_file}" _gucef_ndk_line REGEX "^ndkVersion=")
            string(REGEX REPLACE "^ndkVersion=" "" _gucef_ndk_version "${_gucef_ndk_line}")
            if(_gucef_ndk_version AND EXISTS "${_gucef_android_home}/ndk/${_gucef_ndk_version}")
                set(ANDROID_NDK_ROOT "${_gucef_android_home}/ndk/${_gucef_ndk_version}")
            endif()
        endif()
        if(NOT DEFINED ANDROID_NDK_ROOT)
            message(FATAL_ERROR "The Android NDK was not found. Set ANDROID_NDK_ROOT (or ANDROID_NDK_HOME) to its root "
                "directory, or run projects/Android/install-android-sdk.sh and source the environment file it writes.")
        endif()
    endif()
endif()

if(NOT DEFINED ANDROID_ABI)
    set(ANDROID_ABI "arm64-v8a" CACHE STRING "Android ABI to target" FORCE)
endif()

if(NOT DEFINED ANDROID_PLATFORM)
    set(ANDROID_PLATFORM "android-26" CACHE STRING "Minimum Android API level" FORCE)
endif()

# One C++ runtime shared by all modules, which are all shared libraries
if(NOT DEFINED ANDROID_STL)
    set(ANDROID_STL "c++_shared" CACHE STRING "Android C++ runtime" FORCE)
endif()

include("${ANDROID_NDK_ROOT}/build/cmake/android.toolchain.cmake")
