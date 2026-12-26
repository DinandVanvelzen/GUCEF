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

#include <exception>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#include "TestDRNLinkHalves.h"
#define GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H ? */

#include "TestDRNTestUtils.h"
#include "TestDRNAllocationCounter.h"
#include "TestDRNGroup.h"
#include "TestDRNLossyChannel.h"
#include "TestDRNMemoryChannel.h"
#include "TestDRNLinks.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

static const UInt32 TestOpcode = 9;

static const char* const ChannelTypes[] = { "tcp", "udp", "websocket" };
static const UInt32 ChannelTypeCount = 3;

/*-------------------------------------------------------------------------*/

static DRN::CDRNNodeSettings
TestNodeSettings( void )
{
    DRN::CDRNNodeSettings settings;
    settings.m_echoIntervalMs = 20;
    settings.m_latencyUpdateIntervalMs = 200;
    settings.m_handshakeTimeoutMs = 3000;
    settings.m_linkTimeoutMs = 10000;
    settings.m_pulseIntervalMs = 1;
    return settings;
}

/*-------------------------------------------------------------------------*/

/** A payload carrying a counter and filler up to size */
static void
MakeCountedPayload( CORE::CDynamicBuffer& buffer, UInt32 counter, UInt32 size )
{
    if ( size < 4 )
        size = 4;
    buffer.SetDataSize( size );
    UInt8* p = static_cast< UInt8* >( buffer.GetBufferPtr() );
    p[ 0 ] = (UInt8) ( counter >> 24 );
    p[ 1 ] = (UInt8) ( counter >> 16 );
    p[ 2 ] = (UInt8) ( counter >> 8 );
    p[ 3 ] = (UInt8) counter;
    for ( UInt32 i=4; i<size; ++i )
        p[ i ] = (UInt8) ( counter + i * 7 );
}

/*-------------------------------------------------------------------------*/

/** @return the counter of a counted payload, GUCEF_UINT32MAX if the filler is not intact */
static UInt32
ReadCountedPayload( const CORE::CDynamicBuffer& buffer )
{
    if ( buffer.GetDataSize() < 4 )
        return GUCEF_UINT32MAX;
    const UInt8* p = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
    UInt32 counter = ( (UInt32) p[ 0 ] << 24 ) | ( (UInt32) p[ 1 ] << 16 ) | ( (UInt32) p[ 2 ] << 8 ) | p[ 3 ];
    for ( UInt32 i=4; i<buffer.GetDataSize(); ++i )
        if ( p[ i ] != (UInt8) ( counter + i * 7 ) )
            return GUCEF_UINT32MAX;
    return counter;
}

/*-------------------------------------------------------------------------*/

/** Counts the messages of one lane a recorder got */
class CLaneCountCondition : public CTestCondition
{
    public:
    CLaneCountCondition( const CLinkRecorder& recorder, UInt8 lane, UInt32 expected ) : m_recorder( recorder ), m_lane( lane ), m_expected( expected ) {}
    UInt32 Count( void ) const
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<m_recorder.messages.size(); ++i )
            if ( m_recorder.messages[ i ].lane == m_lane )
                ++count;
        return count;
    }
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return Count() >= m_expected; }
    private:
    const CLinkRecorder& m_recorder;
    UInt8 m_lane;
    UInt32 m_expected;
};

/*-------------------------------------------------------------------------*/

/** The counters of the messages of one lane, in arrival order */
static void
GetLaneCounters( const CLinkRecorder& recorder, UInt8 lane, GUCEF::vector< UInt32 >& counters )
{
    counters.clear();
    for ( UInt32 i=0; i<recorder.messages.size(); ++i )
        if ( recorder.messages[ i ].lane == lane )
            counters.push_back( ReadCountedPayload( recorder.messages[ i ].payload ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsSequence( const GUCEF::vector< UInt32 >& counters, UInt32 count )
{
    if ( counters.size() != count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
        if ( counters[ i ] != i )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Every counter 0..count-1 exactly once, in any order */
static bool
IsCompleteSet( const GUCEF::vector< UInt32 >& counters, UInt32 count )
{
    if ( counters.size() != count )
        return false;
    GUCEF::vector< UInt8 > seen( count, 0 );
    for ( UInt32 i=0; i<counters.size(); ++i )
    {
        if ( counters[ i ] >= count || 0 != seen[ counters[ i ] ] )
            return false;
        seen[ counters[ i ] ] = 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Answers every message of a link at once and flushes each answer on its own, as an RPC server answers requests while
 *  it receives them; closes the link right after the answer to the last one
 */
class CEchoAtOnce : public CORE::CObserver
{
    public:

    DRN::CDRNPeerLinkPtr link;
    UInt32 closeAfter;      /**< closes the link once it answered this many, 0 for never */
    UInt32 answered;

    CEchoAtOnce( void ) : CORE::CObserver(), link(), closeAfter( 0 ), answered( 0 ) {}
    virtual ~CEchoAtOnce() { UnsubscribeAllFromObserver(); }

    void OnMessage( CORE::CNotifier* /* notifier */, const CORE::CEvent& /* eventId */, CORE::CICloneable* eventData )
    {
        if ( link.IsNULL() || GUCEF_NULL == eventData )
            return;
        const DRN::CDRNLinkMessage& message = static_cast< DRN::CDRNLinkMessageEventData* >( eventData )->GetData();
        link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, message.m_payload );
        link->Flush();
        ++answered;
        if ( answered == closeAfter )
            link->Close();
    }
};

typedef CORE::CTEventHandlerFunctor< CEchoAtOnce > TEchoAtOnceCallback;

/*-------------------------------------------------------------------------*/

/** The counters of the messages a CLinkHalves hands over, per reliable lane, in delivery order */
class CReliabilitySink : public DRN::CIDRNLinkMessageSink
{
    public:

    GUCEF::vector< UInt32 > lane0;
    GUCEF::vector< UInt32 > lane1;

    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( message.payloadSize < 4 )
            return true;
        UInt32 counter = ( (UInt32) message.payload[ 0 ] << 24 ) | ( (UInt32) message.payload[ 1 ] << 16 ) | ( (UInt32) message.payload[ 2 ] << 8 ) | message.payload[ 3 ];
        if ( DRN::DRN_LANE_RELIABLE_ORDERED == message.lane )
            lane0.push_back( counter );
        else
        if ( DRN::DRN_LANE_RELIABLE_UNORDERED == message.lane )
            lane1.push_back( counter );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** The messages of a lane in a packet built by a CDRNLinkReliability, with the highest lane sequence among them */
static UInt32
CountLaneMessages( const UInt8* packet, UInt32 size, UInt8 lane, UInt32& highestLaneSequence )
{
    DRN::CDRNWireReader reader( packet, size );
    DRN::CDRNPacketHeader header;
    if ( !DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
        return 0;
    UInt32 count = 0;
    while ( reader.GetRemaining() > 0 )
    {
        DRN::CDRNMessageView message;
        if ( !DRN::CDRNPacketCodec::ReadMessage( reader, message ) )
            break;
        if ( message.lane != lane )
            continue;
        ++count;
        if ( message.laneSequence > highestLaneSequence )
            highestLaneSequence = message.laneSequence;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** The ack fields of the next packet a CLinkHalves builds, a header only one if it has nothing to send */
static bool
GetNextAck( DRNTEST::CLinkHalves& reliability, UInt64 now, UInt32& ackSequence, UInt32& ackBits )
{
    const UInt8* packet = GUCEF_NULL;
    UInt32 packetSize = 0;
    if ( !reliability.BuildPacket( now, true, packet, packetSize ) )
        return false;
    DRN::CDRNWireReader reader( packet, packetSize );
    DRN::CDRNPacketHeader header;
    if ( !DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
        return false;
    ackSequence = header.ackSequence;
    ackBits = header.ackBits;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A packet of one reliable message with the given lane sequence and a counted payload, as a peer's link would send it */
static void
MakeReliablePacket( CORE::CDynamicBuffer& packet, UInt32 sequence, UInt8 lane, UInt32 laneSequence, UInt32 counter )
{
    CORE::CDynamicBuffer payload;
    MakeCountedPayload( payload, counter, 8 );
    packet.SetDataSize( 0 );
    DRN::CDRNWireWriter writer( packet );
    DRN::CDRNPacketHeader header;
    header.sequence = sequence;
    header.sendTime = 1000 * sequence;
    DRN::CDRNPacketCodec::WriteHeader( writer, header );
    DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, TestOpcode, lane, laneSequence, payload.GetConstBufferPtr(), payload.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** What a CSimulatedPath did */
class CSimulatedResult
{
    public:
    UInt32 delivered;
    bool inOrder;
    UInt64 messagesResent;
    UInt32 messagesLost;        /**< in the packets of the sender the path dropped */
    UInt32 ackPackets;
    UInt32 durationMs;          /**< until everything was acknowledged */
    CSimulatedResult( void ) : delivered( 0 ), inOrder( false ), messagesResent( 0 ), messagesLost( 0 ), ackPackets( 0 ), durationMs( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/** The pseudo random numbers of a simulated path, the same ones every run */
class CSimulatedChance
{
    public:
    explicit CSimulatedChance( UInt32 seed ) : m_state( seed ) {}
    bool Happens( UInt32 perThousand )
    {
        m_state = m_state * 1664525u + 1013904223u;
        return ( m_state >> 8 ) % 1000 < perThousand;
    }
    private:
    UInt32 m_state;
};

/*-------------------------------------------------------------------------*/

/** A packet on a simulated path */
class CSimulatedPacket
{
    public:
    UInt64 arrival;
    CORE::CDynamicBuffer data;
    CSimulatedPacket( void ) : arrival( 0 ), data() {}
};

/*-------------------------------------------------------------------------*/

/**
 *  Two CLinkHalves at the ends of a path in simulated time, with the rules of CDRNPeerLink and a tick of 5 ms: a
 *  burst of reliable messages of 1000 bytes goes one way, a share of the packets of both ways is lost
 */
static CSimulatedResult
RunSimulatedBurst( UInt32 messageCount, UInt32 roundTripMs, UInt32 lossPerThousand, UInt32 ackEveryPackets )
{
    const UInt64 lossDelay = (UInt64) roundTripMs * 1000 + 2000;
    const UInt64 rto = 2 * roundTripMs < 50 ? 50000 : (UInt64) roundTripMs * 2000;
    const UInt64 ackDelay = 5000;
    DRNTEST::CLinkHalves sender;
    DRNTEST::CLinkHalves receiver;
    sender.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
    receiver.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
    CSimulatedResult result;
    CSimulatedChance chance( 4711 );
    CReliabilitySink delivered;
    CReliabilitySink none;
    CORE::CDynamicBuffer payload;
    for ( UInt32 i=0; i<messageCount; ++i )
    {
        MakeCountedPayload( payload, i, 1000 );
        sender.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 );
    }

    GUCEF::vector< CSimulatedPacket > toReceiver;
    GUCEF::vector< CSimulatedPacket > toSender;
    UInt32 receiverNext = 0;
    UInt32 senderNext = 0;
    const UInt8* packet = GUCEF_NULL;
    UInt32 packetSize = 0;
    DRN::CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    const UInt64 start = 1000000;
    UInt64 now = start;
    for ( ; now<start+60000000; now+=5000 )
    {
        for ( ; receiverNext<toReceiver.size() && toReceiver[ receiverNext ].arrival<=now; ++receiverNext )
        {
            const CORE::CDynamicBuffer& data = toReceiver[ receiverNext ].data;
            receiver.ProcessPacket( static_cast< const UInt8* >( data.GetConstBufferPtr() ), data.GetDataSize(), now, lossDelay, delivered, header, lostBefore );
            if ( receiver.IsAckDue( now, ackDelay, ackEveryPackets ) && receiver.BuildPacket( now, true, packet, packetSize ) )
            {
                ++result.ackPackets;
                if ( !chance.Happens( lossPerThousand ) )
                {
                    toSender.push_back( CSimulatedPacket() );
                    toSender.back().arrival = now + roundTripMs * 500;
                    toSender.back().data.CopyFrom( packetSize, packet );
                }
            }
        }
        for ( ; senderNext<toSender.size() && toSender[ senderNext ].arrival<=now; ++senderNext )
        {
            const CORE::CDynamicBuffer& data = toSender[ senderNext ].data;
            sender.ProcessPacket( static_cast< const UInt8* >( data.GetConstBufferPtr() ), data.GetDataSize(), now, lossDelay, none, header, lostBefore );
        }
        if ( 0 == sender.GetUnackedCount() )
            break;

        sender.CheckRetransmits( now, rto, 2000000 );
        while ( sender.BuildPacket( now, false, packet, packetSize ) )
        {
            if ( chance.Happens( lossPerThousand ) )
            {
                UInt32 highest = 0;
                result.messagesLost += CountLaneMessages( packet, packetSize, DRN::DRN_LANE_RELIABLE_ORDERED, highest );
                continue;
            }
            toReceiver.push_back( CSimulatedPacket() );
            toReceiver.back().arrival = now + roundTripMs * 500;
            toReceiver.back().data.CopyFrom( packetSize, packet );
        }
        if ( receiver.BuildPacket( now, receiver.IsAckDue( now, ackDelay, ackEveryPackets ), packet, packetSize ) )
        {
            ++result.ackPackets;
            if ( !chance.Happens( lossPerThousand ) )
            {
                toSender.push_back( CSimulatedPacket() );
                toSender.back().arrival = now + roundTripMs * 500;
                toSender.back().data.CopyFrom( packetSize, packet );
            }
        }
    }
    result.delivered = (UInt32) delivered.lane0.size();
    result.inOrder = IsSequence( delivered.lane0, messageCount );
    result.messagesResent = sender.GetStats().m_messagesResent;
    result.durationMs = (UInt32) ( ( now - start ) / 1000 );
    return result;
}

/*-------------------------------------------------------------------------*/

static bool
SetupPair( CLinkedPair& pair, const CORE::CString& channelType, const CORE::CString& params, const DRN::CDRNNodeSettings& settings )
{
    UInt16 port = NextTestPort();
    DRN::CDRNEndpoint listen = LoopbackEndpoint( channelType, port, params );
    DRN::CDRNEndpoint connect = LoopbackEndpoint( channelType, port, params );
    return pair.Setup( settings, settings, listen, connect );
}

/*-------------------------------------------------------------------------*/

/** Counts the pulses of a pulse generator, on whichever thread pulses it */
class CPulseCounter : public CORE::CObserver
{
    public:

    MT::CTAtomic< UInt32 > pulses;

    CPulseCounter( void ) : CORE::CObserver(), pulses( 0 ) {}
    virtual ~CPulseCounter() { UnsubscribeAllFromObserver(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CORE::CPulseGenerator::PulseEvent == eventid )
            ++pulses;
    }
};

/*-------------------------------------------------------------------------*/

/** The pulses of a node's own pulse generator over the given time, while the test thread only waits */
static UInt32
CountNodePulses( DRN::CDRNNode& node, UInt32 durationInMs )
{
    CPulseCounter counter;
    counter.SubscribeTo( node.GetWorkPulseGenerator().GetPointerAlways(), CORE::CPulseGenerator::PulseEvent );
    MT::PrecisionDelay( 200 );
    counter.pulses.Store( 0 );
    MT::PrecisionDelay( durationInMs );
    UInt32 pulses = counter.pulses.Load();
    counter.UnsubscribeAllFromObserver();
    return pulses;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLinkTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Links" );

    bool webSocketAvailable = EnsureHashCodecPluginLoaded();

    GUCEF_TESTFW_TESTCASE( "Links: The web socket channel is available (sha1 codec loaded)" )
    try
    {
        ASSERT_TRUE( webSocketAvailable );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    for ( UInt32 t=0; t<ChannelTypeCount; ++t )
    {
        CORE::CString channelType = ChannelTypes[ t ];
        if ( channelType == "websocket" && !webSocketAvailable )
            continue;

        const CORE::CString caseName1 = "Links: Messages on every lane over " + channelType;
        GUCEF_TESTFW_TESTCASE( caseName1.C_String() )
        try
        {
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, channelType, CORE::CString::Empty, TestNodeSettings() ) );
            ASSERT_TRUE( pair.linkA->IsOperational() && pair.linkB->IsOperational() );
            ASSERT_TRUE( pair.linkA->IsInitiator() && !pair.linkB->IsInitiator() );
            ASSERT_TRUE( pair.linkA->GetRemoteNodeId() == pair.nodeB.GetSettings().m_nodeId );
            ASSERT_TRUE( pair.linkB->GetRemoteNodeId() == pair.nodeA.GetSettings().m_nodeId );

            const UInt32 count = 100;
            CORE::CDynamicBuffer payload;
            for ( UInt32 i=0; i<count; ++i )
            {
                MakeCountedPayload( payload, i, 4 + ( i * 13 ) % 200 );
                for ( UInt8 lane=0; lane<DRN::DRN_LANE_COUNT; ++lane )
                    ASSERT_TRUE( pair.linkA->Send( lane, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                if ( 0 == i % 10 )
                    pair.linkA->Flush();
            }
            CLaneCountCondition lane0( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, count );
            CLaneCountCondition lane1( pair.recorderB, DRN::DRN_LANE_RELIABLE_UNORDERED, count );
            ASSERT_TRUE( PumpUntil( lane0 ) && PumpUntil( lane1 ) );
            PumpFor( 50 );

            GUCEF::vector< UInt32 > counters;
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
            ASSERT_TRUE( IsSequence( counters, count ) );
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_UNORDERED, counters );
            ASSERT_TRUE( IsCompleteSet( counters, count ) );
            // loopback without a lossy channel: nothing is lost on the other lanes either
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_UNRELIABLE, counters );
            ASSERT_TRUE( IsCompleteSet( counters, count ) );
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, counters );
            ASSERT_TRUE( count == counters.size() );

            // the link's own messages are not for the application
            ASSERT_FALSE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, GUCEF_NULL, 0 ) );
            if ( channelType == "udp" )
            {
                // an unreliable message larger than a datagram is refused, a reliable one is fragmented
                CORE::CDynamicBuffer big;
                MakeCountedPayload( big, 7, 5000 );
                ASSERT_FALSE( pair.linkA->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, TestOpcode, big ) );
            }

            // closing: both ends learn about it
            pair.linkA->Close();
            ASSERT_TRUE( PumpUntil( pair.recorderA.closedCount, 1 ) );
            ASSERT_TRUE( PumpUntil( pair.recorderB.closedCount, 1, 12000 ) );
            ASSERT_TRUE( DRN::DRN_LINKREASON_CLOSED_BY_APP == pair.recorderA.lastClosedReason );
            ASSERT_TRUE( DRN::DRN_LINKREASON_REMOTE_CLOSED == pair.recorderB.lastClosedReason || DRN::DRN_LINKREASON_CHANNEL_LOST == pair.recorderB.lastClosedReason );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    for ( UInt32 t=0; t<ChannelTypeCount; ++t )
    {
        CORE::CString channelType = ChannelTypes[ t ];
        if ( channelType == "websocket" && !webSocketAvailable )
            continue;

        // a burst of packets arrives in few reads: the answers each flushed on their own while a read is delivered
        // leave complete and in order, and the close that follows the last answer comes after it
        const CORE::CString caseNameBurst = "Links: Answers flushed one by one while a burst is received arrive complete and in order, before the close, over " + channelType;
        GUCEF_TESTFW_TESTCASE( caseNameBurst.C_String() )
        try
        {
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, channelType, CORE::CString::Empty, TestNodeSettings() ) );

            const UInt32 count = 400;
            CEchoAtOnce echo;
            echo.link = pair.linkB;
            echo.closeAfter = count;
            TEchoAtOnceCallback onMessage( &echo, &CEchoAtOnce::OnMessage );
            echo.SubscribeTo( pair.linkB.GetPointerAlways(), DRN::CDRNPeerLink::MessageReceivedEvent, onMessage );

            CORE::CDynamicBuffer payload;
            for ( UInt32 i=0; i<count; ++i )
            {
                MakeCountedPayload( payload, i, 16 + ( i * 13 ) % 64 );
                ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                pair.linkA->Flush();
            }
            CLaneCountCondition answers( pair.recorderA, DRN::DRN_LANE_RELIABLE_ORDERED, count );
            ASSERT_TRUE( PumpUntil( answers, 30000 ) );
            ASSERT_TRUE( count == echo.answered );
            GUCEF::vector< UInt32 > counters;
            GetLaneCounters( pair.recorderA, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
            ASSERT_TRUE( IsSequence( counters, count ) );

            ASSERT_TRUE( PumpUntil( pair.recorderA.closedCount, 1, 12000 ) );
            ASSERT_TRUE( DRN::DRN_LINKREASON_REMOTE_CLOSED == pair.recorderA.lastClosedReason || DRN::DRN_LINKREASON_CHANNEL_LOST == pair.recorderA.lastClosedReason );
            echo.link.Unlink();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    for ( UInt32 t=0; t<ChannelTypeCount; ++t )
    {
        CORE::CString channelType = ChannelTypes[ t ];
        if ( channelType == "websocket" && !webSocketAvailable )
            continue;

        const CORE::CString caseName2 = "Links: Large messages over " + channelType;
        GUCEF_TESTFW_TESTCASE( caseName2.C_String() )
        try
        {
            // both nodes run on this thread: while one seals and frames 10 MB the other hears nothing. Under a sanitizer
            // that takes longer than the link timeout of the test settings (10 s), and the links time out before the
            // message is through; they get the time it takes
            DRN::CDRNNodeSettings settings = TestNodeSettings();
            if ( IsSanitizerBuild() )
                settings.m_linkTimeoutMs = 120000;
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, channelType, CORE::CString::Empty, settings ) );

            // 10 MB on the stream channels, the datagram channel fragments a smaller one
            UInt32 size = channelType == "udp" ? 300 * 1024 : 10 * 1024 * 1024;
            CORE::CDynamicBuffer payload;
            MakeCountedPayload( payload, 4242, size );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
            CORE::CDynamicBuffer small;
            MakeCountedPayload( small, 1, 10 );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, small ) );
            pair.linkA->Flush();

            // the whole size in every build: what is tested is a message that large; a sanitizer slows the sealing and
            // the framing of it down many times
            UInt64 startUs = DRN::CDRNClock::NowInMicroseconds();
            ASSERT_TRUE( PumpUntil( pair.recorderB.messageCount, 2, IsSanitizerBuild() ? 300000 : 60000 ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Large message of " << size << " bytes over " << channelType << ": " << ( DRN::CDRNClock::NowInMicroseconds() - startUs ) / 1000 << " ms" );
            ASSERT_TRUE( 2 == pair.recorderB.messages.size() );
            if ( 2 == pair.recorderB.messages.size() )
            {
                ASSERT_TRUE( size == pair.recorderB.messages[ 0 ].payload.GetDataSize() );
                ASSERT_TRUE( 4242 == ReadCountedPayload( pair.recorderB.messages[ 0 ].payload ) );
                ASSERT_TRUE( 1 == ReadCountedPayload( pair.recorderB.messages[ 1 ].payload ) );
            }
            if ( channelType == "udp" )
                ASSERT_TRUE( pair.linkA->GetStats().m_fragmentedMessages > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    for ( UInt32 t=0; t<ChannelTypeCount; ++t )
    {
        CORE::CString channelType = ChannelTypes[ t ];
        if ( channelType == "websocket" && !webSocketAvailable )
            continue;

        for ( UInt32 lossy=0; lossy<2; ++lossy )
        {
            CORE::CString type = lossy > 0 ? "lossy-" + channelType : channelType;
            CORE::CString params = lossy > 0 ? CORE::CString( "?loss=0.1&reorder=0.1" ) : CORE::CString::Empty;

            const CORE::CString caseName3 = "Links: Packet sequences wrap around 2^32 without losing or reordering over " + type;
            GUCEF_TESTFW_TESTCASE( caseName3.C_String() )
            try
            {
                DRN::CDRNNodeSettings settings = TestNodeSettings();
                settings.m_firstSequence = 0xFFFFFF00;
                CLinkedPair pair;
                REQUIRE_TRUE( SetupPair( pair, type, params, settings ) );

                const UInt32 count = 600;
                CORE::CDynamicBuffer payload;
                for ( UInt32 i=0; i<count; ++i )
                {
                    MakeCountedPayload( payload, i, 16 );
                    ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                    ASSERT_TRUE( pair.linkB->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                    pair.linkA->Flush();
                    pair.linkB->Flush();
                    if ( 0 == i % 50 )
                        PumpFor( 2 );
                }
                ASSERT_TRUE( PumpUntil( pair.recorderB.messageCount, count, 30000 ) );
                ASSERT_TRUE( PumpUntil( pair.recorderA.messageCount, count, 30000 ) );
                GUCEF::vector< UInt32 > counters;
                GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
                ASSERT_TRUE( IsSequence( counters, count ) );
                GetLaneCounters( pair.recorderA, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
                ASSERT_TRUE( IsSequence( counters, count ) );

                // both directions went past 2^32
                ASSERT_TRUE( pair.linkA->GetNextSequence() < 0x80000000 );
                ASSERT_TRUE( pair.linkB->GetNextSequence() < 0x80000000 );
                ASSERT_TRUE( pair.linkA->IsOperational() && pair.linkB->IsOperational() );
                if ( lossy > 0 )
                    ASSERT_TRUE( pair.linkA->GetStats().m_messagesResent > 0 || pair.linkB->GetStats().m_messagesResent > 0 );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
            GUCEF_TESTFW_TESTCASE_END
        }
    }

    for ( UInt32 t=0; t<ChannelTypeCount; ++t )
    {
        CORE::CString channelType = ChannelTypes[ t ];
        if ( channelType == "websocket" && !webSocketAvailable )
            continue;

        const CORE::CString caseName4 = "Links: Duplicated packets are dropped over lossy-" + channelType;
        GUCEF_TESTFW_TESTCASE( caseName4.C_String() )
        try
        {
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, "lossy-" + channelType, "?dup=1.0", TestNodeSettings() ) );

            const UInt32 count = 200;
            CORE::CDynamicBuffer payload;
            for ( UInt32 i=0; i<count; ++i )
            {
                MakeCountedPayload( payload, i, 8 );
                ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                pair.linkA->Flush();
                if ( 0 == i % 10 )
                    PumpFor( 1 );
            }
            CLaneCountCondition lane0( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, count );
            ASSERT_TRUE( PumpUntil( lane0, 20000 ) );
            PumpFor( 100 );

            GUCEF::vector< UInt32 > counters;
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
            ASSERT_TRUE( IsSequence( counters, count ) );

            // every packet came twice, yet nothing is delivered twice
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_UNRELIABLE, counters );
            GUCEF::vector< UInt8 > seen( count, 0 );
            bool unique = true;
            for ( UInt32 i=0; i<counters.size(); ++i )
            {
                if ( counters[ i ] >= count || 0 != seen[ counters[ i ] ] )
                    unique = false;
                else
                    seen[ counters[ i ] ] = 1;
            }
            ASSERT_TRUE( unique );
            if ( channelType != "udp" )
                ASSERT_TRUE( count == counters.size() );    // over udp the doubled traffic may overflow the socket buffer
            ASSERT_TRUE( pair.linkB->GetStats().m_duplicatePackets >= count / 2 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END

        const CORE::CString caseName5 = "Links: Stale messages on lane 2 are dropped, the newest win, over lossy-" + channelType;
        GUCEF_TESTFW_TESTCASE( caseName5.C_String() )
        try
        {
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, "lossy-" + channelType, "?reorder=0.5", TestNodeSettings() ) );

            const UInt32 count = 300;
            CORE::CDynamicBuffer payload;
            for ( UInt32 i=0; i<count; ++i )
            {
                MakeCountedPayload( payload, i, 8 );
                ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_UNRELIABLE_SEQUENCED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
                pair.linkA->Flush();
                if ( 0 == i % 20 )
                    PumpFor( 1 );
            }
            PumpFor( 300 );

            GUCEF::vector< UInt32 > counters;
            GetLaneCounters( pair.recorderB, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, counters );
            bool increasing = !counters.empty();
            for ( UInt32 i=1; i<counters.size(); ++i )
                if ( counters[ i ] <= counters[ i-1 ] )
                    increasing = false;
            ASSERT_TRUE( increasing );
            UInt64 stale = pair.linkB->GetStats().m_staleMessages;
            ASSERT_TRUE( stale > 0 );
            ASSERT_TRUE( counters.size() + stale == count );
            ASSERT_TRUE( counters.size() > count / 4 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "Links: Reliable lanes over udp through loss, reordering, duplicates and delay" )
    try
    {
        CLinkedPair pair;
        REQUIRE_TRUE( SetupPair( pair, "lossy-udp", "?loss=0.2&dup=0.1&reorder=0.2&delay=3&jitter=4", TestNodeSettings() ) );

        const UInt32 orderedCount = 400;
        const UInt32 unorderedCount = 300;
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<orderedCount; ++i )
        {
            // every 50th message is larger than a datagram and travels in fragments
            MakeCountedPayload( payload, i, 0 == i % 50 ? 3000 + i : 8 + ( i % 300 ) );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
            if ( i < unorderedCount )
            {
                MakeCountedPayload( payload, i, 20 );
                ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
            }
            MakeCountedPayload( payload, i, 12 );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
            if ( 0 == i % 5 )
            {
                pair.linkA->Flush();
                PumpFor( 1 );
            }
        }
        MakeCountedPayload( payload, 99999, 64 * 1024 );
        ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
        pair.linkA->Flush();

        CLaneCountCondition lane0( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, orderedCount + 1 );
        CLaneCountCondition lane1( pair.recorderB, DRN::DRN_LANE_RELIABLE_UNORDERED, unorderedCount );
        ASSERT_TRUE( PumpUntil( lane0, 60000 ) );
        ASSERT_TRUE( PumpUntil( lane1, 60000 ) );
        PumpFor( 200 );

        GUCEF::vector< UInt32 > counters;
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
        ASSERT_TRUE( orderedCount + 1 == counters.size() );
        bool inOrder = orderedCount + 1 == counters.size();
        for ( UInt32 i=0; inOrder && i<orderedCount; ++i )
            inOrder = counters[ i ] == i;
        ASSERT_TRUE( inOrder );
        if ( orderedCount + 1 == counters.size() )
            ASSERT_TRUE( 99999 == counters[ orderedCount ] );
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_UNORDERED, counters );
        ASSERT_TRUE( IsCompleteSet( counters, unorderedCount ) );

        // the unreliable lane loses some, but never delivers twice or something broken
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_UNRELIABLE, counters );
        ASSERT_TRUE( counters.size() < orderedCount && counters.size() > orderedCount / 2 );
        GUCEF::vector< UInt8 > seen( orderedCount, 0 );
        bool unique = true;
        for ( UInt32 i=0; i<counters.size(); ++i )
        {
            if ( counters[ i ] >= orderedCount || 0 != seen[ counters[ i ] ] )
                unique = false;
            else
                seen[ counters[ i ] ] = 1;
        }
        ASSERT_TRUE( unique );

        const DRN::CDRNLinkStats& stats = pair.linkA->GetStats();
        ASSERT_TRUE( stats.m_messagesResent > 0 );
        ASSERT_TRUE( stats.m_fragmentedMessages > 0 );
        ASSERT_TRUE( pair.linkB->GetStats().m_packetsLost > 0 );
        ASSERT_TRUE( pair.linkB->GetStats().m_duplicatePackets > 0 );

        // everything sent reliably is acknowledged in the end
        PumpFor( 500 );
        ASSERT_TRUE( 0 == pair.linkA->GetUnackedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: A burst on the reliable lanes three times the receive window, its first packet lost, arrives complete; the sender keeps no more than the window in flight per lane" )
    try
    {
        DRNTEST::CLinkHalves sender;
        DRNTEST::CLinkHalves receiver;
        DRN::CDRNLinkReliability::TPacketResult result = DRN::CDRNLinkReliability::PACKET_ACCEPTED;
        sender.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
        receiver.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );

        const UInt32 count = 3 * DRN::DRN_RECEIVE_WINDOW_SIZE;
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<count; ++i )
        {
            MakeCountedPayload( payload, i, 16 );
            REQUIRE_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 ) );
            REQUIRE_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 ) );
        }

        // the rounds of a link: what the sender sends goes to the receiver (round 0 loses its first packet), every
        // packet the receiver takes is acknowledged at once, and what is not acknowledged within the RTO goes again
        CReliabilitySink delivered;
        CReliabilitySink none;
        UInt64 now = 1000000;
        const UInt64 rto = 50000;
        UInt32 firstRoundLane0 = 0, firstRoundLane1 = 0, highestLane0 = 0, highestLane1 = 0;
        UInt32 refusedPackets = 0;
        GUCEF::vector< CORE::CDynamicBuffer > packets;
        UInt32 round = 0;
        for ( ; round<200; ++round )
        {
            packets.clear();
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            while ( sender.BuildPacket( now, false, packet, packetSize ) )
            {
                packets.push_back( CORE::CDynamicBuffer() );
                packets.back().CopyFrom( packetSize, packet );
                if ( 0 == round )
                {
                    firstRoundLane0 += CountLaneMessages( packet, packetSize, DRN::DRN_LANE_RELIABLE_ORDERED, highestLane0 );
                    firstRoundLane1 += CountLaneMessages( packet, packetSize, DRN::DRN_LANE_RELIABLE_UNORDERED, highestLane1 );
                }
            }
            for ( UInt32 p=0; p<packets.size(); ++p )
            {
                if ( 0 == round && 0 == p )
                    continue;
                DRN::CDRNPacketHeader header;
                UInt32 lostBefore = 0;
                result = receiver.ProcessPacket( static_cast< const UInt8* >( packets[ p ].GetConstBufferPtr() ), packets[ p ].GetDataSize(), now, rto, delivered, header, lostBefore );
                if ( DRN::CDRNLinkReliability::PACKET_ACCEPTED != result && DRN::CDRNLinkReliability::PACKET_DUPLICATE != result )
                    ++refusedPackets;
                if ( receiver.BuildPacket( now, true, packet, packetSize ) )
                    sender.ProcessPacket( packet, packetSize, now, rto, none, header, lostBefore );
            }
            if ( delivered.lane0.size() >= count && delivered.lane1.size() >= count && 0 == sender.GetUnackedCount() )
                break;
            now += 2 * rto;
            sender.CheckRetransmits( now, rto );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Reliable burst of " << count << " per lane: " << round << " rounds, first round lane 0 " << firstRoundLane0 <<
                   " (up to lane sequence " << highestLane0 << "), lane 1 " << firstRoundLane1 << " (up to " << highestLane1 << "), delivered " <<
                   delivered.lane0.size() << " / " << delivered.lane1.size() << ", unacked " << sender.GetUnackedCount() << ", refused packets " << refusedPackets );

        ASSERT_TRUE( IsSequence( delivered.lane0, count ) );
        ASSERT_TRUE( IsCompleteSet( delivered.lane1, count ) );
        ASSERT_TRUE( 0 == sender.GetUnackedCount() );

        // a conforming receiver never has to refuse a packet of a conforming sender: the sender kept within the window
        ASSERT_TRUE( 0 == refusedPackets );
        ASSERT_TRUE( firstRoundLane0 <= DRN::DRN_RECEIVE_WINDOW_SIZE && highestLane0 < DRN::DRN_RECEIVE_WINDOW_SIZE );
        ASSERT_TRUE( firstRoundLane1 <= DRN::DRN_RECEIVE_WINDOW_SIZE && highestLane1 < DRN::DRN_RECEIVE_WINDOW_SIZE );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: A packet with a reliable message beyond what the receiving lane holds is not taken and not acknowledged" )
    try
    {
        for ( UInt8 lane=DRN::DRN_LANE_RELIABLE_ORDERED; lane<=DRN::DRN_LANE_RELIABLE_UNORDERED; ++lane )
        {
            DRNTEST::CLinkHalves receiver;
            receiver.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
            CReliabilitySink delivered;
            CORE::CDynamicBuffer packet;
            DRN::CDRNPacketHeader header;
            UInt32 lostBefore = 0;

            // lane sequence 0 is the next one the lane expects: the window holds 0 to DRN_RECEIVE_WINDOW_SIZE - 1
            MakeReliablePacket( packet, 1, lane, DRN::DRN_RECEIVE_WINDOW_SIZE + 5, 1 );
            DRN::CDRNLinkReliability::TPacketResult result = receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 1000, 50000, delivered, header, lostBefore );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_WINDOW_FULL == result );
            ASSERT_TRUE( 1 == receiver.GetStats().m_windowRefusedPackets );
            UInt32 ackSequence = 0, ackBits = 0;
            ASSERT_TRUE( GetNextAck( receiver, 2000, ackSequence, ackBits ) );
            ASSERT_TRUE( 0 == ackSequence && 0 == ackBits );

            // the last lane sequence of the window is taken (held back on lane 0), and so is its packet
            MakeReliablePacket( packet, 2, lane, DRN::DRN_RECEIVE_WINDOW_SIZE - 1, 2 );
            result = receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 3000, 50000, delivered, header, lostBefore );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == result );
            MakeReliablePacket( packet, 3, lane, 0, 3 );
            result = receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 4000, 50000, delivered, header, lostBefore );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == result );
            ASSERT_TRUE( GetNextAck( receiver, 5000, ackSequence, ackBits ) );
            ASSERT_TRUE( 3 == ackSequence );
            ASSERT_TRUE( 0x1 == ( ackBits & 0x3 ) );    // 2 taken, 1 not

            // the packet that was refused comes again once the window moved on: now it is taken
            MakeReliablePacket( packet, 1, lane, DRN::DRN_RECEIVE_WINDOW_SIZE + 5, 1 );
            result = receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 6000, 50000, delivered, header, lostBefore );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_WINDOW_FULL == result );
            for ( UInt32 s=1; s<=6; ++s )
            {
                MakeReliablePacket( packet, 3 + s, lane, s, 100 + s );
                ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 7000, 50000, delivered, header, lostBefore ) );
            }
            MakeReliablePacket( packet, 1, lane, DRN::DRN_RECEIVE_WINDOW_SIZE + 5, 1 );
            result = receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 8000, 50000, delivered, header, lostBefore );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == result );
            if ( DRN::DRN_LANE_RELIABLE_ORDERED == lane )
                ASSERT_TRUE( 7 == delivered.lane0.size() );     // 0 to 6, the rest is held back in order
            else
                ASSERT_TRUE( 9 == delivered.lane1.size() );     // every one, as it came
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: A burst is acknowledged while it arrives: nothing is sent again without loss, with loss little more than what was lost" )
    try
    {
        const UInt32 counts[] = { 20, 100, 1000, 5000 };
        for ( UInt32 i=0; i<4; ++i )
        {
            CSimulatedResult result = RunSimulatedBurst( counts[ i ], 60, 0, 16 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simulated burst of " << counts[ i ] << " messages, no loss: " << result.messagesResent << " sent again, " <<
                       result.ackPackets << " acks, " << result.durationMs << " ms" );
            ASSERT_TRUE( result.inOrder );
            ASSERT_TRUE( 0 == result.messagesResent );
            ASSERT_TRUE( result.ackPackets <= counts[ i ] / 16 + 10 );
        }

        for ( UInt32 loss=20; loss<=50; loss+=30 )
        {
            CSimulatedResult result = RunSimulatedBurst( 5000, 60, loss, 16 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simulated burst of 5000 messages, " << loss << " of 1000 packets lost: " << result.messagesLost << " messages lost, " <<
                       result.messagesResent << " sent again, " << result.ackPackets << " acks, " << result.durationMs << " ms" );
            ASSERT_TRUE( result.inOrder );
            ASSERT_TRUE( result.messagesLost > 0 && result.messagesResent >= result.messagesLost );
            ASSERT_TRUE( result.messagesResent * 2 <= result.messagesLost * 3 );
        }

        // without the setting one goes for every 32 packets: a header tells of 33
        CSimulatedResult without = RunSimulatedBurst( 1000, 60, 0, 0 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Simulated burst of 1000 messages, no loss, acknowledged as seldom as the header allows: " << without.messagesResent << " sent again" );
        ASSERT_TRUE( without.inOrder && 0 == without.messagesResent && without.ackPackets <= 1000 / 32 + 10 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: The full windows of both reliable lanes in flight, with other packets after them, are known when their acknowledgements come" )
    try
    {
        DRNTEST::CLinkHalves sender;
        DRNTEST::CLinkHalves receiver;
        sender.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
        receiver.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
        CReliabilitySink delivered;
        CReliabilitySink none;
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<DRN::DRN_RELIABLE_LANE_WINDOW; ++i )
        {
            MakeCountedPayload( payload, i, 1000 );
            REQUIRE_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 ) );
            REQUIRE_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 ) );
        }
        const UInt64 now = 1000000;
        GUCEF::vector< CORE::CDynamicBuffer > packets;
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        while ( sender.BuildPacket( now, false, packet, packetSize ) )
        {
            packets.push_back( CORE::CDynamicBuffer() );
            packets.back().CopyFrom( packetSize, packet );
        }
        ASSERT_TRUE( 2 * DRN::DRN_RELIABLE_LANE_WINDOW == packets.size() );

        // packets that carry nothing reliable, more than any ring holds
        for ( UInt32 i=0; i<10000; ++i )
            ASSERT_TRUE( sender.BuildPacket( now + 1, true, packet, packetSize ) );

        DRN::CDRNPacketHeader header;
        UInt32 lostBefore = 0;
        for ( UInt32 p=0; p<packets.size(); ++p )
        {
            receiver.ProcessPacket( static_cast< const UInt8* >( packets[ p ].GetConstBufferPtr() ), packets[ p ].GetDataSize(), now + 30000, 62000, delivered, header, lostBefore );
            if ( receiver.IsAckDue( now + 30000, 5000, 16 ) && receiver.BuildPacket( now + 30000, true, packet, packetSize ) )
                sender.ProcessPacket( packet, packetSize, now + 60000, 62000, none, header, lostBefore );
        }
        ASSERT_TRUE( IsSequence( delivered.lane0, DRN::DRN_RELIABLE_LANE_WINDOW ) );
        ASSERT_TRUE( 0 == sender.GetUnackedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: An acknowledgement goes out at once when packets are missing, but not more often than every 2 ms" )
    try
    {
        DRNTEST::CLinkHalves receiver;
        receiver.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
        CReliabilitySink delivered;
        CORE::CDynamicBuffer packet;
        DRN::CDRNPacketHeader header;
        UInt32 lostBefore = 0;
        const UInt8* ack = GUCEF_NULL;
        UInt32 ackSize = 0;
        const UInt64 ackDelay = 5000;

        MakeReliablePacket( packet, 1, DRN::DRN_LANE_RELIABLE_UNORDERED, 0, 0 );
        receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 100000, 50000, delivered, header, lostBefore );
        ASSERT_TRUE( receiver.IsAckOwed() && !receiver.IsAckDue( 100000, ackDelay, 16 ) && !receiver.IsAckDue( 104999, ackDelay, 16 ) );
        ASSERT_TRUE( receiver.IsAckDue( 105000, ackDelay, 16 ) );

        // 2 is missing
        MakeReliablePacket( packet, 3, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 2 );
        receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 101000, 50000, delivered, header, lostBefore );
        ASSERT_TRUE( 1 == lostBefore && receiver.IsAckDue( 101000, ackDelay, 16 ) );
        ASSERT_TRUE( receiver.BuildPacket( 101000, true, ack, ackSize ) );
        ASSERT_FALSE( receiver.IsAckOwed() || receiver.IsAckDue( 110000, ackDelay, 16 ) );

        // 4 is missing right after: 2 ms later
        MakeReliablePacket( packet, 5, DRN::DRN_LANE_RELIABLE_UNORDERED, 4, 4 );
        receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 102000, 50000, delivered, header, lostBefore );
        ASSERT_TRUE( 1 == lostBefore && !receiver.IsAckDue( 102000, ackDelay, 16 ) && receiver.IsAckDue( 103000, ackDelay, 16 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: The time before a message is sent again doubles while nothing is acknowledged and is short again after that" )
    try
    {
        DRNTEST::CLinkHalves sender;
        DRNTEST::CLinkHalves receiver;
        sender.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
        receiver.Reset( false, DRN::DRN_DEFAULT_DATAGRAM_SIZE, 1 );
        CReliabilitySink delivered;
        CORE::CDynamicBuffer payload;
        CORE::CDynamicBuffer lastPacket;
        MakeCountedPayload( payload, 0, 16 );
        ASSERT_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 ) );

        const UInt32 expected[] = { 50, 100, 200, 400, 800, 1600, 2000, 2000 };
        GUCEF::vector< UInt32 > intervals;
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        UInt64 now = 1000000;
        UInt64 lastSend = 0;
        for ( ; intervals.size()<8 && now<20000000; now+=1000 )
        {
            sender.CheckRetransmits( now, 50000, 2000000 );
            if ( !sender.BuildPacket( now, false, packet, packetSize ) )
                continue;
            if ( 0 != lastSend )
                intervals.push_back( (UInt32) ( ( now - lastSend ) / 1000 ) );
            lastSend = now;
            lastPacket.CopyFrom( packetSize, packet );
        }
        bool asExpected = 8 == intervals.size();
        for ( UInt32 i=0; asExpected && i<8; ++i )
            asExpected = expected[ i ] == intervals[ i ];
        ASSERT_TRUE( asExpected );

        // the path is back: an acknowledgement, and the next message waits the short time again
        DRN::CDRNPacketHeader header;
        UInt32 lostBefore = 0;
        receiver.ProcessPacket( static_cast< const UInt8* >( lastPacket.GetConstBufferPtr() ), lastPacket.GetDataSize(), now, 50000, delivered, header, lostBefore );
        REQUIRE_TRUE( receiver.BuildPacket( now, true, packet, packetSize ) );
        sender.ProcessPacket( packet, packetSize, now, 50000, delivered, header, lostBefore );
        ASSERT_TRUE( 0 == sender.GetUnackedCount() );
        ASSERT_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload.GetConstBufferPtr(), payload.GetDataSize(), GUCEF_NULL, 0 ) );
        ASSERT_TRUE( sender.BuildPacket( now, false, packet, packetSize ) );
        sender.CheckRetransmits( now + 49000, 50000, 2000000 );
        ASSERT_FALSE( sender.BuildPacket( now + 49000, false, packet, packetSize ) );
        sender.CheckRetransmits( now + 50000, 50000, 2000000 );
        ASSERT_TRUE( sender.BuildPacket( now + 50000, false, packet, packetSize ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: A burst of a megabyte over a path that loses nothing is sent once" )
    try
    {
        // the channel is a stream underneath, so nothing is lost; with reorder set the link does its own reliability
        CLinkedPair pair;
        REQUIRE_TRUE( SetupPair( pair, "lossy-tcp", "?reorder=0.000000001&delay=30", TestNodeSettings() ) );
        PumpFor( 200 );
        REQUIRE_TRUE( !pair.linkA->GetChannel()->GetCapabilities().m_isReliable );
        UInt64 resentBefore = pair.linkA->GetStats().m_messagesResent;
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<1000; ++i )
        {
            MakeCountedPayload( payload, i, 1000 );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
        }
        pair.linkA->Flush();
        CLaneCountCondition lane0( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, 1000 );
        ASSERT_TRUE( PumpUntil( lane0, 20000 ) );
        PumpFor( 300 );
        GUCEF::vector< UInt32 > counters;
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
        ASSERT_TRUE( IsSequence( counters, 1000 ) );
        UInt64 resent = pair.linkA->GetStats().m_messagesResent - resentBefore;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Burst of 1000 messages over a path without loss: " << resent << " sent again, " << pair.linkB->GetStats().m_packetsSent << " packets of the receiver, " << pair.linkB->GetStats().m_duplicateMessages << " messages received twice" );
        ASSERT_TRUE( 0 == resent );
        ASSERT_TRUE( 0 == pair.linkA->GetUnackedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: Reliable messages arrive complete over a path of limited capacity with a short queue" )
    try
    {
        // 250 KB per second with room for 20 KB: a burst of 200 KB is more than the queue holds, so it has to leave at the pace of the path
        CLinkedPair pair;
        REQUIRE_TRUE( SetupPair( pair, "lossy-tcp", "?rate=250000&queue=20000&delay=5", TestNodeSettings() ) );
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<200; ++i )
        {
            MakeCountedPayload( payload, i, 1000 );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
        }
        UInt64 start = DRN::CDRNClock::NowInMicroseconds();
        pair.linkA->Flush();
        CLaneCountCondition lane0( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, 200 );
        ASSERT_TRUE( PumpUntil( lane0, 30000 ) );
        UInt64 elapsedMs = ( DRN::CDRNClock::NowInMicroseconds() - start ) / 1000;
        GUCEF::vector< UInt32 > counters;
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
        ASSERT_TRUE( IsSequence( counters, 200 ) );
        CDRNLossyChannel* channel = static_cast< CDRNLossyChannel* >( pair.linkA->GetChannel().GetPointerAlways() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "200 KB over 250 KB/s with a queue of 20 KB: " << elapsedMs << " ms, " << channel->GetQueueDroppedCount() << " packets found the queue full, " <<
                   pair.linkA->GetStats().m_messagesResent << " messages sent again" );
        ASSERT_TRUE( channel->GetQueueDroppedCount() <= 20 );
        ASSERT_TRUE( elapsedMs >= 700 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: A burst of reliable messages far beyond the receive window arrives complete over lossy-udp, in order on lane 0" )
    try
    {
        CLinkedPair pair;
        REQUIRE_TRUE( SetupPair( pair, "lossy-udp", "?loss=0.05&reorder=0.05", TestNodeSettings() ) );

        const UInt32 orderedCount = 6000;
        const UInt32 unorderedCount = 3000;
        CORE::CDynamicBuffer payload;
        for ( UInt32 i=0; i<orderedCount; ++i )
        {
            MakeCountedPayload( payload, i, 16 + ( i % 40 ) );
            ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
            if ( i < unorderedCount )
                ASSERT_TRUE( pair.linkA->Send( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, TestOpcode, payload ) );
        }
        pair.linkA->Flush();

        CLaneCountCondition lane0( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, orderedCount );
        CLaneCountCondition lane1( pair.recorderB, DRN::DRN_LANE_RELIABLE_UNORDERED, unorderedCount );
        ASSERT_TRUE( PumpUntil( lane0, 120000 ) );
        ASSERT_TRUE( PumpUntil( lane1, 120000 ) );
        PumpFor( 200 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Reliable burst over lossy-udp: delivered " << lane0.Count() << " / " << lane1.Count() << ", resent " <<
                   pair.linkA->GetStats().m_messagesResent << ", unacked " << pair.linkA->GetUnackedCount() << ", refused for the window " <<
                   pair.linkB->GetStats().m_windowRefusedPackets );

        GUCEF::vector< UInt32 > counters;
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_ORDERED, counters );
        ASSERT_TRUE( IsSequence( counters, orderedCount ) );
        GetLaneCounters( pair.recorderB, DRN::DRN_LANE_RELIABLE_UNORDERED, counters );
        ASSERT_TRUE( IsCompleteSet( counters, unorderedCount ) );
        ASSERT_TRUE( pair.linkA->GetStats().m_messagesResent > 0 );
        ASSERT_TRUE( 0 == pair.linkB->GetStats().m_windowRefusedPackets );
        ASSERT_TRUE( pair.linkA->IsOperational() && pair.linkB->IsOperational() );
        PumpFor( 500 );
        ASSERT_TRUE( 0 == pair.linkA->GetUnackedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    for ( UInt32 t=0; t<ChannelTypeCount; ++t )
    {
        CORE::CString channelType = ChannelTypes[ t ];
        if ( channelType == "websocket" && !webSocketAvailable )
            continue;

        const CORE::CString caseName6 = "Links: Round trip time and clock offset within tolerance over a delaying lossy-" + channelType;
        GUCEF_TESTFW_TESTCASE( caseName6.C_String() )
        try
        {
            // 25 ms each way
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, "lossy-" + channelType, "?delay=25", TestNodeSettings() ) );

            PumpFor( 1500 );

            DRN::CDRNLatencyInfo infoA;
            DRN::CDRNLatencyInfo infoB;
            pair.linkA->GetLatencyInfo( infoA );
            pair.linkB->GetLatencyInfo( infoB );
            ASSERT_TRUE( infoA.sampleCount > 10 && infoB.sampleCount > 10 );
            ASSERT_TRUE( infoA.smoothedRtt >= 48000 && infoA.smoothedRtt <= 95000 );
            ASSERT_TRUE( infoB.smoothedRtt >= 48000 && infoB.smoothedRtt <= 95000 );
            ASSERT_TRUE( infoA.minRtt >= 48000 && infoA.minRtt <= infoA.smoothedRtt + 1000 );
            ASSERT_TRUE( infoA.hasClockOffset && infoB.hasClockOffset );

            // both nodes share the process clock: the remote time estimated for now is now. Leaving out the half
            // round trip would be 25 ms off. Over the stream channels the two directions of the sockets do not take
            // equally long (a few ms on loopback), which the estimate cannot see: it gets a wider tolerance there
            UInt64 now = DRN::CDRNClock::NowInMicroseconds();
            Int64 errorA = (Int64) pair.linkA->GetEstimatedRemoteTime( now ) - (Int64) now;
            Int64 errorB = (Int64) pair.linkB->GetEstimatedRemoteTime( now ) - (Int64) now;
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Latency over lossy-" << channelType << ": rtt " << infoA.smoothedRtt << " / " << infoB.smoothedRtt <<
                       " us, remote time error " << errorA << " / " << errorB << " us" );
            Int64 tolerance = channelType == "udp" ? 4000 : 15000;
            ASSERT_TRUE( errorA > -tolerance && errorA < tolerance );
            ASSERT_TRUE( errorB > -tolerance && errorB < tolerance );
            // the link clocks started at different times: the offsets mirror each other
            Int64 sum = infoA.clockOffset + infoB.clockOffset;
            ASSERT_TRUE( sum > -16000 && sum < 16000 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "Links: Latency updates arrive as events at the set interval" )
    try
    {
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_latencyUpdateIntervalMs = 100;
        CLinkedPair pair;
        REQUIRE_TRUE( SetupPair( pair, "tcp", CORE::CString::Empty, settings ) );

        ASSERT_TRUE( PumpUntil( pair.recorderA.latencyEventCount, 3, 3000 ) );
        ASSERT_TRUE( PumpUntil( pair.recorderB.latencyEventCount, 3, 3000 ) );
        ASSERT_TRUE( pair.recorderA.lastLatencyInfo.sampleCount > 0 );
        ASSERT_TRUE( pair.recorderA.lastLatencyInfo.smoothedRtt < 100000 );
        ASSERT_TRUE( pair.recorderA.lastLatencyInfo.lossRatio == 0.0f );

        // about one per interval, not one per pulse
        UInt32 before = pair.recorderA.latencyEventCount;
        PumpFor( 1000 );
        UInt32 events = pair.recorderA.latencyEventCount - before;
        ASSERT_TRUE( events >= 6 && events <= 12 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: A link that hears nothing times out, echoes keep a quiet link alive" )
    try
    {
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_linkTimeoutMs = 400;
        CLinkedPair pair;
        REQUIRE_TRUE( SetupPair( pair, "udp", CORE::CString::Empty, settings ) );

        // quiet but echoing: stays up
        PumpFor( 1000 );
        ASSERT_TRUE( pair.linkA->IsOperational() && pair.linkB->IsOperational() );

        // the other end goes away without a word
        pair.nodeB.Stop();
        ASSERT_TRUE( PumpUntil( pair.recorderA.closedCount, 1, 3000 ) );
        ASSERT_TRUE( DRN::DRN_LINKREASON_LINK_TIMEOUT == pair.recorderA.lastClosedReason || DRN::DRN_LINKREASON_REMOTE_CLOSED == pair.recorderA.lastClosedReason );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: The connector tries the next endpoint when one does not answer" )
    try
    {
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_connectTimeoutMs = 500;
        DRN::CDRNNode nodeA;
        DRN::CDRNNode nodeB;
        ASSERT_TRUE( nodeA.SetSettings( settings ) && nodeB.SetSettings( settings ) );
        CLinkRecorder recorderA;
        recorderA.WatchNode( nodeA );
        UInt16 goodPort = NextTestPort();
        UInt16 deadPort = NextTestPort();
        ASSERT_TRUE( nodeB.Listen( LoopbackEndpoint( "tcp", goodPort ) ) );

        DRN::CDRNEndpointList endpoints;
        endpoints.Add( LoopbackEndpoint( "udp", deadPort ) );      // nobody listens there
        endpoints.Add( LoopbackEndpoint( "tcp", goodPort ) );
        DRN::CDRNConnectorPtr connector = nodeA.Connect( endpoints );
        REQUIRE_TRUE( PumpUntil( recorderA.operationalCount, 1, 5000 ) );
        ASSERT_TRUE( connector->IsDone() && connector->HasSucceeded() );
        ASSERT_TRUE( 2 == connector->GetAttemptCount() );
        ASSERT_TRUE( connector->GetCurrentEndpoint().GetChannelType() == "tcp" );
        ASSERT_FALSE( connector->GetLink().IsNULL() );
        recorderA.links.clear();
        connector.Unlink();
        nodeA.Stop();
        nodeB.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: Endpoints nobody answers at do not hold up the one that answers" )
    try
    {
        // ports that take the packets and stay silent, as an address that cannot be reached does
        const UInt32 silentCount = 6;
        COMCORE::CUDPSocket* silent[ silentCount ];
        DRN::CDRNEndpointList endpoints;
        for ( UInt32 i=0; i<silentCount; ++i )
        {
            UInt16 silentPort = NextTestPort();
            silent[ i ] = GUCEF_NEW COMCORE::CUDPSocket( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false );
            ASSERT_TRUE( silent[ i ]->Open( LoopbackHost(), silentPort ) );
            endpoints.Add( LoopbackEndpoint( "udp", silentPort ) );
        }

        DRN::CDRNNode nodeA;
        DRN::CDRNNode nodeB;
        ASSERT_TRUE( nodeA.SetSettings( TestNodeSettings() ) && nodeB.SetSettings( TestNodeSettings() ) );
        CLinkRecorder recorderA;
        CLinkRecorder recorderB;
        recorderA.WatchNode( nodeA );
        recorderB.WatchNode( nodeB );
        UInt16 goodPort = NextTestPort();
        ASSERT_TRUE( nodeB.Listen( LoopbackEndpoint( "udp", goodPort ) ) );
        endpoints.Add( LoopbackEndpoint( "udp", goodPort ) );

        // one after the other they take 2 s each, which is longer than a session waits for its join (10 s)
        DRN::CDRNConnectorPtr connector = nodeA.Connect( endpoints );
        const bool connected = PumpUntil( recorderA.operationalCount, 1, 6000 );
        ASSERT_TRUE( connected );
        if ( connected )
        {
            ASSERT_TRUE( connector->IsDone() && connector->HasSucceeded() );
            ASSERT_TRUE( endpoints.GetCount() == connector->GetAttemptCount() );
            ASSERT_TRUE( goodPort == connector->GetCurrentEndpoint().GetPort() );

            // the abandoned attempts are gone and leave the link alone
            PumpFor( 2500 );
            ASSERT_TRUE( 1 == nodeA.GetLinkCount() && 1 == nodeB.GetLinkCount() );
            ASSERT_TRUE( 1 == recorderA.operationalCount && 1 == recorderB.operationalCount );
            ASSERT_TRUE( !connector->GetLink().IsNULL() && connector->GetLink()->IsOperational() );
        }
        recorderA.links.clear();
        recorderB.links.clear();
        connector.Unlink();
        nodeA.Stop();
        nodeB.Stop();
        for ( UInt32 i=0; i<silentCount; ++i )
            GUCEF_DELETE silent[ i ];
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: One link comes out of two endpoints of one peer that answers slowly" )
    try
    {
        // a round trip longer than the wait between two attempts: both endpoints are tried, one link is kept
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_linkTimeoutMs = 1500;
        DRN::CDRNNode nodeA;
        DRN::CDRNNode nodeB;
        ASSERT_TRUE( nodeA.SetSettings( settings ) && nodeB.SetSettings( settings ) );
        CLinkRecorder recorderA;
        recorderA.WatchNode( nodeA );
        UInt16 slowPort = NextTestPort();
        UInt16 otherPort = NextTestPort();
        ASSERT_TRUE( nodeB.Listen( LoopbackEndpoint( "lossy-udp", slowPort, "?delay=150" ) ) && nodeB.Listen( LoopbackEndpoint( "lossy-udp", otherPort, "?delay=150" ) ) );
        DRN::CDRNEndpointList endpoints;
        endpoints.Add( LoopbackEndpoint( "lossy-udp", slowPort, "?delay=150" ) );
        endpoints.Add( LoopbackEndpoint( "lossy-udp", otherPort, "?delay=150" ) );
        DRN::CDRNConnectorPtr connector = nodeA.Connect( endpoints );
        ASSERT_TRUE( PumpUntil( recorderA.operationalCount, 1, 5000 ) );
        ASSERT_TRUE( connector->IsDone() && connector->HasSucceeded() );
        ASSERT_TRUE( 1 == nodeA.GetLinkCount( true ) );
        // the attempt that was given up goes at the other end too, with its timeout when the goodbye is lost
        for ( UInt32 waited=0; waited<5000 && ( 1 != nodeA.GetLinkCount() || 1 != nodeB.GetLinkCount() ); waited+=50 )
            PumpFor( 50 );
        ASSERT_TRUE( 1 == nodeA.GetLinkCount() && 1 == nodeB.GetLinkCount() );
        ASSERT_TRUE( 1 == recorderA.operationalCount );
        ASSERT_TRUE( !connector->GetLink().IsNULL() && connector->GetLink()->IsOperational() );
        recorderA.links.clear();
        connector.Unlink();
        nodeA.Stop();
        nodeB.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Links: Nodes on threads of their own stopped one after the other: a channel let go of on the stopping thread while its peer's node still runs (TSan)" )
    try
    {
        // the first node's links and channels go on the calling thread once its own thread ended (its channel reaper
        // has no owner thread any more); the other end of each channel belongs to the node that still runs. Under
        // ThreadSanitizer this finds what the two ends of a channel share without a lock
        for ( UInt32 round=0; round<3; ++round )
        {
            CGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "stop-order", "mem" );
            group.nodeSettings.m_ownThread = true;
            REQUIRE_TRUE( group.Start( 3 ) );
            PumpFor( 50 );
            group.nodes[ 0 ]->Stop();
            PumpFor( 50 );
            group.nodes[ 1 ]->Stop();
            PumpFor( 20 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: Channels connecting over mem to a node on a thread of its own while it pulses: accepting never waits for that thread" )
    try
    {
        // the connecting thread accepts on behalf of the listener; the listener's thread looks for accepted channels
        // on every pulse. Many connects in a row find the listener's thread in its pulse.
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_ownThread = true;
        DRN::CDRNNode host;
        REQUIRE_TRUE( host.SetSettings( settings ) && host.IsRunningOwnThread() );
        DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "mem", NextTestPort() );
        REQUIRE_TRUE( host.Listen( endpoint ) );
        GUCEF::vector< DRN::CIDRNChannelPtr > channels;
        UInt32 connected = 0;
        for ( UInt32 i=0; i<400; ++i )
        {
            DRN::CIDRNChannelPtr channel( GUCEF_NEW CDRNMemoryChannel() );
            if ( channel->Connect( endpoint ) )
                ++connected;
            channels.push_back( channel );
        }
        ASSERT_TRUE( 400 == connected );
        for ( UInt32 i=0; i<channels.size(); ++i )
            channels[ i ]->Close();
        channels.clear();
        host.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Idle: a node on a thread of its own that listens on tcp and udp and has no link pulses a few times per second, not every millisecond (a service that runs unattended)" )
    try
    {
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_ownThread = true;
        DRN::CDRNNode node;
        REQUIRE_TRUE( node.SetSettings( settings ) && node.IsRunningOwnThread() );
        REQUIRE_TRUE( node.Listen( LoopbackEndpoint( "tcp", NextTestPort() ) ) );
        REQUIRE_TRUE( node.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
        UInt32 pulses = CountNodePulses( node, 2000 );
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Idle node on a thread of its own, tcp and udp listeners, no links: " << pulses << " pulses in 2000 ms" );
        ASSERT_TRUE( pulses <= 20 );
        node.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Idle: traffic to an idle node on a thread of its own does not wait for its idle interval: a tcp link after 1.5 s of idle is operational within 500 ms, and both nodes pulse at their pulse interval while it is up" )
    try
    {
        DRN::CDRNNodeSettings settings = TestNodeSettings();
        settings.m_ownThread = true;
        DRN::CDRNNode nodeA;
        DRN::CDRNNode nodeB;
        REQUIRE_TRUE( nodeA.SetSettings( settings ) && nodeB.SetSettings( settings ) );
        CLinkRecorder recorderA;
        CLinkRecorder recorderB;
        recorderA.WatchNode( nodeA );
        recorderB.WatchNode( nodeB );
        UInt16 port = NextTestPort();
        REQUIRE_TRUE( nodeB.Listen( LoopbackEndpoint( "tcp", port ) ) );
        MT::PrecisionDelay( 1500 );
        ASSERT_TRUE( settings.m_idlePulseIntervalMs == nodeB.GetPulseIntervalInEffect() );

        UInt64 start = MT::PrecisionTickCount();
        DRN::CDRNConnectorPtr connector = nodeA.Connect( DRN::CDRNEndpointList( LoopbackEndpoint( "tcp", port ) ) );
        REQUIRE_TRUE( PumpUntil( recorderA.operationalCount, 1, 5000 ) );
        REQUIRE_TRUE( PumpUntil( recorderB.operationalCount, 1, 5000 ) );
        UInt64 elapsedMs = ( MT::PrecisionTickCount() - start ) * 1000 / MT::PrecisionTimerResolution();
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Link to a node that idled for 1.5 s operational after " << elapsedMs << " ms" );
        ASSERT_TRUE( elapsedMs < 500 );

        // with a link the node works at its pulse interval (5 ms by default, 1 ms in these tests): its timers
        // (acknowledgements, echoes, timeouts) need that
        ASSERT_TRUE( settings.m_pulseIntervalMs == nodeB.GetPulseIntervalInEffect() );
        UInt32 pulses = CountNodePulses( nodeB, 1000 );
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Node with a link: " << pulses << " pulses in 1000 ms" );
        ASSERT_TRUE( pulses >= 1000 / ( 2 * settings.m_pulseIntervalMs ) );

        // the link goes: back to the idle interval
        recorderA.links.clear();
        connector.Unlink();
        nodeA.Stop();
        REQUIRE_TRUE( PumpUntil( recorderB.closedCount, 1, 5000 ) );
        recorderB.links.clear();
        UInt64 waitStart = MT::PrecisionTickCount();
        while ( settings.m_idlePulseIntervalMs != nodeB.GetPulseIntervalInEffect() && MT::PrecisionTickCount() - waitStart < 3 * MT::PrecisionTimerResolution() )
            PumpFor( 10 );
        ASSERT_TRUE( settings.m_idlePulseIntervalMs == nodeB.GetPulseIntervalInEffect() );
        pulses = CountNodePulses( nodeB, 2000 );
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Node whose link closed: " << pulses << " pulses in 2000 ms" );
        ASSERT_TRUE( pulses <= 20 );
        nodeB.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links: The unfragmented payload of a link: the datagram budget on udp, the stream limit on stream channels" )
    try
    {
        for ( UInt32 t=0; t<ChannelTypeCount; ++t )
        {
            CORE::CString channelType = ChannelTypes[ t ];
            if ( channelType == "websocket" && !webSocketAvailable )
                continue;
            CLinkedPair pair;
            REQUIRE_TRUE( SetupPair( pair, channelType, CORE::CString::Empty, TestNodeSettings() ) );
            UInt32 payloadA = pair.linkA->GetMaxUnfragmentedPayload();
            UInt32 payloadB = pair.linkB->GetMaxUnfragmentedPayload();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unfragmented payload of a " << channelType << " link: " << payloadA );
            ASSERT_TRUE( payloadA == payloadB );
            if ( channelType == "udp" )
            {
                // a 1200 byte datagram less the tag of packet protection, the packet header and a message header
                ASSERT_TRUE( DRN::DRN_DEFAULT_DATAGRAM_SIZE - DRN::DRN_PACKET_PROTECTION_OVERHEAD - DRN::DRN_MAX_PACKET_HEADER_SIZE - DRN::DRN_MAX_MESSAGE_HEADER_SIZE == payloadA );
            }
            else
            {
                // the stream limit: a stream packet, bounded by the policy's largest message (16 MB by default)
                ASSERT_TRUE( DRN::DRN_MAX_STREAM_PACKET_SIZE - DRN::DRN_PACKET_PROTECTION_OVERHEAD - DRN::DRN_MAX_PACKET_HEADER_SIZE - DRN::DRN_MAX_MESSAGE_HEADER_SIZE == payloadA );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
