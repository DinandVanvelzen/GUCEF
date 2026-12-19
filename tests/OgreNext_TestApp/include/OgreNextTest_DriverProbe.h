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

#ifndef GUCEF_OGRENEXT_TESTAPP_DRIVERPROBE_H
#define GUCEF_OGRENEXT_TESTAPP_DRIVERPROBE_H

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

/** The driver manifest of the lavapipe software Vulkan driver, empty when it is not installed */
GUCEF::CORE::CString
FindLavapipeDriver( void );

/** Why no window can be rendered on this machine, empty when it can */
GUCEF::CORE::CString
WhyNoRendering( void );

/** Why no window can be made on an X server, empty when it can: only a server for tests, never a desktop by surprise */
GUCEF::CORE::CString
WhyNoX11Windows( void );

/** The part of the log of a helper process after "SKIP " on the line that has it, empty when there is none */
GUCEF::CORE::CString
GetSkipReason( const GUCEF::CORE::CString& log );

/** True when the log of a helper process has the line of the check 'id' that passed */
bool
HasPassedCheck( const GUCEF::CORE::CString& log, const char* id );

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXT_TESTAPP_DRIVERPROBE_H ? */
