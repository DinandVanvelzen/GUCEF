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

#include <math.h>
#include <string.h>

#include <algorithm>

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

#include "TestDRNCongestion.h"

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

static const UInt64 SecondUs = 1000000;
static const UInt64 Mbit = 125000;              /**< in bytes per second */
static const UInt32 PacketSize = 1200;
static const UInt32 PassUs = 500;               /**< the shortest time between two passes of a sender without an acknowledgement */
static const UInt32 AckEveryPackets = 16;
static const UInt32 AckDelayUs = 5000;
static const UInt32 MinTimeoutUs = 50000;       /**< as the plan has it for every machinery but the one for low latency */
static const UInt32 LatencyMinTimeoutUs = 15000;
static const UInt32 MaxPacketsPerPass = 4096;   /**< at 1000 Mbit/s a pulse has less than half of that: a flow that sends more has no limit */

/*-------------------------------------------------------------------------*/

/**
 *  The window of the usual loss based congestion control of the internet (RFC 9438): grows until a packet is lost, then
 *  falls to 70 %. It knows no delay and fills every queue
 */
class CLossBasedController : public DRN::CIDRNCongestionController
{
    public:

    CLossBasedController( void )
        : m_name( "lossbased" )
        , m_window( 10.0 * PacketSize )
        , m_threshold( 1e18 )
        , m_windowMax( 0 )
        , m_renoWindow( 0 )
        , m_epochStart( 0 )
        , m_reducedAt( 0 )
        , m_smoothedRttUs( 0 )
    {GUCEF_TRACE;

    }

    virtual const CORE::CString& GetControllerName( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_name; }
    virtual void Start( UInt64, const DRN::CDRNLinkPlan& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void ApplyPlan( const DRN::CDRNLinkPlan& ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void SetAllowedQueue( UInt32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void SetPacketSize( UInt32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnPacketSent( UInt64, UInt32, UInt64, bool ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void OnAcknowledged( const DRN::CDRNDeliverySample& sample ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 != sample.m_smoothedRttUs )
            m_smoothedRttUs = sample.m_smoothedRttUs;
        if ( 0 != sample.m_packetsLost && sample.m_now >= m_reducedAt + m_smoothedRttUs )
        {
            m_reducedAt = sample.m_now;
            m_windowMax = m_window < m_windowMax ? m_window * 0.85 : m_window;
            m_window = m_window * 0.7;
            if ( m_window < 2.0 * PacketSize )
                m_window = 2.0 * PacketSize;
            m_threshold = m_window;
            m_renoWindow = m_window;
            m_epochStart = sample.m_now;
            return;
        }
        if ( 0 == sample.m_bytesAcked )
            return;
        if ( m_window < m_threshold )
        {
            m_window += (Float64) sample.m_bytesAcked;
            return;
        }
        if ( 0 == m_epochStart )
            m_epochStart = sample.m_now;
        Float64 seconds = (Float64) ( sample.m_now - m_epochStart + m_smoothedRttUs ) / 1e6;
        Float64 k = pow( m_windowMax / PacketSize * 0.3 / 0.4, 1.0 / 3.0 );
        Float64 target = ( 0.4 * ( seconds - k ) * ( seconds - k ) * ( seconds - k ) ) * PacketSize + m_windowMax;
        m_renoWindow += 0.53 * PacketSize * (Float64) sample.m_bytesAcked / m_window;
        if ( target > m_window * 1.5 )
            target = m_window * 1.5;
        if ( target > m_window )
            m_window += ( target - m_window ) * (Float64) sample.m_bytesAcked / m_window;
        if ( m_renoWindow > m_window )
            m_window = m_renoWindow;
    }

    virtual void OnPersistentLoss( UInt64 ) GUCEF_VIRTUAL_OVERRIDE { m_threshold = m_window * 0.5; m_window = 2.0 * PacketSize; m_renoWindow = m_window; }
    virtual void OnPathChanged( UInt64 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnTransportQueue( UInt64, UInt32 ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual UInt64 GetSendRate( void ) const GUCEF_VIRTUAL_OVERRIDE { return DRN::DRN_UNLIMITED; }
    virtual UInt64 GetMaxBytesInFlight( void ) const GUCEF_VIRTUAL_OVERRIDE { return (UInt64) m_window; }
    virtual UInt64 GetBandwidth( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual UInt32 GetBaseDelay( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual const char* GetStateName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "lossbased"; }

    private:

    CORE::CString m_name;
    Float64 m_window;
    Float64 m_threshold;
    Float64 m_windowMax;
    Float64 m_renoWindow;
    UInt64 m_epochStart;
    UInt64 m_reducedAt;
    UInt32 m_smoothedRttUs;
};

/*-------------------------------------------------------------------------*/

/** Lets the packets of a path wait for a time that varies, without changing their order unless they may overtake */
class CJitterFilter : public CSimulatedPacketFilter
{
    public:

    UInt32 maxJitterUs;
    UInt32 redrawUs;                /**< the wait stays the same for so long, 0 = drawn for every packet */
    bool overtaking;

    CJitterFilter( void )
        : maxJitterUs( 0 )
        , redrawUs( 0 )
        , overtaking( false )
        , m_waitUs( 0 )
        , m_drawnAt( 0 )
        , m_random()
        , m_lastArrival( 0 )
    {GUCEF_TRACE;

    }

    virtual bool OnPacket( UInt64 now, CSimulatedPacket& packet ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 == maxJitterUs )
            return true;
        if ( 0 == redrawUs || now >= m_drawnAt + redrawUs )
        {
            m_waitUs = m_random.GetNext() % maxJitterUs;
            m_drawnAt = now;
        }
        UInt64 arrival = now + m_waitUs;
        if ( arrival < m_lastArrival && !overtaking )
            arrival = m_lastArrival;
        m_lastArrival = arrival;
        packet.extraDelayUs = (UInt32) ( arrival - now );
        return true;
    }

    void SetSeed( UInt32 seed ) { m_random.Seed( seed ); }

    private:

    UInt32 m_waitUs;
    UInt64 m_drawnAt;
    CSimulatedRandom m_random;
    UInt64 m_lastArrival;
};

/*-------------------------------------------------------------------------*/

/**
 *  One connection over the bottleneck: a sender with the parts a link sender has, and a receiver that acknowledges. All
 *  of the delay of the path is on the way back, so that flows of one bottleneck can differ in it
 */
class CPathFlow
{
    public:

    UInt32 packetSize;
    UInt32 intervalUs;                      /**< 0 = there is always more to send */
    UInt32 packetsPerInterval;
    UInt64 startTime;
    UInt64 stopTime;
    UInt64 bytesToSend;                     /**< then it stops; what is lost goes again */
    UInt64 mostUnderWay;                    /**< bytes; with so many it has nothing to send, as when a window of the peer is full */
    UInt32 ackEveryPackets;                 /**< of the receiver */
    UInt32 ackDelayUs;
    UInt32 minTimeoutUs;
    UInt32 pulseUs;

    DRN::CDRNPathBudget* budget;            /**< its own when it has a controller */
    UInt32 connection;
    DRN::CDRNPathBudget* watcher;           /**< of others, that is told the round trips of this flow */
    UInt32 watchedAs;
    CSimulatedBottleneck* forward;
    CSimulatedBottleneck back;
    CJitterFilter jitter;

    bool isRunaway;                         /**< it wanted to send without a limit, and was stopped */
    UInt64 bytesReceived;                   /**< since the start of the measurement */
    UInt64 bytesSent;                       /**< since then, whether it arrived or not */
    UInt64 doneTime;                        /**< when bytesToSend had arrived, 0 = not yet */
    GUCEF::vector< UInt32 > ages;           /**< of the packets that arrived, from the time they were made */

    CPathFlow( void )
        : packetSize( PacketSize )
        , intervalUs( 0 )
        , packetsPerInterval( 1 )
        , startTime( 0 )
        , stopTime( DRN::DRN_TIME_NEVER )
        , bytesToSend( DRN::DRN_UNLIMITED )
        , mostUnderWay( DRN::DRN_UNLIMITED )
        , ackEveryPackets( AckEveryPackets )
        , ackDelayUs( AckDelayUs )
        , minTimeoutUs( MinTimeoutUs )
        , pulseUs( 5000 )
        , budget( GUCEF_NULL )
        , connection( 0 )
        , watcher( GUCEF_NULL )
        , watchedAs( 0 )
        , forward( GUCEF_NULL )
        , back()
        , jitter()
        , isRunaway( false )
        , bytesReceived( 0 )
        , bytesSent( 0 )
        , doneTime( 0 )
        , ages()
        , m_plan()
        , m_ownBudget()
        , m_recovery()
        , m_pacer()
        , m_ranges()
        , m_ackBuffer()
        , m_index( 0 )
        , m_sequence( 1 )
        , m_next( 0 )
        , m_nextMade( 0 )
        , m_waiting()
        , m_waitingRead( 0 )
        , m_sinceAck( 0 )
        , m_newestArrival( 0 )
        , m_ackDue( DRN::DRN_TIME_NEVER )
        , m_receivedInAll( 0 )
        , m_leftToSend( 0 )
    {GUCEF_TRACE;

        ages.reserve( 1 << 16 );
        m_waiting.reserve( 1 << 14 );
    }

    /** With a controller of its own */
    void SetController( DRN::CIDRNCongestionController* controller, const DRN::CDRNLinkPlan& plan )
    {GUCEF_TRACE;

        m_plan = plan;
        m_controller = DRN::CIDRNCongestionControllerPtr( controller );
    }

    void Start( UInt32 index )
    {GUCEF_TRACE;

        m_index = index;
        if ( !m_controller.IsNULL() )
        {
            m_controller->Start( startTime, m_plan );
            m_ownBudget.Reset( m_controller );
            connection = m_ownBudget.AddConnection( 0, m_plan.m_maxBytesPerSecond, m_plan.m_allowedQueueUs, true );
            budget = &m_ownBudget;
        }
        back.AddFilter( jitter );
        m_recovery.Reset( 1, ackDelayUs, minTimeoutUs );
        m_pacer.Reset( startTime, packetSize, m_plan.m_initialPackets, pulseUs );
        m_nextMade = startTime;
        m_leftToSend = bytesToSend;
        m_next = startTime;
    }

    DRN::CIDRNCongestionController* GetController( void )
    {GUCEF_TRACE;

        return budget->GetController();
    }

    DRN::CDRNLossRecovery& GetRecovery( void ) { return m_recovery; }

    /** A packet of this flow arrived at the receiver */
    void OnPacket( UInt64 now, const CSimulatedPacket& packet, bool measuring )
    {GUCEF_TRACE;

        UInt64 made = 0;
        UInt32 sequence = 0;
        memcpy( &sequence, packet.GetData(), 4 );
        memcpy( &made, packet.GetData() + 4, 8 );
        m_ranges.Insert( sequence );
        m_receivedInAll += packet.GetSize();
        if ( 0 == doneTime && m_receivedInAll >= bytesToSend )
            doneTime = now;
        if ( measuring )
        {
            bytesReceived += packet.GetSize();
            if ( 0 != intervalUs )
                ages.push_back( (UInt32) ( now - made ) );
        }
        m_newestArrival = now;
        if ( ++m_sinceAck >= ackEveryPackets )
            Acknowledge( now );
        else
        if ( DRN::DRN_TIME_NEVER == m_ackDue )
            m_ackDue = now + ackDelayUs;
    }

    void Update( UInt64 now )
    {GUCEF_TRACE;

        if ( now >= m_ackDue )
            Acknowledge( now );
        bool pass = now >= m_next;
        const CSimulatedPacket* packet = GUCEF_NULL;
        while ( GUCEF_NULL != ( packet = back.Receive( now ) ) )
        {
            DRN::CDRNWireReader reader( packet->GetData(), packet->GetSize() );
            DRN::CDRNAckRanges ranges;
            DRN::CDRNDeliverySample sample;
            ranges.Read( reader );
            m_recovery.OnAcknowledged( now, ranges, sample );
            UInt32 sequence = 0;
            while ( m_recovery.TakeAcknowledged( sequence ) ) {}
            if ( 0 != sample.m_packetsAcked || 0 != sample.m_packetsLost )
                budget->OnAcknowledged( connection, sample );
            if ( GUCEF_NULL != watcher && 0 != sample.m_rttUs )
                watcher->OnDelay( watchedAs, now, sample.m_rttUs );
            pass = true;
        }
        if ( pass )
            Pass( now );
    }

    UInt64 GetNextTime( void ) const
    {GUCEF_TRACE;

        UInt64 next = m_next < m_ackDue ? m_next : m_ackDue;
        return back.GetNextTime() < next ? back.GetNextTime() : next;
    }

    UInt32 GetAge( UInt32 perMille )
    {GUCEF_TRACE;

        if ( ages.empty() )
            return 0;
        std::sort( ages.begin(), ages.end() );
        return ages[ ( ages.size() - 1 ) * perMille / 1000 ];
    }

    private:

    /** @param extraBytes about to be sent */
    bool HasMore( UInt32 extraBytes = 0 ) const
    {GUCEF_TRACE;

        if ( DRN::DRN_UNLIMITED != mostUnderWay && m_recovery.GetBytesInFlight() + extraBytes >= mostUnderWay )
            return false;
        return 0 == intervalUs ? 0 != m_leftToSend : m_waitingRead < m_waiting.size();
    }

    void Acknowledge( UInt64 now )
    {GUCEF_TRACE;

        // what is long known is not repeated
        DRN::CDRNAckRanges recent;
        UInt32 covered = 0;
        for ( UInt32 i=0; i<m_ranges.GetRangeCount() && covered < 2048; ++i )
        {
            const DRN::CDRNAckRanges::CRange& range = m_ranges.GetRange( i );
            recent.AddOlderRange( range.newest, range.length < 2048 ? range.length : 2048 );
            covered += range.length;
        }
        recent.SetAckDelay( (UInt32) ( now - m_newestArrival ) );
        DRN::CDRNWireWriter writer( m_ackBuffer );
        recent.Write( writer );
        back.Send( now, 0, m_ackBuffer.GetConstBufferPtr(), writer.GetOffset() );
        m_sinceAck = 0;
        m_ackDue = DRN::DRN_TIME_NEVER;
    }

    void Pass( UInt64 now )
    {GUCEF_TRACE;

        UInt32 sequence = 0;
        bool anyLost = false;
        while ( m_recovery.TakeLost( now, sequence ) )
        {
            anyLost = true;
            if ( DRN::DRN_UNLIMITED != bytesToSend )
                m_leftToSend += packetSize;
        }
        if ( anyLost )
        {
            DRN::CDRNAckRanges nothing;
            DRN::CDRNDeliverySample sample;
            m_recovery.OnAcknowledged( now, nothing, sample );
            budget->OnAcknowledged( connection, sample );
        }
        UInt32 probes = m_recovery.TakeProbes( now );
        for ( UInt32 i=0; i<probes && HasMore(); ++i )
            Send( now, DRN::CDRNLossRecovery::PACKETFLAG_PROBE );
        if ( m_recovery.TakePersistentLoss( now ) )
            budget->OnPersistentLoss( connection, now );

        bool running = now >= startTime && now < stopTime;
        if ( 0 != intervalUs )
        {
            while ( running && m_nextMade <= now )
            {
                if ( m_waitingRead == m_waiting.size() )
                {
                    m_waiting.clear();
                    m_waitingRead = 0;
                }
                for ( UInt32 i=0; i<packetsPerInterval; ++i )
                    m_waiting.push_back( m_nextMade );
                m_nextMade += intervalUs;
            }
        }
        budget->SetActive( connection, now, running && HasMore() );
        UInt32 sent = 0;
        while ( running && HasMore() && m_recovery.GetBytesInFlight() < budget->GetMaxBytesInFlight( connection ) && 0 != m_pacer.GetCredit( now, budget->GetSendRate( connection, now ) ) )
        {
            if ( ++sent > MaxPacketsPerPass )
            {
                isRunaway = true;
                stopTime = now;
                running = false;
                break;
            }
            Send( now, 0 );
        }
        budget->SetActive( connection, now, running && HasMore() );

        m_next = m_recovery.GetNextTime();
        if ( running && 0 != intervalUs && m_nextMade < m_next )
            m_next = m_nextMade;
        if ( running && HasMore() && m_recovery.GetBytesInFlight() < budget->GetMaxBytesInFlight( connection ) && m_pacer.GetNextTime( 1 ) < m_next )
            m_next = m_pacer.GetNextTime( 1 );
        if ( now < startTime )
            m_next = startTime;
        if ( m_next < now + PassUs )
            m_next = now + PassUs;
    }

    void Send( UInt64 now, UInt32 flags )
    {GUCEF_TRACE;

        UInt8 data[ 2048 ];
        UInt64 made = now;
        if ( 0 != intervalUs )
            made = m_waiting[ m_waitingRead++ ];
        else
        if ( DRN::DRN_UNLIMITED != m_leftToSend )
            m_leftToSend = m_leftToSend > packetSize ? m_leftToSend - packetSize : 0;
        memcpy( data, &m_sequence, 4 );
        memcpy( data + 4, &made, 8 );
        flags |= DRN::CDRNLossRecovery::PACKETFLAG_WANTS_ACK;
        if ( !HasMore( packetSize ) )
            flags |= DRN::CDRNLossRecovery::PACKETFLAG_SENDER_LIMITED;
        m_recovery.OnPacketSent( now, m_sequence, packetSize, flags );
        m_pacer.Take( packetSize );
        budget->OnPacketSent( connection, now, packetSize, m_recovery.GetBytesInFlight(), !HasMore() );
        forward->Send( now, m_index, data, packetSize );
        bytesSent += packetSize;
        ++m_sequence;
    }

    CPathFlow( const CPathFlow& src );
    CPathFlow& operator=( const CPathFlow& src );

    DRN::CDRNLinkPlan m_plan;
    DRN::CIDRNCongestionControllerPtr m_controller;
    DRN::CDRNPathBudget m_ownBudget;
    DRN::CDRNLossRecovery m_recovery;
    DRN::CDRNPacer m_pacer;
    DRN::CDRNAckRanges m_ranges;            /**< at the receiver */
    CORE::CDynamicBuffer m_ackBuffer;
    UInt32 m_index;
    UInt32 m_sequence;
    UInt64 m_next;
    UInt64 m_nextMade;
    GUCEF::vector< UInt64 > m_waiting;      /**< when they were made */
    size_t m_waitingRead;
    UInt32 m_sinceAck;
    UInt64 m_newestArrival;
    UInt64 m_ackDue;
    UInt64 m_receivedInAll;
    UInt64 m_leftToSend;
};

/*-------------------------------------------------------------------------*/

/** Flows over one bottleneck, and what became of its queue */
class CPathRun
{
    public:

    CSimulatedBottleneck forward;
    CJitterFilter forwardJitter;
    CPathFlow flows[ 8 ];
    UInt32 flowCount;
    UInt32 seed;
    UInt64 now;
    bool measuring;
    GUCEF::vector< UInt32 > queueDelays;    /**< every millisecond */

    CPathRun( void )
        : forward()
        , forwardJitter()
        , flowCount( 0 )
        , seed( 0 )
        , now( SecondUs )
        , measuring( false )
        , queueDelays()
        , m_nextSample( SecondUs )
        , m_measureStart( 0 )
    {GUCEF_TRACE;

        queueDelays.reserve( 1 << 17 );
        forward.AddFilter( forwardJitter );
    }

    /** @param queueUs what the queue holds, as time on the line */
    void SetLine( UInt64 bytesPerSecond, UInt32 queueUs, Float64 lossRate )
    {GUCEF_TRACE;

        UInt64 queueBytes = bytesPerSecond * queueUs / 1000000;
        forward.Configure( bytesPerSecond, 0, queueBytes > 2 * PacketSize ? (UInt32) queueBytes : 2 * PacketSize, lossRate );
    }

    CPathFlow& AddFlow( UInt32 roundTripUs )
    {GUCEF_TRACE;

        CPathFlow& flow = flows[ flowCount++ ];
        flow.startTime = now;
        flow.jitter.SetSeed( seed * 8 + flowCount );
        flow.forward = &forward;
        flow.back.Configure( 0, roundTripUs, 0, 0 );
        return flow;
    }

    CPathFlow& AddModelFlow( UInt32 roundTripUs, UInt32 allowedQueueUs )
    {GUCEF_TRACE;

        DRN::CDRNLinkPlan plan;
        plan.m_allowedQueueUs = allowedQueueUs;
        CPathFlow& flow = AddFlow( roundTripUs );
        flow.SetController( GUCEF_NEW DRN::CDRNModelController(), plan );
        return flow;
    }

    /** One of several connections over one budget, that has been given its connections */
    CPathFlow& AddSharedFlow( UInt32 roundTripUs, DRN::CDRNPathBudget& budget, UInt32 connection )
    {GUCEF_TRACE;

        CPathFlow& flow = AddFlow( roundTripUs );
        flow.budget = &budget;
        flow.connection = connection;
        return flow;
    }

    CPathFlow& AddLossBasedFlow( UInt32 roundTripUs )
    {GUCEF_TRACE;

        CPathFlow& flow = AddFlow( roundTripUs );
        flow.SetController( GUCEF_NEW CLossBasedController(), DRN::CDRNLinkPlan() );
        return flow;
    }

    void Start( void )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<flowCount; ++i )
            flows[ i ].Start( i );
    }

    void RunFor( UInt64 duration )
    {GUCEF_TRACE;

        UInt64 end = now + duration;
        while ( now < end )
        {
            UInt64 next = end < m_nextSample ? end : m_nextSample;
            next = forward.GetNextTime() < next ? forward.GetNextTime() : next;
            for ( UInt32 i=0; i<flowCount; ++i )
                next = flows[ i ].GetNextTime() < next ? flows[ i ].GetNextTime() : next;
            now = next > now ? next : now + 1;
            const CSimulatedPacket* packet = GUCEF_NULL;
            while ( GUCEF_NULL != ( packet = forward.Receive( now ) ) )
                flows[ packet->flow ].OnPacket( now, *packet, measuring );
            for ( UInt32 i=0; i<flowCount; ++i )
                if ( flows[ i ].GetNextTime() <= now )
                    flows[ i ].Update( now );
            if ( now >= m_nextSample )
            {
                m_nextSample += 1000;
                if ( measuring )
                    queueDelays.push_back( forward.GetQueueDelay( now ) );
            }
        }
    }

    void StartMeasuring( void )
    {GUCEF_TRACE;

        measuring = true;
        m_measureStart = now;
        queueDelays.clear();
        for ( UInt32 i=0; i<flowCount; ++i )
        {
            flows[ i ].bytesReceived = 0;
            flows[ i ].bytesSent = 0;
            flows[ i ].ages.clear();
        }
    }

    /** Bytes that all of them sent since StartMeasuring(), whether they arrived or not */
    UInt64 GetBytesSent( void ) const
    {GUCEF_TRACE;

        UInt64 sent = 0;
        for ( UInt32 i=0; i<flowCount; ++i )
            sent += flows[ i ].bytesSent;
        return sent;
    }

    bool IsAnyRunaway( void ) const
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<flowCount; ++i )
            if ( flows[ i ].isRunaway )
                return true;
        return false;
    }

    /** Bytes per second that arrived since StartMeasuring() */
    UInt64 GetGoodput( UInt32 flow ) const
    {GUCEF_TRACE;

        return flows[ flow ].bytesReceived * 1000000 / ( now - m_measureStart );
    }

    UInt32 GetMeanQueue( void ) const
    {GUCEF_TRACE;

        UInt64 sum = 0;
        for ( size_t i=0; i<queueDelays.size(); ++i )
            sum += queueDelays[ i ];
        return queueDelays.empty() ? 0 : (UInt32) ( sum / queueDelays.size() );
    }

    UInt32 GetQueue( UInt32 perMille )
    {GUCEF_TRACE;

        if ( queueDelays.empty() )
            return 0;
        std::sort( queueDelays.begin(), queueDelays.end() );
        return queueDelays[ ( queueDelays.size() - 1 ) * perMille / 1000 ];
    }

    private:

    CPathRun( const CPathRun& src );
    CPathRun& operator=( const CPathRun& src );

    UInt64 m_nextSample;
    UInt64 m_measureStart;
};

/*-------------------------------------------------------------------------*/

/** The numbers of the scenarios are for people: what is demanded stands in the tests */
static void
Report( const char* what, UInt64 worst, UInt64 worstQueueUs )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: " << what << ": worst " << worst << ", longest mean queue " << worstQueueUs << " us" );
}

/*-------------------------------------------------------------------------*/

/** Different random numbers for the line and for the controllers */
static void
SetSeed( CPathRun& run, UInt32 seed )
{GUCEF_TRACE;

    run.seed = seed;
    run.forward.SetSeed( seed + 1 );
    run.forwardJitter.SetSeed( seed + 1 );
    run.now += seed * 7919;
}

/*-------------------------------------------------------------------------*/

/** What flows that always have more to send do together */
class CShare
{
    public:

    UInt32 usedPerMille;        /**< of the line, by all */
    UInt32 firstPerMille;       /**< the part of the first in that */
    UInt32 leastPerMille;       /**< the part of the one that gets least */
    UInt32 meanQueueUs;

    CShare( void )
        : usedPerMille( 0 )
        , firstPerMille( 0 )
        , leastPerMille( 0 )
        , meanQueueUs( 0 )
    {GUCEF_TRACE;

    }

    void Read( CPathRun& run, UInt64 bytesPerSecond )
    {GUCEF_TRACE;

        UInt64 all = 0;
        UInt64 least = GUCEF_UINT64MAX;
        for ( UInt32 i=0; i<run.flowCount; ++i )
        {
            all += run.GetGoodput( i );
            least = run.GetGoodput( i ) < least ? run.GetGoodput( i ) : least;
        }
        usedPerMille = (UInt32) ( all * 1000 / bytesPerSecond );
        firstPerMille = 0 != all ? (UInt32) ( run.GetGoodput( 0 ) * 1000 / all ) : 0;
        leastPerMille = 0 != all ? (UInt32) ( least * 1000 / all ) : 0;
        meanQueueUs = run.GetMeanQueue();
    }
};

/*-------------------------------------------------------------------------*/

static CShare
RunAlone( UInt64 mbit, UInt32 roundTripMs, UInt32 queueMs, UInt32 lossPercent, UInt32 allowedQueueMs, UInt32 seed, UInt32 jitterUs = 0 )
{GUCEF_TRACE;

    CPathRun* run = GUCEF_NEW CPathRun();
    SetSeed( *run, seed );
    run->SetLine( mbit * Mbit, queueMs * 1000, lossPercent * 0.01 );
    run->AddModelFlow( roundTripMs * 1000, allowedQueueMs * 1000 ).jitter.maxJitterUs = jitterUs;
    run->Start();
    run->RunFor( 3 * SecondUs );
    run->StartMeasuring();
    run->RunFor( ( mbit < 1000 ? 12 : 3 ) * SecondUs );
    CShare share;
    share.Read( *run, mbit * Mbit );
    GUCEF_DELETE run;
    return share;
}

/*-------------------------------------------------------------------------*/

/** The last flow starts later: it has to get its part from the others. With a loss based flow that one is the last */
static CShare
RunTogether( UInt64 mbit, UInt32 roundTripMs, UInt32 queueMs, UInt32 lossPercent, UInt32 allowedQueueMs, UInt32 flows, bool besideLossBased, UInt32 seed )
{GUCEF_TRACE;

    CPathRun* run = GUCEF_NEW CPathRun();
    SetSeed( *run, seed );
    run->SetLine( mbit * Mbit, queueMs * 1000, lossPercent * 0.01 );
    for ( UInt32 i=0; i<flows; ++i )
        run->AddModelFlow( roundTripMs * 1000, allowedQueueMs * 1000 ).startTime += i * SecondUs;
    if ( besideLossBased )
        run->AddLossBasedFlow( roundTripMs * 1000 );
    run->Start();
    run->RunFor( 20 * SecondUs );
    run->StartMeasuring();
    run->RunFor( 40 * SecondUs );
    CShare share;
    share.Read( *run, mbit * Mbit );
    GUCEF_DELETE run;
    return share;
}

/*-------------------------------------------------------------------------*/

/** @return the time from the start of the first flow until it brings four fifths of the line, in microseconds */
static UInt64
GetFillTime( CPathRun& run, UInt64 bytesPerSecond, UInt64 longest )
{GUCEF_TRACE;

    UInt64 begin = run.now;
    while ( run.now < begin + longest )
    {
        run.StartMeasuring();
        run.RunFor( 50000 );
        if ( run.GetGoodput( 0 ) >= bytesPerSecond / 5 * 4 )
            return run.now - begin;
    }
    return longest;
}

/*-------------------------------------------------------------------------*/

/** A game with a small packet 60 times per second, and a transfer that begins later, over one budget or without one */
class CGameRun
{
    public:

    CPathRun run;
    DRN::CDRNPathBudget budget;
    UInt32 gameConnection;
    UInt32 filesConnection;

    CGameRun( UInt64 mbit, UInt32 roundTripMs, UInt32 queueMs, UInt32 lossPercent, UInt32 seed, bool withFiles )
        : run()
        , budget()
        , gameConnection( 0 )
        , filesConnection( 0 )
    {GUCEF_TRACE;

        SetSeed( run, seed );
        run.SetLine( mbit * Mbit, queueMs * 1000, lossPercent * 0.01 );
        DRN::CDRNLinkPlan plan;
        plan.m_allowedQueueUs = 10000;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNModelController() );
        controller->Start( run.now, plan );
        budget.Reset( controller );
        gameConnection = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, true );
        CPathFlow& game = run.AddSharedFlow( roundTripMs * 1000, budget, gameConnection );
        game.intervalUs = 16667;
        game.packetSize = 300;
        if ( withFiles )
        {
            filesConnection = budget.AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
            run.AddSharedFlow( roundTripMs * 1000, budget, filesConnection ).startTime += SecondUs;
        }
        run.Start();
    }
};

/*-------------------------------------------------------------------------*/

/** What a controller is told, without a network */
static DRN::CDRNDeliverySample
MakeSample( UInt64 now, UInt64 bytes, UInt32 rttUs, UInt64 rate, UInt64& delivered )
{GUCEF_TRACE;

    DRN::CDRNDeliverySample sample;
    sample.m_now = now;
    sample.m_bytesAcked = bytes;
    sample.m_packetsAcked = (UInt32) ( bytes / PacketSize );
    sample.m_rttUs = rttUs;
    sample.m_smoothedRttUs = rttUs;
    sample.m_minRttUs = rttUs;
    sample.m_deliveredAtSend = delivered;
    delivered += bytes;
    sample.m_delivered = delivered;
    sample.m_deliveryRate = rate;
    return sample;
}

/*-------------------------------------------------------------------------*/

/** A line of 10 Mbit/s on which every acknowledgement ends a round: ten packets every 9.6 ms */
static void
Drive( DRN::CDRNModelController& controller, UInt32 rounds, UInt32 rttUs, UInt64& now, UInt64& delivered )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<rounds; ++i )
    {
        controller.OnPacketSent( now, 10 * PacketSize, 60 * PacketSize, false );
        controller.OnAcknowledged( MakeSample( now, 10 * PacketSize, rttUs, 10 * Mbit, delivered ) );
        now += 9600;
    }
}

/*-------------------------------------------------------------------------*/

/** @return false when it does not begin to compete with the queue of 250 ms */
static bool
DriveUntilCompeting( DRN::CDRNModelController& controller, UInt64& now, UInt64& delivered )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<200; ++i )
    {
        Drive( controller, 1, 280000, now, delivered );
        if ( 0 == strcmp( "compete", controller.GetStateName() ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** For a receiver that acknowledges as the plan of a connection with this allowed queue has it */
static void
SetAcknowledging( CPathFlow& flow, UInt32 allowedQueueUs )
{GUCEF_TRACE;

    if ( allowedQueueUs <= 10000 )
    {
        flow.ackEveryPackets = 2;
        flow.ackDelayUs = 1000;
        flow.minTimeoutUs = LatencyMinTimeoutUs;
    }
    else
    if ( allowedQueueUs >= 100000 )
    {
        flow.ackEveryPackets = 64;
        flow.ackDelayUs = 20000;
    }
}

/*-------------------------------------------------------------------------*/

/** @return the most that six senders without a common budget send in a second, in thousandths of the line, while the path gets up to 200 ms longer or shorter every 10 seconds */
static UInt32
GetMostSent( UInt64 mbit, UInt32 queueUs, UInt32 seed )
{GUCEF_TRACE;

    CPathRun* run = GUCEF_NEW CPathRun();
    SetSeed( *run, seed );
    run->SetLine( mbit * Mbit, queueUs, 0 );
    run->forwardJitter.maxJitterUs = 20000;
    for ( UInt32 i=0; i<6; ++i )
    {
        CPathFlow& flow = run->AddModelFlow( 60000, 10000 );
        SetAcknowledging( flow, 10000 );
        flow.startTime += i * SecondUs;
    }
    run->Start();
    UInt64 mostSent = 0;
    UInt32 random = seed * 7919 + 17;
    for ( UInt32 second=0; second<90; ++second )
    {
        if ( 0 != second && 0 == second % 10 )
        {
            random = random * 1664525 + 1013904223;
            for ( UInt32 i=0; i<run->flowCount; ++i )
                run->flows[ i ].back.Configure( 0, 60000 + ( random >> 8 ) % 201 * 1000, 0, 0 );
        }
        run->StartMeasuring();
        run->RunFor( SecondUs );
        if ( second > 6 && run->GetBytesSent() > mostSent )
            mostSent = run->GetBytesSent();         // without the starts
    }
    GUCEF_DELETE run;
    return (UInt32) ( mostSent * 1000 / ( mbit * Mbit ) );
}

/*-------------------------------------------------------------------------*/

/** @return the longest time below half of the line of a sender that shared it with five others until they left and the path became 200 ms longer */
static UInt64
GetLowTimeAfterSharing( UInt32 seed )
{GUCEF_TRACE;

    static const UInt32 SlotUs = 500000;
    CPathRun* run = GUCEF_NEW CPathRun();
    SetSeed( *run, seed );
    run->SetLine( 10 * Mbit, 100000, 0 );
    run->forwardJitter.maxJitterUs = 60000;
    for ( UInt32 i=0; i<6; ++i )
    {
        CPathFlow& flow = run->AddModelFlow( 40000, 100000 );
        SetAcknowledging( flow, 100000 );
        if ( 0 != i )
            flow.stopTime = run->now + 40 * SecondUs;
    }
    run->Start();
    run->RunFor( 40 * SecondUs );
    run->flows[ 0 ].back.Configure( 0, 240000, 0, 0 );
    UInt64 low = 0;
    UInt64 longest = 0;
    for ( UInt32 i=0; i<120; ++i )
    {
        run->StartMeasuring();
        run->RunFor( SlotUs );
        low = run->GetGoodput( 0 ) < 10 * Mbit / 2 ? low + SlotUs : 0;
        longest = low > longest ? low : longest;
    }
    GUCEF_DELETE run;
    return longest;
}

/*-------------------------------------------------------------------------*/

/** @return the mean queue of senders without a common budget on a line of 5 Mbit/s whose delay varies: all but the first leave after 40 seconds */
static UInt32
GetQueueOfSenders( UInt32 senders, UInt32 jitterUs, bool isAfterwards, UInt32 seed )
{GUCEF_TRACE;

    CPathRun* run = GUCEF_NEW CPathRun();
    SetSeed( *run, seed );
    run->SetLine( 5 * Mbit, 400000, 0 );
    run->forwardJitter.maxJitterUs = jitterUs;
    for ( UInt32 i=0; i<senders; ++i )
    {
        CPathFlow& flow = run->AddModelFlow( 60000, 10000 );
        SetAcknowledging( flow, 10000 );
        flow.startTime += i * SecondUs;
        if ( 0 != i )
            flow.stopTime = run->now + 40 * SecondUs;
    }
    run->Start();
    run->RunFor( ( isAfterwards ? 40 : 20 ) * SecondUs );
    run->StartMeasuring();
    run->RunFor( 20 * SecondUs );
    UInt32 queueUs = run->GetMeanQueue();
    GUCEF_DELETE run;
    return queueUs;
}

/*-------------------------------------------------------------------------*/

/** @return how much later 99 % of the packets of a game arrive because senders on other machines send files */
static UInt32
GetDelayByOthers( UInt32 senders, UInt32 jitterUs, UInt32 seed )
{GUCEF_TRACE;

    UInt32 ages[ 2 ];
    for ( UInt32 withFiles=0; withFiles<2; ++withFiles )
    {
        CPathRun* run = GUCEF_NEW CPathRun();
        SetSeed( *run, seed );
        run->SetLine( 20 * Mbit, 200000, 0 );
        run->forwardJitter.maxJitterUs = jitterUs;
        CPathFlow& game = run->AddModelFlow( 60000, 10000 );
        game.intervalUs = 16667;
        game.packetSize = 300;
        SetAcknowledging( game, 10000 );
        for ( UInt32 i=0; i<withFiles*senders; ++i )
        {
            CPathFlow& files = run->AddModelFlow( 60000, 10000 );
            files.startTime += ( i + 1 ) * SecondUs;
            SetAcknowledging( files, 10000 );
        }
        run->Start();
        run->RunFor( 10 * SecondUs );
        run->StartMeasuring();
        run->RunFor( 60 * SecondUs );
        ages[ withFiles ] = run->flows[ 0 ].GetAge( 990 );
        GUCEF_DELETE run;
    }
    return ages[ 1 ] > ages[ 0 ] ? ages[ 1 ] - ages[ 0 ] : 0;
}

/*-------------------------------------------------------------------------*/

/** Same, for a game and files of equal priority over one budget. @param isPlanOfGame what the controller was started with */
static UInt32
GetDelayByEqual( UInt32 jitterUs, bool isGameFirst, bool isPlanOfGame, UInt32 seed )
{GUCEF_TRACE;

    UInt32 ages[ 2 ];
    for ( UInt32 withFiles=0; withFiles<2; ++withFiles )
    {
        CPathRun* run = GUCEF_NEW CPathRun();
        DRN::CDRNPathBudget* budget = GUCEF_NEW DRN::CDRNPathBudget();
        SetSeed( *run, seed );
        run->SetLine( 5 * Mbit, 200000, 0 );
        run->forwardJitter.maxJitterUs = jitterUs;
        DRN::CDRNLinkPlan plan;
        plan.m_allowedQueueUs = isPlanOfGame ? 10000 : 100000;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNModelController() );
        controller->Start( run->now, plan );
        budget->Reset( controller );
        UInt32 filesConnection = 0;
        if ( 0 != withFiles && !isGameFirst )
            filesConnection = budget->AddConnection( 0, DRN::DRN_UNLIMITED, 100000, true );
        UInt32 gameConnection = budget->AddConnection( 0, DRN::DRN_UNLIMITED, 10000, true );
        if ( 0 != withFiles && isGameFirst )
            filesConnection = budget->AddConnection( 0, DRN::DRN_UNLIMITED, 100000, true );
        CPathFlow& game = run->AddSharedFlow( 60000, *budget, gameConnection );
        game.intervalUs = 16667;
        game.packetSize = 300;
        SetAcknowledging( game, 10000 );
        if ( 0 != withFiles )
            run->AddSharedFlow( 60000, *budget, filesConnection ).startTime += SecondUs;
        run->Start();
        run->RunFor( 4 * SecondUs );
        run->StartMeasuring();
        run->RunFor( 30 * SecondUs );
        ages[ withFiles ] = run->flows[ 0 ].GetAge( 990 );
        GUCEF_DELETE run;
        GUCEF_DELETE budget;
    }
    return ages[ 1 ] > ages[ 0 ] ? ages[ 1 ] - ages[ 0 ] : 0;
}

/*-------------------------------------------------------------------------*/

/** Keeps what a budget tells it */
class CListeningController : public DRN::CDRNModelController
{
    public:

    UInt32 allowedQueueUs;
    bool isQueueShared;

    CListeningController( void )
        : DRN::CDRNModelController()
        , allowedQueueUs( 0 )
        , isQueueShared( false )
    {GUCEF_TRACE;

    }

    virtual void ApplyPlan( const DRN::CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        allowedQueueUs = plan.m_allowedQueueUs;
        DRN::CDRNModelController::ApplyPlan( plan );
    }

    virtual void SetAllowedQueue( UInt32 queueUs ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        allowedQueueUs = queueUs;
        DRN::CDRNModelController::SetAllowedQueue( queueUs );
    }

    virtual void SetQueueShared( bool isShared ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        isQueueShared = isShared;
        DRN::CDRNModelController::SetQueueShared( isShared );
    }
};

}   /* namespace */

/*-------------------------------------------------------------------------*/

enum EPathChange
{
    PATHCHANGE_LONGER,              /**< the round trip grows while the flow runs */
    PATHCHANGE_LONGER_AFTER_OUTAGE, /**< same, after two seconds without a packet that arrives */
    PATHCHANGE_REMEMBERED_SHORTER   /**< the plan holds a base delay from before that is too short */
};

/** @return the longest time in which a flow brought less than half of the line in every half second in the minute after its path became longer */
static UInt64
GetLowTime( EPathChange change, UInt64 mbit, UInt32 roundTripMs, UInt32 queueMs, UInt32 addedMs, UInt32 jitterMs, UInt32 allowedQueueUs, UInt32 seed )
{GUCEF_TRACE;

    static const UInt32 SlotUs = 500000;
    CPathRun* run = GUCEF_NEW CPathRun();
    SetSeed( *run, seed );
    run->SetLine( mbit * Mbit, queueMs * 1000, 0 );
    run->forwardJitter.maxJitterUs = jitterMs * 1000;
    DRN::CDRNLinkPlan plan;
    plan.m_allowedQueueUs = allowedQueueUs;
    if ( PATHCHANGE_REMEMBERED_SHORTER == change )
    {
        plan.m_startBytesPerSecond = mbit * Mbit;
        plan.m_startBaseDelayUs = roundTripMs * 1000;
    }
    CPathFlow& flow = run->AddFlow( ( roundTripMs + ( PATHCHANGE_REMEMBERED_SHORTER == change ? addedMs : 0 ) ) * 1000 );
    flow.SetController( GUCEF_NEW DRN::CDRNModelController(), plan );
    SetAcknowledging( flow, allowedQueueUs );
    run->Start();
    if ( PATHCHANGE_REMEMBERED_SHORTER != change )
    {
        run->RunFor( 20 * SecondUs );
        if ( PATHCHANGE_LONGER_AFTER_OUTAGE == change )
        {
            run->SetLine( mbit * Mbit, queueMs * 1000, 1.0 );
            run->RunFor( 2 * SecondUs );
            run->SetLine( mbit * Mbit, queueMs * 1000, 0 );
        }
        flow.back.Configure( 0, ( roundTripMs + addedMs ) * 1000, 0, 0 );
    }
    UInt64 low = 0;
    UInt64 longest = 0;
    for ( UInt32 i=0; i<120; ++i )
    {
        run->StartMeasuring();
        run->RunFor( SlotUs );
        low = run->GetGoodput( 0 ) < mbit * Mbit / 2 ? low + SlotUs : 0;
        longest = low > longest ? low : longest;
    }
    GUCEF_DELETE run;
    return longest;
}

/*-------------------------------------------------------------------------*/

void
PerformDRNCongestionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Congestion" );

    GUCEF_TESTFW_LONG_TESTCASE( "Model: one flow fills lines of 1 to 1000 Mbit/s and keeps the queue short" )
    try
    {
        static const UInt64 rates[] = { 1, 10, 100, 1000 };
        static const UInt32 roundTrips[] = { 5, 20, 60, 200 };
        static const UInt32 queues[] = { 20, 400 };
        static const UInt32 losses[] = { 0, 1, 10 };
        UInt32 least = 1000;
        UInt32 leastOfFew = 1000;       // a slow line with much loss: a few packets are under way, and every tenth is lost
        UInt32 longest = 0;
        for ( UInt32 m=0; m<4; ++m )
        {
            for ( UInt32 r=0; r<4; ++r )
            {
                for ( UInt32 q=0; q<2; ++q )
                {
                    for ( UInt32 l=0; l<3; ++l )
                    {
                        CShare share = RunAlone( rates[ m ], roundTrips[ r ], queues[ q ], losses[ l ], 25, r + q + l );
                        UInt32& worst = 1 == rates[ m ] && 10 == losses[ l ] ? leastOfFew : least;
                        worst = share.usedPerMille < worst ? share.usedPerMille : worst;
                        longest = share.meanQueueUs > longest ? share.meanQueueUs : longest;
                    }
                }
            }
        }
        Report( "one flow, use of the line in 1/1000", least, longest );
        Report( "one flow at 1 Mbit/s with a loss of 10 %, use of the line in 1/1000", leastOfFew, 0 );
        ASSERT_TRUE( least >= 800 );
        ASSERT_TRUE( leastOfFew >= 550 );
        ASSERT_TRUE( longest <= 30000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: usual lines with small and large queues, with and without loss, are used for four fifths and more" )
    try
    {
        // rate, round trip and queue: 64 KB or 256 KB
        static const UInt32 lines[][ 3 ] = { { 20, 60, 26 }, { 5, 60, 105 }, { 5, 60, 420 }, { 20, 20, 26 } };
        static const UInt32 allowed[] = { 10, 25, 100 };
        UInt32 least = 1000;
        UInt32 longest = 0;
        for ( UInt32 i=0; i<4; ++i )
        {
            for ( UInt32 a=0; a<3; ++a )
            {
                for ( UInt32 seed=0; seed<4; ++seed )
                {
                    CShare share = RunAlone( lines[ i ][ 0 ], lines[ i ][ 1 ], lines[ i ][ 2 ], seed % 2 * 2, allowed[ a ], seed );
                    least = share.usedPerMille < least ? share.usedPerMille : least;
                    longest = share.meanQueueUs > longest ? share.meanQueueUs : longest;
                }
            }
        }
        Report( "usual lines, use in 1/1000", least, longest );
        ASSERT_TRUE( least >= 900 );
        ASSERT_TRUE( longest <= 25000 );
        ASSERT_TRUE( RunAlone( 20, 60, 50, 10, 25, 1 ).usedPerMille >= 950 );       // what is lost at random is sent on top
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a delay that varies does not lower the rate" )
    try
    {
        UInt32 least = 1000;
        for ( UInt32 seed=0; seed<4; ++seed )
        {
            CShare share = RunAlone( 20, 60, 50, seed % 2 * 2, 25, seed, 30000 );
            least = share.usedPerMille < least ? share.usedPerMille : least;
            share = RunAlone( 100, 20, 40, 0, 10, seed, 10000 );
            least = share.usedPerMille < least ? share.usedPerMille : least;
            share = RunAlone( 20, 60, 50, 0, 10, seed, 30000 );
            least = share.usedPerMille < least ? share.usedPerMille : least;
        }
        Report( "varying delay, use in 1/1000", least, 0 );
        ASSERT_TRUE( least >= 700 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: two flows of which one starts later share evenly" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 20, 60, 26 }, { 5, 60, 105 }, { 5, 60, 420 }, { 50, 40, 50 } };
        UInt32 least = 1000;
        UInt32 longest = 0;
        UInt32 leastMean = 1000;
        for ( UInt32 i=0; i<4; ++i )
        {
            UInt32 sum = 0;
            for ( UInt32 seed=0; seed<6; ++seed )
            {
                CShare share = RunTogether( lines[ i ][ 0 ], lines[ i ][ 1 ], lines[ i ][ 2 ], 0, 25, 2, false, seed );
                sum += share.leastPerMille;
                least = share.leastPerMille < least ? share.leastPerMille : least;
                longest = share.meanQueueUs > longest ? share.meanQueueUs : longest;
                ASSERT_TRUE( share.usedPerMille >= 900 );
            }
            leastMean = sum / 6 < leastMean ? sum / 6 : leastMean;
        }
        Report( "two flows, smaller part in 1/1000", least, longest );
        Report( "two flows, smaller part in 1/1000, mean over the seeds", leastMean, longest );
        ASSERT_TRUE( least >= 350 );
        ASSERT_TRUE( leastMean >= 420 );
        ASSERT_TRUE( longest <= 40000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: four senders without a common budget share a line of 5 Mbit/s and make no long queue" )
    try
    {
        static const UInt32 queues[] = { 50, 500 };
        UInt32 least = 1000;
        UInt32 longest = 0;
        for ( UInt32 q=0; q<2; ++q )
        {
            for ( UInt32 seed=0; seed<8; ++seed )
            {
                CShare share = RunTogether( 5, 60, queues[ q ], 0, 10 + seed % 2 * 15, 4, false, seed );
                least = share.leastPerMille < least ? share.leastPerMille : least;
                longest = share.meanQueueUs > longest ? share.meanQueueUs : longest;
                ASSERT_TRUE( share.usedPerMille >= 900 );
            }
        }
        Report( "four flows, smallest part in 1/1000", least, longest );
        ASSERT_TRUE( least >= 125 );
        ASSERT_TRUE( longest <= 70000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a transfer and a flow that reacts to loss only leave each other a part" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 20, 60, 26 }, { 20, 60, 105 }, { 5, 60, 105 }, { 5, 60, 420 }, { 50, 40, 50 }, { 20, 30, 26 } };
        static const UInt32 SeedCount = 6;
        UInt32 worstMean = 1000;
        for ( UInt32 i=0; i<6; ++i )
        {
            UInt32 sum = 0;
            for ( UInt32 seed=0; seed<SeedCount; ++seed )
            {
                CShare share = RunTogether( lines[ i ][ 0 ], lines[ i ][ 1 ], lines[ i ][ 2 ], 0, 100, 1, true, seed );
                sum += share.firstPerMille;
                ASSERT_TRUE( share.leastPerMille >= 60 );
                ASSERT_TRUE( share.usedPerMille >= 900 );
            }
            UInt32 mean = sum / SeedCount;
            ASSERT_TRUE( 5 != i || mean >= 330 );       // in a short queue a sender that yields would get little
            mean = mean < 1000 - mean ? mean : 1000 - mean;
            if ( 420 == lines[ i ][ 2 ] )
            {
                // a short queue for others on the line comes before a part of a long one
                ASSERT_TRUE( mean >= 180 );
            }
            else
                worstMean = mean < worstMean ? mean : worstMean;
        }
        // others keep a long queue full: who only yields is left with a few percent
        UInt32 sumOfFirst = 0;
        for ( UInt32 seed=0; seed<4; ++seed )
            sumOfFirst += RunTogether( 5, 60, 420, 0, 25, 1, true, seed ).firstPerMille;
        ASSERT_TRUE( sumOfFirst / 4 >= 250 );
        Report( "beside a loss based flow, smaller part in 1/1000, mean over the seeds", worstMean, 0 );
        ASSERT_TRUE( worstMean >= 200 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a delay that goes up and down from packet to packet hardly lowers the rate" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 20, 60, 50 }, { 50, 40, 100 }, { 100, 20, 40 } };
        static const UInt32 allowed[] = { 10000, 25000, 100000 };
        static const UInt32 jitters[] = { 0, 30000, 60000, 100000 };
        static const UInt32 leasts[][ 4 ] = { { 980, 700, 600, 400 }, { 980, 850, 700, 500 }, { 950, 850, 700, 500 } };
        for ( UInt32 a=0; a<3; ++a )
        {
            const UInt32 seedCount = 0 == a ? 16 : 8;       // the short queue differs most from one run to the next
            for ( UInt32 j=0; j<4; ++j )
            {
                UInt32 worst = 1000;
                for ( UInt32 i=0; i<3; ++i )
                {
                    UInt32 sum = 0;
                    for ( UInt32 seed=0; seed<seedCount; ++seed )
                    {
                        CPathRun* run = GUCEF_NEW CPathRun();
                        SetSeed( *run, seed );
                        run->SetLine( lines[ i ][ 0 ] * Mbit, lines[ i ][ 2 ] * 1000, 0 );
                        run->forwardJitter.maxJitterUs = jitters[ j ];
                        SetAcknowledging( run->AddModelFlow( lines[ i ][ 1 ] * 1000, allowed[ a ] ), allowed[ a ] );
                        run->Start();
                        run->RunFor( 3 * SecondUs );
                        run->StartMeasuring();
                        run->RunFor( 12 * SecondUs );
                        CShare share;
                        share.Read( *run, lines[ i ][ 0 ] * Mbit );
                        bool isRunaway = run->IsAnyRunaway();
                        GUCEF_DELETE run;
                        ASSERT_TRUE( !isRunaway );
                        sum += share.usedPerMille;
                    }
                    worst = sum / seedCount < worst ? sum / seedCount : worst;
                }
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: allowed queue " << allowed[ a ] << " us, delay that varies by " << jitters[ j ] << " us: uses at least " << worst << " / 1000 of the line" );
                ASSERT_TRUE( worst >= leasts[ a ][ j ] );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a path that becomes longer is used again within seconds, also when its delay varies" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 20, 60, 50 }, { 50, 40, 100 }, { 5, 60, 200 } };
        static const UInt32 allowed[] = { 10000, 25000, 100000 };
        static const UInt32 added[] = { 100, 200 };
        static const UInt32 jitters[] = { 0, 20, 40, 60 };
        static const EPathChange changes[] = { PATHCHANGE_LONGER, PATHCHANGE_LONGER_AFTER_OUTAGE, PATHCHANGE_REMEMBERED_SHORTER };
        for ( UInt32 c=0; c<3; ++c )
        {
            UInt32 runs = 0;
            UInt32 slowRuns = 0;            // more than ten seconds
            UInt64 longest = 0;
            for ( UInt32 a=0; a<3; ++a )
            {
                for ( UInt32 j=0; j<4; ++j )
                {
                    for ( UInt32 i=0; i<3; ++i )
                    {
                        for ( UInt32 d=0; d<2; ++d )
                        {
                            UInt64 low = GetLowTime( changes[ c ], lines[ i ][ 0 ], lines[ i ][ 1 ], lines[ i ][ 2 ], added[ d ], jitters[ j ], allowed[ a ], runs );
                            ++runs;
                            if ( low > 10 * SecondUs )
                                ++slowRuns;
                            longest = low > longest ? low : longest;
                        }
                    }
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: longer path, way " << c << ": below half of the line for at most " << longest << " us, " << slowRuns << " of " << runs << " runs more than 10 s" );
            ASSERT_TRUE( slowRuns <= runs / 10 );
            ASSERT_TRUE( longest <= 20 * SecondUs );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a delay that keeps one value for a while leaves a part of the line" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 20, 60, 50 }, { 50, 40, 100 }, { 100, 20, 40 } };
        static const UInt32 allowed[] = { 10000, 25000, 100000 };
        static const UInt32 holds[] = { 200000, 500000, 1000000 };
        static const UInt32 leasts[] = { 15, 50, 800 };
        for ( UInt32 a=0; a<3; ++a )
        {
            UInt32 worst = 1000;
            UInt32 longestQueueUs = 0;
            for ( UInt32 h=0; h<3; ++h )
            {
                for ( UInt32 i=0; i<3; ++i )
                {
                    UInt32 used = 0;
                    UInt32 queueUs = 0;
                    for ( UInt32 seed=0; seed<8; ++seed )
                    {
                        CPathRun* run = GUCEF_NEW CPathRun();
                        SetSeed( *run, seed );
                        run->SetLine( lines[ i ][ 0 ] * Mbit, lines[ i ][ 2 ] * 1000, 0 );
                        run->forwardJitter.maxJitterUs = 100000;
                        run->forwardJitter.redrawUs = holds[ h ];
                        SetAcknowledging( run->AddModelFlow( lines[ i ][ 1 ] * 1000, allowed[ a ] ), allowed[ a ] );
                        run->Start();
                        run->RunFor( 5 * SecondUs );
                        run->StartMeasuring();
                        run->RunFor( 25 * SecondUs );
                        CShare share;
                        share.Read( *run, lines[ i ][ 0 ] * Mbit );
                        GUCEF_DELETE run;
                        used += share.usedPerMille / 8;
                        queueUs += share.meanQueueUs / 8;
                    }
                    worst = used < worst ? used : worst;
                    longestQueueUs = queueUs > longestQueueUs ? queueUs : longestQueueUs;
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: allowed queue " << allowed[ a ] << " us, delay that keeps its value: uses at least " << worst << " / 1000 of the line, longest mean queue " << longestQueueUs << " us" );
            ASSERT_TRUE( worst >= leasts[ a ] );
            ASSERT_TRUE( longestQueueUs <= allowed[ a ] + 10000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: several senders without a common budget make no long queue where there is room for one" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 5, 60, 1000 }, { 10, 40, 500 }, { 20, 60, 250 } };
        static const UInt32 allowed[] = { 10, 25, 100 };
        static const UInt32 SeedCount = 6;
        for ( UInt32 flows=4; flows<=8; flows+=2 )
        {
            UInt32 bad = 0;
            UInt32 longest = 0;
            for ( UInt32 i=0; i<3; ++i )
            {
                for ( UInt32 a=0; a<3; ++a )
                {
                    for ( UInt32 seed=0; seed<SeedCount; ++seed )
                    {
                        CShare share = RunTogether( lines[ i ][ 0 ], lines[ i ][ 1 ], lines[ i ][ 2 ], 0, allowed[ a ], flows, false, seed );
                        ASSERT_TRUE( share.usedPerMille >= 950 );
                        longest = share.meanQueueUs > longest ? share.meanQueueUs : longest;
                        if ( share.meanQueueUs > 70000 && share.meanQueueUs > 2000 * allowed[ a ] )
                            ++bad;
                    }
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: " << flows << " senders, " << bad << " of " << 9 * SeedCount << " runs with a long queue, longest mean " << longest << " us" );
            ASSERT_TRUE( bad <= ( flows < 8 ? 0u : 9 * SeedCount / 20 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: several senders on a path whose delay varies do not take the queue of the others for a longer path" )
    try
    {
        static const UInt32 senders[] = { 4, 8 };
        static const UInt32 jitters[] = { 20000, 40000 };
        static const UInt32 longest[][ 2 ] = { { 38000, 48000 }, { 50000, 72000 } };
        static const UInt32 SeedCount = 8;
        for ( UInt32 n=0; n<2; ++n )
        {
            for ( UInt32 j=0; j<2; ++j )
            {
                UInt32 queueUs = 0;
                for ( UInt32 seed=0; seed<SeedCount; ++seed )
                    queueUs += GetQueueOfSenders( senders[ n ], jitters[ j ], false, seed ) / SeedCount;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: " << senders[ n ] << " senders, delay that varies by " << jitters[ j ] << " us: mean queue " << queueUs << " us" );
                ASSERT_TRUE( queueUs <= longest[ n ][ j ] );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: when other senders leave their queue is forgotten, also where the delay varies" )
    try
    {
        static const UInt32 SeedCount = 8;
        UInt32 queueUs = 0;
        for ( UInt32 seed=0; seed<SeedCount; ++seed )
            queueUs += GetQueueOfSenders( 8, 20000, true, seed ) / SeedCount;
        Report( "a sender after seven others have left: mean queue in the first 20 seconds", 0, queueUs );
        ASSERT_TRUE( queueUs <= 24000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: senders that compete on a path that gets longer and shorter do not send many times what it carries" )
    try
    {
        static const UInt32 SeedCount = 6;
        UInt32 most = 0;
        for ( UInt32 seed=0; seed<SeedCount; ++seed )
        {
            UInt32 slow = GetMostSent( 5, 200000, seed );
            UInt32 fast = GetMostSent( 20, 100000, seed );
            most = slow > most ? slow : most;
            most = fast > most ? fast : most;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: six senders on a path that gets longer and shorter: in one second at most " << most << " thousandths of the line were sent" );
        ASSERT_TRUE( most <= 3000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a path that becomes longer is used again also by a sender that had only a part of it before" )
    try
    {
        static const UInt32 SeedCount = 20;
        UInt64 longest = 0;
        for ( UInt32 seed=0; seed<SeedCount; ++seed )
        {
            UInt64 low = GetLowTimeAfterSharing( seed );
            longest = low > longest ? low : longest;
        }
        Report( "the path becomes longer when others leave: longest time below half of the line", longest, 0 );
        ASSERT_TRUE( longest <= 32 * SecondUs );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: files sent by other machines delay a game little, also where the delay varies" )
    try
    {
        static const UInt32 jitters[] = { 20000, 40000 };
        static const UInt32 longest[] = { 88000, 130000 };
        static const UInt32 SeedCount = 8;
        for ( UInt32 j=0; j<2; ++j )
        {
            UInt32 addedUs = 0;
            for ( UInt32 seed=0; seed<SeedCount; ++seed )
                addedUs += GetDelayByOthers( 3, jitters[ j ], seed ) / SeedCount;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: a game beside three senders of files on other machines, delay that varies by " << jitters[ j ] << " us: " << addedUs << " us more for 99 % of the packets" );
            ASSERT_TRUE( addedUs <= longest[ j ] );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: beside a flow that fills a long queue no allowed queue and no way of acknowledging is left with nothing" )
    try
    {
        static const UInt32 allowed[] = { 10000, 25000, 100000 };
        for ( UInt32 a=0; a<3; ++a )
        {
            for ( UInt32 asPlanned=0; asPlanned<2; ++asPlanned )
            {
                UInt64 sum = 0;
                for ( UInt32 seed=0; seed<8; ++seed )
                {
                    CPathRun* run = GUCEF_NEW CPathRun();
                    SetSeed( *run, seed );
                    run->SetLine( 5 * Mbit, 420000, 0 );
                    CPathFlow& flow = run->AddModelFlow( 60000, allowed[ a ] );
                    if ( 0 != asPlanned )
                        SetAcknowledging( flow, allowed[ a ] );
                    run->AddLossBasedFlow( 60000 );
                    run->Start();
                    run->RunFor( 20 * SecondUs );
                    run->StartMeasuring();
                    run->RunFor( 40 * SecondUs );
                    sum += run->GetGoodput( 0 );
                    GUCEF_DELETE run;
                }
                UInt32 mean = (UInt32) ( sum / 8 * 1000 / ( 5 * Mbit ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: allowed queue " << allowed[ a ] << " us beside a loss based flow with a queue of 420 ms: " << mean << " / 1000 of the line" );
                ASSERT_TRUE( mean >= 180 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: acknowledgements that report many packets at once do not empty a line with a short queue" )
    try
    {
        for ( UInt32 seed=0; seed<4; ++seed )
        {
            CPathRun* run = GUCEF_NEW CPathRun();
            SetSeed( *run, seed );
            run->SetLine( 20 * Mbit, 26000, 0 );
            SetAcknowledging( run->AddModelFlow( 20000, 100000 ), 100000 );
            run->Start();
            run->RunFor( 3 * SecondUs );
            run->StartMeasuring();
            run->RunFor( 12 * SecondUs );
            UInt64 used = run->GetGoodput( 0 );
            GUCEF_DELETE run;
            ASSERT_TRUE( used >= 18 * Mbit );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a new link fills the line within a few round trips, and sooner when the path is remembered" )
    try
    {
        static const UInt64 rates[] = { 5, 20, 100 };
        UInt64 slowest = 0;
        for ( UInt32 m=0; m<3; ++m )
        {
            UInt64 times[ 2 ];
            for ( UInt32 known=0; known<2; ++known )
            {
                CPathRun* run = GUCEF_NEW CPathRun();
                run->SetLine( rates[ m ] * Mbit, 100000, 0 );
                DRN::CDRNLinkPlan plan;
                plan.m_allowedQueueUs = 25000;
                if ( 0 != known )
                {
                    DRN::CDRNPathMemory memory;
                    memory.Remember( run->now, "host", rates[ m ] * Mbit, 60000 );
                    ASSERT_TRUE( memory.Recall( run->now, "host", plan.m_startBytesPerSecond, plan.m_startBaseDelayUs ) );
                }
                run->AddFlow( 60000 ).SetController( GUCEF_NEW DRN::CDRNModelController(), plan );
                run->Start();
                times[ known ] = GetFillTime( *run, rates[ m ] * Mbit, 10 * SecondUs );
                GUCEF_DELETE run;
            }
            slowest = times[ 0 ] > slowest ? times[ 0 ] : slowest;
            ASSERT_TRUE( times[ 0 ] <= 1200000 );
            ASSERT_TRUE( times[ 1 ] <= 450000 );
            ASSERT_TRUE( rates[ m ] < 20 || times[ 1 ] < times[ 0 ] );
        }
        CPathRun* run = GUCEF_NEW CPathRun();
        run->SetLine( 5 * Mbit, 200000, 0 );
        run->AddModelFlow( 60000, 25000 );
        run->Start();
        run->RunFor( 700000 );
        run->StartMeasuring();
        run->RunFor( 300000 );
        UInt32 queueAfterStart = run->GetMeanQueue();
        GUCEF_DELETE run;
        ASSERT_TRUE( queueAfterStart <= 17000 );
        Report( "time to fill a line at a round trip of 60 ms in us", slowest, 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a line that gets slower and faster again" )
    try
    {
        UInt64 longestDrop = 0;
        UInt64 longestRise = 0;
        for ( UInt32 seed=0; seed<8; ++seed )
        {
            CPathRun* run = GUCEF_NEW CPathRun();
            SetSeed( *run, seed );
            UInt32 allowedQueueUs = 0 == seed % 2 ? 10000 : 25000;
            run->SetLine( 20 * Mbit, 50000, 0 );
            run->AddModelFlow( 60000, allowedQueueUs );
            run->Start();
            run->RunFor( 5 * SecondUs + seed * 37000 );
            run->SetLine( 5 * Mbit, 200000, 0 );       // the same queue in bytes
            run->StartMeasuring();
            run->RunFor( 5 * SecondUs );
            UInt64 used = run->GetGoodput( 0 );
            UInt64 above = 0;
            UInt32 fine = 0;
            for ( size_t i=0; i<run->queueDelays.size() && fine<300; ++i )
            {
                fine = run->queueDelays[ i ] > allowedQueueUs * 3 / 2 + 10000 ? 0 : fine + 1;
                above = 0 == fine ? ( i + 1 ) * 1000 : above;
            }
            run->SetLine( 20 * Mbit, 50000, 0 );
            UInt64 rise = GetFillTime( *run, 20 * Mbit, 10 * SecondUs );
            GUCEF_DELETE run;
            longestDrop = above > longestDrop ? above : longestDrop;
            longestRise = rise > longestRise ? rise : longestRise;
            ASSERT_TRUE( used >= 5 * Mbit / 10 * 9 );
        }
        Report( "after a drop from 20 to 5 Mbit/s, time with a longer queue than allowed in us", longestDrop, 0 );
        Report( "after the rise to 20 Mbit/s, time to use it in us", longestRise, 0 );
        ASSERT_TRUE( longestDrop <= 2500000 );
        ASSERT_TRUE( longestRise <= 3000000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: another path of the same link is measured anew, also when nobody tells" )
    try
    {
        for ( UInt32 told=0; told<2; ++told )
        {
            for ( UInt32 longer=0; longer<2; ++longer )
            {
                CPathRun* run = GUCEF_NEW CPathRun();
                run->SetLine( 20 * Mbit, 50000, 0 );
                CPathFlow& flow = run->AddModelFlow( 0 == longer ? 120000 : 40000, 25000 );
                run->Start();
                run->RunFor( 5 * SecondUs );
                run->SetLine( 40 * Mbit, 50000, 0 );
                flow.back.Configure( 0, 0 == longer ? 40000 : 120000, 0, 0 );
                if ( 0 != told )
                    flow.budget->OnPathChanged( run->now );
                run->RunFor( ( 0 != told ? 3 : 50 ) * SecondUs );
                run->StartMeasuring();
                run->RunFor( 10 * SecondUs );
                UInt64 used = run->GetGoodput( 0 );
                UInt32 baseDelay = flow.GetController()->GetBaseDelay();
                UInt32 queue = run->GetMeanQueue();
                GUCEF_DELETE run;
                ASSERT_TRUE( used >= 40 * Mbit / 10 * 8 );
                ASSERT_TRUE( baseDelay >= ( 0 == longer ? 38000u : 118000u ) && baseDelay <= ( 0 == longer ? 50000u : 140000u ) );
                ASSERT_TRUE( queue <= 40000 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Model: a game that sends little does not talk down what is known of the path" )
    try
    {
        CPathRun* run = GUCEF_NEW CPathRun();
        run->SetLine( 20 * Mbit, 50000, 0.01 );
        DRN::CDRNLinkPlan plan;
        plan.m_allowedQueueUs = 10000;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNModelController() );
        controller->Start( run->now, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        UInt32 connection = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, true );
        CPathFlow& flow = run->AddSharedFlow( 60000, budget, connection );
        run->Start();
        run->RunFor( 5 * SecondUs );
        UInt64 known = controller->GetBandwidth();
        ASSERT_TRUE( known >= 19 * Mbit );
        flow.intervalUs = 16667;            // from here on 300 bytes 60 times per second
        flow.packetSize = 300;
        run->RunFor( SecondUs );
        run->StartMeasuring();
        run->RunFor( 60 * SecondUs );
        UInt64 stillKnown = controller->GetBandwidth();
        UInt64 rate = controller->GetSendRate();
        UInt32 age = flow.GetAge( 1000 );
        size_t arrived = flow.ages.size();
        GUCEF_DELETE run;
        ASSERT_TRUE( stillKnown >= known / 10 * 9 );
        ASSERT_TRUE( rate >= known / 10 * 3 );
        ASSERT_TRUE( age <= 2000 );         // nothing ever waited for its turn
        ASSERT_TRUE( arrived >= 3500 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: the start ends once the path is full, also when a window of the peer keeps the sender from filling it further" )
    try
    {
        CPathRun* run = GUCEF_NEW CPathRun();
        run->SetLine( 100 * Mbit, 1000000, 0 );
        CPathFlow& flow = run->AddModelFlow( 40000, 100000 );
        flow.mostUnderWay = 650000;         // the path holds 500000
        run->Start();
        run->RunFor( 2 * SecondUs );
        const bool isStarting = 0 == strcmp( "start", flow.GetController()->GetStateName() );
        const UInt64 bandwidth = flow.GetController()->GetBandwidth();
        GUCEF_DELETE run;
        ASSERT_TRUE( !isStarting );
        ASSERT_TRUE( bandwidth >= 90 * Mbit && bandwidth <= 110 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a game alone is never slowed, from the first packet on" )
    try
    {
        static const UInt64 rates[] = { 1, 5, 100 };
        for ( UInt32 m=0; m<3; ++m )
        {
            CGameRun* game = GUCEF_NEW CGameRun( rates[ m ], 100, 100, 5, m, false );
            game->run.StartMeasuring();
            game->run.RunFor( 20 * SecondUs );
            UInt32 age = game->run.flows[ 0 ].GetAge( 1000 );
            GUCEF_DELETE game;
            ASSERT_TRUE( age <= 300 * 1000000 / ( rates[ m ] * Mbit ) + 2 * PassUs );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: an interrupted path gets four packets per round trip, then is found again" )
    try
    {
        CPathRun* run = GUCEF_NEW CPathRun();
        run->SetLine( 20 * Mbit, 50000, 0 );
        CPathFlow& flow = run->AddModelFlow( 60000, 25000 );
        run->Start();
        run->RunFor( 4 * SecondUs );
        run->SetLine( 20 * Mbit, 50000, 1.0 );
        run->RunFor( 8 * SecondUs );
        UInt64 inFlight = flow.GetController()->GetMaxBytesInFlight();
        UInt64 rate = flow.GetController()->GetSendRate();
        run->SetLine( 20 * Mbit, 50000, 0 );
        run->RunFor( 3 * SecondUs );
        run->StartMeasuring();
        run->RunFor( 3 * SecondUs );
        UInt64 used = run->GetGoodput( 0 );
        GUCEF_DELETE run;
        ASSERT_TRUE( inFlight == 4 * PacketSize );
        ASSERT_TRUE( rate <= 5 * PacketSize * 1000 / 60 );
        ASSERT_TRUE( used >= 18 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: when packets that counted as lost arrive after all the rate from before is back" )
    try
    {
        DRN::CDRNModelController controller;
        DRN::CDRNLinkPlan plan;
        plan.m_startBytesPerSecond = 0;
        controller.Start( SecondUs, plan );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        for ( UInt32 i=0; i<400; ++i )
        {
            controller.OnPacketSent( now, 10 * PacketSize, 20 * PacketSize, false );
            controller.OnAcknowledged( MakeSample( now, 10 * PacketSize, 30000, 10 * Mbit, delivered ) );
            now += 9600;
        }
        UInt64 before = controller.GetBandwidth();
        ASSERT_TRUE( before >= 9 * Mbit );
        controller.OnPersistentLoss( now );
        ASSERT_TRUE( controller.GetSendRate() <= 4 * PacketSize * 1000 / 30 );
        now += 60000;
        controller.OnNotLost( now, 5 );
        ASSERT_TRUE( controller.GetBandwidth() == before );
        ASSERT_TRUE( controller.GetSendRate() >= before );

        // long after it says nothing about the path of now
        controller.OnPersistentLoss( now );
        controller.OnNotLost( now + 60 * SecondUs, 5 );
        ASSERT_TRUE( controller.GetBandwidth() < before );

        // the same for what a loss in a full queue took
        controller.Start( now, plan );
        UInt64 flight = 0;
        UInt64 lost = 0;
        bool isReduced = false;
        for ( UInt32 i=0; i<600 && !isReduced; ++i )
        {
            // the queue is 20 ms long at last, then every tenth packet does not arrive in time
            controller.OnPacketSent( now, 10 * PacketSize, 60 * PacketSize, false );
            DRN::CDRNDeliverySample sample = MakeSample( now, 10 * PacketSize, i < 400 ? 30000 : 50000, 10 * Mbit, delivered );
            flight = i < 505 ? controller.GetMaxBytesInFlight() : flight;
            sample.m_packetsLost = i < 500 ? 0 : 1;
            lost += sample.m_packetsLost;
            controller.OnAcknowledged( sample );
            isReduced = i > 505 && controller.GetMaxBytesInFlight() < flight / 5 * 4;
            now += 9600;
        }
        ASSERT_TRUE( isReduced );
        controller.OnNotLost( now, lost );
        ASSERT_TRUE( controller.GetMaxBytesInFlight() >= flight / 10 * 9 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a path that stood still for a while is used in full at once" )
    try
    {
        static const UInt32 allowed[] = { 10000, 25000, 100000 };
        static const UInt32 pauses[] = { 300000, 1000000, 2000000 };
        for ( UInt32 a=0; a<3; ++a )
        {
            for ( UInt32 i=0; i<3; ++i )
            {
                CPathRun* run = GUCEF_NEW CPathRun();
                SetSeed( *run, i );
                run->SetLine( 20 * Mbit, 200000, 0 );
                SetAcknowledging( run->AddModelFlow( 60000, allowed[ a ] ), allowed[ a ] );
                run->Start();
                run->RunFor( 6 * SecondUs );
                run->forward.AddInterruption( run->now, pauses[ i ], true );
                run->RunFor( pauses[ i ] );
                run->StartMeasuring();
                run->RunFor( SecondUs );
                UInt64 used = run->GetGoodput( 0 );
                GUCEF_DELETE run;
                ASSERT_TRUE( used >= 19 * Mbit );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: when what left before a persistent loss is acknowledged the rate from before is back, once" )
    try
    {
        DRN::CDRNModelController controller;
        controller.Start( SecondUs, DRN::CDRNLinkPlan() );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        Drive( controller, 400, 30000, now, delivered );
        UInt64 before = controller.GetBandwidth();
        ASSERT_TRUE( before >= 9 * Mbit );

        // a probe is acknowledged: that says nothing about the packets from before
        controller.OnPersistentLoss( now );
        controller.OnPacketSent( now, 2 * PacketSize, 2 * PacketSize, false );
        now += 30000;
        controller.OnAcknowledged( MakeSample( now, 2 * PacketSize, 30000, Mbit / 2, delivered ) );
        ASSERT_TRUE( controller.GetBandwidth() < before / 2 );

        // more than was sent since then: they arrived, although none was declared lost
        controller.OnAcknowledged( MakeSample( now, PacketSize, 30000, Mbit / 2, delivered ) );
        ASSERT_TRUE( controller.GetBandwidth() == before );
        now += 20000;
        controller.OnAcknowledged( MakeSample( now, PacketSize, 30000, Mbit / 2, delivered ) );
        ASSERT_TRUE( controller.GetBandwidth() == before );     // also after the round that ran

        // the second persistent loss in a row knows less than the first, and a sample can say itself that packets were not lost
        controller.OnPersistentLoss( now );
        controller.OnPacketSent( now, 4 * PacketSize, 4 * PacketSize, false );
        now += 200000;
        controller.OnPersistentLoss( now );
        controller.OnPacketSent( now, 4 * PacketSize, 4 * PacketSize, false );
        now += 30000;
        DRN::CDRNDeliverySample sample = MakeSample( now, PacketSize, 30000, Mbit / 2, delivered );
        sample.m_packetsNotLost = 1;
        sample.m_bytesNotLost = PacketSize;
        controller.OnAcknowledged( sample );
        ASSERT_TRUE( controller.GetBandwidth() == before );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: packets that were not lost after all do not take away the limit of a competition" )
    try
    {
        DRN::CDRNModelController controller;
        controller.Start( SecondUs, DRN::CDRNLinkPlan() );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        Drive( controller, 400, 30000, now, delivered );
        Drive( controller, 100, 50000, now, delivered );
        UInt64 before = controller.GetMaxBytesInFlight();
        UInt64 lost = 0;
        for ( UInt32 i=0; i<100 && controller.GetMaxBytesInFlight() >= before / 5 * 4; ++i )
        {
            controller.OnPacketSent( now, 10 * PacketSize, 60 * PacketSize, false );
            DRN::CDRNDeliverySample sample = MakeSample( now, 10 * PacketSize, 50000, 10 * Mbit, delivered );
            sample.m_packetsLost = 1;
            controller.OnAcknowledged( sample );
            ++lost;
            now += 9600;
        }
        ASSERT_TRUE( controller.GetMaxBytesInFlight() < before / 5 * 4 );
        ASSERT_TRUE( DriveUntilCompeting( controller, now, delivered ) );
        UInt64 limit = controller.GetMaxBytesInFlight();
        controller.OnNotLost( now, lost );
        ASSERT_TRUE( controller.GetMaxBytesInFlight() <= limit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a competition ends when the queue falls, and soon anyway" )
    try
    {
        for ( UInt32 falls=0; falls<2; ++falls )
        {
            DRN::CDRNModelController controller;
            controller.Start( SecondUs, DRN::CDRNLinkPlan() );
            UInt64 delivered = 0;
            UInt64 now = SecondUs;
            Drive( controller, 400, 30000, now, delivered );
            ASSERT_TRUE( DriveUntilCompeting( controller, now, delivered ) );
            UInt32 samples = 0;
            for ( ; samples<80 && 0 == strcmp( "compete", controller.GetStateName() ); ++samples )
                Drive( controller, 1, 0 != falls && samples >= 20 ? 200000 : 280000, now, delivered );
            // every third sample ends a round
            ASSERT_TRUE( 0 != falls ? samples <= 30 : samples > 40 && samples < 80 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a longer base delay is believed when measurements agree, a queue that never empties lengthens it a little" )
    try
    {
        DRN::CDRNModelController controller;
        controller.Start( SecondUs, DRN::CDRNLinkPlan() );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        Drive( controller, 400, 30000, now, delivered );
        CSimulatedRandom random;
        UInt32 longest = 0;
        for ( UInt32 i=0; i<6000; ++i )
        {
            Drive( controller, 1, 100000 + i * 20 + random.GetNext() % 20000, now, delivered );
            longest = controller.GetBaseDelay() > longest ? controller.GetBaseDelay() : longest;
        }
        ASSERT_TRUE( longest <= 80000 );
        Drive( controller, 6000, 230000, now, delivered );
        ASSERT_TRUE( 230000 == controller.GetBaseDelay() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: an allowed queue without a sensible value counts as the longest there is" )
    try
    {
        static const UInt32 allowed[] = { 1 << 24, 70000000, GUCEF_UINT32MAX };
        UInt64 flights[ 3 ];
        for ( UInt32 set=0; set<2; ++set )
        {
            for ( UInt32 a=0; a<3; ++a )
            {
                DRN::CDRNModelController controller;
                DRN::CDRNLinkPlan plan;
                controller.Start( SecondUs, plan );
                plan.m_allowedQueueUs = allowed[ a ];
                if ( 0 == set )
                    controller.ApplyPlan( plan );
                else
                    controller.SetAllowedQueue( allowed[ a ] );
                UInt64 delivered = 0;
                UInt64 now = SecondUs;
                Drive( controller, 400, 30000, now, delivered );
                Drive( controller, 200, 280000, now, delivered );
                ASSERT_TRUE( 0 != strcmp( "compete", controller.GetStateName() ) );
                flights[ a ] = controller.GetMaxBytesInFlight();
            }
            ASSERT_TRUE( flights[ 0 ] == flights[ 1 ] && flights[ 0 ] == flights[ 2 ] );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: false round trips and delivery rates do not lift the limits" )
    try
    {
        DRN::CDRNModelController controller;
        controller.Start( SecondUs, DRN::CDRNLinkPlan() );
        ASSERT_TRUE( DRN::DRN_UNLIMITED != controller.GetMaxBytesInFlight() );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        for ( UInt32 i=0; i<20; ++i )
        {
            // a round trip of a microsecond, and a hundred times what could leave
            UInt64 allowed = controller.GetSendRate();
            controller.OnPacketSent( now, PacketSize, PacketSize, false );
            controller.OnAcknowledged( MakeSample( now, PacketSize, 1, allowed * 100, delivered ) );
            ASSERT_TRUE( controller.GetBandwidth() <= allowed / 4 * 5 );
            ASSERT_TRUE( controller.GetMaxBytesInFlight() < DRN::DRN_UNLIMITED / 2 );
            now += 1000;
        }

        // a round trip of a microsecond alone gives no more than one of a millisecond would
        DRN::CDRNModelController other;
        other.Start( now, DRN::CDRNLinkPlan() );
        delivered = 0;
        other.OnPacketSent( now, PacketSize, PacketSize, true );
        DRN::CDRNDeliverySample sample = MakeSample( now, PacketSize, 1, 1000, delivered );
        sample.m_isSenderLimited = true;
        other.OnAcknowledged( sample );
        ASSERT_TRUE( other.GetSendRate() <= (UInt64) 3 * 10 * PacketSize * 1000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: the fixed rate of the plan is an upper limit" )
    try
    {
        CPathRun* run = GUCEF_NEW CPathRun();
        run->SetLine( 20 * Mbit, 50000, 0 );
        DRN::CDRNLinkPlan plan;
        plan.m_fixedBytesPerSecond = 4 * Mbit;
        CPathFlow& flow = run->AddFlow( 40000 );
        flow.SetController( GUCEF_NEW DRN::CDRNModelController(), plan );
        run->Start();
        run->RunFor( SecondUs );
        run->StartMeasuring();
        run->RunFor( 5 * SecondUs );
        UInt64 limited = run->GetGoodput( 0 );
        plan.m_fixedBytesPerSecond = DRN::DRN_UNLIMITED;
        flow.GetController()->ApplyPlan( plan );
        run->RunFor( 3 * SecondUs );
        run->StartMeasuring();
        run->RunFor( 3 * SecondUs );
        UInt64 unlimited = run->GetGoodput( 0 );
        GUCEF_DELETE run;
        ASSERT_TRUE( limited >= 4 * Mbit / 10 * 9 && limited <= 4 * Mbit / 100 * 102 );
        ASSERT_TRUE( unlimited >= 18 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fixed and none: what the plan says, whatever the path does" )
    try
    {
        DRN::CDRNFixedController fixed;
        DRN::CDRNNoController none;
        DRN::CDRNLinkPlan plan;
        plan.m_fixedBytesPerSecond = 3 * Mbit;
        fixed.Start( 0, plan );
        none.Start( 0, plan );
        DRN::CIDRNCongestionController* const both[] = { &fixed, &none };
        for ( UInt32 i=0; i<2; ++i )
        {
            UInt64 rate = both[ i ]->GetSendRate();
            UInt64 delivered = 0;
            both[ i ]->OnAcknowledged( MakeSample( 1000, PacketSize, 30000, 1000, delivered ) );
            DRN::CDRNDeliverySample loss;
            loss.m_now = 2000;
            loss.m_bytesLost = PacketSize;
            loss.m_packetsLost = 1;
            both[ i ]->OnAcknowledged( loss );
            both[ i ]->OnPersistentLoss( 3000 );
            both[ i ]->OnTransportQueue( 3000, 1 << 30 );
            ASSERT_TRUE( rate == both[ i ]->GetSendRate() );
            ASSERT_TRUE( DRN::DRN_UNLIMITED == both[ i ]->GetMaxBytesInFlight() );
            ASSERT_TRUE( 30000 == both[ i ]->GetBaseDelay() );
            both[ i ]->OnPathChanged( 4000 );
            ASSERT_TRUE( 0 == both[ i ]->GetBaseDelay() );
        }
        ASSERT_TRUE( 3 * Mbit == fixed.GetSendRate() && 3 * Mbit == fixed.GetBandwidth() );
        ASSERT_TRUE( DRN::DRN_UNLIMITED == none.GetSendRate() );
        plan.m_fixedBytesPerSecond = Mbit;
        fixed.ApplyPlan( plan );
        ASSERT_TRUE( Mbit == fixed.GetSendRate() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Transport: what waits in the transport is what it sends within the allowed queue" )
    try
    {
        static const UInt64 rates[] = { 5, 100 };
        for ( UInt32 m=0; m<2; ++m )
        {
            DRN::CDRNTransportController controller;
            DRN::CDRNLinkPlan plan;
            plan.m_allowedQueueUs = 25000;
            controller.Start( 0, plan );
            UInt64 queued = 0;
            UInt64 sent = 0;
            UInt64 waitedMs = 0;
            for ( UInt64 ms=1; ms<=10000; ++ms )
            {
                UInt64 gone = rates[ m ] * Mbit / 1000;
                queued = queued > gone ? queued - gone : 0;
                controller.OnTransportQueue( ms * 1000, (UInt32) queued );
                UInt64 credit = controller.GetSendRate() / 1000;
                for ( ; credit>=PacketSize; credit-=PacketSize )
                {
                    controller.OnPacketSent( ms * 1000, PacketSize, 0, false );
                    queued += PacketSize;
                    sent += ms > 5000 ? PacketSize : 0;
                }
                waitedMs += ms > 5000 ? queued / gone : 0;
            }
            ASSERT_TRUE( sent >= rates[ m ] * Mbit * 5 / 10 * 9 );
            ASSERT_TRUE( waitedMs / 5000 <= 40 );
            ASSERT_TRUE( controller.GetBandwidth() >= rates[ m ] * Mbit / 10 * 8 );
        }
        DRN::CDRNTransportController controller;
        controller.Start( 0, DRN::CDRNLinkPlan() );
        ASSERT_TRUE( 0 != controller.GetSendRate() );
        controller.OnTransportQueue( 1000, 1 << 20 );
        ASSERT_TRUE( 0 == controller.GetSendRate() );
        DRN::CDRNDeliverySample sample;
        sample.m_minRttUs = 40000;
        controller.OnAcknowledged( sample );
        sample.m_minRttUs = 0;
        controller.OnAcknowledged( sample );
        ASSERT_TRUE( 40000 == controller.GetBaseDelay() );

        // a transport that gets much faster empties its queue between two passes
        DRN::CDRNLinkPlan plan;
        plan.m_allowedQueueUs = 25000;
        controller.Start( 0, plan );
        UInt64 queued = 0;
        for ( UInt64 ms=1; ms<=4000; ++ms )
        {
            UInt64 gone = ( ms < 2000 ? 5 : 200 ) * Mbit / 1000;
            queued = queued > gone ? queued - gone : 0;
            controller.OnTransportQueue( ms * 1000, (UInt32) queued );
            for ( UInt64 credit=controller.GetSendRate() / 1000; credit>=PacketSize; credit-=PacketSize )
            {
                controller.OnPacketSent( ms * 1000, PacketSize, 0, false );
                queued += PacketSize;
            }
        }
        ASSERT_TRUE( controller.GetBandwidth() >= 160 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Budget: a transfer on another connection of the path hardly delays a game, and uses the line" )
    try
    {
        // rate, queue and loss
        static const UInt32 lines[][ 3 ] = { { 20, 26, 1 }, { 20, 100, 0 }, { 5, 50, 0 }, { 5, 500, 0 } };
        for ( UInt32 i=0; i<4; ++i )
        {
            UInt32 mostAdded = 0;
            UInt32 least = 1000;
            for ( UInt32 seed=0; seed<4; ++seed )
            {
                UInt32 ages[ 2 ];
                UInt64 used = 0;
                for ( UInt32 withFiles=0; withFiles<2; ++withFiles )
                {
                    CGameRun* game = GUCEF_NEW CGameRun( lines[ i ][ 0 ], 60, lines[ i ][ 1 ], lines[ i ][ 2 ], seed, 0 != withFiles );
                    game->run.RunFor( 4 * SecondUs );
                    game->run.StartMeasuring();
                    game->run.RunFor( 20 * SecondUs );
                    ages[ withFiles ] = game->run.flows[ 0 ].GetAge( 990 );
                    used = 0 != withFiles ? game->run.GetGoodput( 1 ) : 0;
                    GUCEF_DELETE game;
                }
                UInt32 added = ages[ 1 ] > ages[ 0 ] ? ages[ 1 ] - ages[ 0 ] : 0;
                mostAdded = added > mostAdded ? added : mostAdded;
                UInt32 perMille = (UInt32) ( used * 1000 / ( lines[ i ][ 0 ] * Mbit ) );
                least = perMille < least ? perMille : least;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: game beside a transfer over " << lines[ i ][ 0 ] << " Mbit/s with a queue of " << lines[ i ][ 1 ] <<
                       " ms: 99 % of the packets at most " << mostAdded << " us later, transfer at least " << least << " / 1000 of the line" );
            ASSERT_TRUE( least >= 800 );
            ASSERT_TRUE( mostAdded <= 11000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Budget: a transfer beside a game finds what a line that gets faster gives" )
    try
    {
        for ( UInt32 seed=0; seed<4; ++seed )
        {
            CGameRun* game = GUCEF_NEW CGameRun( 5, 60, 50, 1, seed, true );
            game->run.RunFor( 6 * SecondUs );
            game->run.SetLine( 20 * Mbit, 50000, 0.01 );
            UInt64 begin = game->run.now;
            UInt64 used = 0;
            while ( used < 16 * Mbit && game->run.now < begin + 20 * SecondUs )
            {
                game->run.StartMeasuring();
                game->run.RunFor( 500000 );
                used = game->run.GetGoodput( 1 );
            }
            UInt64 duration = game->run.now - begin;
            GUCEF_DELETE game;
            ASSERT_TRUE( duration <= 5 * SecondUs );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: the transfer yields within a round trip, takes the rest back when the other is quiet, and never starves" )
    try
    {
        DRN::CDRNLinkPlan plan;
        plan.m_fixedBytesPerSecond = 10 * Mbit;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNFixedController() );
        controller->Start( 0, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        UInt32 first = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, true );
        UInt32 files = budget.AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        budget.OnAcknowledged( first, MakeSample( now, PacketSize, 40000, 1000, delivered ) );
        budget.OnAcknowledged( files, MakeSample( now, PacketSize, 40000, 1000, delivered ) );
        budget.SetActive( first, now, false );
        budget.SetActive( files, now, true );
        ASSERT_TRUE( 10 * Mbit == budget.GetSendRate( files, now ) );

        // 6 Mbit/s for the first: within the round trip the files have what it leaves
        for ( UInt32 i=0; i<40; ++i, now+=1000 )
            budget.OnPacketSent( first, now, (UInt32) ( 6 * Mbit / 1000 ), 0, false );
        UInt64 left = budget.GetSendRate( files, now );
        ASSERT_TRUE( left <= 5 * Mbit + 100000 );
        for ( UInt32 i=0; i<200; ++i, now+=1000 )
            budget.OnPacketSent( first, now, (UInt32) ( 6 * Mbit / 1000 ), 0, false );
        left = budget.GetSendRate( files, now );
        ASSERT_TRUE( left >= 3 * Mbit && left <= 5 * Mbit );

        // all of it: the files keep two packets per round trip, and the first leaves them that
        for ( UInt32 i=0; i<200; ++i, now+=1000 )
            budget.OnPacketSent( first, now, (UInt32) ( 12 * Mbit / 1000 ), 0, false );
        UInt64 floor = (UInt64) 2 * DRN::DRN_DEFAULT_DATAGRAM_SIZE * 1000000 / 40000;
        budget.SetActive( files, now, true );
        ASSERT_TRUE( floor == budget.GetSendRate( files, now ) );
        ASSERT_TRUE( 10 * Mbit - floor == budget.GetSendRate( first, now ) );

        // quiet: everything is back after a tenth of a second
        now += 100000;
        budget.SetActive( first, now, false );
        budget.SetActive( files, now, true );
        ASSERT_TRUE( 10 * Mbit == budget.GetSendRate( files, now ) );

        // two of the same priority: half each while both have more, and what one leaves goes to the other
        UInt32 other = budget.AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
        now += SecondUs;
        budget.SetActive( first, now, false );
        budget.OnPacketSent( files, now, PacketSize, PacketSize, false );
        budget.OnPacketSent( other, now, PacketSize, PacketSize, false );
        ASSERT_TRUE( 5 * Mbit == budget.GetSendRate( files, now ) );
        ASSERT_TRUE( 5 * Mbit == budget.GetSendRate( other, now ) );
        budget.OnPacketSent( other, now, PacketSize, PacketSize, true );
        ASSERT_TRUE( budget.GetSendRate( files, now ) > 9 * Mbit );

        // what is gone or never was does no harm
        budget.RemoveConnection( other );
        budget.RemoveConnection( other );
        budget.RemoveConnection( 77 );
        budget.SetActive( 77, now, true );
        budget.OnPacketSent( 77, now, 1, 1, false );
        budget.OnDelay( 77, now, 1 );
        ASSERT_TRUE( 0 == budget.GetSendRate( 77, now ) );
        ASSERT_TRUE( 10 * Mbit == budget.GetSendRate( files, now ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: the allowed queue is that of the most sensitive active connection, also when it sends now and then" )
    try
    {
        CGameRun* game = GUCEF_NEW CGameRun( 20, 60, 200, 0, 1, true );
        game->run.RunFor( 5 * SecondUs );
        game->run.StartMeasuring();
        game->run.RunFor( 10 * SecondUs );
        UInt32 queueWithGame = game->run.GetQueue( 990 );
        game->run.flows[ 0 ].intervalUs = 180000;
        game->run.RunFor( SecondUs );
        game->run.StartMeasuring();
        game->run.RunFor( 10 * SecondUs );
        UInt32 queueWithRareGame = game->run.GetQueue( 990 );
        game->run.flows[ 0 ].stopTime = game->run.now;
        game->run.RunFor( SecondUs );
        game->run.StartMeasuring();
        game->run.RunFor( 10 * SecondUs );
        UInt64 inFlight = game->budget.GetMaxBytesInFlight( game->filesConnection );
        UInt64 bandwidth = game->budget.GetController()->GetBandwidth();
        GUCEF_DELETE game;
        ASSERT_TRUE( queueWithGame <= 12000 );
        ASSERT_TRUE( queueWithRareGame <= 12000 );
        ASSERT_TRUE( inFlight >= bandwidth * 150 / 1000 );      // 60 ms of path and 100 ms of queue
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Budget: a transfer slows down for a connection of another route, and keeps going" )
    try
    {
        // two flows with controllers of their own, the transfer watches the delay of the first
        UInt32 ages[ 2 ];
        UInt64 used[ 2 ];
        UInt64 usedAfter = 0;
        for ( UInt32 watched=0; watched<2; ++watched )
        {
            CPathRun* run = GUCEF_NEW CPathRun();
            run->SetLine( 10 * Mbit, 200000, 0 );
            CPathFlow& game = run->AddModelFlow( 60000, 10000 );
            game.intervalUs = 16667;
            game.packetSize = 300;
            CPathFlow& files = run->AddModelFlow( 40000, 100000 );
            files.startTime += SecondUs;
            run->Start();
            if ( 0 != watched )
            {
                game.watcher = files.budget;
                game.watchedAs = files.budget->AddConnection( 0, DRN::DRN_UNLIMITED, 10000, false );
                UInt32 own = files.connection;
                files.budget->RemoveConnection( own );
                files.connection = files.budget->AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
            }
            run->RunFor( 10 * SecondUs );
            run->StartMeasuring();
            run->RunFor( 20 * SecondUs );
            ages[ watched ] = game.GetAge( 500 );
            used[ watched ] = run->GetGoodput( 1 );
            game.stopTime = run->now;
            run->RunFor( 3 * SecondUs );
            run->StartMeasuring();
            run->RunFor( 3 * SecondUs );
            usedAfter = run->GetGoodput( 1 );
            GUCEF_DELETE run;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: another route, half of the packets wait " << ages[ 0 ] << " us, with yielding " << ages[ 1 ] << " us; transfer " <<
                   used[ 0 ] * 8 / 1000 << " and " << used[ 1 ] * 8 / 1000 << " kbit/s" );
        ASSERT_TRUE( ages[ 1 ] <= 15000 );
        ASSERT_TRUE( ages[ 1 ] < ages[ 0 ] );
        ASSERT_TRUE( used[ 1 ] >= 5 * Mbit );
        ASSERT_TRUE( usedAfter >= 9 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: a lying or broken connection of another route leaves the transfer its floor, for as long as it is heard" )
    try
    {
        DRN::CDRNLinkPlan plan;
        plan.m_fixedBytesPerSecond = 10 * Mbit;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNFixedController() );
        controller->Start( 0, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        UInt32 other = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, false );
        UInt32 files = budget.AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        budget.OnAcknowledged( files, MakeSample( now, PacketSize, 1, 1000, delivered ) );
        budget.OnDelay( other, now, 1 );
        for ( UInt32 i=0; i<100; ++i )
        {
            now += 100000;
            budget.OnDelay( other, now, 300000 );
            budget.SetActive( files, now, true );
            // the forged round trip of a microsecond gives no floor above an eighth of the path
            ASSERT_TRUE( budget.GetSendRate( files, now ) >= 10 * Mbit / 8 );
            ASSERT_TRUE( budget.GetMaxBytesInFlight( files ) >= 2 * DRN::DRN_DEFAULT_DATAGRAM_SIZE );
        }
        ASSERT_TRUE( budget.GetSendRate( files, now ) == 10 * Mbit / 8 );
        now += 2 * SecondUs;
        budget.SetActive( files, now, true );
        ASSERT_TRUE( budget.GetSendRate( files, now ) == 10 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: a connection that gets nothing through does not stop the path while another does" )
    try
    {
        CGameRun* game = GUCEF_NEW CGameRun( 20, 60, 50, 0, 1, true );
        game->run.RunFor( 5 * SecondUs );
        UInt64 before = game->budget.GetController()->GetBandwidth();
        game->budget.OnPersistentLoss( game->gameConnection, game->run.now - 100000 );
        UInt64 withOthers = game->budget.GetController()->GetBandwidth();
        game->budget.OnPersistentLoss( game->gameConnection, game->run.now + 10 * SecondUs );
        UInt64 alone = game->budget.GetController()->GetBandwidth();
        GUCEF_DELETE game;
        ASSERT_TRUE( before == withOthers );
        ASSERT_TRUE( alone < before / 2 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Budget: packets that overtake each other give the path no more than it carries" )
    try
    {
        static const UInt32 rates[] = { 5, 20, 100 };
        for ( UInt32 m=0; m<3; ++m )
        {
            for ( UInt32 seed=0; seed<4; ++seed )
            {
                CGameRun* game = GUCEF_NEW CGameRun( rates[ m ], 60, 100, 0, seed, true );
                game->run.forwardJitter.maxJitterUs = 30000;
                game->run.forwardJitter.overtaking = true;
                game->run.RunFor( 4 * SecondUs );
                UInt64 highest = 0;
                for ( UInt32 i=0; i<50; ++i )
                {
                    game->run.RunFor( 200000 );
                    UInt64 bandwidth = game->budget.GetController()->GetBandwidth();
                    highest = bandwidth > highest ? bandwidth : highest;
                }
                bool isRunaway = game->run.IsAnyRunaway();
                GUCEF_DELETE game;
                ASSERT_TRUE( !isRunaway );
                ASSERT_TRUE( highest <= rates[ m ] * Mbit / 10 * 14 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: an acknowledgement without a round trip of its own gives no higher rate" )
    try
    {
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNModelController() );
        controller->Start( SecondUs, DRN::CDRNLinkPlan() );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        UInt32 first = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 25000, true );
        budget.AddConnection( 1, DRN::DRN_UNLIMITED, 25000, true );
        UInt64 delivered = 0;
        UInt64 now = SecondUs;
        UInt64 highest = 0;
        for ( UInt32 i=0; i<1000; ++i )
        {
            // every tenth fills a gap, right after another one
            budget.OnPacketSent( first, now, 10 * PacketSize, 40 * PacketSize, false );
            budget.OnAcknowledged( first, MakeSample( now, 9 * PacketSize, 30000, 10 * Mbit, delivered ) );
            now += 100;
            budget.OnAcknowledged( first, MakeSample( now, PacketSize, 0 == i % 10 ? 0 : 30000, 10 * Mbit, delivered ) );
            now += 9500;
            highest = controller->GetBandwidth() > highest ? controller->GetBandwidth() : highest;
        }
        ASSERT_TRUE( highest >= 9 * Mbit && highest <= 14 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Budget: files beside a game keep the queue short and get their part where the delay varies" )
    try
    {
        static const UInt32 lines[][ 3 ] = { { 20, 60, 100 }, { 50, 40, 100 }, { 100, 20, 40 } };
        static const UInt32 jitters[] = { 0, 20000, 40000 };
        static const UInt32 leasts[] = { 960, 660, 400 };      // of the line for the files, mean of the lines
        for ( UInt32 j=0; j<3; ++j )
        {
            UInt64 files = 0;
            UInt32 longestQueueUs = 0;
            for ( UInt32 i=0; i<3; ++i )
            {
                for ( UInt32 seed=0; seed<8; ++seed )
                {
                    CGameRun* game = GUCEF_NEW CGameRun( lines[ i ][ 0 ], lines[ i ][ 1 ], lines[ i ][ 2 ], 0, seed, true );
                    game->run.forwardJitter.maxJitterUs = jitters[ j ];
                    SetAcknowledging( game->run.flows[ 0 ], 10000 );
                    game->run.RunFor( 4 * SecondUs );
                    for ( UInt32 second=0; second<30; ++second )
                    {
                        // a mean over a longer time hides a single second in which the game stutters
                        game->run.StartMeasuring();
                        game->run.RunFor( SecondUs );
                        longestQueueUs = game->run.GetMeanQueue() > longestQueueUs ? game->run.GetMeanQueue() : longestQueueUs;
                        files += game->run.GetGoodput( 1 ) * 1000 / ( lines[ i ][ 0 ] * Mbit );
                    }
                    GUCEF_DELETE game;
                }
            }
            files /= 3 * 8 * 30;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: files beside a game, delay that varies by " << jitters[ j ] << " us: files " << files << " / 1000 of the line, longest mean queue of a second " << longestQueueUs << " us" );
            ASSERT_TRUE( files >= leasts[ j ] );
            ASSERT_TRUE( longestQueueUs <= 20000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Budget: files with the priority of a game delay it little, whoever joins first and whose plan the controller has" )
    try
    {
        static const UInt32 SeedCount = 6;
        for ( UInt32 way=0; way<4; ++way )
        {
            UInt32 addedUs = 0;
            for ( UInt32 seed=0; seed<SeedCount; ++seed )
                addedUs += GetDelayByEqual( 20000, 0 == way % 2, way < 2, seed ) / SeedCount;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: files with the priority of a game, way " << way << ": " << addedUs << " us more for 99 % of the packets of the game" );
            ASSERT_TRUE( addedUs <= 45000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: the controller knows whether another connection bears the queue of the one that sends most" )
    try
    {
        CListeningController* controller = GUCEF_NEW CListeningController();
        DRN::CIDRNCongestionControllerPtr controllerPtr( controller );
        DRN::CDRNLinkPlan plan;
        plan.m_allowedQueueUs = 10000;
        controller->Start( SecondUs, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controllerPtr );
        UInt32 game = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, true );
        UInt32 files = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 100000, true );
        UInt64 now = SecondUs;
        budget.SetActive( game, now, true );
        ASSERT_TRUE( !controller->isQueueShared );          // alone
        for ( UInt32 i=0; i<40; ++i )
        {
            budget.OnPacketSent( game, now, 300, 300, true );
            for ( UInt32 k=0; k<5; ++k )
                budget.OnPacketSent( files, now, PacketSize, 5 * PacketSize, false );
            now += 10000;
        }
        ASSERT_TRUE( controller->isQueueShared );           // the files send most, the game bears it
        ASSERT_TRUE( 10000 == controller->allowedQueueUs );
        for ( UInt32 i=0; i<40; ++i )
        {
            budget.OnPacketSent( files, now, 300, 300, true );
            for ( UInt32 k=0; k<5; ++k )
                budget.OnPacketSent( game, now, PacketSize, 5 * PacketSize, false );
            now += 10000;
        }
        ASSERT_TRUE( !controller->isQueueShared );          // the game sends most, the files bear more than it does

        // a plan for one of the connections does not lift what the other one asks for
        plan.m_allowedQueueUs = 100000;
        controller->ApplyPlan( plan );
        budget.SetConnectionLimits( files, DRN::DRN_UNLIMITED, 100000 );
        ASSERT_TRUE( 10000 == controller->allowedQueueUs );

        budget.RemoveConnection( game );
        ASSERT_TRUE( !controller->isQueueShared && 100000 == controller->allowedQueueUs );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: a game that hardly sends keeps its short queue" )
    try
    {
        static const UInt32 intervals[] = { 250000, 300000, 500000, 1000000 };
        for ( UInt32 i=0; i<4; ++i )
        {
            CGameRun* game = GUCEF_NEW CGameRun( 20, 60, 200, 0, i, true );
            game->run.RunFor( 5 * SecondUs );
            game->run.flows[ 0 ].intervalUs = intervals[ i ];
            game->run.RunFor( 2 * SecondUs );
            game->run.StartMeasuring();
            game->run.RunFor( 20 * SecondUs );
            UInt32 queue = game->run.GetQueue( 990 );
            GUCEF_DELETE game;
            ASSERT_TRUE( queue <= 12000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: a connection that gets nothing through does not take the path from the others" )
    try
    {
        CGameRun* game = GUCEF_NEW CGameRun( 20, 60, 100, 0, 1, true );
        game->run.RunFor( 5 * SecondUs );
        game->run.flows[ 0 ].back.Configure( 0, 60000, 0, 1.0 );
        UInt64 least = GUCEF_UINT64MAX;
        for ( UInt32 i=0; i<10; ++i )
        {
            game->run.RunFor( SecondUs );
            game->run.StartMeasuring();
            game->run.RunFor( SecondUs );
            least = game->run.GetGoodput( 1 ) < least ? game->run.GetGoodput( 1 ) : least;
        }
        GUCEF_DELETE game;
        ASSERT_TRUE( least >= 17 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: the order in which connections are added does not matter, what is on its way before a transfer does" )
    try
    {
        UInt64 flights[ 2 ];
        for ( UInt32 filesFirst=0; filesFirst<2; ++filesFirst )
        {
            DRN::CDRNLinkPlan plan;
            plan.m_startBytesPerSecond = 20 * Mbit;
            plan.m_startBaseDelayUs = 60000;
            DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNModelController() );
            controller->Start( SecondUs, plan );
            DRN::CDRNPathBudget budget;
            budget.Reset( controller );
            UInt32 one = budget.AddConnection( 0 != filesFirst ? 1 : 0, DRN::DRN_UNLIMITED, 25000, true );
            UInt32 two = budget.AddConnection( 0 != filesFirst ? 0 : 1, DRN::DRN_UNLIMITED, 25000, true );
            budget.SetActive( one, SecondUs, true );
            budget.SetActive( two, SecondUs, true );
            UInt32 game = 0 != filesFirst ? two : one;
            UInt32 files = 0 != filesFirst ? one : two;
            UInt64 delivered = 0;
            budget.OnAcknowledged( game, MakeSample( SecondUs, PacketSize, 60000, 1000, delivered ) );
            flights[ filesFirst ] = controller->GetMaxBytesInFlight();

            UInt64 limit = budget.GetMaxBytesInFlight( files );
            ASSERT_TRUE( limit == controller->GetMaxBytesInFlight() );
            budget.OnPacketSent( game, SecondUs, PacketSize, 50000, false );
            ASSERT_TRUE( budget.GetMaxBytesInFlight( files ) + 50000 == controller->GetMaxBytesInFlight() );
            ASSERT_TRUE( budget.GetMaxBytesInFlight( game ) == controller->GetMaxBytesInFlight() );
        }
        ASSERT_TRUE( flights[ 0 ] == flights[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Budget: when the connection of another route is gone the transfer has all of its rate again" )
    try
    {
        DRN::CDRNLinkPlan plan;
        plan.m_fixedBytesPerSecond = 10 * Mbit;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNFixedController() );
        controller->Start( 0, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        UInt32 other = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, false );
        UInt32 files = budget.AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
        UInt64 now = SecondUs;
        budget.OnDelay( other, now, 20000 );
        for ( UInt32 i=0; i<10; ++i )
        {
            now += 100000;
            budget.OnDelay( other, now, 300000 );
        }
        ASSERT_TRUE( budget.GetSendRate( files, now ) < 5 * Mbit );
        budget.RemoveConnection( other );
        ASSERT_TRUE( budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, false ) == other );
        ASSERT_TRUE( budget.GetSendRate( files, now ) == 10 * Mbit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Path memory: half of the bandwidth for ten minutes, the oldest make room" )
    try
    {
        DRN::CDRNPathMemory memory;
        UInt64 rate = 7;
        UInt32 delay = 7;
        ASSERT_TRUE( !memory.Recall( 0, "a", rate, delay ) );
        memory.Remember( 1000, "a", 1000000, 20000 );
        memory.Remember( 1000, "nothing", 0, 20000 );
        ASSERT_TRUE( 1 == memory.GetEntryCount() );
        ASSERT_TRUE( memory.Recall( 1000 + 600 * SecondUs, "a", rate, delay ) );
        ASSERT_TRUE( 500000 == rate && 20000 == delay );
        ASSERT_TRUE( !memory.Recall( 1001 + 600 * SecondUs, "a", rate, delay ) );
        memory.SetLimits( 2, 1000 );
        memory.Remember( 2000, "b", 2000000, 30000 );
        memory.Remember( 3000, "c", 3000000, 40000 );
        ASSERT_TRUE( 2 == memory.GetEntryCount() );
        ASSERT_TRUE( !memory.Recall( 3000, "a", rate, delay ) );
        ASSERT_TRUE( memory.Recall( 3000, "b", rate, delay ) && 1000000 == rate );
        memory.SetLimits( 1, 1000 );
        ASSERT_TRUE( 1 == memory.GetEntryCount() );
        ASSERT_TRUE( memory.Recall( 3000, "c", rate, delay ) );
        memory.Clear();
        ASSERT_TRUE( 0 == memory.GetEntryCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nothing allocates once a budget with two connections is warm" )
    GUCEF_TESTFW_SKIP_IF( !IsAllocationCountingAvailable(), GetAllocationCountingUnavailableReason() );
    try
    {
        DRN::CDRNLinkPlan plan;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNModelController() );
        controller->Start( SecondUs, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        budget.AddConnection( 0, DRN::DRN_UNLIMITED, 10000, true );
        budget.AddConnection( 1, DRN::DRN_UNLIMITED, 100000, true );
        CSimulatedRandom random;
        UInt64 delivered[ 2 ] = { 0, 0 };
        UInt64 now = SecondUs;
        UInt64 passes = 0;
        StartAllocationCounting();
        for ( ; passes<200000; ++passes )
        {
            now += 500;
            UInt32 connection = random.GetNext() % 2;
            budget.SetActive( connection, now, 0 != random.GetNext() % 4 );
            budget.OnPacketSent( connection, now, PacketSize, 20 * PacketSize, 0 == random.GetNext() % 4 );
            DRN::CDRNDeliverySample sample = MakeSample( now, 2 * PacketSize, 30000 + random.GetNext() % 60000, 10 * Mbit, delivered[ connection ] );
            sample.m_packetsLost = 0 == random.GetNext() % 50 ? 1 : 0;
            budget.OnAcknowledged( connection, sample );
            budget.GetSendRate( connection, now );
            budget.GetMaxBytesInFlight( connection );
            if ( 0 == passes % 20000 )
                budget.OnPersistentLoss( connection, now );
            if ( 0 == passes % 50000 )
                budget.OnPathChanged( now );
        }
        UInt32 allocations = StopAllocationCounting();
        if ( 0 != allocations )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Congestion: " << allocations << " allocations, from:\n" << GetCountedAllocationStacks() );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
