/*
 *  animpluginOGRE_TestApp: GUCEF test application for the animpluginOGRE plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTALLOCATIONCOUNTER_H
#define GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTALLOCATIONCOUNTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The allocation-free harness of the test application (the counting operator new method of the gucefMATH FFT
 *  tests): the test application replaces the global operator new and new[] (forwarding to malloc), and while counting
 *  is armed every call made on the thread that armed it is counted. Calls on other threads are not counted. The
 *  RealtimeSanitizer build additionally reports every allocation made inside a GUCEF_ANIMATION_REALTIME_CONTEXT
 *  function.
 *
 *  Usage: warm up, StartCountingAllocations(), run the hot path, then 0 == StopCountingAllocations().
 */

void
StartCountingAllocations( void );

/** Disarms the counter and returns the number of allocations counted since StartCountingAllocations() */
GUCEF::UInt32
StopCountingAllocations( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_TESTAPP_TESTALLOCATIONCOUNTER_H ? */
