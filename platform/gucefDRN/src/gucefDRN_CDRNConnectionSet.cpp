/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include "gucefDRN_CDRNConnectionSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNConnectionSet::CEntry::CEntry( void )
    : state( STATE_CLOSED )
    , wanted( false )
    , closeAfterIdleUs( 0 )
    , lastActivity( 0 )
    , retryTime( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectionSet::CDRNConnectionSet( void )
    : m_entries()
    , m_supported( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNConnectionSet::~CDRNConnectionSet()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNConnectionSet::Reset( UInt64 now, const TDRNLinkPlanVector& links )
{GUCEF_TRACE;

    m_entries.clear();
    m_entries.resize( links.size() );
    for ( UInt32 i=0; i<links.size(); ++i )
    {
        m_entries[ i ].wanted = 0 != i && DRN_CONNECTIONOPEN_AT_JOIN == links[ i ].m_open;
        m_entries[ i ].closeAfterIdleUs = links[ i ].m_closeAfterIdleUs;
        m_entries[ i ].lastActivity = now;
    }
    if ( !m_entries.empty() )
        m_entries[ 0 ].state = STATE_OPEN;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectionSet::SetSupported( bool supported )
{GUCEF_TRACE;

    m_supported = supported;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNConnectionSet::GetCarrier( UInt32 connection ) const
{GUCEF_TRACE;

    return STATE_OPEN == GetState( connection ) ? connection : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectionSet::OnWanted( UInt32 connection, UInt64 now )
{GUCEF_TRACE;

    if ( 0 == connection || connection >= m_entries.size() )
        return;
    m_entries[ connection ].wanted = true;
    m_entries[ connection ].lastActivity = now;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectionSet::TakeOpen( UInt64 now, UInt32& connection )
{GUCEF_TRACE;

    if ( !m_supported )
        return false;
    for ( UInt32 i=1; i<m_entries.size(); ++i )
    {
        CEntry& entry = m_entries[ i ];
        if ( !entry.wanted || ( STATE_CLOSED != entry.state && STATE_FAILED != entry.state ) || now < entry.retryTime )
            continue;
        entry.state = STATE_OPENING;
        connection = i;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectionSet::OnOpened( UInt32 connection, UInt64 now )
{GUCEF_TRACE;

    m_entries[ connection ].state = STATE_OPEN;
    m_entries[ connection ].retryTime = 0;
    m_entries[ connection ].lastActivity = now;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectionSet::OnActivity( UInt32 connection, UInt64 now )
{GUCEF_TRACE;

    m_entries[ connection ].lastActivity = now;
}

/*-------------------------------------------------------------------------*/

void
CDRNConnectionSet::OnClosed( UInt32 connection, UInt64 now, bool failed )
{GUCEF_TRACE;

    if ( 0 == connection )
        return;
    CEntry& entry = m_entries[ connection ];
    entry.state = failed ? STATE_FAILED : STATE_CLOSED;
    entry.wanted = failed && entry.wanted;
    entry.retryTime = failed ? now + (UInt64) RetryDelayMs * 1000 : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNConnectionSet::TakeClose( UInt64 now, UInt32& connection )
{GUCEF_TRACE;

    for ( UInt32 i=1; i<m_entries.size(); ++i )
    {
        CEntry& entry = m_entries[ i ];
        if ( STATE_OPEN != entry.state || 0 == entry.closeAfterIdleUs || now < entry.lastActivity + entry.closeAfterIdleUs )
            continue;
        entry.state = STATE_CLOSED;
        entry.wanted = false;
        connection = i;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CDRNConnectionSet::TState
CDRNConnectionSet::GetState( UInt32 connection ) const
{GUCEF_TRACE;

    return connection < m_entries.size() ? m_entries[ connection ].state : STATE_CLOSED;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNConnectionSet::GetNextTime( void ) const
{GUCEF_TRACE;

    UInt64 next = DRN_TIME_NEVER;
    for ( UInt32 i=1; i<m_entries.size(); ++i )
    {
        const CEntry& entry = m_entries[ i ];
        UInt64 time = DRN_TIME_NEVER;
        if ( STATE_OPEN == entry.state && 0 != entry.closeAfterIdleUs )
            time = entry.lastActivity + entry.closeAfterIdleUs;
        if ( m_supported && entry.wanted && ( STATE_CLOSED == entry.state || STATE_FAILED == entry.state ) )
            time = entry.retryTime;
        if ( time < next )
            next = time;
    }
    return next;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
