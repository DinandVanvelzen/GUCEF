/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefDEVICECONTROL_CDeviceBackendWatchdog.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDeviceBackendWatchdog::CDeviceBackendWatchdog( void )
    : MT::CActiveObject()
    , m_watched()
    , m_stallTimeInMs( DefaultStallTimeInMs )
    , m_checkIntervalInMs( 250 )
    , m_lastCheckInMs( 0 )
    , m_lock()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendWatchdog::~CDeviceBackendWatchdog()
{GUCEF_TRACE;
    if ( IsActive() )
        Deactivate( false, true );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendWatchdog::SetStallTimeInMs( UInt32 stallTimeInMs )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_stallTimeInMs = stallTimeInMs > 0 ? stallTimeInMs : DefaultStallTimeInMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDeviceBackendWatchdog::GetStallTimeInMs( void ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    return m_stallTimeInMs;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendWatchdog::SetCheckIntervalInMs( UInt32 intervalInMs )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_checkIntervalInMs = intervalInMs > 0 ? intervalInMs : 250;
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendWatchdog::Watch( const CIDeviceBackendPtr& backend )
{GUCEF_TRACE;
    if ( backend.IsNULL() )
        return;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_watched.size(); ++i )
            if ( m_watched[ i ].backend == backend )
                return;
        SWatched watched;
        watched.backend = backend;
        watched.stalled = false;
        m_watched.push_back( watched );
    }
    if ( !IsActive() )
        Activate( GUCEF_NULL, 1, 1 );
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendWatchdog::Unwatch( const CIDeviceBackendPtr& backend )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    TWatchedVector::iterator i = m_watched.begin();
    while ( i != m_watched.end() )
    {
        if ( (*i).backend == backend )
            i = m_watched.erase( i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendWatchdog::UnwatchAll( void )
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_lock );
    m_watched.clear();
}

/*-------------------------------------------------------------------------*/

void
CDeviceBackendWatchdog::CheckNow( void )
{GUCEF_TRACE;
    TWatchedVector watched;
    UInt32 stallTimeInMs = 0;
    {
        MT::CScopeMutex lock( m_lock );
        watched = m_watched;
        stallTimeInMs = m_stallTimeInMs;
    }

    UInt64 now = GetDeviceControlTickInMs();
    for ( size_t i=0; i<watched.size(); ++i )
    {
        CIDeviceBackendPtr& backend = watched[ i ].backend;
        UInt64 heartbeat = backend->GetHeartbeatInMs();
        bool stalled = 0 != heartbeat && now > heartbeat && now - heartbeat > stallTimeInMs;
        if ( stalled == watched[ i ].stalled )
            continue;

        bool stillWatched = false;
        {
            MT::CScopeMutex lock( m_lock );
            for ( size_t w=0; w<m_watched.size(); ++w )
            {
                if ( m_watched[ w ].backend == backend )
                {
                    m_watched[ w ].stalled = stalled;
                    stillWatched = true;
                }
            }
        }
        if ( stillWatched )
            backend->OnWatchdogVerdict( stalled );
    }
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CDeviceBackendWatchdog::AsLockable( void ) const
{GUCEF_TRACE;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendWatchdog::OnThreadStart( void* taskdata )
{GUCEF_TRACE;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceBackendWatchdog::OnThreadCycle( void* taskdata )
{GUCEF_TRACE;
    UInt32 interval = 0;
    {
        MT::CScopeMutex lock( m_lock );
        interval = m_checkIntervalInMs;
    }
    UInt64 now = GetDeviceControlTickInMs();
    if ( now - m_lastCheckInMs >= interval )
    {
        m_lastCheckInMs = now;
        CheckNow();
    }
    MT::PrecisionDelay( 20 );
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
