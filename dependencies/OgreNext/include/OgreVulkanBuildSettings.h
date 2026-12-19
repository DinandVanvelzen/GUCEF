#ifndef GUCEF_OGRENEXT_OGREVULKANBUILDSETTINGS_H
#define GUCEF_OGRENEXT_OGREVULKANBUILDSETTINGS_H

/* Build configuration of the OgreNext Vulkan render system in this code base.
   This is the equivalent of the OgreVulkanBuildSettings.h which the upstream CMake build generates from
   CMake/Templates/OgreVulkanBuildSettings.h.in (OgreNext branch v3-0, commit 4c97d03a2c2b94281013d5ba6124dbd7ec375ebd).
   One file serves all platforms.

   OgreVulkanPrerequisites.h includes this file after OgrePrerequisites.h, so OGRE_PLATFORM is defined here. */

#include "OgrePlatform.h"

/* The window that has no operating system window: render to a texture, for tools and tests. It is turned on for every
   platform. Whether the render system starts on a machine without a Vulkan device is not part of this setting. */
#define OGRE_VULKAN_WINDOW_NULL

#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
#   define OGRE_VULKAN_WINDOW_WIN32
#elif OGRE_PLATFORM == OGRE_PLATFORM_ANDROID
#   define OGRE_VULKAN_WINDOW_ANDROID
#elif OGRE_PLATFORM == OGRE_PLATFORM_LINUX
#   define OGRE_VULKAN_WINDOW_XCB
#endif

#endif /* GUCEF_OGRENEXT_OGREVULKANBUILDSETTINGS_H ? */
