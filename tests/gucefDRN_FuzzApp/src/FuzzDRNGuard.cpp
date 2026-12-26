/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#include <stddef.h>

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

#ifdef GUCEF_DRN_FUZZAPP_ASAN
    #include <sanitizer/allocator_interface.h>
#else
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
        #include <malloc.h>
        #if defined( __GLIBC__ ) && defined( __GLIBC_PREREQ )
            #if __GLIBC_PREREQ( 2, 33 )
                #define DRNFUZZ_KNOWS_HEAP
            #endif
        #endif
    #endif
#endif

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

UInt64 g_maxBytes = CFuzzDRNGuard::DefaultMaxBytes;
UInt64 g_maxAllocations = CFuzzDRNGuard::DefaultMaxAllocations;
UInt64 g_bytes = 0;
UInt64 g_allocations = 0;
UInt64 g_highestBytes = 0;
UInt64 g_highestAllocations = 0;

#ifdef GUCEF_DRN_FUZZAPP_ASAN

bool g_isCounting = false;

// the counts are of all threads: an input runs on one, what a task of the thread pool does for it counts too
void
OnAllocate( const volatile void* /* pointer */, size_t size )
{
    if ( g_isCounting )
    {
        __sync_add_and_fetch( &g_bytes, (UInt64) size );
        __sync_add_and_fetch( &g_allocations, (UInt64) 1 );
    }
}

void
OnFree( const volatile void* /* pointer */ )
{
}

#else

UInt64
GetHeapBytes( void )
{
    #ifdef DRNFUZZ_KNOWS_HEAP
    struct mallinfo2 info = mallinfo2();
    return (UInt64) info.uordblks + (UInt64) info.hblkhd;
    #else
    return 0;
    #endif
}

UInt64 g_heapAtBegin = 0;

#endif

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
CFuzzDRNGuard::Install( void )
{GUCEF_TRACE;

    #ifdef GUCEF_DRN_FUZZAPP_ASAN
    __sanitizer_install_malloc_and_free_hooks( OnAllocate, OnFree );
    #endif
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNGuard::SetLimits( UInt64 maxBytes, UInt64 maxAllocations )
{GUCEF_TRACE;

    g_maxBytes = maxBytes;
    g_maxAllocations = maxAllocations;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNGuard::Begin( void )
{GUCEF_TRACE;

    g_bytes = 0;
    g_allocations = 0;
    #ifdef GUCEF_DRN_FUZZAPP_ASAN
    g_isCounting = true;
    #else
    g_heapAtBegin = GetHeapBytes();
    #endif
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNGuard::End( const char* targetName )
{GUCEF_TRACE;

    #ifdef GUCEF_DRN_FUZZAPP_ASAN
    g_isCounting = false;
    #else
    UInt64 heap = GetHeapBytes();
    g_bytes = heap > g_heapAtBegin ? heap - g_heapAtBegin : 0;
    #endif

    if ( g_bytes > g_highestBytes )
        g_highestBytes = g_bytes;
    if ( g_allocations > g_highestAllocations )
        g_highestAllocations = g_allocations;

    if ( g_bytes > g_maxBytes )
        CFuzzDRNReport::Fail( CORE::CString( targetName ) + ": one input took " + CORE::ToString( g_bytes ) + " bytes of memory, the bound is " + CORE::ToString( g_maxBytes ) );
    if ( g_allocations > g_maxAllocations )
        CFuzzDRNReport::Fail( CORE::CString( targetName ) + ": one input took " + CORE::ToString( g_allocations ) + " allocations, the bound is " + CORE::ToString( g_maxAllocations ) );
}

/*-------------------------------------------------------------------------*/

UInt64
CFuzzDRNGuard::GetHighestBytes( void )
{GUCEF_TRACE;

    return g_highestBytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CFuzzDRNGuard::GetHighestAllocations( void )
{GUCEF_TRACE;

    return g_highestAllocations;
}

}; /* namespace DRNFUZZ */
