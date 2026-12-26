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

#include "gucefDRN_CDRNTransportController.h"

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

/** What may wait in the transport: before it is known how fast it gets rid of it, and the limits */
static const UInt32 FirstQueuedBytes = 64 * 1024;
static const UInt32 LeastQueuedBytes = 8 * 1024;
static const UInt32 MostQueuedBytes = 4 * 1024 * 1024;

/** How fast the transport sends is measured over at least this long */
static const UInt64 SpanUs = 20000;

/** What there is room for goes out within about a millisecond, and not all of a long backlog in one pass */
static const UInt64 PassesPerSecond = 1000;

const CORE::CString CDRNTransportController::ControllerName = "transport";

/*-------------------------------------------------------------------------*/

CDRNTransportController::CDRNTransportController( void )
    : CIDRNCongestionController()
    , m_allowedQueueUs( 10000 )
    , m_queuedBytes( 0 )
    , m_limitBytes( FirstQueuedBytes )
    , m_bytesPerSecond( 0 )
    , m_spanStart( 0 )
    , m_spanQueuedBytes( 0 )
    , m_spanSentBytes( 0 )
    , m_spanRanDry( true )
    , m_baseDelayUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNTransportController::~CDRNTransportController()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const
CORE::CString& CDRNTransportController::GetControllerName( void ) const
{GUCEF_TRACE;

    return ControllerName;
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::Start( UInt64 now, const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_queuedBytes = 0;
    m_limitBytes = FirstQueuedBytes;
    m_bytesPerSecond = 0;
    m_spanStart = now;
    m_spanQueuedBytes = 0;
    m_spanSentBytes = 0;
    m_spanRanDry = true;
    m_baseDelayUs = 0;
    ApplyPlan( plan );
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    SetAllowedQueue( plan.m_allowedQueueUs );
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::SetAllowedQueue( UInt32 allowedQueueUs )
{GUCEF_TRACE;

    m_allowedQueueUs = allowedQueueUs;
    UpdateLimit();
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::SetPacketSize( UInt32 /* maxPacketSize */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::OnPacketSent( UInt64 /* now */, UInt32 size, UInt64 /* bytesInFlight */, bool /* senderIsIdle */ )
{GUCEF_TRACE;

    m_spanSentBytes += size;
    m_queuedBytes += size;      // until the transport says what is left of it
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::OnAcknowledged( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    if ( 0 != sample.m_minRttUs )
        m_baseDelayUs = sample.m_minRttUs;        // one with losses only has none
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::OnPersistentLoss( UInt64 /* now */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    m_baseDelayUs = 0;
    m_bytesPerSecond = 0;
    m_limitBytes = FirstQueuedBytes;
    m_spanStart = now;
    m_spanQueuedBytes = m_queuedBytes;
    m_spanSentBytes = 0;
    m_spanRanDry = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::OnTransportQueue( UInt64 now, UInt32 queuedBytes )
{GUCEF_TRACE;

    // an empty queue after so much was sent as there was room for, but for a part of a packet: more could have gone
    bool wasFull = (UInt64) m_queuedBytes + DRN_DEFAULT_DATAGRAM_SIZE > m_limitBytes;
    m_queuedBytes = queuedBytes;
    if ( 0 == queuedBytes )
    {
        m_spanRanDry = true;
        if ( wasFull && 0 != m_bytesPerSecond )
        {
            m_bytesPerSecond += m_bytesPerSecond / 4;
            UpdateLimit();
        }
    }
    if ( now < m_spanStart + SpanUs )
        return;

    // while something waits all the time it sends as fast as it can
    UInt64 before = m_spanQueuedBytes + m_spanSentBytes;
    if ( !m_spanRanDry && before > queuedBytes )
    {
        UInt64 measured = ( before - queuedBytes ) * 1000000 / ( now - m_spanStart );
        m_bytesPerSecond = 0 == m_bytesPerSecond ? measured : ( m_bytesPerSecond * 3 + measured ) / 4;
        UpdateLimit();
    }
    m_spanStart = now;
    m_spanQueuedBytes = queuedBytes;
    m_spanSentBytes = 0;
    m_spanRanDry = 0 == queuedBytes;
}

/*-------------------------------------------------------------------------*/

void
CDRNTransportController::UpdateLimit( void )
{GUCEF_TRACE;

    if ( 0 == m_bytesPerSecond )
        return;
    UInt64 limit = m_bytesPerSecond / 1000 * m_allowedQueueUs / 1000;
    limit = limit > LeastQueuedBytes ? limit : LeastQueuedBytes;
    m_limitBytes = limit < MostQueuedBytes ? (UInt32) limit : MostQueuedBytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNTransportController::GetSendRate( void ) const
{GUCEF_TRACE;

    return m_queuedBytes < m_limitBytes ? ( m_limitBytes - m_queuedBytes ) * PassesPerSecond : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNTransportController::GetMaxBytesInFlight( void ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNTransportController::GetBandwidth( void ) const
{GUCEF_TRACE;

    return m_bytesPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNTransportController::GetBaseDelay( void ) const
{GUCEF_TRACE;

    return m_baseDelayUs;
}

/*-------------------------------------------------------------------------*/

const char*
CDRNTransportController::GetStateName( void ) const
{GUCEF_TRACE;

    return m_queuedBytes < m_limitBytes ? "open" : "waiting";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
