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

#ifndef GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTHLMS_H
#define GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTHLMS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgreNextTest_CEnvironment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace OgreNextTest {

/**
 *  Mounts the data of the HLMS modules, registers the archive factory of the test and makes and registers HlmsUnlit and
 *  HlmsPbs of the render system that the Root has set (the GLSL folders for GL3Plus). The environment keeps both.
 */
bool
RegisterHlmsFromVfs( CEnvironment& env, GUCEF::CORE::CString& failure );

/**
 *  T4: HlmsUnlit and HlmsPbs are made from the data of their modules, which the VFS mounts, and registered, and a
 *  datablock of each is created. T11: PlanarReflections are made with a scene manager and handed to HlmsPbs.
 *  Run after the start-up cases.
 */
void
PerformHlmsTests( CEnvironment& env );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_TESTOGRENEXTHLMS_H ? */
