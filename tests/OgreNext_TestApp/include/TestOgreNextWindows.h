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


#ifndef GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTWINDOWS_H
#define GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTWINDOWS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  The cases of the windows of the GL3Plus and Vulkan render systems on native windows that the application provides,
 *  and of the windows that need no native window (headless EGL, the Vulkan null window). Each case runs in a process of
 *  its own, this test application started again with HelperEnvironmentVariable set to "window-<name>": a process of its
 *  own has a Root and a render system of its own, and a driver that crashes only fails its case.
 *  The helper reports what it checks as lines of its log file ("CHECK <id> PASS|FAIL <text>", "FACT <text>",
 *  "SKIP <reason>"), which the case reads.
 *
 *  The cases that make windows on an X server need GUCEF_TEST_X11_WINDOWS=1 and a DISPLAY that names a server for tests
 *  (Xvfb, with the GLX and XTEST extensions); the Vulkan cases need the lavapipe software driver (lvp_icd.json) and the
 *  headless cases a Mesa EGL. GUCEF_TEST_RENDER_GPU=0 skips all of them. A case that lacks its driver, display or library
 *  is skipped with a log line that says what is missing.
 *
 *  The stand-in for a window of the gucefGUI window backend XWinGL without a graphics API is made by CX11StandInWindow
 *  and the input events go through the input driver plug-in inputdriverXWINMSG, which the XTEST extension feeds.
 *
 *  GL1 GL3Plus GLX child window of the native window: parameters, own X connection, a frame cleared and presented, depth
 *      and stencil formats, the native window outlives the render window
 *  GL2 pointer and key events reach the input driver through the GLX child that covers the native window
 *  GL3 resize of the native window: requestResolution resizes the child; the render target follows only after the window
 *      event pump of OgreNext or a call of windowMovedOrResized
 *  GL4 GL3Plus with no display: the GLX interface is not offered, the headless EGL interface is selected and makes a window
 *  GL5 GL3Plus headless EGL: a window without a display, a frame, the pixels, the size after requestResolution
 *  VK1 Vulkan on the native window (SDL2x11): no child window, a frame, the pixels in the X window, the handle struct
 *      is not read after creation, resize by windowMovedOrResized, the native window outlives the render window
 *  VK2 pointer and key events reach the input driver through the Vulkan window
 *  VK3 a native window whose size differs from the requested size: the swap chain takes the size of the native window
 *  VK4 the Vulkan null window: a window without a display, a frame, the pixels, the size is fixed by the creation
 *  VK5 a null window and an xcb window in one Root
 */
void
PerformWindowTests( void );

/**
 *  The helper process of the window cases.
 *  @param mode     "window-" followed by gl-glx, gl-glx-input, gl-glx-resize, gl-nodisplay, gl-egl, vk-xcb, vk-xcb-input,
 *                  vk-xcb-size, vk-null or vk-mixed
 *  @return the exit code of the process: 0 for a pass, 3 for a failure, 6 when the machine lacks what the case needs
 */
int
RunWindowHelper( const GUCEF::CORE::CString& mode );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTWINDOWS_H ? */
