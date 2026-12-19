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

#ifndef GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTEFFECTMATERIALS_H
#define GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTEFFECTMATERIALS_H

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
 *  The materials that effects and debug drawing need, rendered on GL3Plus on a GLX child window of a native window and
 *  read back from the pixels. The case runs in a process of its own, this test application started again with
 *  HelperEnvironmentVariable set to "effectmat-gl-glx". It needs GUCEF_TEST_X11_WINDOWS=1 and a DISPLAY that names a
 *  server for tests; GUCEF_TEST_RENDER_GPU=0 skips it, and a machine without the driver, display or library skips it with
 *  a log line that says what is missing.
 *
 *  EM1  the window, HlmsUnlit and HlmsPbs on GL3Plus; the plane mesh imported from a v1 mesh
 *  EM2  vertex colour: v1 billboards and a v2 ManualObject with lines draw in the colours of their vertices through a
 *       HlmsUnlit datablock without a colour of its own
 *  EM3  tint: a clone of the datablock of an Item, made tinted, shows the tint while the datablock it was cloned from
 *       still shows its own colour; for HlmsUnlit (colour) and HlmsPbs (diffuse and emissive)
 *  EM4  x-ray: a line behind an opaque plane is hidden with a depth tested datablock and visible with a datablock that
 *       has the depth check off, drawn after the opaque queue
 *  Facts (not pass or fail): the colour a datablock colour and a vertex colour give together, the formats of the window
 */
void
PerformEffectMaterialTests( void );

/**
 *  The helper process of the case.
 *  @param mode     "effectmat-" followed by gl-glx
 *  @return the exit code of the process: 0 for a pass, 3 for a failure, 6 when the machine lacks what the case needs
 */
int
RunEffectMaterialHelper( const GUCEF::CORE::CString& mode );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTEFFECTMATERIALS_H ? */
