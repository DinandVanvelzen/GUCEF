/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#include <android/looper.h>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#include "gucefCORE_CAndroidLooperPulseGeneratorDriver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How long a cycle waits at least while the application is in the background */
static const UInt32 IdleMinimalWaitInMs = 1000;

static MT::CMutex g_handlerLock;
static CILooperSourceHandler* g_handler = GUCEF_NULL;
static MT::CTAtomic< bool > g_idle( false );
static MT::CTAtomic< void* > g_activeLooper( GUCEF_NULL );   /**< the looper of the driver that runs, for SetIdle() */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAndroidLooperPulseGeneratorDriver::CAndroidLooperPulseGeneratorDriver( void )
    : CBusyWaitPulseGeneratorDriver()
    , m_looper( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAndroidLooperPulseGeneratorDriver::~CAndroidLooperPulseGeneratorDriver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CILooperSourceHandler*
CAndroidLooperPulseGeneratorDriver::SetLooperSourceHandler( CILooperSourceHandler* handler )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_handlerLock );
    CILooperSourceHandler* previous = g_handler;
    g_handler = handler;
    return previous;
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::SetIdle( bool idle )
{GUCEF_TRACE;

    g_idle = idle;
    ALooper* looper = static_cast< ALooper* >( g_activeLooper.Load() );
    if ( GUCEF_NULL != looper )
        ALooper_wake( looper );
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::Wake( void )
{GUCEF_TRACE;

    ALooper* looper = static_cast< ALooper* >( m_looper.Load() );
    if ( GUCEF_NULL != looper )
        ALooper_wake( looper );
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::RequestImmediatePulse( CPulseGenerator& pulseGenerator )
{GUCEF_TRACE;

    CBusyWaitPulseGeneratorDriver::RequestImmediatePulse( pulseGenerator );
    Wake();
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::QueueImmediatePulse( CPulseGenerator& pulseGenerator )
{GUCEF_TRACE;

    CBusyWaitPulseGeneratorDriver::QueueImmediatePulse( pulseGenerator );
    Wake();
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::RequestStopOfPeriodicUpdates( CPulseGenerator& pulseGenerator )
{GUCEF_TRACE;

    CBusyWaitPulseGeneratorDriver::RequestStopOfPeriodicUpdates( pulseGenerator );
    Wake();
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::Run( CPulseGenerator& pulseGenerator            ,
                                         UInt32 forcedMinimalCycleDeltaInMilliSecs  ,
                                         UInt32 desiredMaximumCycleDeltaInMilliSecs )
{GUCEF_TRACE;

    // the looper of this thread, made when the thread has none yet
    ALooper* looper = ALooper_prepare( 0 );
    m_looper = looper;
    g_activeLooper = looper;

    CBusyWaitPulseGeneratorDriver::Run( pulseGenerator, forcedMinimalCycleDeltaInMilliSecs, desiredMaximumCycleDeltaInMilliSecs );

    g_activeLooper = GUCEF_NULL;
    m_looper = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAndroidLooperPulseGeneratorDriver::WaitForNextCycle( CPulseGenerator& pulseGenerator            ,
                                                      UInt32 forcedMinimalCycleDeltaInMilliSecs  ,
                                                      UInt32 desiredMaximumCycleDeltaInMilliSecs )
{GUCEF_TRACE;

    UInt32 timeout = pulseGenerator.GetTimeTillNextPulseWindowInMilliSecs( forcedMinimalCycleDeltaInMilliSecs, desiredMaximumCycleDeltaInMilliSecs );
    if ( g_idle && timeout < IdleMinimalWaitInMs )
        timeout = IdleMinimalWaitInMs;

    // The first poll waits, the following ones only collect what else is ready
    int timeoutToUse = (int) timeout;
    for ( ;; )
    {
        int fd = -1;
        int events = 0;
        void* data = GUCEF_NULL;
        int ident = ALooper_pollOnce( timeoutToUse, &fd, &events, &data );
        if ( ident < 0 )
            break;      // woken, a callback source ran, timed out or failed: this cycle is done

        {
            MT::CScopeMutex lock( g_handlerLock );
            if ( GUCEF_NULL != g_handler )
                g_handler->OnLooperSource( ident, fd, events, data );
        }
        timeoutToUse = 0;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
