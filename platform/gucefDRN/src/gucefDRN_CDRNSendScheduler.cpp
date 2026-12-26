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

#include "gucefDRN_CDRNSendScheduler.h"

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

/** A byte at weight 1: a multiple of every weight up to 16, so those shares have no rounding */
static const UInt64 ServedPerByte = 720720 * 32;

static const UInt32 MaxClassWeight = 65535;
static const UInt32 MaxPacketRoom = 1 << 24;

/** How far filling the ends of packets can put a class back, in packets of its share */
static const UInt64 MaxPacketsAhead = 2;

/** The positions are moved back before they can wrap; no class that matters is further behind than the distance kept */
static const UInt64 MaxPosition = (UInt64) 1 << 62;
static const UInt64 KeptDistance = (UInt64) 1 << 50;

/*-------------------------------------------------------------------------*/

CDRNSendScheduler::CDRNSendScheduler( void )
{GUCEF_TRACE;

    Reset();
}

/*-------------------------------------------------------------------------*/

void
CDRNSendScheduler::Reset( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        m_weights[ i ] = 1;
        m_waiting[ i ] = 0;
        m_served[ i ] = 0;
        m_bytesSent[ i ] = 0;
    }
    m_position = 0;
    m_packetRoom = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNSendScheduler::SetWeight( UInt32 sendClass, UInt32 weight )
{GUCEF_TRACE;

    if ( 0 == weight )
        weight = 1;
    m_weights[ sendClass ] = weight < MaxClassWeight ? weight : MaxClassWeight;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSendScheduler::GetWeight( UInt32 sendClass ) const
{GUCEF_TRACE;

    return m_weights[ sendClass ];
}

/*-------------------------------------------------------------------------*/

void
CDRNSendScheduler::SetWaiting( UInt32 sendClass, UInt32 nextBytes )
{GUCEF_TRACE;

    if ( 0 == m_waiting[ sendClass ] && 0 != nextBytes )
    {
        UInt64 ahead = m_packetRoom * ServedPerByte / m_weights[ sendClass ];
        UInt64 least = m_position > ahead ? m_position - ahead : 0;
        if ( m_served[ sendClass ] < least )
            m_served[ sendClass ] = least;
    }
    m_waiting[ sendClass ] = nextBytes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSendScheduler::HasWaiting( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        if ( 0 != m_waiting[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSendScheduler::SelectNext( UInt32 maxBytes, UInt32& sendClass )
{GUCEF_TRACE;

    UInt32 room = maxBytes < MaxPacketRoom ? maxBytes : MaxPacketRoom;
    if ( room > m_packetRoom )
        m_packetRoom = room;

    if ( 0 != m_waiting[ DRN_SENDCLASS_CONTROL ] && m_waiting[ DRN_SENDCLASS_CONTROL ] <= maxBytes )
    {
        sendClass = DRN_SENDCLASS_CONTROL;
        return true;
    }
    UInt32 best = DRN_SENDCLASS_COUNT;
    for ( UInt32 i=DRN_SENDCLASS_CONTROL+1; i<DRN_SENDCLASS_COUNT; ++i )
    {
        if ( 0 != m_waiting[ i ] && m_waiting[ i ] <= maxBytes && ( DRN_SENDCLASS_COUNT == best || m_served[ i ] < m_served[ best ] ) )
            best = i;
    }
    if ( DRN_SENDCLASS_COUNT == best )
        return false;
    sendClass = best;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNSendScheduler::OnSent( UInt32 sendClass, UInt32 bytes )
{GUCEF_TRACE;

    m_bytesSent[ sendClass ] += bytes;
    if ( DRN_SENDCLASS_CONTROL == sendClass )
        return;

    // The furthest behind of the others that wait. A class ahead of it only filled room that the other had no use for:
    // that neither moves the position nor puts the class back by more than MaxPacketsAhead
    UInt64 served = m_served[ sendClass ];
    UInt64 behind = GUCEF_UINT64MAX;
    for ( UInt32 i=DRN_SENDCLASS_CONTROL+1; i<DRN_SENDCLASS_COUNT; ++i )
    {
        if ( i != sendClass && 0 != m_waiting[ i ] && m_served[ i ] < behind )
            behind = m_served[ i ];
    }
    const UInt64 least = served < behind ? served : behind;
    if ( least > m_position )
        m_position = least;
    const UInt64 before = served;
    served += bytes * ServedPerByte / m_weights[ sendClass ];
    if ( before > behind )
    {
        const UInt64 most = behind + MaxPacketsAhead * m_packetRoom * ServedPerByte / m_weights[ sendClass ];
        if ( served > most )
            served = most > before ? most : before;
    }
    m_served[ sendClass ] = served;

    if ( m_position > MaxPosition )
    {
        UInt64 back = m_position - KeptDistance;
        for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
            m_served[ i ] = m_served[ i ] > back ? m_served[ i ] - back : 0;
        m_position = KeptDistance;
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNSendScheduler::GetBytesSent( UInt32 sendClass ) const
{GUCEF_TRACE;

    return m_bytesSent[ sendClass ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
