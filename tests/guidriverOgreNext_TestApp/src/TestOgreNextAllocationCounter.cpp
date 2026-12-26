/*
 *  guidriverOgreNext_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <new>

#ifndef GUCEF_MT_CONFIG_H
#include "gucefMT_config.h"
#define GUCEF_MT_CONFIG_H
#endif /* GUCEF_MT_CONFIG_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <execinfo.h>
  #include <dlfcn.h>
  #include <string.h>
#endif

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestOgreNextAllocationCounter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static volatile bool g_countAllocations = false;
static volatile GUCEF::UInt32 g_allocationCount = 0;
static GUCEF::TThreadId g_countingThread = 0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

/**
 *  Whether the allocation is made by the system's own graphics code (the Metal driver and the frameworks under it)
 *  and not by the code under test. The innermost caller that is not the C++ runtime decides: the system driver
 *  keeps its own tables per draw and those are not ours to change. Allocations the code under test makes, also
 *  through the C++ runtime, are still counted.
 */
static bool __attribute__(( noinline ))
IsAllocationOfSystemCode( void )
{
    void* frames[ 12 ];
    int count = backtrace( frames, 12 );
    // 0 is this function, 1 is CountAllocation(), 2 is operator new: the caller is the first one after those
    for ( int i=3; i<count; ++i )
    {
        Dl_info info;
        if ( 0 == dladdr( frames[ i ], &info ) || GUCEF_NULL == info.dli_fname )
            return false;
        if ( 0 == strncmp( info.dli_fname, "/usr/lib/", 9 ) )
            continue;
        return 0 == strncmp( info.dli_fname, "/System/", 8 );
    }
    return false;
}

#endif

/*-------------------------------------------------------------------------*/

static void
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
__attribute__(( noinline ))
#endif
CountAllocation( void )
{
    if ( !g_countAllocations )
        return;
    if ( GUCEF::MT::GetCurrentThreadID() != g_countingThread )
        return;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    if ( IsAllocationOfSystemCode() )
        return;
    #endif
    ++g_allocationCount;
}

/*-------------------------------------------------------------------------*/

#if defined( __cplusplus ) && ( __cplusplus >= 201103L )
  #define OGRENEXTTEST_NEW_SPEC
  #define OGRENEXTTEST_DELETE_SPEC noexcept
#else
  #define OGRENEXTTEST_NEW_SPEC throw( std::bad_alloc )
  #define OGRENEXTTEST_DELETE_SPEC throw()
#endif

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
__attribute__(( noinline ))
#endif
void* operator new( std::size_t size ) OGRENEXTTEST_NEW_SPEC
{
    CountAllocation();
    void* memory = malloc( 0 == size ? 1 : size );
    if ( GUCEF_NULL == memory )
        throw std::bad_alloc();
    return memory;
}

void* operator new[]( std::size_t size ) OGRENEXTTEST_NEW_SPEC
{
    CountAllocation();
    void* memory = malloc( 0 == size ? 1 : size );
    if ( GUCEF_NULL == memory )
        throw std::bad_alloc();
    return memory;
}

void operator delete( void* memory ) OGRENEXTTEST_DELETE_SPEC { free( memory ); }
void operator delete[]( void* memory ) OGRENEXTTEST_DELETE_SPEC { free( memory ); }
#if defined( __cplusplus ) && ( __cplusplus >= 201402L )
void operator delete( void* memory, std::size_t ) OGRENEXTTEST_DELETE_SPEC { free( memory ); }
void operator delete[]( void* memory, std::size_t ) OGRENEXTTEST_DELETE_SPEC { free( memory ); }
#endif

/*-------------------------------------------------------------------------*/

void
StartCountingAllocations( void )
{
    g_countingThread = GUCEF::MT::GetCurrentThreadID();
    g_allocationCount = 0;
    g_countAllocations = true;
}

/*-------------------------------------------------------------------------*/

GUCEF::UInt32
StopCountingAllocations( void )
{
    g_countAllocations = false;
    return g_allocationCount;
}

/*-------------------------------------------------------------------------*/
