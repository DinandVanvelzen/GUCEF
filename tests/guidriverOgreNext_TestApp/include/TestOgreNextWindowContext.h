/*
 *  guidriverOgreNext_TestApp: Test application for the window backend OgreNext (guidriverOgreNext)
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

#ifndef GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTWINDOWCONTEXT_H
#define GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTWINDOWCONTEXT_H

/**
 *  The tests of the window context of the backend OgreNext on real windows: windows of the X server of DISPLAY (Xvfb,
 *  GUCEF_TEST_X11_WINDOWS=1) when there is one, or headless windows when there is no display, each with the render
 *  systems GL3Plus and Vulkan that can draw on this system. Window creation, resize and close, the order of a frame,
 *  the activation of the line before each entry that can reach the render system, the workspaces of several windows
 *  and the capture of a frame.
 */
void PerformOgreNextWindowContextTests( void );

/**
 *  The tests above with OpenGL on a driver without indirect draws, and on one without base instances as well: the
 *  application runs itself with what Mesa takes for that. Skipped with a driver other than Mesa.
 */
void PerformOgreNextDrawPathTests( void );

#endif /* GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTWINDOWCONTEXT_H ? */
