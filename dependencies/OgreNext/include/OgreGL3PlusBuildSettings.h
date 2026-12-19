#ifndef GUCEF_OGRENEXT_OGREGL3PLUSBUILDSETTINGS_H
#define GUCEF_OGRENEXT_OGREGL3PLUSBUILDSETTINGS_H

/* Build configuration of the OgreNext GL3Plus render system in this code base.
   This is the equivalent of the OgreGL3PlusBuildSettings.h which the upstream CMake build generates from
   CMake/Templates/OgreGL3PlusBuildSettings.h.in (OgreNext branch v3-0, commit 4c97d03a2c2b94281013d5ba6124dbd7ec375ebd).
   One file serves all platforms.

   OgreGL3PlusPrerequisites.h includes this file after OgrePrerequisites.h, so OGRE_PLATFORM is defined here.

   The render system always builds the switchable support (src/windowing/OgreGlSwitchableSupport.cpp), which offers every
   windowing interface that is defined here as a choice of the render system configuration option. */

#include "OgrePlatform.h"

#if OGRE_PLATFORM == OGRE_PLATFORM_WIN32
/* Windows: WGL. */
#   define OGRE_GLSUPPORT_USE_WGL
#elif OGRE_PLATFORM == OGRE_PLATFORM_LINUX
/* Linux: GLX with an X server, and EGL with a pbuffer for rendering without one (tests, headless tools). */
#   define OGRE_GLSUPPORT_USE_GLX
#   define OGRE_GLSUPPORT_USE_EGL_HEADLESS
#endif

/* OGRE_GLSUPPORT_USE_COCOA is not defined: GL3Plus with Cocoa is not built. */

#endif /* GUCEF_OGRENEXT_OGREGL3PLUSBUILDSETTINGS_H ? */
