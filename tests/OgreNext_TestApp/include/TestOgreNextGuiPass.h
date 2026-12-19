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

#ifndef GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTGUIPASS_H
#define GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTGUIPASS_H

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
 *  The cases of a GUI pass on a bare OgreNext Root: a custom compositor pass that draws geometry of low-level programs
 *  with pipeline state objects made by the test (HlmsPso), after a stencil clear, with all load actions Load, a scissor
 *  change per draw call by beginning the render pass descriptor again, and a stencil state per draw call; every result
 *  is read back from the pixels. Each case runs in a process of its own, this test application started again with
 *  HelperEnvironmentVariable set to "guipass-<name>" (see TestOgreNextWindows.h for the way the helpers report).
 *
 *  The cases that make windows on an X server need GUCEF_TEST_X11_WINDOWS=1 and a DISPLAY that names a server for tests
 *  (Xvfb with the GLX extension); the Vulkan cases need the lavapipe software driver (lvp_icd.json).
 *  GUCEF_TEST_RENDER_GPU=0 skips all of them. A case that lacks its driver, display or library is skipped with a log
 *  line that says what is missing. Direct3D11 has no case here: it cannot run on this platform.
 *
 *  Every case runs the same checks, numbered (the checks of the stencil clear passes run where the passes of the
 *  workspace share one depth and stencil texture; the cases with a native surface):
 *  GUI1  the window and its stencil buffer, the material (programs, blocks, textures, buffers), the workspace, the
 *        passes share the depth and stencil texture, programs made without the version macro are refused
 *  GUI2  orientation: where a quad and a scissor rectangle land in the image and in the X window
 *  GUI3  two draws with two scissors in one pass and a third with the whole target, nothing cleared on the way; no
 *        more than one pipeline state object; the scissor changes counted; the X window shows the same
 *  GUI4  stencil: a clear pass leaves 0 after a clear to 5, a stencil write masks later draws, the mask survives a
 *        scissor change, one clear pass, a Clear stencil load action of the GUI pass and what it does to a mask
 *  GUI5  blend modes and a texture
 *  GUI6  a Clear load action clears again each time the pass descriptor is begun again
 *  Facts (not pass or fail): draw path, orientation, window formats, stencil state left behind
 *
 *  GL  GL3Plus on a GLX child window of a native window
 *  VK1 Vulkan on a native window (SDL2x11)
 *  VK2 Vulkan on a null window
 */
void
PerformGuiPassTests( void );

/**
 *  The helper process of the cases.
 *  @param mode     "guipass-" followed by gl-glx, vk-xcb or vk-null
 *  @return the exit code of the process: 0 for a pass, 3 for a failure, 6 when the machine lacks what the case needs
 */
int
RunGuiPassHelper( const GUCEF::CORE::CString& mode );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTGUIPASS_H ? */
