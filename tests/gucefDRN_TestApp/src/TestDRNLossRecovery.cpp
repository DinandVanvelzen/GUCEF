/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#include <string.h>

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

#include "TestDRNLossRecovery.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

namespace {

static const UInt32 WantsAck = DRN::CDRNLossRecovery::PACKETFLAG_WANTS_ACK;
static const UInt32 AckDelayUs = 5000;

typedef GUCEF::vector< UInt32 > TUInt32Vector;

/*-------------------------------------------------------------------------*/

static UInt64
Min( UInt64 a, UInt64 b )
{GUCEF_TRACE;

    return a < b ? a : b;
}

/*-------------------------------------------------------------------------*/

static UInt64
Max( UInt64 a, UInt64 b )
{GUCEF_TRACE;

    return a > b ? a : b;
}

/*-------------------------------------------------------------------------*/

/** The sequence so many packets after another one: 0 is never sent */
static UInt32
Advance( UInt32 sequence, UInt32 count )
{GUCEF_TRACE;

    UInt32 result = sequence + count;
    return result < sequence ? result + 1 : result;
}

/*-------------------------------------------------------------------------*/

/** How many packets after first a sequence was sent */
static UInt32
GetIndex( UInt32 first, UInt32 sequence )
{GUCEF_TRACE;

    return sequence < first ? sequence - first - 1 : sequence - first;
}

/*-------------------------------------------------------------------------*/

/** Packets that vary in delay, and stretches of time in which every packet or every packet of a pattern is lost */
class CDisturbance : public CSimulatedPacketFilter
{
    public:

    UInt32 jitterUs;
    UInt64 dropFrom;
    UInt64 dropUntil;
    CSimulatedRandom random;

    CDisturbance( void )
        : CSimulatedPacketFilter()
        , jitterUs( 0 )
        , dropFrom( 0 )
        , dropUntil( 0 )
        , random()
    {GUCEF_TRACE;

    }

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 != jitterUs )
            packet.extraDelayUs = random.GetNext() % ( jitterUs + 1 );
        return now < dropFrom || now >= dropUntil;
    }
};

/*-------------------------------------------------------------------------*/

/** Sends numbered messages, one per packet, over a simulated path until every one is acknowledged */
class CTransfer
{
    public:

    static const UInt32 PacketSize = 1000;
    static const UInt32 StepUs = 250;

    CSimulatedBottleneck forward;
    CSimulatedBottleneck backward;
    CDisturbance forwardDisturbance;
    CDisturbance backwardDisturbance;
    DRN::CDRNLossRecovery recovery;
    UInt64 now;
    UInt32 firstSequence;
    bool useRanges;                 /**< else what the header of a packet can say */
    bool useProbes;
    UInt64 bytesPerSecond;          /**< the rate of the sender, 0 = all at once */
    UInt32 messageCount;
    UInt64 pauseFrom;               /**< the sender does not run in this time */
    UInt64 pauseUntil;

    UInt32 packetsSent;
    UInt32 repeats;
    UInt32 probes;
    UInt32 persistentLosses;
    UInt32 unnecessary;             /**< repeats of messages that had arrived */
    UInt32 maxSmoothedRttUs;
    UInt64 maxDeliveryRate;         /**< of samples that are not limited by the sender */
    UInt64 lastDeliveryRate;
    UInt64 maxMessageTimeUs;        /**< from the first time a message left until it arrived */
    bool refused;

    CTransfer( void )
        : forward()
        , backward()
        , forwardDisturbance()
        , backwardDisturbance()
        , recovery()
        , now( 1000000 )
        , firstSequence( 1 )
        , useRanges( true )
        , useProbes( true )
        , bytesPerSecond( 0 )
        , messageCount( 1000 )
        , pauseFrom( 0 )
        , pauseUntil( 0 )
        , packetsSent( 0 )
        , repeats( 0 )
        , probes( 0 )
        , persistentLosses( 0 )
        , unnecessary( 0 )
        , maxSmoothedRttUs( 0 )
        , maxDeliveryRate( 0 )
        , lastDeliveryRate( 0 )
        , maxMessageTimeUs( 0 )
        , refused( false )
        , m_nextSequence( 1 )
        , m_nextMessage( 0 )
        , m_nextSendTime( 0 )
        , m_ackedCount( 0 )
        , m_oldestMessage( 0 )
        , m_repairRead( 0 )
        , m_newestReceiveTime( 0 )
        , m_owed( 0 )
        , m_owedSince( 0 )
    {GUCEF_TRACE;

        forward.AddFilter( forwardDisturbance );
        backward.AddFilter( backwardDisturbance );
        backward.SetSeed( 77 );
        backwardDisturbance.random.Seed( 78 );
    }

    /** @return true when every message was acknowledged in time */
    bool Run( UInt64 maxTimeUs )
    {GUCEF_TRACE;

        recovery.Reset( firstSequence, AckDelayUs, 0 );
        m_nextSequence = firstSequence;
        m_acked.resize( messageCount, 0 );
        m_arrived.resize( messageCount, 0 );
        m_firstSent.resize( messageCount, 0 );
        m_nextSendTime = now;
        UInt64 end = now + maxTimeUs;
        while ( now < end && m_ackedCount < messageCount && !refused )
        {
            ReceivePackets();
            if ( now < pauseFrom || now >= pauseUntil )
            {
                ReceiveAcknowledgements();
                RunTimers();
                SendPackets();
            }
            now += StepUs;
        }
        return m_ackedCount == messageCount && !refused;
    }

    private:

    UInt32 m_nextSequence;
    UInt32 m_nextMessage;
    UInt64 m_nextSendTime;
    UInt32 m_ackedCount;
    UInt32 m_oldestMessage;
    TUInt32Vector m_carried;            /**< the message of every packet, by its index */
    TUInt32Vector m_acked;              /**< by message */
    TUInt32Vector m_arrived;
    GUCEF::vector< UInt64 > m_firstSent;
    TUInt32Vector m_repairs;
    size_t m_repairRead;
    DRN::CDRNAckRanges m_received;
    UInt64 m_newestReceiveTime;
    UInt32 m_owed;
    UInt64 m_owedSince;
    UInt8 m_data[ PacketSize ];

    void Send( UInt32 message, UInt32 flags )
    {GUCEF_TRACE;

        if ( message < m_nextMessage )
        {
            ++repeats;
            if ( 0 != m_arrived[ message ] )
                ++unnecessary;
        }
        else
        {
            m_nextMessage = message + 1;
            m_firstSent[ message ] = now;
        }
        memset( m_data, 0, PacketSize );
        memcpy( m_data, &m_nextSequence, 4 );
        memcpy( m_data + 4, &message, 4 );
        m_carried.push_back( message );
        recovery.OnPacketSent( now, m_nextSequence, PacketSize, WantsAck | flags );
        forward.Send( now, 0, m_data, PacketSize );
        m_nextSequence = Advance( m_nextSequence, 1 );
        ++packetsSent;
    }

    void SendPackets( void )
    {GUCEF_TRACE;

        while ( now >= m_nextSendTime )
        {
            while ( m_repairRead < m_repairs.size() && 0 != m_acked[ m_repairs[ m_repairRead ] ] )
                ++m_repairRead;
            if ( m_repairRead < m_repairs.size() )
                Send( m_repairs[ m_repairRead++ ], 0 );
            else
            if ( m_nextMessage < messageCount )
                Send( m_nextMessage, 0 );
            else
                return;
            if ( 0 != bytesPerSecond )
            {
                if ( now > m_nextSendTime + 10000 )
                    m_nextSendTime = now;
                m_nextSendTime += (UInt64) PacketSize * 1000000 / bytesPerSecond;
            }
        }
    }

    void RunTimers( void )
    {GUCEF_TRACE;

        UInt32 sequence = 0;
        while ( recovery.TakeLost( now, sequence ) )
            m_repairs.push_back( m_carried[ GetIndex( firstSequence, sequence ) ] );
        UInt32 count = useProbes ? recovery.TakeProbes( now ) : 0;
        for ( UInt32 message=m_oldestMessage; count > 0 && message < m_nextMessage; ++message )
        {
            if ( 0 != m_acked[ message ] )
                continue;
            Send( message, DRN::CDRNLossRecovery::PACKETFLAG_PROBE );
            ++probes;
            --count;
        }
        if ( recovery.TakePersistentLoss( now ) )
            ++persistentLosses;
    }

    void ReceivePackets( void )
    {GUCEF_TRACE;

        const CSimulatedPacket* packet = forward.Receive( now );
        while ( GUCEF_NULL != packet )
        {
            UInt32 sequence = 0;
            UInt32 message = 0;
            memcpy( &sequence, packet->GetData(), 4 );
            memcpy( &message, packet->GetData() + 4, 4 );
            if ( 0 == m_arrived[ message ] && now - m_firstSent[ message ] > maxMessageTimeUs )
                maxMessageTimeUs = now - m_firstSent[ message ];
            m_arrived[ message ] = 1;
            bool inOrder = sequence == Advance( m_received.GetNewest(), 1 ) || m_received.IsEmpty();
            if ( m_received.IsEmpty() || DRN::DRNIsNewerSequence( sequence, m_received.GetNewest() ) )
                m_newestReceiveTime = now;
            m_received.Insert( sequence );
            if ( 0 == m_owed++ )
                m_owedSince = now;
            if ( m_owed >= 16 || !inOrder )
                SendAcknowledgement();
            packet = forward.Receive( now );
        }
        if ( 0 != m_owed && now >= m_owedSince + AckDelayUs )
            SendAcknowledgement();
    }

    void SendAcknowledgement( void )
    {GUCEF_TRACE;

        m_owed = 0;
        DRN::CDRNAckRanges ranges;
        if ( useRanges )
            ranges = m_received;
        else
        {
            UInt32 ackSequence = 0;
            UInt32 ackBits = 0;
            m_received.GetForHeader( ackSequence, ackBits );
            ranges.SetFromHeader( ackSequence, ackBits );
        }
        ranges.SetAckDelay( (UInt32) ( now - m_newestReceiveTime ) );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        ranges.Write( writer );
        backward.Send( now, 0, buffer.GetConstBufferPtr(), writer.GetOffset() );
    }

    void ReceiveAcknowledgements( void )
    {GUCEF_TRACE;

        const CSimulatedPacket* packet = backward.Receive( now );
        while ( GUCEF_NULL != packet )
        {
            DRN::CDRNAckRanges ranges;
            DRN::CDRNWireReader reader( packet->GetData(), packet->GetSize() );
            DRN::CDRNDeliverySample sample;
            if ( !ranges.Read( reader ) || !recovery.OnAcknowledged( now, ranges, sample ) )
                refused = true;
            UInt32 sequence = 0;
            while ( recovery.TakeAcknowledged( sequence ) )
            {
                UInt32 message = m_carried[ GetIndex( firstSequence, sequence ) ];
                if ( 0 == m_acked[ message ] )
                    ++m_ackedCount;
                m_acked[ message ] = 1;
            }
            while ( m_oldestMessage < messageCount && 0 != m_acked[ m_oldestMessage ] )
                ++m_oldestMessage;
            if ( 0 != sample.m_deliveryRate && !sample.m_isSenderLimited )
            {
                lastDeliveryRate = sample.m_deliveryRate;
                if ( sample.m_deliveryRate > maxDeliveryRate )
                    maxDeliveryRate = sample.m_deliveryRate;
            }
            if ( recovery.GetSmoothedRtt() > maxSmoothedRttUs )
                maxSmoothedRttUs = recovery.GetSmoothedRtt();
            packet = backward.Receive( now );
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Packets sent and acknowledged one by one at chosen times, with a round trip of 100 ms measured */
class CManual
{
    public:

    DRN::CDRNLossRecovery recovery;
    DRN::CDRNDeliverySample sample;
    UInt64 now;
    UInt32 next;
    UInt64 sent;

    CManual( void )
        : recovery()
        , sample()
        , now( 1000000 )
        , next( 1 )
        , sent( 0 )
    {GUCEF_TRACE;

        recovery.Reset( next, AckDelayUs, 0 );
        recovery.TakeProbes( now );
        for ( UInt32 i=0; i<40; ++i )
        {
            UInt32 sequence = Send();
            now += 100000;
            Ack( sequence );
        }
        Drain();
    }

    /** @return the sequence of the first of them */
    UInt32 Send( UInt32 count = 1, UInt32 flags = WantsAck, UInt32 size = 1000 )
    {GUCEF_TRACE;

        UInt32 first = next;
        for ( UInt32 i=0; i<count; ++i )
        {
            recovery.OnPacketSent( now, next, size, flags );
            next = Advance( next, 1 );
            ++sent;
        }
        return first;
    }

    bool Ack( UInt32 newest, UInt32 length = 1, UInt32 ackDelayUs = 0 )
    {GUCEF_TRACE;

        DRN::CDRNAckRanges ranges;
        ranges.AddOlderRange( newest, length );
        ranges.SetAckDelay( ackDelayUs );
        return recovery.OnAcknowledged( now, ranges, sample );
    }

    /** @return how many packets are lost now */
    UInt32 TakeLost( void )
    {GUCEF_TRACE;

        UInt32 count = 0;
        UInt32 sequence = 0;
        while ( recovery.TakeLost( now, sequence ) )
            ++count;
        return count;
    }

    UInt32 TakeAcknowledged( void )
    {GUCEF_TRACE;

        UInt32 count = 0;
        UInt32 sequence = 0;
        while ( recovery.TakeAcknowledged( sequence ) )
            ++count;
        return count;
    }

    void Drain( void )
    {GUCEF_TRACE;

        TakeLost();
        TakeAcknowledged();
    }
};

/*-------------------------------------------------------------------------*/

/** The rules of CDRNLossRecovery written down plainly: every question is answered by looking at every packet */
class CSlowModel
{
    public:

    enum TState { FLIGHT, QUIET, LOST_ORDER, LOST_TIME, ACKED };

    class CPacket
    {
        public:
        UInt32 sequence;
        UInt32 size;
        UInt64 sendTime;
        TState state;
    };

    GUCEF::vector< CPacket > packets;
    TUInt32Vector acked;
    TUInt32Vector lost;
    Int32 newestAcked;              /**< index, -1 = none */
    UInt32 rtt;
    UInt32 variance;
    UInt64 trip;
    UInt32 orderTolerance;
    UInt32 timeTolerance;
    UInt64 timeToleranceSince;
    UInt64 toleranceTime;
    UInt64 silentSince;
    UInt64 probeBase;
    UInt64 lastProbe;
    UInt32 probeCount;
    UInt64 maxInterval;
    bool fromOldest;
    UInt64 steady;
    UInt64 steadyFrom;
    UInt64 lastCall;
    UInt64 resumeTime;
    UInt64 notBefore;
    bool hadTimeToRead;
    bool measured;

    CSlowModel( void )
        : packets()
        , acked()
        , lost()
        , newestAcked( -1 )
        , rtt( 0 )
        , variance( 0 )
        , trip( 0 )
        , orderTolerance( 3 )
        , timeTolerance( 9 )
        , timeToleranceSince( 0 )
        , toleranceTime( 0 )
        , silentSince( DRN::DRN_TIME_NEVER )
        , probeBase( 0 )
        , lastProbe( 0 )
        , probeCount( 0 )
        , maxInterval( 500000 )
        , fromOldest( false )
        , steady( 0 )
        , steadyFrom( 0 )
        , lastCall( 0 )
        , resumeTime( 0 )
        , notBefore( 0 )
        , hadTimeToRead( false )
        , measured( true )
    {GUCEF_TRACE;

    }

    UInt32 CountInFlight( UInt64& bytes ) const
    {GUCEF_TRACE;

        UInt32 count = 0;
        bytes = 0;
        for ( size_t i=0; i<packets.size(); ++i )
        {
            if ( FLIGHT != packets[ i ].state )
                continue;
            ++count;
            bytes += packets[ i ].size;
        }
        return count;
    }

    void NoteTime( UInt64 now )
    {GUCEF_TRACE;

        UInt64 due = GetNextTime( false );
        UInt64 expected = Max( due, notBefore );
        if ( now > lastCall && !hadTimeToRead && due > lastCall && now >= expected && now - expected >= 50000 )
        {
            silentSince += now - expected;
            notBefore = now + 5000;
            steadyFrom = now;
            hadTimeToRead = true;
            if ( measured )
                resumeTime = now;
            measured = false;
        }
        lastCall = Max( now, lastCall );
    }

    void OnSent( UInt64 now, UInt32 sequence, UInt32 size, bool wantsAck )
    {GUCEF_TRACE;

        UInt64 bytes = 0;
        if ( wantsAck && 0 == CountInFlight( bytes ) )
        {
            silentSince = DRN::DRN_TIME_NEVER == silentSince ? now : silentSince;
            probeBase = now;
            hadTimeToRead = false;
        }
        CPacket packet;
        packet.sequence = sequence;
        packet.size = size;
        packet.sendTime = now;
        packet.state = wantsAck ? FLIGHT : QUIET;
        packets.push_back( packet );
    }

    UInt32 GetDistance( Int32 from, Int32 to ) const
    {GUCEF_TRACE;

        // of sequences: some were left out
        UInt64 a = packets[ from ].sequence;
        UInt64 b = packets[ to ].sequence;
        return (UInt32) ( b >= a ? b - a : b + 0xFFFFFFFFUL - a );
    }

    UInt64 GetBaseTimeout( void ) const
    {GUCEF_TRACE;

        UInt64 timeout = 0 == rtt ? 200000 : rtt + Max( 4 * (UInt64) variance, 1000 ) + AckDelayUs;
        timeout = Min( timeout, Max( 200000, Max( maxInterval, 2 * trip + AckDelayUs ) ) );
        return Max( timeout, 10000 );
    }

    UInt64 GetLossDelay( void ) const
    {GUCEF_TRACE;

        return 0 == rtt ? GetBaseTimeout() : Max( Max( trip, rtt ) * timeTolerance / 8, 1000 );
    }

    void FindLost( UInt64 now )
    {GUCEF_TRACE;

        for ( ; now >= toleranceTime + 5000000 && ( orderTolerance > 3 || timeTolerance > 9 ); toleranceTime += 5000000 )
        {
            orderTolerance = (UInt32) Max( orderTolerance - 1, 3 );
            timeTolerance = (UInt32) Max( timeTolerance - 1, 9 );
        }
        for ( Int32 i=0; i<newestAcked; ++i )
        {
            if ( FLIGHT != packets[ i ].state )
                continue;
            bool byOrder = GetDistance( i, newestAcked ) >= orderTolerance;
            if ( !byOrder && now < Max( notBefore, packets[ i ].sendTime + GetLossDelay() ) )
                continue;
            packets[ i ].state = byOrder ? LOST_ORDER : LOST_TIME;
            lost.push_back( packets[ i ].sequence );
        }
        UInt64 bytes = 0;
        if ( newestAcked >= 0 && 0 == CountInFlight( bytes ) )
            silentSince = DRN::DRN_TIME_NEVER;
    }

    void OnAcknowledged( UInt64 now, const DRN::CDRNAckRanges& ranges )
    {GUCEF_TRACE;

        Int32 newestBefore = newestAcked;
        bool any = false;
        for ( Int32 i=(Int32)packets.size()-1; i>=0; --i )
        {
            CPacket& packet = packets[ i ];
            if ( ACKED == packet.state || !ranges.Contains( packet.sequence ) )
                continue;
            any = true;
            if ( packet.sequence == ranges.GetNewest() && ranges.GetAckDelay() <= now - packet.sendTime )
            {
                UInt32 value = (UInt32) Max( (UInt32) ( now - packet.sendTime ) - ranges.GetAckDelay(), 1 );
                if ( packet.sendTime >= resumeTime || ( 0 != rtt && value <= rtt + 4 * (UInt64) variance ) )
                {
                    measured = true;
                    trip = value + Min( ranges.GetAckDelay(), AckDelayUs );
                    variance = 0 == rtt ? value / 2 : ( variance * 3 + ( value > rtt ? value - rtt : rtt - value ) ) / 4;
                    rtt = 0 == rtt ? value : ( rtt * 7 + value ) / 8;
                }
            }
            if ( LOST_ORDER == packet.state || LOST_TIME == packet.state )
                toleranceTime = now;
            if ( LOST_ORDER == packet.state )
                orderTolerance = (UInt32) Max( orderTolerance, (UInt32) Min( GetDistance( i, newestBefore ) + 1, 16 ) );
            if ( LOST_TIME == packet.state && packet.sendTime >= timeToleranceSince )
            {
                timeTolerance = (UInt32) Min( timeTolerance + 1, 16 );
                timeToleranceSince = now;
            }
            if ( QUIET != packet.state )
                acked.push_back( packet.sequence );
            packet.state = ACKED;
            if ( i > newestAcked )
                newestAcked = i;
        }
        if ( any )
        {
            UInt64 bytes = 0;
            silentSince = 0 != CountInFlight( bytes ) ? now : DRN::DRN_TIME_NEVER;
            probeBase = now;
            probeCount = 0;
            hadTimeToRead = false;
        }
        FindLost( now );
    }

    UInt64 GetProbeTime( void ) const
    {GUCEF_TRACE;

        UInt64 bytes = 0;
        if ( 0 == CountInFlight( bytes ) )
            return DRN::DRN_TIME_NEVER;
        UInt64 timeout = GetBaseTimeout();
        for ( UInt32 i=0; i<probeCount; ++i )
            timeout = Min( timeout * 2, Max( maxInterval, GetBaseTimeout() ) );
        UInt64 start = probeBase;
        for ( Int32 i=(Int32)packets.size()-1; i>=0 && fromOldest && 0 == probeCount; --i )
            if ( FLIGHT == packets[ i ].state )
                start = i < newestAcked ? probeBase : Max( packets[ i ].sendTime, lastProbe );
        return start + timeout;
    }

    UInt64 GetPersistentTime( void ) const
    {GUCEF_TRACE;

        return DRN::DRN_TIME_NEVER == silentSince ? silentSince : silentSince + 3 * GetBaseTimeout();
    }

    UInt64 GetNextTime( bool withReading ) const
    {GUCEF_TRACE;

        UInt64 time = Min( GetProbeTime(), GetPersistentTime() );
        for ( Int32 i=0; i<newestAcked; ++i )
            if ( FLIGHT == packets[ i ].state )
                time = Min( time, packets[ i ].sendTime + GetLossDelay() );
        return withReading ? Max( time, notBefore ) : time;
    }

    UInt32 TakeProbes( UInt64 now )
    {GUCEF_TRACE;

        if ( now < Max( GetProbeTime(), notBefore ) )
            return 0;
        UInt64 bytes = 0;
        UInt64 oldest = now;
        for ( Int32 i=(Int32)packets.size()-1; i>=0; --i )
            oldest = FLIGHT == packets[ i ].state ? packets[ i ].sendTime : oldest;
        probeCount += now - Max( oldest, steadyFrom ) >= steady ? 1 : 0;
        probeBase = now;
        lastProbe = now;
        return (UInt32) Min( CountInFlight( bytes ), 2 );
    }

    bool TakePersistentLoss( UInt64 now )
    {GUCEF_TRACE;

        if ( now < Max( GetPersistentTime(), notBefore ) )
            return false;
        UInt64 bytes = 0;
        silentSince = 0 != CountInFlight( bytes ) ? now : DRN::DRN_TIME_NEVER;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** The same random events for both; @return what differs first, empty = nothing */
static CORE::CString
CompareWithSlowModel( UInt32 seed, UInt32 firstSequence, UInt32 steps, UInt32 tickUs, UInt32& lateCount, UInt32& probeCount )
{GUCEF_TRACE;

    CSimulatedRandom random;
    random.Seed( seed );
    DRN::CDRNLossRecovery recovery;
    recovery.Reset( firstSequence, AckDelayUs, 0 );
    CSlowModel model;
    if ( 0 == seed % 3 )
    {
        model.maxInterval = 50000 * (UInt64) seed;
        model.fromOldest = true;
        model.steady = 0 == seed % 2 ? 1500000 : 0;
        recovery.SetProbing( (UInt32) model.maxInterval, true, (UInt32) model.steady );
    }
    DRN::CDRNAckRanges received;
    UInt64 newestArrival = 0;
    GUCEF::vector< UInt64 > arrivals;       /**< by index of the packet, 0 = lost or has arrived */
    size_t oldestPending = 0;
    UInt32 next = firstSequence;
    UInt64 now = 5000000;
    recovery.TakeProbes( now );
    for ( UInt32 step=0; step<steps; ++step )
    {
        // silent phases let the timers run; now and then the caller is away, or it is a slow one
        now += 0 != tickUs ? tickUs : random.GetNext() % 6000;
        if ( 0 == random.GetNext() % 200 )
            now += random.GetNext() % 1000000;
        model.NoteTime( now );
        bool silent = ( step / 400 ) % 5 == 4;
        for ( UInt32 n=random.GetNext() % 4; n>0; --n )
        {
            if ( 0 == random.GetNext() % 50 )
                next = Advance( next, 1 + random.GetNext() % 3 );
            UInt32 size = 40 + random.GetNext() % 1200;
            bool wantsAck = 0 != random.GetNext() % 5;
            if ( silent && 0 != random.GetNext() % 40 )
                continue;
            recovery.OnPacketSent( now, next, size, wantsAck ? WantsAck : 0 );
            model.OnSent( now, next, size, wantsAck );
            bool isLost = 0 == random.GetNext() % 20;
            UInt32 jitter = ( step / 1500 ) % 2 != 0 ? 30000 : 2000;
            arrivals.push_back( isLost ? 0 : now + 20000 + random.GetNext() % jitter );
            next = Advance( next, 1 );
        }
        for ( size_t i=oldestPending; i<arrivals.size(); ++i )
        {
            if ( 0 == arrivals[ i ] || arrivals[ i ] > now )
                continue;
            if ( received.IsEmpty() || DRN::DRNIsNewerSequence( model.packets[ i ].sequence, received.GetNewest() ) )
                newestArrival = arrivals[ i ];
            received.Insert( model.packets[ i ].sequence );
            arrivals[ i ] = 0;
        }
        while ( oldestPending < arrivals.size() && 0 == arrivals[ oldestPending ] )
            ++oldestPending;
        if ( !silent && !received.IsEmpty() && 0 != random.GetNext() % 3 )
        {
            received.SetAckDelay( (UInt32) ( now - newestArrival ) );
            DRN::CDRNDeliverySample sample;
            if ( !recovery.OnAcknowledged( now, received, sample ) )
                return "refused";
            model.OnAcknowledged( now, received );
            UInt32 sequence = 0;
            for ( size_t i=0; i<model.acked.size(); ++i )
                if ( !recovery.TakeAcknowledged( sequence ) || sequence != model.acked[ i ] )
                    return "acknowledged";
            if ( recovery.TakeAcknowledged( sequence ) || sample.m_packetsAcked != model.acked.size() )
                return "more acknowledged";
            model.acked.clear();
            lateCount += sample.m_packetsNotLost;
        }
        model.FindLost( now );
        UInt32 sequence = 0;
        for ( size_t i=0; i<model.lost.size(); ++i )
            if ( !recovery.TakeLost( now, sequence ) || sequence != model.lost[ i ] )
                return "lost";
        if ( recovery.TakeLost( now, sequence ) )
            return "more lost";
        model.lost.clear();
        UInt32 probes = recovery.TakeProbes( now );
        if ( probes != model.TakeProbes( now ) )
            return "probes";
        probeCount += probes;
        if ( recovery.TakePersistentLoss( now ) != model.TakePersistentLoss( now ) )
            return "persistent loss";
        UInt64 bytes = 0;
        if ( recovery.GetPacketsInFlight() != model.CountInFlight( bytes ) || recovery.GetBytesInFlight() != bytes )
            return "in flight";
        if ( recovery.GetSmoothedRtt() != model.rtt || recovery.GetRttVariance() != model.variance )
            return "round trip";
        if ( recovery.GetReorderTolerance() != model.orderTolerance )
            return "tolerance";
        if ( recovery.GetNextTime() != model.GetNextTime( true ) )
            return "next time";
        // the model looks at every packet each time: what was settled long ago is left out
        if ( model.packets.size() > 600 && model.newestAcked > 300 )
        {
            for ( UInt32 i=0; i<300; ++i )
                if ( CSlowModel::FLIGHT == model.packets[ i ].state )
                    return "not settled";
            if ( oldestPending < 300 )
                return "not arrived";
            model.packets.erase( model.packets.begin(), model.packets.begin() + 300 );
            arrivals.erase( arrivals.begin(), arrivals.begin() + 300 );
            oldestPending -= 300;
            model.newestAcked -= 300;
        }
    }
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** A steady flow with so many packets in flight and every 50th one lost; @return whether all was as expected */
static bool
RunSteadyFlow( DRN::CDRNLossRecovery& recovery, DRN::CDRNAckRanges& received, UInt32 flight, UInt32 packets, UInt32& next, UInt64& now )
{GUCEF_TRACE;

    DRN::CDRNDeliverySample sample;
    bool result = true;
    for ( UInt32 i=0; i<packets; ++i )
    {
        now += 10;
        recovery.OnPacketSent( now, next, 1000, WantsAck );
        UInt32 arrives = next - flight;
        next = Advance( next, 1 );
        if ( 0 != arrives % 50 )
            received.Insert( arrives );
        if ( 0 != i % 16 || received.IsEmpty() )
            continue;
        result = recovery.OnAcknowledged( now, received, sample ) && result;
        UInt32 sequence = 0;
        while ( recovery.TakeAcknowledged( sequence ) )
            result = 0 != sequence % 50 && result;
        while ( recovery.TakeLost( now, sequence ) )
            result = 0 == sequence % 50 && result;
        result = 0 == recovery.TakeProbes( now ) && result;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
ReadBytes( const UInt8* data, UInt32 size, DRN::CDRNAckRanges& ranges )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( data, size );
    return ranges.Read( reader );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNLossRecoveryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LossRecovery" );

    GUCEF_TESTFW_TESTCASE( "Ranges hold the same as a plain list of what arrived, also over the wrap" )
    try
    {
        CSimulatedRandom random;
        static const UInt32 starts[] = { 1, 5000, 0xFFFFFF00 };
        for ( UInt32 run=0; run<12; ++run )
        {
            UInt32 start = starts[ run % 3 ];
            UInt32 spread = 0 != run % 2 ? 400 : 40;
            DRN::CDRNAckRanges ranges;
            TUInt32Vector arrived( 1200, 0 );       // by index after start
            UInt32 newest = 0;
            UInt32 forgotten = 0;                   // everything before this index may have made room
            bool same = true;
            for ( UInt32 i=0; i<600; ++i )
            {
                UInt32 index = i + random.GetNext() % spread;
                UInt32 sequence = Advance( start, index );
                bool isNew = !ranges.Contains( sequence );
                UInt32 oldestBefore = ranges.IsEmpty() ? index : GetIndex( start, ranges.GetRange( ranges.GetRangeCount() - 1 ).GetOldest() );
                bool taken = ranges.Insert( sequence );
                UInt32 oldest = GetIndex( start, ranges.GetRange( ranges.GetRangeCount() - 1 ).GetOldest() );
                if ( oldest > oldestBefore || ( !taken && isNew ) )
                {
                    same = same && DRN::CDRNAckRanges::MaxRanges == ranges.GetRangeCount();
                    forgotten = oldest > forgotten ? oldest : forgotten;
                }
                same = same && taken == ( isNew && ranges.Contains( sequence ) );
                arrived[ index ] = 1;
                newest = index > newest || 0 == i ? index : newest;
                same = same && ranges.GetNewest() == Advance( start, newest );
                for ( UInt32 n=0; n<=newest; ++n )
                {
                    bool contained = ranges.Contains( Advance( start, n ) );
                    same = same && ( contained == ( 0 != arrived[ n ] ) || ( n < forgotten && !contained ) );
                }
                for ( UInt32 n=1; n<ranges.GetRangeCount(); ++n )
                    same = same && ranges.GetRange( n - 1 ).GetOldest() - ranges.GetRange( n ).newest >= 2;

                UInt32 ackSequence = 0;
                UInt32 ackBits = 0;
                ranges.GetForHeader( ackSequence, ackBits );
                for ( UInt32 bit=0; bit<32; ++bit )
                    same = same && ( 0 != ( ackBits & ( 1U << bit ) ) ) == ranges.Contains( ackSequence - 1 - bit );
                DRN::CDRNAckRanges fromHeader;
                fromHeader.SetFromHeader( ackSequence, ackBits );
                for ( UInt32 n=0; n<=32; ++n )
                    same = same && fromHeader.Contains( ackSequence - n ) == ranges.Contains( ackSequence - n );
                same = same && !fromHeader.ExceedsHeader();
            }
            ASSERT_TRUE( same );
        }
        // the oldest range makes room, and the span is bounded
        DRN::CDRNAckRanges ranges;
        for ( UInt32 i=1; i<=40; ++i )
            ASSERT_TRUE( ranges.Insert( i * 2 ) );
        ASSERT_TRUE( DRN::CDRNAckRanges::MaxRanges == ranges.GetRangeCount() && 80 == ranges.GetNewest() && !ranges.Contains( 16 ) && ranges.Contains( 18 ) );
        ASSERT_TRUE( !ranges.Insert( 4 ) && !ranges.Insert( 80 ) && !ranges.Insert( 0 ) );
        ASSERT_TRUE( ranges.Insert( 80 + DRN::CDRNAckRanges::MaxSpan ) && 1 == ranges.GetRangeCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ranges that are not well-formed are refused, whatever the bytes are" )
    try
    {
        DRN::CDRNAckRanges ranges;
        static const UInt8 good[] = { 100, 7, 2, 2, 0, 10, 5, 20 };
        ASSERT_TRUE( ReadBytes( good, sizeof( good ), ranges ) );
        ASSERT_TRUE( 100 == ranges.GetNewest() && 2 == ranges.GetRangeCount() && 91 == ranges.GetRange( 0 ).GetOldest() );
        ASSERT_TRUE( 85 == ranges.GetRange( 1 ).newest && 66 == ranges.GetRange( 1 ).GetOldest() && 2 == ranges.GetPlainReceived() );
        static const UInt8 bad[][ 12 ] =
        {
            { 8, 0, 7, 2, 2, 0, 10, 5, 20 },                        // newest is 0
            { 6, 100, 7, 2, 0, 0, 10 },                             // no ranges
            { 8, 100, 7, 2, 33, 0, 1, 1, 1 },                       // too many
            { 8, 100, 7, 2, 2, 1, 10, 5, 20 },                      // a gap before the first range
            { 8, 100, 7, 2, 2, 0, 10, 0, 20 },                      // no gap between two
            { 8, 100, 7, 2, 2, 0, 0, 5, 20 },                       // an empty range
            { 6, 100, 7, 2, 1, 0, 101 },                            // runs over 0
            { 8, 100, 7, 2, 2, 0, 10, 5, 86 },                      // the same in the second range
            { 8, 100, 7, 2, 2, 0, 10, 90, 1 },                      // the second range is 0
            { 7, 100, 7, 2, 2, 0, 10, 5 },                          // cut off
            { 11, 0xFF, 0xFF, 0xFF, 0xFF, 0x1F, 7, 2, 1, 0, 1, 1 }  // more than 32 bits
        };
        for ( size_t i=0; i<sizeof( bad ) / sizeof( bad[ 0 ] ); ++i )
        {
            bool taken = ReadBytes( bad[ i ] + 1, bad[ i ][ 0 ], ranges );
            if ( taken )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Malformed ranges " << (UInt32) i << " were taken" );
            ASSERT_TRUE( !taken && ranges.IsEmpty() );
        }
        ASSERT_TRUE( !ranges.AddOlderRange( 200000, DRN::CDRNAckRanges::MaxSpan + 1 ) && ranges.AddOlderRange( 200000, DRN::CDRNAckRanges::MaxSpan ) );
        ASSERT_TRUE( !ranges.AddOlderRange( 200000 - DRN::CDRNAckRanges::MaxSpan - 1, 1 ) );
        ranges.Clear();
        ASSERT_TRUE( ranges.AddOlderRange( 100, 10 ) && !ranges.AddOlderRange( 90, 5 ) && !ranges.AddOlderRange( 91, 5 ) && ranges.AddOlderRange( 89, 5 ) );

        CSimulatedRandom random;
        UInt32 takenCount = 0;
        bool wellFormed = true;
        for ( UInt32 i=0; i<100000; ++i )
        {
            // a good one with up to three bytes changed
            UInt8 data[ 24 ] = { 100, 7, 2, 4, 0, 10, 5, 20, 1, 1, 2, 5, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9 };
            for ( UInt32 n=random.GetNext() % 4; n>0; --n )
                data[ random.GetNext() % 12 ] = (UInt8) ( random.GetNext() >> ( random.GetNext() % 32 ) );
            DRN::CDRNWireReader reader( data, sizeof( data ) );
            if ( !ranges.Read( reader ) )
            {
                wellFormed = wellFormed && ranges.IsEmpty();
                continue;
            }
            ++takenCount;
            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            DRN::CDRNAckRanges again;
            wellFormed = wellFormed && ranges.Write( writer ) && writer.GetOffset() == ranges.GetEncodedSize();
            wellFormed = wellFormed && ReadBytes( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset(), again );
            wellFormed = wellFormed && again.GetRangeCount() == ranges.GetRangeCount() && !ranges.Contains( 0 );
            wellFormed = wellFormed && ranges.GetNewest() - ranges.GetRange( ranges.GetRangeCount() - 1 ).GetOldest() < DRN::CDRNAckRanges::MaxSpan;
        }
        ASSERT_TRUE( wellFormed && takenCount > 1000 );
        // bits of the header for sequences around 0
        ranges.SetFromHeader( 2, 0xFFFFFFFF );
        ASSERT_TRUE( !ranges.Contains( 0 ) && ranges.Contains( 1 ) && ranges.Contains( 0xFFFFFFFF ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A burst without loss sends nothing again and needs no probe" )
    try
    {
        CTransfer transfer;
        transfer.forward.Configure( 1000000, 20000, 0, 0 );
        transfer.backward.Configure( 1000000, 20000, 0, 0 );
        ASSERT_TRUE( transfer.Run( 10000000 ) );
        ASSERT_TRUE( 0 == transfer.repeats && 0 == transfer.probes && 0 == transfer.persistentLosses && 1000 == transfer.packetsSent );
        // acknowledgements that are lost do not change that
        CTransfer lossy;
        lossy.forward.Configure( 1000000, 20000, 0, 0 );
        lossy.backward.Configure( 1000000, 20000, 0, 0.5 );
        lossy.bytesPerSecond = 900000;
        lossy.messageCount = 3000;
        ASSERT_TRUE( lossy.Run( 20000000 ) );
        ASSERT_TRUE( 0 == lossy.recovery.GetPacketsLost() && lossy.repeats == lossy.probes && lossy.probes <= 20 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Random loss repeats what was lost and little more" )
    try
    {
        for ( UInt32 run=0; run<4; ++run )
        {
            CTransfer transfer;
            transfer.forward.SetSeed( 10 + run );
            transfer.forward.Configure( 1000000, 30000, 0, 0.02 );
            transfer.backward.Configure( 1000000, 30000, 0, 0.02 );
            transfer.bytesPerSecond = 500000;
            transfer.messageCount = 5000;
            transfer.useProbes = 0 == run % 2;
            ASSERT_TRUE( transfer.Run( 60000000 ) );
            UInt64 lost = transfer.forward.GetStats( 0 ).packetsLost;
            ASSERT_TRUE( lost > 50 && transfer.repeats * 10 <= lost * 11 && transfer.unnecessary <= 3 );
            // sent again as soon as three later packets are known to have arrived
            ASSERT_TRUE( transfer.maxMessageTimeUs < 400000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A loss of many packets in a row, and a path that is dead for a while" )
    try
    {
        CTransfer burst;
        burst.forward.Configure( 1000000, 30000, 0, 0 );
        burst.backward.Configure( 1000000, 30000, 0, 0 );
        burst.forwardDisturbance.dropFrom = burst.now + 500000;
        burst.forwardDisturbance.dropUntil = burst.now + 540000;
        burst.bytesPerSecond = 500000;
        burst.messageCount = 1000;
        ASSERT_TRUE( burst.Run( 10000000 ) );
        ASSERT_TRUE( burst.repeats == burst.forward.GetStats( 0 ).packetsFiltered && 0 == burst.unnecessary && 0 == burst.probes );
        ASSERT_TRUE( burst.maxMessageTimeUs < 160000 );

        for ( UInt32 run=0; run<2; ++run )
        {
            CTransfer dead;
            dead.forward.Configure( 1000000, 30000, 0, 0 );
            dead.backward.Configure( 1000000, 30000, 0, 0 );
            dead.forwardDisturbance.dropFrom = dead.backwardDisturbance.dropFrom = dead.now + 100000;
            dead.forwardDisturbance.dropUntil = dead.backwardDisturbance.dropUntil = dead.now + 1500000;
            dead.bytesPerSecond = 500000;
            dead.messageCount = 100;
            dead.useProbes = 0 == run;
            ASSERT_TRUE( dead.Run( 20000000 ) );
            // probes double their distance: a few find out that the path is back
            ASSERT_TRUE( dead.persistentLosses >= 3 && dead.repeats < 80 && dead.maxMessageTimeUs < 2000000 );
            ASSERT_TRUE( 0 != run || ( dead.probes >= 6 && dead.probes <= 14 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Packets that overtake each other are sent again only until the tolerance fits" )
    try
    {
        CTransfer transfer;
        transfer.forward.Configure( 0, 30000, 0, 0 );
        transfer.backward.Configure( 0, 30000, 0, 0 );
        transfer.forwardDisturbance.jitterUs = 8000;
        transfer.bytesPerSecond = 1000000;
        transfer.messageCount = 5000;
        ASSERT_TRUE( transfer.Run( 60000000 ) );
        ASSERT_TRUE( transfer.recovery.GetReorderTolerance() > 6 && transfer.recovery.GetReorderTolerance() <= 16 );
        ASSERT_TRUE( transfer.repeats > 0 && transfer.repeats <= 40 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A packet is lost when three later ones arrived, not when two did" )
    try
    {
        CManual link;
        UInt32 first = link.Send( 10 );
        link.now += 100000;
        ASSERT_TRUE( link.Ack( first + 2, 2 ) && 0 == link.TakeLost() && 8 == link.recovery.GetPacketsInFlight() );
        ASSERT_TRUE( link.Ack( first + 3 ) );
        // the sample has the loss that the same acknowledgement showed
        ASSERT_TRUE( 1 == link.sample.m_packetsLost && 1000 == link.sample.m_bytesLost && 6000 == link.sample.m_bytesInFlight );
        UInt32 sequence = 0;
        ASSERT_TRUE( link.recovery.TakeLost( link.now, sequence ) && first == sequence && !link.recovery.TakeLost( link.now, sequence ) );
        ASSERT_TRUE( link.Ack( first + 3 ) && 0 == link.sample.m_packetsLost && 1 == link.recovery.GetPacketsLost() );
        // the size of a datagram was tested: that is no loss for the sample
        CManual test;
        first = test.Send( 1, WantsAck | DRN::CDRNLossRecovery::PACKETFLAG_SIZE_TEST );
        test.Send( 3 );
        test.now += 100000;
        ASSERT_TRUE( test.Ack( first + 3, 3 ) && 0 == test.sample.m_packetsLost && 0 == test.sample.m_bytesLost && 1 == test.TakeLost() && 0 == test.recovery.GetBytesInFlight() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A packet is lost 9/8 of a round trip after it left when a newer one arrived" )
    try
    {
        CManual link;
        UInt32 rtt = link.recovery.GetSmoothedRtt();
        ASSERT_TRUE( 100000 == rtt );
        UInt64 sendTime = link.now;
        UInt32 first = link.Send();
        link.now += 1000;
        link.Send( 2 );
        link.now += 100000;
        ASSERT_TRUE( link.Ack( first + 1 ) && 0 == link.TakeLost() );
        ASSERT_TRUE( sendTime + 112500 == link.recovery.GetNextTime() );
        link.now = sendTime + 112499;
        ASSERT_TRUE( 0 == link.TakeLost() );
        link.now = sendTime + 112500;
        UInt32 sequence = 0;
        ASSERT_TRUE( link.recovery.TakeLost( link.now, sequence ) && first == sequence && !link.recovery.TakeLost( link.now, sequence ) );
        // the packet after the newest that arrived is never lost by time alone
        link.now += 40000;
        ASSERT_TRUE( 0 == link.TakeLost() && 1 == link.recovery.GetPacketsInFlight() );
        // on a short path clocks and callers are not more precise than a millisecond
        DRN::CDRNLossRecovery lan;
        DRN::CDRNAckRanges ranges;
        DRN::CDRNDeliverySample sample;
        lan.Reset( 1, AckDelayUs, 0 );
        lan.OnPacketSent( 1000, 1, 100, WantsAck );
        lan.OnPacketSent( 1000, 2, 100, WantsAck );
        ranges.Insert( 2 );
        ASSERT_TRUE( lan.OnAcknowledged( 1200, ranges, sample ) && 0 == sample.m_packetsLost && 2000 == lan.GetNextTime() );
        // the latest round trip counts when it is the longer one, with the wait the receiver is allowed
        CManual slower;
        sendTime = slower.now;
        first = slower.Send( 2 );
        slower.now += 145000;
        ASSERT_TRUE( slower.Ack( first + 1, 1, 25000 ) && slower.recovery.GetSmoothedRtt() < 105000 );
        ASSERT_TRUE( 1 == slower.sample.m_packetsLost );
        CManual later;
        sendTime = later.now;
        first = later.Send( 2 );
        later.now += 144000;
        ASSERT_TRUE( later.Ack( first + 1, 1, 4000 ) && 0 == later.TakeLost() && sendTime + 162000 == later.recovery.GetNextTime() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes come after a silence that doubles, and an acknowledgement starts it over" )
    try
    {
        CManual link;
        UInt32 first = link.Send( 5 );
        UInt32 timeout = link.recovery.GetTimeout();
        // the variance has gone down to nothing, a millisecond stays
        ASSERT_TRUE( 100000 + 1000 + AckDelayUs == timeout );
        UInt64 start = link.now;
        UInt64 wait = timeout;
        for ( UInt32 i=0; i<8; ++i )
        {
            // persistent loss is due in between
            while ( link.recovery.GetNextTime() < start + wait )
            {
                link.now = link.recovery.GetNextTime();
                ASSERT_TRUE( link.recovery.TakePersistentLoss( link.now ) && 0 == link.recovery.TakeProbes( link.now ) );
            }
            link.now = start + wait - 1;
            ASSERT_TRUE( 0 == link.recovery.TakeProbes( link.now ) && 0 == link.TakeLost() );
            link.now = start + wait;
            ASSERT_TRUE( 0 == link.TakeLost() && 2 == link.recovery.TakeProbes( link.now ) && 0 == link.recovery.TakeProbes( link.now ) );
            link.recovery.TakePersistentLoss( link.now );
            start = link.now;
            wait = wait * 2 < 500000 ? wait * 2 : 500000;
            ASSERT_TRUE( wait == link.recovery.GetTimeout() );
        }
        ASSERT_TRUE( 5 == link.recovery.GetPacketsInFlight() && 0 == link.recovery.GetPacketsLost() );
        UInt32 probe = link.Send( 1, WantsAck | DRN::CDRNLossRecovery::PACKETFLAG_PROBE );
        link.now += 100000;
        ASSERT_TRUE( link.Ack( probe ) && 5 == link.TakeLost() && first + 5 == probe && timeout == link.recovery.GetTimeout() );
        // one packet, one probe; and none when nothing is on its way
        ASSERT_TRUE( DRN::DRN_TIME_NEVER == link.recovery.GetNextTime() && 0 == link.recovery.TakeProbes( link.now + 40000 ) );
        link.Send();
        link.now += timeout;
        ASSERT_TRUE( 1 == link.recovery.TakeProbes( link.now ) );
        // the shortest timeout is a setting
        CManual slow;
        slow.recovery.SetTimes( AckDelayUs, 700000 );
        ASSERT_TRUE( 700000 == slow.recovery.GetTimeout() );
        // the limit is one of the doubling and not of the timeout
        slow.Send();
        slow.now += 700000;
        ASSERT_TRUE( 1 == slow.recovery.TakeProbes( slow.now ) && 700000 == slow.recovery.GetTimeout() );
        slow.recovery.SetProbing( 900000, false, 0 );
        ASSERT_TRUE( 900000 == slow.recovery.GetTimeout() );
        // no setting and no peer makes it shorter than 10 ms
        DRN::CDRNLossRecovery lying;
        DRN::CDRNAckRanges ranges;
        DRN::CDRNDeliverySample sample;
        lying.Reset( 1, 0, 0 );
        lying.OnPacketSent( 1000, 1, 100, WantsAck );
        ranges.Insert( 1 );
        ranges.SetAckDelay( 60000 );
        ASSERT_TRUE( lying.OnAcknowledged( 61000, ranges, sample ) && 1 == lying.GetSmoothedRtt() && 10000 == lying.GetTimeout() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A sender that never stops still finds out that nothing arrives" )
    try
    {
        CManual link;
        UInt64 start = link.now;
        UInt32 probes = 0;
        UInt64 firstProbe = 0;
        for ( UInt32 i=0; i<30; ++i )
        {
            link.Send();
            link.now += 10000;
            if ( 0 != link.recovery.TakeProbes( link.now ) && 0 == probes++ )
                firstProbe = link.now - start;
        }
        ASSERT_TRUE( 1 == probes && firstProbe >= link.recovery.GetSmoothedRtt() && firstProbe <= 120000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A caller without probes gets the oldest packets instead" )
    try
    {
        DRN::CDRNLossRecovery recovery;
        recovery.Reset( 1, AckDelayUs, 0 );
        UInt64 now = 1000000;
        for ( UInt32 i=1; i<=5; ++i )
            recovery.OnPacketSent( now, i, 1000, WantsAck );
        UInt32 sequence = 0;
        now += 199999;
        ASSERT_TRUE( !recovery.TakeLost( now, sequence ) );
        now += 1;
        ASSERT_TRUE( now == recovery.GetNextTime() );
        ASSERT_TRUE( recovery.TakeLost( now, sequence ) && 1 == sequence && recovery.TakeLost( now, sequence ) && 2 == sequence );
        ASSERT_TRUE( !recovery.TakeLost( now, sequence ) && now + 400000 == recovery.GetNextTime() && 3 == recovery.GetPacketsInFlight() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A lost packet that arrives after all is reported, and the tolerance for order rises and falls" )
    try
    {
        CManual link;
        UInt32 first = link.Send( 10 );
        link.now += 100000;
        ASSERT_TRUE( link.Ack( first + 6, 6 ) && 1 == link.TakeLost() && 6 == link.TakeAcknowledged() );
        UInt64 delivered = link.sample.m_delivered;
        ASSERT_TRUE( link.Ack( first ) && 1 == link.TakeAcknowledged() && 1 == link.sample.m_packetsNotLost && 1000 == link.sample.m_bytesNotLost );
        ASSERT_TRUE( delivered + 1000 == link.sample.m_delivered && 1 == link.recovery.GetPacketsNotLost() && 0 == link.sample.m_packetsLost );
        ASSERT_TRUE( 7 == link.recovery.GetReorderTolerance() && 3000 == link.recovery.GetBytesInFlight() );
        ASSERT_TRUE( link.Ack( first ) && 0 == link.TakeAcknowledged() );
        // a distance of six is no loss any more, one of seven is
        link.Ack( first + 9, 3 );
        first = link.Send( 10 );
        link.now += 100000;
        ASSERT_TRUE( link.Ack( first + 6, 6 ) && 0 == link.TakeLost() );
        link.Ack( first + 9, 10 );
        first = link.Send( 10 );
        link.now += 100000;
        ASSERT_TRUE( link.Ack( first + 7, 7 ) && 1 == link.TakeLost() );
        // one that arrives before the caller asks is not given as lost at all
        link.Drain();
        CManual quick;
        first = quick.Send( 5 );
        quick.now += 100000;
        ASSERT_TRUE( quick.Ack( first + 4, 4 ) && quick.Ack( first ) && 0 == quick.TakeLost() && 5 == quick.TakeAcknowledged() );
        // never more than 16
        CManual far;
        first = far.Send( 60 );
        far.now += 100000;
        ASSERT_TRUE( far.Ack( first + 50, 50 ) && far.Ack( first ) && 16 == far.recovery.GetReorderTolerance() );
        far.Ack( first + 59, 60 );
        far.Drain();
        // it falls a step for every five seconds in which no lost packet arrives
        UInt64 raised = far.now;
        far.now = raised + 4999999;
        far.TakeLost();
        ASSERT_TRUE( 16 == far.recovery.GetReorderTolerance() );
        far.now = raised + 5000000;
        far.TakeLost();
        ASSERT_TRUE( 15 == far.recovery.GetReorderTolerance() );
        far.now = raised + 5000000 * (UInt64) 14;
        far.TakeLost();
        ASSERT_TRUE( 3 == far.recovery.GetReorderTolerance() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The tolerance for time rises once per round trip when it was too small" )
    try
    {
        CManual link;
        static const UInt64 expected[] = { 112500, 125000, 137500, 150000, 162500, 175000, 187500, 200000, 200000 };
        for ( UInt32 i=0; i<9; ++i )
        {
            UInt64 sendTime = link.now;
            UInt32 first = link.Send( 3 );
            link.now += 100000;
            ASSERT_TRUE( link.Ack( first + 2 ) && 0 == link.TakeLost() );
            ASSERT_TRUE( sendTime + expected[ i ] == link.recovery.GetNextTime() );
            link.now = sendTime + expected[ i ];
            ASSERT_TRUE( 2 == link.TakeLost() );
            link.now += 1000;
            ASSERT_TRUE( link.Ack( first + 2, 3 ) && 2 == link.sample.m_packetsNotLost );
            link.Drain();
            link.now += 1000;
        }
        ASSERT_TRUE( 3 == link.recovery.GetReorderTolerance() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Persistent loss is told once for each three timeouts without an acknowledgement" )
    try
    {
        CManual link;
        UInt32 timeout = link.recovery.GetTimeout();
        link.Send( 3 );
        UInt64 start = link.now;
        UInt32 told = 0;
        for ( ; link.now<start+9*(UInt64)timeout+1000; link.now+=1000 )
        {
            link.recovery.TakeProbes( link.now );
            if ( link.recovery.TakePersistentLoss( link.now ) )
            {
                ++told;
                ASSERT_TRUE( link.now - start >= told * 3 * (UInt64) timeout && link.now - start < told * ( 3 * (UInt64) timeout + 1000 ) );
                ASSERT_TRUE( !link.recovery.TakePersistentLoss( link.now ) );
            }
        }
        ASSERT_TRUE( 3 == told );
        // packets keep arriving: there is loss, but the path is not dead
        CManual alive;
        for ( UInt32 i=0; i<100; ++i )
        {
            UInt32 first = alive.Send( 5 );
            alive.now += 100000;
            alive.Ack( first + 4 );
            ASSERT_TRUE( ( 0 == i ? 2 : 4 ) == alive.TakeLost() );
            ASSERT_TRUE( !alive.recovery.TakePersistentLoss( alive.now ) );
        }
        alive.now += 12500;
        ASSERT_TRUE( 2 == alive.TakeLost() && DRN::DRN_TIME_NEVER == alive.recovery.GetNextTime() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The round trip leaves out the wait at the receiver" )
    try
    {
        CManual link;
        UInt32 first = link.Send( 1, 0 );           // it wants no acknowledgement, and measures all the same
        link.now += 3100000;
        ASSERT_TRUE( link.Ack( first, 1, 3000000 ) && 100000 == link.sample.m_rttUs && 0 == link.sample.m_packetsAcked && 100000 == link.recovery.GetSmoothedRtt() );
        // not the newest one that is acknowledged, or acknowledged before: no measurement
        first = link.Send( 3 );
        link.now += 50000;
        ASSERT_TRUE( link.Ack( first + 1 ) && 50000 == link.sample.m_rttUs && 50000 == link.sample.m_minRttUs );
        link.now += 50000;
        ASSERT_TRUE( link.Ack( first + 1, 2 ) && 0 == link.sample.m_rttUs && 1 == link.sample.m_packetsAcked );
        // nobody waits longer than the whole trip took
        UInt32 smoothed = link.recovery.GetSmoothedRtt();
        ASSERT_TRUE( link.Ack( first + 2, 1, 100001 ) && 0 == link.sample.m_rttUs && 1 == link.sample.m_packetsAcked );
        ASSERT_TRUE( smoothed == link.recovery.GetSmoothedRtt() && 50000 == link.recovery.GetMinRtt() );
        // the average and the variance move by 1/8 and 1/4
        CManual average;
        first = average.Send();
        average.now += 110000;
        average.recovery.TakeProbes( average.now );
        average.now += 70000;
        average.Ack( first );
        ASSERT_TRUE( 110000 == average.recovery.GetSmoothedRtt() && 180000 == average.recovery.GetLatestRtt() );
        ASSERT_TRUE( average.recovery.GetRttVariance() >= 20000 && average.recovery.GetRttVariance() < 20010 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A caller that did not run for a second draws no wrong conclusions" )
    try
    {
        for ( UInt32 run=0; run<2; ++run )
        {
            CManual link;
            UInt32 first = link.Send( 10 );
            UInt32 smoothed = link.recovery.GetSmoothedRtt();
            UInt32 timeout = link.recovery.GetTimeout();
            link.now += 1000000;
            if ( 0 == run )
            {
                // the timers are asked before what waits is read
                ASSERT_TRUE( 0 == link.TakeLost() && 0 == link.recovery.TakeProbes( link.now ) && !link.recovery.TakePersistentLoss( link.now ) );
                ASSERT_TRUE( link.now + 5000 == link.recovery.GetNextTime() );
            }
            ASSERT_TRUE( link.Ack( first + 4, 5 ) && 0 == link.sample.m_rttUs && link.sample.m_isSenderLimited );
            ASSERT_TRUE( link.Ack( first + 9, 10 ) && 10 == link.TakeAcknowledged() && 0 == link.TakeLost() );
            ASSERT_TRUE( smoothed == link.recovery.GetSmoothedRtt() && timeout == link.recovery.GetTimeout() );
            // packets from here on measure
            first = link.Send();
            link.now += 120000;
            ASSERT_TRUE( link.Ack( first ) && 120000 == link.sample.m_rttUs );
        }
        // when nothing had arrived the probes come after all
        CManual silent;
        silent.Send( 3 );
        silent.now += 1000000;
        silent.recovery.TakeProbes( silent.now );
        silent.now += 5000;
        ASSERT_TRUE( 2 == silent.recovery.TakeProbes( silent.now ) && !silent.recovery.TakePersistentLoss( silent.now ) );
        // after one pause the next counts in full, until a packet leaves with nothing before it
        DRN::CDRNLossRecovery again;
        again.Reset( 1, AckDelayUs, 0 );
        UInt64 now = 1000000;
        UInt32 sequence = 0;
        for ( UInt32 i=1; i<=2; ++i )
        {
            again.OnPacketSent( now, i, 100, WantsAck );
            now += 1000000;
            ASSERT_TRUE( !again.TakeLost( now, sequence ) );
            now += 1000000;
            ASSERT_TRUE( again.TakeLost( now, sequence ) && i == sequence && !again.TakeLost( now, sequence ) );
            again.TakePersistentLoss( now );
        }
        // a caller that is late each time sees a longer round trip all the same
        CManual late;
        for ( UInt32 i=0; i<40; ++i )
        {
            UInt32 first = late.Send();
            late.now += 400000;
            late.Ack( first );
            late.Drain();
        }
        ASSERT_TRUE( late.recovery.GetSmoothedRtt() > 300000 );

        CTransfer transfer;
        transfer.forward.Configure( 1000000, 20000, 0, 0 );
        transfer.backward.Configure( 1000000, 20000, 0, 0 );
        transfer.bytesPerSecond = 500000;
        transfer.messageCount = 2000;
        transfer.pauseFrom = transfer.now + 1000000;
        transfer.pauseUntil = transfer.now + 2000000;
        ASSERT_TRUE( transfer.Run( 20000000 ) );
        ASSERT_TRUE( 0 == transfer.repeats && 0 == transfer.persistentLosses && transfer.maxSmoothedRttUs < 60000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Another path is measured by packets sent on it only" )
    try
    {
        CManual link;
        UInt32 first = link.Send( 4 );
        link.now += 50000;
        link.recovery.OnPathChanged( link.now );
        ASSERT_TRUE( 0 == link.recovery.GetSmoothedRtt() && 0 == link.recovery.GetMinRtt() && 4 == link.recovery.GetPacketsInFlight() );
        ASSERT_TRUE( link.now + 200000 == link.recovery.GetNextTime() );
        UInt32 second = link.Send( 4 );
        link.now += 50000;
        ASSERT_TRUE( link.Ack( first ) && 0 == link.sample.m_rttUs && 0 == link.sample.m_deliveryRate && 1 == link.sample.m_packetsAcked );
        link.now += 10000;
        ASSERT_TRUE( link.Ack( second ) && 60000 == link.sample.m_rttUs && 60000 == link.recovery.GetSmoothedRtt() );
        // packets of the old path that come late say nothing about the order on this one
        ASSERT_TRUE( link.Ack( second + 3, 4 ) && 3 == link.TakeLost() );
        ASSERT_TRUE( link.Ack( first + 3, 3 ) && 0 == link.sample.m_packetsNotLost && 3 == link.recovery.GetPacketsNotLost() && 3 == link.recovery.GetReorderTolerance() );
        ASSERT_TRUE( 0 == link.recovery.GetPacketsInFlight() );
        // the timers start with the path, and losses on the one before stay out of the samples
        CManual moved;
        moved.recovery.SetProbing( 250000, true, 0 );
        first = moved.Send( 3 );
        moved.now += 100000;
        moved.Ack( first + 2 );
        moved.now += 12500;
        ASSERT_TRUE( 2 == moved.TakeLost() );
        moved.Send();
        moved.now += 50000;
        moved.recovery.OnPathChanged( moved.now );
        ASSERT_TRUE( moved.now + 200000 == moved.recovery.GetNextTime() );
        ASSERT_TRUE( moved.Ack( first + 2 ) && 0 == moved.sample.m_packetsLost && 0 == moved.sample.m_bytesLost );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A slow caller loses nothing for ever: losses, probes and persistent loss come at every tick" )
    try
    {
        static const UInt32 ticks[] = { 55000, 100000, 1000000 };
        for ( UInt32 n=0; n<3; ++n )
        {
            // nothing arrives
            CManual dead;
            dead.Send( 3 );
            UInt32 probes = 0;
            UInt32 persistent = 0;
            for ( UInt32 i=0; i<40; ++i )
            {
                dead.now += ticks[ n ];
                ASSERT_TRUE( 0 == dead.TakeLost() );
                probes += dead.recovery.TakeProbes( dead.now );
                persistent += dead.recovery.TakePersistentLoss( dead.now ) ? 1 : 0;
            }
            ASSERT_TRUE( probes >= ( 0 == n ? 8U : 14U ) && persistent >= 4 );

            // every packet in five is lost, and one leaves with each tick
            CManual flow;
            UInt32 lost = 0;
            UInt32 sequence = flow.Send();
            for ( UInt32 i=1; i<=100; ++i )
            {
                flow.now += ticks[ n ];
                if ( 0 != i % 5 )
                    ASSERT_TRUE( flow.Ack( sequence ) );
                lost += flow.TakeLost();
                flow.recovery.TakeProbes( flow.now );
                sequence = flow.Send();
                // the loss is known two ticks after the acknowledgement of the next packet at the latest
                ASSERT_TRUE( flow.recovery.GetPacketsInFlight() <= 4 );
            }
            ASSERT_TRUE( lost >= 19 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes from the oldest packet repeat the end of a burst sooner, and do not come with every acknowledgement" )
    try
    {
        for ( UInt32 run=0; run<2; ++run )
        {
            CManual link;
            link.recovery.SetProbing( 250000, 0 != run, 0 );
            UInt32 timeout = link.recovery.GetTimeout();
            UInt64 start = link.now;
            UInt32 first = link.Send( 5 );
            link.now += 100000;
            ASSERT_TRUE( link.Ack( first + 3, 4 ) && 0 == link.TakeLost() );
            ASSERT_TRUE( ( 0 != run ? start : link.now ) + timeout == link.recovery.GetNextTime() );
            if ( 0 == run )
                continue;
            link.now = start + timeout;
            ASSERT_TRUE( 1 == link.recovery.TakeProbes( link.now ) );
            // an acknowledgement of an older packet starts the doubling over, the last probe still counts
            CManual flow;
            flow.recovery.SetProbing( 250000, true, 0 );
            start = flow.now;
            first = flow.Send( 40 );
            flow.now += timeout;
            ASSERT_TRUE( 2 == flow.recovery.TakeProbes( flow.now ) );
            for ( UInt32 i=0; i<40; ++i )
            {
                flow.now += 1000;
                ASSERT_TRUE( flow.Ack( first + i ) && 0 == flow.TakeLost() && 0 == flow.recovery.TakeProbes( flow.now ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What is in flight has a limit, and the oldest packet makes room" )
    try
    {
        static const UInt32 limit = DRN::CDRNLossRecovery::MaxInFlight;
        CManual link;
        UInt32 first = link.Send( limit - 1 );
        ASSERT_TRUE( !link.recovery.IsFull() );
        link.Send();
        ASSERT_TRUE( link.recovery.IsFull() && limit == link.recovery.GetPacketsInFlight() && 0 == link.recovery.GetPacketsLost() );
        bool allocates = false;
        for ( UInt32 i=0; i<1000; ++i )
        {
            StartAllocationCounting();
            link.Send();
            UInt32 sequence = 0;
            bool lost = link.recovery.TakeLost( link.now, sequence );
            allocates = 0 != StopAllocationCounting() || allocates;
            ASSERT_TRUE( lost && first + i == sequence );
        }
        ASSERT_TRUE( !allocates && limit == link.recovery.GetPacketsInFlight() && (UInt64) limit * 1000 == link.recovery.GetBytesInFlight() );
        // a sequence far ahead pushes out all of them
        link.next += 0x40000000;
        StartAllocationCounting();
        link.Send();
        allocates = 0 != StopAllocationCounting();
        ASSERT_TRUE( !allocates && 1 == link.recovery.GetPacketsInFlight() && 1000 == link.recovery.GetBytesInFlight() && !link.recovery.IsFull() );
        ASSERT_TRUE( limit == link.TakeLost() );
        link.now += 50000;
        ASSERT_TRUE( link.Ack( link.next - 1 ) && 1 == link.sample.m_packetsAcked && !link.Ack( link.next - 2 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A lost packet is remembered as long as a flight takes, and one given up is not a sign of the path" )
    try
    {
        // 200 in flight all the time, the first one arrives after 390 others
        CManual link;
        UInt32 first = link.Send( 200 );
        for ( UInt32 i=1; i<=190; ++i )
        {
            link.now += 1000;
            link.Send();
            ASSERT_TRUE( link.Ack( first + i ) );
        }
        ASSERT_TRUE( link.recovery.GetPacketsInFlight() < 201 && 1 == link.TakeLost() );
        link.TakeAcknowledged();
        ASSERT_TRUE( link.Ack( first ) && 1 == link.TakeAcknowledged() && 1 == link.sample.m_packetsNotLost );

        DRN::CDRNLossRecovery recovery;
        DRN::CDRNAckRanges ranges;
        DRN::CDRNDeliverySample sample;
        recovery.Reset( 1, 0, 0 );
        for ( UInt32 i=1; i<=4; ++i )
            recovery.OnPacketSent( 1000, i, 100, WantsAck );
        UInt32 sequence = 0;
        ASSERT_TRUE( recovery.TakeLost( 201000, sequence ) && recovery.TakeLost( 201000, sequence ) && !recovery.TakeLost( 201000, sequence ) );
        ranges.AddOlderRange( 4, 4 );
        ASSERT_TRUE( recovery.OnAcknowledged( 201000, ranges, sample ) && 2 == sample.m_packetsNotLost && 200 == sample.m_bytesNotLost );
        // 9/8 of the round trip of 200 ms, as before
        recovery.OnPacketSent( 300000, 5, 100, WantsAck );
        recovery.OnPacketSent( 300000, 6, 100, WantsAck );
        ranges.Clear();
        ranges.AddOlderRange( 6, 1 );
        recovery.OnAcknowledged( 500000, ranges, sample );
        ASSERT_TRUE( 300000 + 225000 == recovery.GetNextTime() && 3 == recovery.GetReorderTolerance() );

        // the size of a datagram was tested: that it was late says nothing either
        CManual test;
        first = test.Send( 1, WantsAck | DRN::CDRNLossRecovery::PACKETFLAG_SIZE_TEST );
        test.Send( 3 );
        test.now += 100000;
        test.Ack( first + 3, 3 );
        ASSERT_TRUE( test.Ack( first ) && 1 == test.sample.m_packetsAcked && 0 == test.sample.m_packetsNotLost && 0 == test.sample.m_bytesNotLost );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A path that stood still does not make the next probe wait" )
    try
    {
        // 60 packets per second with a round trip of 60 ms until all of them are held for a while and then delivered; one
        // acknowledgement for 16 packets
        static const UInt64 stalls[] = { 1000000, 3000000 };
        for ( UInt32 n=0; n<2; ++n )
        {
            DRN::CDRNLossRecovery recovery;
            recovery.Reset( 1, AckDelayUs, 15000 );
            recovery.SetProbing( 250000, true, 0 );
            DRN::CDRNDeliverySample sample;
            GUCEF::vector< UInt64 > arrivals;
            UInt64 stallStart = 3000000;
            UInt64 stallEnd = stallStart + stalls[ n ];
            UInt64 now = 1000000;
            UInt64 nextSend = now;
            UInt32 read = 0;
            UInt32 sequence = 0;
            for ( ; now<stallEnd+400000; now+=1000 )
            {
                if ( now >= nextSend && now < stallEnd )
                {
                    UInt64 arrival = now + 60000;
                    arrivals.push_back( arrival >= stallStart && arrival < stallEnd ? stallEnd : arrival );
                    recovery.OnPacketSent( now, (UInt32) arrivals.size(), 100, WantsAck );
                    nextSend += 16667;
                }
                while ( read < arrivals.size() && arrivals[ read ] <= now )
                {
                    UInt32 before = read;
                    while ( read < arrivals.size() && arrivals[ read ] <= now && read - before < 16 )
                        ++read;
                    DRN::CDRNAckRanges ranges;
                    ranges.AddOlderRange( read, read - before );
                    ASSERT_TRUE( recovery.OnAcknowledged( now, ranges, sample ) );
                }
                while ( recovery.TakeAcknowledged( sequence ) || recovery.TakeLost( now, sequence ) ) {}
                recovery.TakeProbes( now );
                recovery.TakePersistentLoss( now );
            }
            // nothing was lost, and the stall still shows in the variance
            ASSERT_TRUE( 0 == recovery.GetPacketsLost() && 0 == recovery.GetPacketsInFlight() );
            ASSERT_TRUE( recovery.GetSmoothedRtt() + 4 * (UInt64) recovery.GetRttVariance() > 500000 );
            // the next message is lost, with nothing behind it
            recovery.OnPacketSent( now, (UInt32) arrivals.size() + 1, 100, WantsAck );
            ASSERT_TRUE( now + 250000 == recovery.GetNextTime() );
            // the limit follows the setting, and is not less than the timeout before anything was measured
            recovery.SetProbing( 400000, true, 0 );
            ASSERT_TRUE( now + 400000 == recovery.GetNextTime() );
            recovery.SetProbing( 0, true, 0 );
            ASSERT_TRUE( now + 200000 == recovery.GetNextTime() );
        }
        // a round trip that is long all the time is waited for, whatever the interval is
        CManual slow;
        slow.recovery.OnPathChanged( slow.now );
        slow.recovery.SetProbing( 0, false, 0 );
        for ( UInt32 i=0; i<30; ++i )
        {
            UInt32 first = slow.Send();
            slow.now += 200000;
            slow.recovery.TakeProbes( slow.now );
            for ( UInt32 k=0; k<4; ++k )
            {
                slow.now += 200000;
                slow.recovery.TakeProbes( slow.now );
            }
            slow.Ack( first );
            slow.Drain();
        }
        ASSERT_TRUE( 1000000 == slow.recovery.GetSmoothedRtt() && slow.recovery.GetTimeout() > 1000000 );
        UInt32 timeout = slow.recovery.GetTimeout();
        slow.Send();
        slow.now += timeout;
        ASSERT_TRUE( 1 == slow.recovery.TakeProbes( slow.now ) && timeout == slow.recovery.GetTimeout() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The time between probes does not double before the steady period is over" )
    try
    {
        for ( UInt32 run=0; run<3; ++run )
        {
            CManual link;
            link.recovery.SetProbing( 250000, true, 1000000 );
            UInt32 timeout = link.recovery.GetTimeout();
            ASSERT_TRUE( 106000 == timeout );
            UInt32 first = link.Send( 3 );
            UInt64 start = link.now;
            if ( 1 == run )
            {
                // the period starts with a path
                for ( UInt32 i=0; i<30; ++i )
                {
                    link.now += 50000;
                    link.recovery.TakeProbes( link.now );
                }
                link.recovery.OnPathChanged( link.now );
                start = link.now;
                timeout = 200000;
            }
            if ( 2 == run )
            {
                // time in which the caller did not run is not in it
                link.now += 3000000;
                ASSERT_TRUE( 0 == link.recovery.TakeProbes( link.now ) );
                start = link.now;
                link.now += 5000;
                ASSERT_TRUE( 2 == link.recovery.TakeProbes( link.now ) && timeout == link.recovery.GetTimeout() );
            }
            UInt32 steady = 0;
            UInt64 last = link.now;
            while ( last < start + 3000000 )
            {
                link.now += 1000;
                link.recovery.TakePersistentLoss( link.now );
                if ( 0 == link.recovery.TakeProbes( link.now ) )
                    continue;
                if ( link.now < start + 1000000 )
                {
                    ASSERT_TRUE( timeout == link.now - last && timeout == link.recovery.GetTimeout() );
                    ++steady;
                }
                else
                    ASSERT_TRUE( Min( 2 * timeout, 250000 ) <= link.recovery.GetTimeout() );
                last = link.now;
            }
            ASSERT_TRUE( steady >= 4 && 250000 == link.recovery.GetTimeout() );
            // an answer starts the period over, and Reset() ends it
            link.Ack( first + 2, 3 );
            link.Send();
            timeout = link.recovery.GetTimeout();
            link.now += timeout;
            ASSERT_TRUE( 1 == link.recovery.TakeProbes( link.now ) && timeout == link.recovery.GetTimeout() );
            link.recovery.Reset( 1, AckDelayUs, 0 );
            link.next = 1;
            link.Send();
            link.now += 200000;
            link.recovery.TakeProbes( link.now );
            ASSERT_TRUE( 400000 == link.recovery.GetTimeout() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Samples of another path have nothing of the one before" )
    try
    {
        // 1000 packets are in flight on the old path, and arrive among those of the new one
        CManual link;
        UInt32 old = link.Send( 1000 );
        link.now += 50000;
        link.recovery.OnPathChanged( link.now );
        UInt32 first = link.next;
        UInt64 maxRate = 0;
        for ( UInt32 i=0; i<300; ++i )
        {
            link.Send();
            link.now += 1000;
            if ( i < 100 )
                ASSERT_TRUE( link.Ack( old + i * 5 + 4, 5 ) && 0 == link.sample.m_deliveryRate && 5000 == link.sample.m_bytesAcked );
            if ( i < 59 )
                continue;
            ASSERT_TRUE( link.Ack( first + i - 59 ) && 0 == link.sample.m_packetsLost && 0 == link.sample.m_bytesLost );
            maxRate = Max( maxRate, link.sample.m_deliveryRate );
            ASSERT_TRUE( i > 59 || ( link.sample.m_deliveryRate > 15000 && link.sample.m_deliveryRate < 17000 ) );
        }
        ASSERT_TRUE( maxRate > 950000 && maxRate < 1050000 );
        ASSERT_TRUE( 500 == link.TakeLost() );
        ASSERT_TRUE( link.Ack( old + 999 ) && 1 == link.sample.m_packetsAcked && 0 == link.sample.m_packetsNotLost && 0 == link.sample.m_bytesNotLost );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Samples measure what the path delivers" )
    try
    {
        // the sender is faster than the line: the rate is that of the line
        CTransfer transfer;
        transfer.forward.Configure( 500000, 20000, 0, 0 );
        transfer.backward.Configure( 0, 20000, 0, 0 );
        transfer.bytesPerSecond = 700000;
        transfer.messageCount = 1500;
        ASSERT_TRUE( transfer.Run( 10000000 ) );
        ASSERT_TRUE( transfer.lastDeliveryRate > 480000 && transfer.lastDeliveryRate < 520000 );
        // acknowledgements that arrive together do not show more than was sent
        CManual together;
        UInt32 first = together.next;
        UInt32 acked = 0;
        bool anyRate = false;
        for ( UInt32 i=0; i<700; ++i )
        {
            together.Send();
            together.now += 1000;
            // the way takes 100 ms, or 140 for the packets in the middle: those behind them arrive together with 40 others
            UInt32 arrived = acked;
            for ( UInt32 n=acked; n<=i; ++n )
                if ( n + ( n >= 200 && n < 300 ? 140 : 100 ) <= i )
                    arrived = n + 1;
            if ( arrived == acked )
                continue;
            ASSERT_TRUE( together.Ack( first + arrived - 1, arrived - acked ) && together.sample.m_deliveryRate <= 1020000 );
            anyRate = anyRate || together.sample.m_deliveryRate > 980000;
            acked = arrived;
        }
        ASSERT_TRUE( anyRate && 600 == acked );
        // 1000 bytes per ms after a time without packets: that time is not in the rate
        CManual idle;
        idle.now += 5000000;
        first = idle.next;
        for ( UInt32 i=0; i<300; ++i )
        {
            idle.Send();
            idle.now += 1000;
            if ( i >= 99 )
            {
                ASSERT_TRUE( idle.Ack( first + i - 99 ) );
                ASSERT_TRUE( i >= 199 || idle.sample.m_deliveryRate >= (UInt64) ( i - 98 ) * 1000000 / ( i + 1 ) );
                ASSERT_TRUE( i < 200 || ( idle.sample.m_deliveryRate > 980000 && idle.sample.m_deliveryRate < 1020000 ) );
                ASSERT_TRUE( !idle.sample.m_isSenderLimited && ( i >= 199 || idle.sample.m_deliveredAtSend == idle.sample.m_delivered - ( i - 98 ) * 1000 ) );
            }
        }
        // a clock that goes back makes no rate out of nothing
        CManual back;
        first = back.Send();
        back.now += 100000;
        back.Ack( first );
        first = back.Send();
        back.now -= 150000;
        UInt32 earlier = back.Send();
        back.now += 250000;
        ASSERT_TRUE( back.Ack( earlier ) && back.sample.m_deliveryRate > 1000 && back.sample.m_deliveryRate < 100000 );
        // a gap in what the sender had shows in the packets that leave before it is past, and in no other
        CManual gap;
        first = gap.Send( 5 );
        gap.Send( 1, WantsAck | DRN::CDRNLossRecovery::PACKETFLAG_SENDER_LIMITED );
        gap.now += 50000;
        gap.Send( 2 );
        gap.now += 50000;
        ASSERT_TRUE( gap.Ack( first + 4, 5 ) && !gap.sample.m_isSenderLimited );
        ASSERT_TRUE( gap.Ack( first + 5 ) && gap.sample.m_isSenderLimited );
        gap.now += 50000;
        ASSERT_TRUE( gap.Ack( first + 6 ) && gap.sample.m_isSenderLimited );
        UInt32 after = gap.Send();
        gap.now += 100000;
        ASSERT_TRUE( gap.Ack( after ) && !gap.sample.m_isSenderLimited );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A run over the wrap of the sequences is the same as one without" )
    try
    {
        UInt32 repeats[ 2 ];
        UInt32 sent[ 2 ];
        UInt64 ends[ 2 ];
        for ( UInt32 run=0; run<2; ++run )
        {
            CTransfer transfer;
            transfer.firstSequence = 0 == run ? 1000 : 0xFFFFFE00;
            transfer.forward.Configure( 1000000, 30000, 0, 0.05 );
            transfer.backward.Configure( 0, 30000, 0, 0.05 );
            transfer.forwardDisturbance.jitterUs = 3000;
            transfer.bytesPerSecond = 500000;
            ASSERT_TRUE( transfer.Run( 60000000 ) );
            repeats[ run ] = transfer.repeats;
            sent[ run ] = transfer.packetsSent;
            ends[ run ] = transfer.now;
        }
        ASSERT_TRUE( repeats[ 0 ] > 20 && repeats[ 0 ] == repeats[ 1 ] && sent[ 0 ] == sent[ 1 ] && ends[ 0 ] == ends[ 1 ] );
        // order is counted in packets: there is none with the sequence 0
        DRN::CDRNLossRecovery recovery;
        recovery.Reset( 0xFFFFFFFE, AckDelayUs, 0 );
        recovery.OnPacketSent( 1000, 0xFFFFFFFE, 100, WantsAck );
        recovery.OnPacketSent( 1000, 0xFFFFFFFF, 100, WantsAck );
        recovery.OnPacketSent( 1000, 1, 100, WantsAck );
        recovery.OnPacketSent( 1000, 2, 100, WantsAck );
        DRN::CDRNAckRanges ranges;
        DRN::CDRNDeliverySample sample;
        ranges.Insert( 1 );
        ASSERT_TRUE( recovery.OnAcknowledged( 2000, ranges, sample ) && 0 == sample.m_packetsLost );
        ranges.Insert( 2 );
        ASSERT_TRUE( recovery.OnAcknowledged( 2000, ranges, sample ) && 1 == sample.m_packetsLost );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Acknowledgements that lie are refused as a whole, and those that repeat do nothing" )
    try
    {
        CManual link;
        UInt32 first = link.Send( 5 );
        link.now += 50000;
        ASSERT_TRUE( !link.Ack( first + 5 ) && !link.Ack( first + 5, 6 ) && !link.Ack( first + 1000 ) );
        ASSERT_TRUE( 0 == link.TakeAcknowledged() && 5 == link.recovery.GetPacketsInFlight() && 0 == link.sample.m_packetsAcked );
        // a sequence that was left out was never sent either
        link.next = Advance( link.next, 1 );
        UInt32 last = link.Send( 3 ) + 2;
        ASSERT_TRUE( !link.Ack( last, 4 ) && 0 == link.TakeAcknowledged() && 8 == link.recovery.GetPacketsInFlight() );
        ASSERT_TRUE( link.Ack( last, 3 ) && 3 == link.TakeAcknowledged() );
        UInt64 delivered = link.sample.m_delivered;
        ASSERT_TRUE( !link.Ack( last, 4 ) && 0 == link.TakeAcknowledged() );
        // the same again, and an older one
        for ( UInt32 i=0; i<10; ++i )
        {
            ASSERT_TRUE( link.Ack( last, 3 ) && 0 == link.sample.m_packetsAcked && 0 == link.sample.m_bytesAcked && 0 == link.sample.m_deliveryRate && 0 == link.sample.m_rttUs );
            ASSERT_TRUE( link.Ack( last - 2 ) && 0 == link.TakeAcknowledged() );
        }
        ASSERT_TRUE( delivered == link.sample.m_delivered );
        // a packet with an old sequence is not taken
        UInt32 inFlight = link.recovery.GetPacketsInFlight();
        link.recovery.OnPacketSent( link.now, first, 1000, WantsAck );
        link.recovery.OnPacketSent( link.now, 0, 1000, WantsAck );
        ASSERT_TRUE( inFlight == link.recovery.GetPacketsInFlight() );

        // others sent what is before the first sequence
        DRN::CDRNLossRecovery taken;
        taken.Reset( 10, AckDelayUs, 0 );
        taken.OnPacketSent( 1000, 10, 100, WantsAck );
        DRN::CDRNAckRanges ranges;
        ranges.AddOlderRange( 10, 5 );
        DRN::CDRNDeliverySample sample;
        ASSERT_TRUE( taken.OnAcknowledged( 2000, ranges, sample ) && 1 == sample.m_packetsAcked );
        ranges.Insert( 11 );
        ASSERT_TRUE( !taken.OnAcknowledged( 2000, ranges, sample ) );

        // invented ones, near what was sent
        CSimulatedRandom random;
        CManual target;
        bool sound = true;
        UInt32 refusedCount = 0;
        for ( UInt32 i=0; i<50000; ++i )
        {
            target.now += random.GetNext() % 3000;
            target.Send( random.GetNext() % 3 );
            if ( 0 == random.GetNext() % 20 )
                target.next = Advance( target.next, random.GetNext() % 5 );
            DRN::CDRNAckRanges invented;
            UInt32 newest = target.next + 2 - random.GetNext() % 400;
            for ( UInt32 n=random.GetNext() % 5; n>0 && 0 != newest; --n )
            {
                invented.AddOlderRange( newest, 1 + random.GetNext() % 20 );
                newest -= 21 + random.GetNext() % 100;
            }
            invented.SetAckDelay( random.GetNext() >> ( random.GetNext() % 32 ) );
            UInt64 bytesBefore = target.recovery.GetBytesInFlight();
            bool accepted = target.recovery.OnAcknowledged( target.now, invented, target.sample );
            refusedCount += accepted ? 0 : 1;
            sound = sound && ( accepted || bytesBefore == target.recovery.GetBytesInFlight() );
            sound = sound && target.recovery.GetBytesInFlight() == target.recovery.GetPacketsInFlight() * 1000;
            target.TakeLost();
            target.TakeAcknowledged();
            target.recovery.TakeProbes( target.now );
        }
        ASSERT_TRUE( sound && refusedCount > 100 && refusedCount < 40000 );
        ASSERT_TRUE( target.recovery.GetPacketsAcknowledged() + target.recovery.GetPacketsLost() - target.recovery.GetPacketsNotLost() + target.recovery.GetPacketsInFlight() == target.sent );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Random events have the same outcome as in a plain model" )
    try
    {
        static const UInt32 ticks[] = { 0, 0, 16000, 55000, 100000, 1000000 };
        for ( UInt32 n=0; n<6; ++n )
        {
            UInt32 lateCount = 0;
            UInt32 probeCount = 0;
            for ( UInt32 seed=1+n*3; seed<=3+n*3; ++seed )
            {
                CORE::CString difference = CompareWithSlowModel( seed, 0 != seed % 2 ? 1 : 0xFFFFFFFF - seed * 200, 6000, ticks[ n ], lateCount, probeCount );
                if ( !difference.IsNULLOrEmpty() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The model differs with seed " << seed << ": " << difference );
                ASSERT_TRUE( difference.IsNULLOrEmpty() );
            }
            ASSERT_TRUE( probeCount > 10 && ( lateCount > 20 || ticks[ n ] > 20000 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nothing allocates with ten thousand packets in flight" )
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    try
    {
        DRN::CDRNLossRecovery recovery;
        recovery.Reset( 1, AckDelayUs, 0 );
        DRN::CDRNAckRanges received;
        UInt32 next = 1;
        UInt64 now = 1000000;
        for ( UInt32 i=0; i<10000; ++i )
        {
            recovery.OnPacketSent( ++now, next, 1000, WantsAck );
            ++next;
        }
        ASSERT_TRUE( RunSteadyFlow( recovery, received, 10000, 20000, next, now ) );
        StartAllocationCounting();
        bool asExpected = RunSteadyFlow( recovery, received, 10000, 100000, next, now );
        // one acknowledgement for all of them
        for ( UInt32 i=1; i<=10000; ++i )
            received.Insert( next - i );
        DRN::CDRNDeliverySample sample;
        asExpected = recovery.OnAcknowledged( now, received, sample ) && sample.m_packetsAcked >= 10000 && asExpected;
        UInt32 allocations = StopAllocationCounting();
        ASSERT_TRUE( asExpected && 0 == allocations && 0 == recovery.GetPacketsInFlight() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_PERF_TESTCASE( "The time per packet does not follow the number in flight" )
    GUCEF_TESTFW_SKIP_IF( IsSanitizerBuild(), "timings of a sanitizer build say nothing" );
    try
    {
        static const UInt32 flights[] = { 100, 10000 };
        Float64 nanoseconds[ 2 ];
        for ( UInt32 run=0; run<2; ++run )
        {
            DRN::CDRNLossRecovery recovery;
            recovery.Reset( 1, AckDelayUs, 0 );
            DRN::CDRNAckRanges received;
            UInt32 next = 1;
            UInt64 now = 1000000;
            for ( UInt32 i=0; i<flights[ run ]; ++i )
            {
                recovery.OnPacketSent( ++now, next, 1000, WantsAck );
                ++next;
            }
            ASSERT_TRUE( RunSteadyFlow( recovery, received, flights[ run ], 50000, next, now ) );
            nanoseconds[ run ] = 1e9;
            for ( UInt32 n=0; n<5; ++n )
            {
                UInt64 start = MT::PrecisionTickCount();
                bool asExpected = RunSteadyFlow( recovery, received, flights[ run ], 200000, next, now );
                Float64 value = (Float64) ( MT::PrecisionTickCount() - start ) * 1e9 / (Float64) MT::PrecisionTimerResolution() / 200000;
                ASSERT_TRUE( asExpected );
                if ( value < nanoseconds[ run ] )
                    nanoseconds[ run ] = value;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Loss recovery: " << nanoseconds[ run ] << " ns per packet with " << flights[ run ] << " in flight" );
        }
        ASSERT_TRUE( nanoseconds[ 1 ] < 4 * nanoseconds[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
