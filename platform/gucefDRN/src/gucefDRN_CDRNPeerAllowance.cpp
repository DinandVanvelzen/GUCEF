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

#include "gucefDRN_CDRNPeerAllowance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt64 OneSecondUs = 1000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNPeerAllowance::CBucket::CBucket( void )
    : perSecond( 0 )
    , tokens( 0 )
    , remainder( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::CBucket::Reset( UInt32 limit )
{GUCEF_TRACE;

    perSecond = limit;
    if ( limit > 1 )
        perSecond = (UInt64) limit * 9 / 10;
    tokens = (Int64) ( perSecond / 2 + 1 );
    remainder = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::CBucket::Refill( UInt64 elapsedUs )
{GUCEF_TRACE;

    if ( 0 == perSecond )
        return;
    Int64 most = (Int64) ( perSecond / 2 + 1 );
    UInt64 seconds = elapsedUs / OneSecondUs;
    UInt64 earned = perSecond * ( elapsedUs % OneSecondUs ) + remainder;
    remainder = earned % OneSecondUs;
    tokens += (Int64) ( perSecond * ( seconds < 1000 ? seconds : 1000 ) + earned / OneSecondUs );
    if ( tokens >= most )
    {
        tokens = most;
        remainder = 0;
    }
}

/*-------------------------------------------------------------------------*/

/** The microseconds until there is a token, 0 = there is one */
UInt64
CDRNPeerAllowance::CBucket::GetWait( void ) const
{GUCEF_TRACE;

    if ( 0 == perSecond || tokens > 0 )
        return 0;
    UInt64 missing = (UInt64) ( 1 - tokens ) * OneSecondUs - remainder;
    return ( missing + perSecond - 1 ) / perSecond;
}

/*-------------------------------------------------------------------------*/

CDRNPeerAllowance::CDRNPeerAllowance( void )
    : m_messages()
    , m_bytes()
    , m_time( 0 )
    , m_maxGroups( 0 )
    , m_maxGroupBytes( 0 )
    , m_groups( 0 )
    , m_orderedGroups( 0 )
    , m_groupBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPeerAllowance::~CDRNPeerAllowance()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::Reset( UInt64 now, const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_messages.Reset( plan.m_peerMessagesPerSecond );
    m_bytes.Reset( plan.m_peerBytesPerSecond );
    m_time = now;
    SetGroupLimits( plan );
    m_groups = 0;
    m_orderedGroups = 0;
    m_groupBytes = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::SetGroupLimits( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_maxGroups = plan.m_peerFragmentGroups - plan.m_peerFragmentGroups / 8;
    m_maxGroupBytes = plan.m_peerFragmentBytes - plan.m_peerFragmentBytes / 8;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerAllowance::HasRoom( UInt64 now )
{GUCEF_TRACE;

    if ( now > m_time )
    {
        m_messages.Refill( now - m_time );
        m_bytes.Refill( now - m_time );
        m_time = now;
    }
    return 0 == m_messages.GetWait() && 0 == m_bytes.GetWait();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPeerAllowance::GetNextTime( void ) const
{GUCEF_TRACE;

    UInt64 messages = m_messages.GetWait();
    UInt64 bytes = m_bytes.GetWait();
    UInt64 wait = messages > bytes ? messages : bytes;
    return 0 != wait ? m_time + wait : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::OnSent( UInt32 bytes, UInt32 messages )
{GUCEF_TRACE;

    if ( 0 != m_messages.perSecond )
        m_messages.tokens -= (Int64) messages;
    if ( 0 != m_bytes.perSecond )
        m_bytes.tokens -= (Int64) bytes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPeerAllowance::CanBegin( UInt32 payloadSize, UInt32 parts, bool isOrdered, bool isFile ) const
{GUCEF_TRACE;

    // one alone always goes: a larger peer limit does not come by waiting
    if ( 0 == m_groups + m_orderedGroups )
        return true;
    if ( 0 != m_maxGroups )
    {
        UInt32 most = isFile && m_maxGroups > 4 ? m_maxGroups - m_maxGroups / 4 : m_maxGroups;
        UInt32 groups = m_groups + ( isOrdered || m_orderedGroups > 0 ? 1 : 0 ) + ( isOrdered ? 0 : 1 );
        if ( groups > most )
            return false;
    }
    return 0 == m_maxGroupBytes || m_groupBytes + payloadSize + parts <= m_maxGroupBytes;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::OnBegin( UInt32 payloadSize, UInt32 parts, bool isOrdered )
{GUCEF_TRACE;

    ++( isOrdered ? m_orderedGroups : m_groups );
    m_groupBytes += (UInt64) payloadSize + parts;
}

/*-------------------------------------------------------------------------*/

void
CDRNPeerAllowance::OnComplete( UInt32 payloadSize, UInt32 parts, bool isOrdered )
{GUCEF_TRACE;

    --( isOrdered ? m_orderedGroups : m_groups );
    m_groupBytes -= (UInt64) payloadSize + parts;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
