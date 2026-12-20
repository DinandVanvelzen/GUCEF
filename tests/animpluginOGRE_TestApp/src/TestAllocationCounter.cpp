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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>
#include <new>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestAllocationCounter.h"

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

static void
CountAllocation( void )
{
    if ( !g_countAllocations )
        return;
    if ( GUCEF::MT::GetCurrentThreadID() != g_countingThread )
        return;
    ++g_allocationCount;
}

/*-------------------------------------------------------------------------*/

#if defined( __cplusplus ) && ( __cplusplus >= 201103L )
  #define ANIMTEST_NEW_SPEC
  #define ANIMTEST_DELETE_SPEC noexcept
#else
  #define ANIMTEST_NEW_SPEC throw( std::bad_alloc )
  #define ANIMTEST_DELETE_SPEC throw()
#endif

void* operator new( std::size_t size ) ANIMTEST_NEW_SPEC
{
    CountAllocation();
    void* memory = malloc( 0 == size ? 1 : size );
    if ( GUCEF_NULL == memory )
        throw std::bad_alloc();
    return memory;
}

void* operator new[]( std::size_t size ) ANIMTEST_NEW_SPEC
{
    CountAllocation();
    void* memory = malloc( 0 == size ? 1 : size );
    if ( GUCEF_NULL == memory )
        throw std::bad_alloc();
    return memory;
}

void* operator new( std::size_t size, const std::nothrow_t& ) ANIMTEST_DELETE_SPEC
{
    CountAllocation();
    return malloc( 0 == size ? 1 : size );
}

void* operator new[]( std::size_t size, const std::nothrow_t& ) ANIMTEST_DELETE_SPEC
{
    CountAllocation();
    return malloc( 0 == size ? 1 : size );
}

void operator delete( void* memory ) ANIMTEST_DELETE_SPEC { free( memory ); }
void operator delete[]( void* memory ) ANIMTEST_DELETE_SPEC { free( memory ); }
void operator delete( void* memory, const std::nothrow_t& ) ANIMTEST_DELETE_SPEC { free( memory ); }
void operator delete[]( void* memory, const std::nothrow_t& ) ANIMTEST_DELETE_SPEC { free( memory ); }
#if defined( __cplusplus ) && ( __cplusplus >= 201402L )
void operator delete( void* memory, std::size_t ) ANIMTEST_DELETE_SPEC { free( memory ); }
void operator delete[]( void* memory, std::size_t ) ANIMTEST_DELETE_SPEC { free( memory ); }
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
