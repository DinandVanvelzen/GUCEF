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

#include "gucefDRN_CDRNPathBudget.h"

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

/** The time over which it is measured what a connection sends */
static const UInt64 RateWindowUs = 50000;

/** A connection counts as active for so long after it had something to send, so that one that sends now and then keeps its place: longer than the usual time between two signs of life */
static const UInt64 ActiveHoldUs = 2500000;

/** What a connection has on its way does not count when nothing of it was acknowledged for this and four round trips, while others were */
static const UInt64 SilentUs = 200000;

/** The shortest round trip of another route is that of two of these spans at most */
static const UInt64 MinRttSpanUs = 30000000;

/** What yields to another route takes everything back when nothing was heard of it for so long */
static const UInt64 YieldHoldUs = 1000000;

/** The share is changed once per round trip of the other route, but not more often than this */
static const UInt64 LeastYieldStepUs = 10000;

/** A shorter round trip gives no higher rate: it can be a mistake of the other side */
static const UInt32 LeastRttUs = 1000;
static const UInt32 UnknownRttUs = 100000;

/** The part of the allowed queue that is used while a connection of a later priority sends beside the most sensitive one */
static const UInt32 SharedQueuePart = 4;

/** What was delivered is noted this often at most */
static const UInt64 LeastDeliveredStepUs = 500;

/*-------------------------------------------------------------------------*/

CDRNPathBudget::CConnection::CConnection( void )
    : used( false )
    , sameRoute( true )
    , active( false )
    , hasMore( false )
    , priority( 0 )
    , maxBytesPerSecond( DRN_UNLIMITED )
    , allowedQueueUs( 0 )
    , activeTime( 0 )
    , bytesInFlight( 0 )
    , acknowledgedTime( 0 )
    , waitingSince( 0 )
    , rttUs( 0 )
    , minRttUs( 0 )
    , previousMinRttUs( 0 )
    , minRttTime( 0 )
    , windowStart( 0 )
    , windowBytes( 0 )
    , bytesPerSecond( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPathBudget::CDelivered::CDelivered( void )
    : time( 0 )
    , bytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPathBudget::CDRNPathBudget( void )
    : m_controller()
    , m_connections()
    , m_sameRouteCount( 0 )
    , m_isShared( false )
    , m_yieldShare( FullShare )
    , m_yieldPriority( 0 )
    , m_yieldTime( 0 )
    , m_yieldDelayTime( 0 )
    , m_acknowledgedTime( 0 )
    , m_deliveredBytes( 0 )
    , m_deliveredCount( 0 )
    , m_deliveredNewest( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNPathBudget::~CDRNPathBudget()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::Reset( const CIDRNCongestionControllerPtr& controller )
{GUCEF_TRACE;

    m_controller = controller;
    m_connections.clear();
    m_sameRouteCount = 0;
    m_isShared = false;
    m_acknowledgedTime = 0;
    m_deliveredBytes = 0;
    m_yieldShare = FullShare;
    m_yieldPriority = 0;
    m_yieldTime = 0;
    m_yieldDelayTime = 0;
    ForgetDelivered();
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::ForgetDelivered( void )
{GUCEF_TRACE;

    m_deliveredCount = 0;
    m_deliveredNewest = 0;
}

/*-------------------------------------------------------------------------*/

const CIDRNCongestionController*
CDRNPathBudget::GetController( void ) const
{GUCEF_TRACE;

    return m_controller.IsNULL() ? GUCEF_NULL : m_controller.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

CIDRNCongestionController*
CDRNPathBudget::GetController( void )
{GUCEF_TRACE;

    return m_controller.IsNULL() ? GUCEF_NULL : m_controller.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNPathBudget::AddConnection( UInt32 priority, UInt64 maxBytesPerSecond, UInt32 allowedQueueUs, bool sameRoute )
{GUCEF_TRACE;

    UInt32 index = 0;
    while ( index < m_connections.size() && m_connections[ index ].used )
        ++index;
    if ( index == m_connections.size() )
        m_connections.push_back( CConnection() );

    CConnection& connection = m_connections[ index ];
    connection = CConnection();
    connection.used = true;
    connection.sameRoute = sameRoute;
    connection.priority = priority;
    connection.maxBytesPerSecond = maxBytesPerSecond;
    connection.allowedQueueUs = allowedQueueUs;
    if ( sameRoute )
        ++m_sameRouteCount;
    if ( m_sameRouteCount > 1 )
        m_isShared = true;
    UpdateAllowedQueue();
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::RemoveConnection( UInt32 connection )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() || !m_connections[ connection ].used )
        return;
    if ( m_connections[ connection ].sameRoute )
        --m_sameRouteCount;
    else
        m_yieldShare = FullShare;
    m_connections[ connection ] = CConnection();
    UpdateAllowedQueue();
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::SetConnectionLimits( UInt32 connection, UInt64 maxBytesPerSecond, UInt32 allowedQueueUs )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() )
        return;
    m_connections[ connection ].maxBytesPerSecond = maxBytesPerSecond;
    m_connections[ connection ].allowedQueueUs = allowedQueueUs;
    UpdateAllowedQueue();
}

/*-------------------------------------------------------------------------*/

/** What changes because time passed */
void
CDRNPathBudget::Refresh( UInt64 now )
{GUCEF_TRACE;

    if ( FullShare != m_yieldShare && now >= m_yieldDelayTime + YieldHoldUs )
        m_yieldShare = FullShare;
    if ( m_connections.size() < 2 )
        return;
    bool changed = false;
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        CConnection& connection = m_connections[ i ];
        if ( connection.active && now >= connection.activeTime + ActiveHoldUs && now >= connection.activeTime + 2 * (UInt64) connection.rttUs )
        {
            connection.active = false;
            connection.hasMore = false;
            changed = true;
        }
    }
    if ( changed )
        UpdateAllowedQueue();
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::UpdateAllowedQueue( void )
{GUCEF_TRACE;

    if ( m_controller.IsNULL() )
        return;
    UInt32 allowedQueueUs = GUCEF_UINT32MAX;
    UInt32 priority = 0;
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        const CConnection& connection = m_connections[ i ];
        if ( connection.used && connection.sameRoute && connection.active &&
             ( connection.allowedQueueUs < allowedQueueUs || ( connection.allowedQueueUs == allowedQueueUs && connection.priority < priority ) ) )
        {
            allowedQueueUs = connection.allowedQueueUs;
            priority = connection.priority;
        }
    }
    // what yields does not use up the queue that the one before it allows for itself
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        const CConnection& connection = m_connections[ i ];
        if ( connection.used && connection.sameRoute && connection.active && connection.priority > priority )
        {
            allowedQueueUs /= SharedQueuePart;
            break;
        }
    }
    if ( GUCEF_UINT32MAX != allowedQueueUs )
        m_controller->SetAllowedQueue( allowedQueueUs );
    UpdateQueueShared();
}

/*-------------------------------------------------------------------------*/

/** The queue on the path is that of the connection that sends most: whether another one bears it that is at least as sensitive */
void
CDRNPathBudget::UpdateQueueShared( void )
{GUCEF_TRACE;

    const CConnection* most = GUCEF_NULL;
    UInt32 leastQueueUs = GUCEF_UINT32MAX;      // of the others
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        const CConnection& connection = m_connections[ i ];
        if ( !connection.used || !connection.sameRoute || !connection.active )
            continue;
        const CConnection* other = &connection;
        if ( GUCEF_NULL == most || connection.bytesPerSecond > most->bytesPerSecond ||
             ( connection.bytesPerSecond == most->bytesPerSecond && connection.allowedQueueUs > most->allowedQueueUs ) )
        {
            other = most;
            most = &connection;
        }
        if ( GUCEF_NULL != other && other->allowedQueueUs < leastQueueUs )
            leastQueueUs = other->allowedQueueUs;
    }
    m_controller->SetQueueShared( GUCEF_NULL != most && GUCEF_UINT32MAX != leastQueueUs && leastQueueUs <= most->allowedQueueUs );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::SetActive( UInt32 connection, UInt64 now, bool active )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() )
        return;
    CConnection& entry = m_connections[ connection ];
    if ( active )
    {
        entry.activeTime = now;
        if ( !entry.active )
        {
            entry.active = true;
            UpdateAllowedQueue();
        }
    }
    else
        entry.hasMore = false;
    Refresh( now );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::OnPacketSent( UInt32 connection, UInt64 now, UInt32 size, UInt64 bytesInFlight, bool senderIsIdle )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() )
        return;
    CConnection& entry = m_connections[ connection ];
    if ( 0 == entry.bytesInFlight )
        entry.waitingSince = now;
    entry.bytesInFlight = bytesInFlight;
    entry.hasMore = !senderIsIdle;
    entry.activeTime = now;
    if ( !entry.active )
    {
        entry.active = true;
        UpdateAllowedQueue();
    }
    if ( now >= entry.windowStart + RateWindowUs )
    {
        UInt64 duration = now - entry.windowStart;
        entry.bytesPerSecond = duration < 2 * RateWindowUs ? entry.windowBytes * 1000000 / duration : 0;
        entry.windowStart = now;
        entry.windowBytes = 0;
        if ( m_sameRouteCount > 1 && !m_controller.IsNULL() )
            UpdateQueueShared();
    }
    entry.windowBytes += size;
    if ( entry.sameRoute && !m_controller.IsNULL() )
        m_controller->OnPacketSent( now, size, GetBytesInFlight(), senderIsIdle );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::OnAcknowledged( UInt32 connection, const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() )
        return;
    CConnection& entry = m_connections[ connection ];
    entry.bytesInFlight = sample.m_bytesInFlight;
    if ( 0 != sample.m_packetsAcked )
    {
        entry.acknowledgedTime = sample.m_now;
        entry.waitingSince = sample.m_now;
        if ( entry.sameRoute && sample.m_now > m_acknowledgedTime )
            m_acknowledgedTime = sample.m_now;
    }
    if ( 0 != sample.m_rttUs )
        OnDelay( connection, sample.m_now, sample.m_rttUs );
    if ( !entry.sameRoute || m_controller.IsNULL() )
        return;
    if ( !m_isShared )
        m_deliveredBytes = sample.m_delivered;
    if ( !m_isShared && FullShare == m_yieldShare )
    {
        m_controller->OnAcknowledged( sample );
        return;
    }
    CDRNDeliverySample pathSample = sample;
    if ( m_isShared )
        OnDelivered( connection, sample, pathSample );
    if ( IsYielding( entry ) )
        pathSample.m_isSenderLimited = true;      // slower than the path on purpose
    m_controller->OnAcknowledged( pathSample );
}

/*-------------------------------------------------------------------------*/

/** What a sample of one connection says about all of the path */
void
CDRNPathBudget::OnDelivered( UInt32 connection, const CDRNDeliverySample& sample, CDRNDeliverySample& pathSample )
{GUCEF_TRACE;

    if ( 0 == m_deliveredCount )
    {
        // from here on what the connections deliver is counted together
        m_delivered[ 0 ].time = sample.m_now > sample.m_rttUs ? sample.m_now - sample.m_rttUs : 0;
        m_delivered[ 0 ].bytes = m_deliveredBytes;
        m_deliveredNewest = 0;
        m_deliveredCount = 1;
    }
    m_deliveredBytes += sample.m_bytesAcked;

    // the last note from before the packet left; one that fills a gap has no round trip of its own, and took no less than the others
    UInt32 rttUs = 0 != sample.m_rttUs ? sample.m_rttUs : m_connections[ connection ].rttUs;
    UInt64 sentTime = sample.m_now > rttUs ? sample.m_now - rttUs : 0;
    UInt32 index = m_deliveredNewest;
    for ( UInt32 i=1; i<m_deliveredCount && m_delivered[ index ].time > sentTime; ++i )
        index = 0 != index ? index - 1 : MaxDelivered - 1;
    const CDelivered atSend = m_delivered[ index ];

    pathSample.m_bytesInFlight = GetBytesInFlight();
    pathSample.m_delivered = m_deliveredBytes;
    pathSample.m_deliveredAtSend = atSend.bytes;
    if ( 0 != sample.m_packetsAcked && 0 != rttUs && sample.m_now > atSend.time )
        pathSample.m_deliveryRate = ( m_deliveredBytes - atSend.bytes ) * 1000000 / ( sample.m_now - atSend.time );
    for ( UInt32 i=0; i<m_connections.size(); ++i )
        if ( i != connection && m_connections[ i ].used && m_connections[ i ].sameRoute && m_connections[ i ].hasMore && !IsYielding( m_connections[ i ] ) )
            pathSample.m_isSenderLimited = false;

    // the notes reach back two round trips
    UInt64 stepUs = 0 != sample.m_smoothedRttUs ? sample.m_smoothedRttUs / ( MaxDelivered / 2 ) : 0;
    stepUs = stepUs > LeastDeliveredStepUs ? stepUs : LeastDeliveredStepUs;
    if ( 0 != sample.m_bytesAcked && sample.m_now >= m_delivered[ m_deliveredNewest ].time + stepUs )
    {
        m_deliveredNewest = ( m_deliveredNewest + 1 ) % MaxDelivered;
        m_delivered[ m_deliveredNewest ].time = sample.m_now;
        m_delivered[ m_deliveredNewest ].bytes = m_deliveredBytes;
        if ( m_deliveredCount < MaxDelivered )
            ++m_deliveredCount;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::OnDelay( UInt32 connection, UInt64 now, UInt32 rttUs )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() || 0 == rttUs )
        return;
    CConnection& entry = m_connections[ connection ];
    entry.rttUs = rttUs;
    if ( now >= entry.minRttTime + MinRttSpanUs )
    {
        entry.previousMinRttUs = now < entry.minRttTime + 2 * MinRttSpanUs ? entry.minRttUs : 0;
        entry.minRttUs = 0;
        entry.minRttTime = now;
    }
    if ( 0 == entry.minRttUs || rttUs < entry.minRttUs )
        entry.minRttUs = rttUs;
    if ( entry.sameRoute )
        return;

    UInt32 baseUs = 0 != entry.previousMinRttUs && entry.previousMinRttUs < entry.minRttUs ? entry.previousMinRttUs : entry.minRttUs;
    UInt32 queueUs = rttUs - baseUs;
    if ( queueUs <= entry.allowedQueueUs && FullShare == m_yieldShare )
        return;
    m_yieldPriority = entry.priority;
    m_yieldDelayTime = now;
    UInt64 stepUs = rttUs > LeastYieldStepUs ? rttUs : LeastYieldStepUs;
    if ( now < m_yieldTime + stepUs )
        return;
    m_yieldTime = now;
    if ( queueUs > entry.allowedQueueUs )
    {
        m_yieldShare -= m_yieldShare / ( queueUs / 2 > entry.allowedQueueUs ? 2 : 4 );
        m_yieldShare = m_yieldShare > 8 ? m_yieldShare : 8;
    }
    else
    if ( queueUs <= entry.allowedQueueUs / 2 )
    {
        m_yieldShare += m_yieldShare / 16 + 8;
        m_yieldShare = m_yieldShare < FullShare ? m_yieldShare : (UInt32) FullShare;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::OnPersistentLoss( UInt32 connection, UInt64 now )
{GUCEF_TRACE;

    if ( connection >= m_connections.size() || !m_connections[ connection ].sameRoute || m_controller.IsNULL() )
        return;
    // the path carries packets when another connection gets its through
    const CConnection& entry = m_connections[ connection ];
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        const CConnection& other = m_connections[ i ];
        if ( i != connection && other.used && other.sameRoute && other.acknowledgedTime > entry.acknowledgedTime &&
             now < other.acknowledgedTime + 2 * (UInt64) other.rttUs + RateWindowUs )
            return;
    }
    m_controller->OnPersistentLoss( now );
}

/*-------------------------------------------------------------------------*/

void
CDRNPathBudget::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        if ( m_connections[ i ].sameRoute )
        {
            m_connections[ i ].rttUs = 0;
            m_connections[ i ].minRttUs = 0;
            m_connections[ i ].previousMinRttUs = 0;
            m_connections[ i ].bytesInFlight = 0;
        }
    }
    if ( !m_controller.IsNULL() )
        m_controller->OnPathChanged( now );
}

/*-------------------------------------------------------------------------*/

bool
CDRNPathBudget::IsYielding( const CConnection& connection ) const
{GUCEF_TRACE;

    return m_yieldShare < FullShare && connection.priority > m_yieldPriority;
}

/*-------------------------------------------------------------------------*/

/** What is on its way and takes room on the path: not what a connection that gets nothing through still waits for */
UInt64
CDRNPathBudget::GetCountedBytes( const CConnection& connection ) const
{GUCEF_TRACE;

    return m_acknowledgedTime > connection.waitingSince + 4 * (UInt64) connection.rttUs + SilentUs ? 0 : connection.bytesInFlight;
}

/*-------------------------------------------------------------------------*/

/** Packets of the default size are counted: the least a connection keeps does not depend on the size of its packets */
UInt64
CDRNPathBudget::GetFloor( const CConnection& connection, UInt64 pathRate ) const
{GUCEF_TRACE;

    UInt64 rttUs = 0 != connection.rttUs ? connection.rttUs : UnknownRttUs;
    rttUs = rttUs > LeastRttUs ? rttUs : LeastRttUs;
    UInt64 floor = (UInt64) DRN_MIN_PACKETS_PER_ROUND * DRN_DEFAULT_DATAGRAM_SIZE * 1000000 / rttUs;
    return floor < pathRate / 8 ? floor : pathRate / 8;
}

/*-------------------------------------------------------------------------*/

/** What a connection sends at the moment: a burst counts at once, and for two windows at most */
UInt64
CDRNPathBudget::GetUsedRate( const CConnection& connection, UInt64 now ) const
{GUCEF_TRACE;

    if ( now >= connection.windowStart + 2 * RateWindowUs )
        return 0;
    UInt64 current = connection.windowBytes * 1000000 / RateWindowUs;
    return current > connection.bytesPerSecond ? current : connection.bytesPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPathBudget::GetSendRate( UInt32 connection, UInt64 now ) const
{GUCEF_TRACE;

    if ( connection >= m_connections.size() )
        return 0;
    const CConnection& entry = m_connections[ connection ];
    UInt64 pathRate = m_controller.IsNULL() ? DRN_UNLIMITED : m_controller->GetSendRate();
    if ( 0 == pathRate || ( DRN_UNLIMITED == pathRate && !IsYielding( entry ) ) )
        return pathRate < entry.maxBytesPerSecond ? pathRate : entry.maxBytesPerSecond;

    UInt64 floor = GetFloor( entry, pathRate );
    UInt64 rate = pathRate;
    if ( DRN_UNLIMITED == pathRate )
        rate = GetUsedRate( entry, now );       // no rate is known but its own
    else
    if ( m_sameRouteCount > 1 )
    {
        UInt64 usedByOthers = 0;
        UInt32 sharing = 1;
        for ( UInt32 i=0; i<m_connections.size(); ++i )
        {
            const CConnection& other = m_connections[ i ];
            if ( i == connection || !other.used || !other.sameRoute || !other.active )
                continue;
            if ( other.priority > entry.priority )
                usedByOthers += GetFloor( other, pathRate );
            else
            if ( other.priority < entry.priority )
                usedByOthers += GetUsedRate( other, now );
            else
                ++sharing;
        }
        rate = rate > usedByOthers ? rate - usedByOthers : 0;
        if ( sharing > 1 )
        {
            // an equal part, and what the others leave of theirs
            UInt64 equalPart = rate / sharing;
            for ( UInt32 i=0; i<m_connections.size(); ++i )
            {
                const CConnection& other = m_connections[ i ];
                if ( i == connection || !other.used || !other.sameRoute || !other.active || other.priority != entry.priority )
                    continue;
                UInt64 used = GetUsedRate( other, now );
                used = other.hasMore || used > equalPart ? equalPart : used;
                rate = rate > used ? rate - used : 0;
            }
        }
    }
    if ( IsYielding( entry ) )
        rate = rate / FullShare * m_yieldShare;
    rate = rate > floor ? rate : floor;
    return rate < entry.maxBytesPerSecond ? rate : entry.maxBytesPerSecond;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPathBudget::GetMaxBytesInFlight( UInt32 connection ) const
{GUCEF_TRACE;

    if ( connection >= m_connections.size() )
        return 0;
    const CConnection& entry = m_connections[ connection ];
    UInt64 limit = m_controller.IsNULL() ? DRN_UNLIMITED : m_controller->GetMaxBytesInFlight();
    if ( DRN_UNLIMITED == limit )
        return limit;
    if ( m_sameRouteCount > 1 )
    {
        UInt64 usedBefore = 0;
        UInt64 usedByEqual = 0;
        UInt32 sharing = 1;
        for ( UInt32 i=0; i<m_connections.size(); ++i )
        {
            const CConnection& other = m_connections[ i ];
            if ( i == connection || !other.used || !other.sameRoute )
                continue;
            if ( other.priority < entry.priority )
                usedBefore += GetCountedBytes( other );
            else
            if ( other.priority == entry.priority )
            {
                usedByEqual += GetCountedBytes( other );
                if ( other.active )
                    ++sharing;
            }
        }
        limit = limit > usedBefore ? limit - usedBefore : 0;
        UInt64 left = limit > usedByEqual ? limit - usedByEqual : 0;
        limit = left > limit / sharing ? left : limit / sharing;
    }
    if ( IsYielding( entry ) )
        limit = limit / FullShare * m_yieldShare;
    UInt64 least = (UInt64) DRN_MIN_PACKETS_PER_ROUND * DRN_DEFAULT_DATAGRAM_SIZE;
    return limit > least ? limit : least;
}

/*-------------------------------------------------------------------------*/

bool
CDRNPathBudget::IsBehindOthers( UInt32 connection ) const
{GUCEF_TRACE;

    if ( connection >= m_connections.size() || !m_connections[ connection ].sameRoute )
        return false;
    for ( UInt32 i=0; i<m_connections.size(); ++i )
    {
        const CConnection& other = m_connections[ i ];
        if ( i != connection && other.used && other.sameRoute && other.active && other.priority < m_connections[ connection ].priority )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNPathBudget::GetBytesInFlight( void ) const
{GUCEF_TRACE;

    UInt64 bytes = 0;
    for ( UInt32 i=0; i<m_connections.size(); ++i )
        if ( m_connections[ i ].used && m_connections[ i ].sameRoute )
            bytes += GetCountedBytes( m_connections[ i ] );
    return bytes;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
