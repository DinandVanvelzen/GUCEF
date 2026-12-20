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

#ifndef GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTGUIMATERIAL_H
#define GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTGUIMATERIAL_H

/**
 *  The tests of the GUI material of the backend OgreNext (COgreNextGuiMaterial) on real windows and render systems: quads
 *  of both blend modes, a texture, the scissor, the stencil clip mask that survives a scissor change, the translation and
 *  the transform, an indirect buffer that grows inside a frame, and a second frame that makes nothing new. The pictures
 *  are read back from the window and compared pixel by pixel.
 *
 *  The cases run inside the window systems of the window context tests, with the Root of one render system.
 *
 *  @param rendererName     "OpenGL" or "Vulkan"
 *  @param label            the label of the window system, for the names of the test cases
 *  @param ready            whether the window systems are set up; the cases are skipped otherwise
 *  @param reason           why the window systems are not set up
 *  @param offscreen        windows without a platform window
 */
void PerformOgreNextGuiMaterialCases( const char* rendererName, const char* label, bool ready, const char* reason, bool offscreen );

/**
 *  The case of a window with several samples per pixel, on running systems without a window: with OpenGL on GLX every
 *  window has the framebuffer configuration of the first one
 */
void PerformOgreNextGuiMultisampleCase( const char* rendererName, const char* label, bool ready, const char* reason, bool offscreen );

#endif /* GUIDRIVEROGRENEXT_TESTAPP_TESTOGRENEXTGUIMATERIAL_H ? */
