/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

/**
 *  Counts the heap allocations (malloc, calloc, realloc and so operator new) made by the calling thread between
 *  Start and Stop. Available where the C library allows it to be interposed (glibc).
 */
bool IsAllocationCountingAvailable( void );

/** True in a build with an address or thread sanitizer, where timings say nothing about the code */
bool IsSanitizerBuild( void );

/** Why allocations are not counted in this build, empty when they are */
const char* GetAllocationCountingUnavailableReason( void );

void StartAllocationCounting( void );

GUCEF::UInt32 StopAllocationCounting( void );

/** Where the first counted allocations came from, one call stack per line (empty where that is not available) */
GUCEF::CORE::CString GetCountedAllocationStacks( void );

/**
 *  One allocation of the calling thread fails, as without memory: the one with the given number, counted from 1 from here on,
 *  0 for none. Available where allocations are counted.
 *  @return whether the one set before was reached
 */
bool SetFailingAllocation( GUCEF::UInt32 number );

/** While it is paused allocations neither fail nor count for SetFailingAllocation(): those of the test itself */
void PauseFailingAllocation( bool isPaused );

/** All allocations after the one that failed fail as well, until SetFailingAllocation() is called again */
void SetFurtherAllocationsFailing( void );

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */
