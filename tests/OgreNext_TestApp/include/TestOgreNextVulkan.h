/*
 *  OgreNext_TestApp: Smoke test of the OgreNext modules of GUCEF
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */


#ifndef GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTVULKAN_H
#define GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTVULKAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreNextTest_CEnvironment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The cases of the Vulkan render system. Each runs in a process of its own: this test application started again with
 *  the environment variable HelperEnvironmentVariable set, which makes it call RunVulkanHelper() instead of the cases.
 *  A process of its own has a Root of its own, a Vulkan loader whose environment the case sets, and in the case of V3 a
 *  file system view without the Vulkan loader.
 *
 *  V1: the plug-in loads as an optional plug-in, the render system with the NULL window initialises on the lavapipe
 *      software driver, a GLSL fragment program compiles through glslang and the driver takes the SPIR-V. A program with
 *      a syntax error does not compile. Skipped when no lavapipe driver is installed.
 *  V2: the loader is pointed at a driver manifest that does not exist. Loading the plug-in as an optional plug-in does
 *      not crash and the Root shuts down cleanly. The loader fails the instance or reports no device, both pass.
 *  V3: no Vulkan loader. Loading the plug-in as an optional plug-in logs that the loader could not be loaded, does not
 *      crash and registers no render system. The process runs in a private mount namespace in which the loader file is
 *      replaced by an empty one (Linux, needs unprivileged user namespaces and the unshare program). The case is skipped,
 *      with a log line that says why, when that cannot be set up and the machine has a loader.
 *  The cases need only the plug-in library and this test application, not the Root of the other cases.
 */
void
PerformVulkanTests( void );

/**
 *  The helper process of the Vulkan cases.
 *  @param mode     vulkan-v1, vulkan-v2 or vulkan-v3
 *  @return the exit code of the process: 0 for a pass, 3 for a failure, 4 when V3 found a Vulkan loader
 */
int
RunVulkanHelper( const GUCEF::CORE::CString& mode );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTVULKAN_H ? */
