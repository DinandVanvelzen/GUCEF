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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKACKNOWLEDGEMENT_H
#include "TestDRNLinkAcknowledgement.h"
#define GUCEF_DRN_TESTAPP_TESTDRNLINKACKNOWLEDGEMENT_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKACKNOWLEDGEMENT_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#include "TestDRNLinkHalves.h"
#define GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H ? */

#include "TestDRNLinkReceiver.h"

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

namespace {

/*-------------------------------------------------------------------------*/

/** Counts the messages */
class CMessageCountSink : public DRN::CIDRNLinkMessageSink
{
    public:

    UInt32 messages;

    CMessageCountSink( void ) : DRN::CIDRNLinkMessageSink(), messages( 0 ) {}
    virtual ~CMessageCountSink() {}
    virtual bool OnLinkMessage( const DRN::CDRNMessageView& /* message */ ) GUCEF_VIRTUAL_OVERRIDE { ++messages; return true; }
};

/*-------------------------------------------------------------------------*/

/** Has from send a message in a packet, and gives it to to, unless isLost */
static DRN::CDRNLinkReliability::TPacketResult
Pass( CLinkHalves& from, CLinkHalves& to, UInt8 lane, UInt64 now, CMessageCountSink& sink, bool isLost = false )
{GUCEF_TRACE;

    const UInt8* packet = GUCEF_NULL;
    UInt32 packetSize = 0;
    if ( !from.QueueMessage( lane, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 ) || !from.BuildPacket( now, false, packet, packetSize ) )
        return DRN::CDRNLinkReliability::PACKET_MALFORMED;
    if ( isLost )
        return DRN::CDRNLinkReliability::PACKET_ACCEPTED;
    DRN::CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    return to.ProcessPacket( packet, packetSize, now, 100000, sink, header, lostBefore );
}

/*-------------------------------------------------------------------------*/

/** A packet with one FRAGMENT message, as a peer can write it */
static void
MakeFragment( CORE::CDynamicBuffer& packet, UInt32 sequence, UInt8 lane, UInt32 laneSequence, UInt32 group, UInt32 index, UInt32 count, UInt32 totalSize, UInt32 offset, UInt32 bytes )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter fragment( payload );
    fragment.WriteVarUInt32( group );
    fragment.WriteVarUInt32( index );
    fragment.WriteVarUInt32( count );
    fragment.WriteVarUInt32( totalSize );
    fragment.WriteVarUInt32( offset );
    fragment.WriteUInt8( DRN::DRN_MSGCLASS_APP );
    fragment.WriteVarUInt32( 1 );
    for ( UInt32 i=0; i<bytes; ++i )
        fragment.WriteUInt8( 7 );

    packet.SetDataSize( 0 );
    DRN::CDRNWireWriter writer( packet );
    DRN::CDRNPacketHeader header;
    header.sequence = sequence;
    DRN::CDRNPacketCodec::WriteHeader( writer, header );
    DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_FRAGMENT, lane, laneSequence, payload.GetConstBufferPtr(), fragment.GetOffset() );
    packet.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

static DRN::CDRNLinkReliability::TPacketResult
Give( CLinkHalves& halves, const CORE::CDynamicBuffer& packet, CMessageCountSink& sink )
{GUCEF_TRACE;

    DRN::CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    return halves.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packet.GetDataSize(), 1000, 100000, sink, header, lostBefore );
}

/*-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------*/

void
PerformDRNLinkReceiverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LinkReceiver" );

    GUCEF_TESTFW_TESTCASE( "A receiver says when its acknowledgement is due: after the delay, after so many packets, and soon for a gap" )
    try
    {
        CLinkHalves a, b;
        CMessageCountSink sink;
        a.Reset( false, 1150, 1 );
        b.Reset( false, 1150, 1 );
        DRN::CIDRNLinkReceiver& receiver = b.GetReceiver();
        ASSERT_TRUE( !b.IsAckDue( 1000, 5000, 4 ) && !receiver.IsAckOwed() && DRN::DRN_TIME_NEVER == receiver.GetNextAckTime() );

        // an unreliable message asks for none
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 10000, sink ) );
        ASSERT_TRUE( !receiver.IsAckOwed() && !receiver.IsAckDue( 1000000 ) );

        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_RELIABLE_ORDERED, 20000, sink ) );
        ASSERT_TRUE( receiver.IsAckOwed() && 25000 == receiver.GetNextAckTime() );
        ASSERT_TRUE( !receiver.IsAckDue( 24999 ) && receiver.IsAckDue( 25000 ) );

        // any packet carries it, without force
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ASSERT_TRUE( b.BuildPacket( 21000, false, packet, packetSize ) );
        ASSERT_TRUE( !receiver.IsAckOwed() && !receiver.IsAckDue( 1000000 ) && DRN::DRN_TIME_NEVER == receiver.GetNextAckTime() );
        ASSERT_FALSE( b.BuildPacket( 21000, false, packet, packetSize ) );

        for ( UInt32 i=0; i<4; ++i )
        {
            ASSERT_FALSE( receiver.IsAckDue( 30000 ) );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_RELIABLE_UNORDERED, 30000, sink ) );
        }
        ASSERT_TRUE( receiver.IsAckDue( 30000 ) && receiver.GetNextAckTime() <= 30000 );
        ASSERT_TRUE( b.BuildPacket( 30000, false, packet, packetSize ) );

        // a gap is told at once, whatever lane showed it
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 40000, sink, true );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 40000, sink ) );
        ASSERT_TRUE( !receiver.IsAckOwed() && receiver.IsAckDue( 40000 ) && receiver.GetNextAckTime() <= 40000 );
        ASSERT_TRUE( b.BuildPacket( 40000, true, packet, packetSize ) );
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 40500, sink, true );
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 40500, sink );
        ASSERT_TRUE( !receiver.IsAckDue( 41999 ) && receiver.IsAckDue( 42000 ) && 42000 == receiver.GetNextAckTime() );
        ASSERT_TRUE( 8 == sink.messages && 2 == b.GetStats().m_packetsLost );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A receiver on a stream acknowledges nothing by itself" )
    try
    {
        CLinkHalves a, b;
        CMessageCountSink sink;
        a.Reset( true, 0, 1 );
        b.Reset( true, 0, 1 );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_RELIABLE_ORDERED, 1000, sink ) );
        ASSERT_TRUE( 1 == sink.messages && !b.GetReceiver().IsAckOwed() && !b.IsAckDue( 1000000, 5000, 1 ) && DRN::DRN_TIME_NEVER == b.GetReceiver().GetNextAckTime() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A receiver counts the messages of a PLAIN packet that may not travel in one, and believes nothing else of it" )
    try
    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        DRN::CDRNPacketHeader header;
        header.sequence = 5;
        header.ackSequence = 1;
        DRN::CDRNPacketCodec::WriteHeader( writer, header );
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, 1, DRN::DRN_LANE_UNRELIABLE, 0, "abcd", 4 );
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, 1, DRN::DRN_LANE_RELIABLE_ORDERED, 0, "abcd", 4 );
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, 1, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, 0, "abcd", 4 );
        static_cast< UInt8* >( buffer.GetBufferPtr() )[ 0 ] = DRN::DRN_PROTOCOL_ID_PUBLIC_PLAIN;

        CLinkHalves halves;
        CMessageCountSink sink;
        halves.Reset( false, 1150, 1 );
        halves.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ASSERT_TRUE( halves.BuildPacket( 1000, false, packet, packetSize ) );
        UInt32 refused = 77;
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == halves.ProcessPlainPacket( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset(), sink, refused ) );
        ASSERT_TRUE( 2 == refused && 1 == sink.messages && 1 == halves.GetUnackedCount() && !halves.IsAckOwed() );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_DUPLICATE == halves.ProcessPlainPacket( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset(), sink, refused ) );
        ASSERT_TRUE( 0 == refused && 1 == sink.messages && 1 == halves.GetStats().m_duplicatePackets );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The sequence of packets skips 0 at its wrap, which is no loss; what is lost around it is" )
    try
    {
        // from, to, packets missing in between
        static const UInt32 Steps[][ 3 ] = { { 0xFFFFFFFE, 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 1, 0 }, { 0xFFFFFFFE, 1, 1 }, { 0xFFFFFFFF, 2, 1 }, { 0xFFFFFFFF, 3, 2 },
                                             { 0xFFFFFFF0, 5, 19 }, { 0xFFFFF000, 0x2000, 0x2FFE }, { 1, 2, 0 }, { 1, 4, 2 }, { 0x7FFFFFFF, 0x80000001, 1 } };
        for ( size_t i=0; i<sizeof( Steps ) / sizeof( Steps[ 0 ] ); ++i )
        {
            DRN::CDRNSequenceWindow window;
            UInt32 gap = 77;
            ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_NEWEST == window.Accept( Steps[ i ][ 0 ], gap ) && 0 == gap );
            ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_NEWEST == window.Accept( Steps[ i ][ 1 ], gap ) && Steps[ i ][ 2 ] == gap );
        }

        // late ones and those that come twice across the wrap, and what the header acknowledges
        DRN::CDRNSequenceWindow window;
        UInt32 gap = 0;
        window.Accept( 0xFFFFFFFC, gap );
        window.Accept( 2, gap );
        ASSERT_TRUE( 4 == gap && 0x20 == window.GetAckBits() );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_LATE == window.Accept( 0xFFFFFFFF, gap ) && 0 == gap );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_LATE == window.Accept( 1, gap ) && 0x25 == window.GetAckBits() );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_DUPLICATE == window.Accept( 0xFFFFFFFF, gap ) );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_DUPLICATE == window.Accept( 0xFFFFFFFC, gap ) );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_TOO_OLD == window.Accept( 2 - DRN::CDRNSequenceWindow::WindowSize, gap ) );
        ASSERT_TRUE( DRN::CDRNSequenceWindow::SEQUENCE_LATE == window.Accept( 3 - DRN::CDRNSequenceWindow::WindowSize, gap ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Two halves count no loss over the wrap of the sequence, and one packet for one that is lost there" )
    try
    {
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            bool isStream = 1 == kind;
            CLinkHalves a, b;
            CMessageCountSink sink;
            a.Reset( isStream, isStream ? 0 : 1150, 0xFFFFFFFE );
            b.Reset( isStream, isStream ? 0 : 1150, 1 );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 10000 + i, sink, 2 == kind && 1 == i ) );
            UInt32 lost = 2 == kind ? 1 : 0;
            ASSERT_TRUE( 5 == a.GetNextSequence() && 6 - lost == sink.messages );
            ASSERT_TRUE( lost == b.GetStats().m_packetsLost );
            ASSERT_TRUE( ( 0 != lost ) == b.IsAckDue( 20000, 5000, 16 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The history of losses has the right packet when one from before the wrap comes late" )
    try
    {
        DRN::CDRNLatencyMeter meter;
        DRN::CDRNPacketHeader header;
        DRN::CDRNSequenceWindow window;
        static const UInt32 Order[] = { 0xFFFFFFFD, 0xFFFFFFFE, 2, 0xFFFFFFFF, 1 };
        static const UInt32 LossPermille[] = { 0, 0, 400, 200, 0 };
        for ( UInt32 i=0; i<5; ++i )
        {
            UInt32 gap = 0;
            window.Accept( Order[ i ], gap );
            header.sequence = Order[ i ];
            meter.OnPacketReceived( header, 1000 * i, gap );
            ASSERT_TRUE( LossPermille[ i ] == meter.GetLossPermille() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A receiver whose time goes back does not take it for a long time" )
    try
    {
        CLinkHalves a, b;
        CMessageCountSink sink;
        a.Reset( false, 1150, 1 );
        b.Reset( false, 1150, 1 );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Pass( a, b, DRN::DRN_LANE_RELIABLE_ORDERED, 20000, sink ) );
        ASSERT_TRUE( b.GetReceiver().IsAckOwed() && !b.IsAckDue( 19000, 5000, 16 ) && !b.IsAckDue( 24999, 5000, 16 ) && b.IsAckDue( 25000, 5000, 16 ) );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ASSERT_TRUE( b.BuildPacket( 30000, true, packet, packetSize ) );
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 30000, sink, true );
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 30000, sink );
        ASSERT_TRUE( b.IsAckDue( 30000, 5000, 16 ) && b.BuildPacket( 30000, true, packet, packetSize ) );
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 30000, sink, true );
        Pass( a, b, DRN::DRN_LANE_UNRELIABLE, 30000, sink );
        ASSERT_TRUE( !b.IsAckDue( 29000, 5000, 16 ) && b.IsAckDue( 32000, 5000, 16 ) );

        // the least round trip of the last seconds, when a packet that waited is timed after a newer one
        DRN::CDRNLatencyMeter meter;
        DRN::CDRNPacketHeader header;
        header.sequence = header.ackSequence = 1;
        header.echoTime = 11000000 - 100;
        meter.OnPacketReceived( header, 11000000, 0 );
        header.sequence = header.ackSequence = 2;
        header.echoTime = 10900000 - 500;
        meter.OnPacketReceived( header, 10900000, 0 );
        DRN::CDRNLatencyInfo info;
        meter.GetLatencyInfo( info );
        ASSERT_TRUE( 2 == info.sampleCount && 500 == info.lastRtt && 100 == info.minRtt );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A burst is seen although the time of a packet in it goes back" )
    try
    {
        DRN::CDRNAnomalyThresholds thresholds;
        thresholds.m_silenceMs = 1000;
        thresholds.m_burstPackets = 5;
        thresholds.m_burstWindowMs = 100;
        DRN::CDRNLinkMonitor monitor;
        monitor.Reset( DRN::CDRNPolicyLimits(), thresholds, 1000000 );
        static const UInt32 Times[] = { 1000000, 3000000, 3001000, 3002000, 3001500, 3003000 };
        UInt32 found = 0;
        for ( size_t i=0; i<sizeof( Times ) / sizeof( Times[ 0 ] ); ++i )
        {
            DRN::CDRNLinkAnomaly anomaly;
            if ( monitor.OnPacketArrival( Times[ i ], 100, anomaly ) )
                ++found;
        }
        ASSERT_TRUE( 1 == found );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A fragment of a message that is too large breaks a limit, one that is malformed or contradicts is not acknowledged in silence" )
    try
    {
        static const UInt32 Most = 16 * 1024 * 1024;
        for ( UInt32 lane=0; lane<2; ++lane )
        {
            CMessageCountSink sink;
            CORE::CDynamicBuffer packet;
            const UInt32 count = 20000;

            // the largest there is, without a limit of the application
            CLinkHalves most;
            most.Reset( false, 1150, 1 );
            MakeFragment( packet, 1, (UInt8) lane, 0, 1, 0, count, Most, 0, 900 );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Give( most, packet, sink ) );
            ASSERT_TRUE( 1 == most.GetOpenFragmentGroups() && most.IsAckOwed() );

            // a byte more
            CLinkHalves over;
            over.Reset( false, 1150, 1 );
            MakeFragment( packet, 1, (UInt8) lane, 0, 1, 0, count, Most + 1, 0, 900 );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_LIMIT_EXCEEDED == Give( over, packet, sink ) );
            ASSERT_TRUE( DRN::CDRNLinkReliability::LIMIT_MESSAGE_SIZE == over.GetLimitViolation() && 0 == over.GetOpenFragmentGroups() );

            // malformed: nothing of the packet is taken, so nothing is acknowledged
            CLinkHalves malformed;
            malformed.Reset( false, 1150, 1 );
            MakeFragment( packet, 1, (UInt8) lane, 0, 1, 5, 5, 4000, 0, 900 );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_MALFORMED == Give( malformed, packet, sink ) );
            MakeFragment( packet, 2, (UInt8) lane, 0, 1, 1, 5, 4500, 901, 900 );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_MALFORMED == Give( malformed, packet, sink ) );
            ASSERT_TRUE( !malformed.IsAckOwed() && 0 == malformed.GetStats().m_packetsReceived );

            // another size for the message than its first fragment gave
            MakeFragment( packet, 3, (UInt8) lane, 0, 1, 0, 5, 4500, 0, 900 );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == Give( malformed, packet, sink ) );
            MakeFragment( packet, 4, (UInt8) lane, 1, 1, 1, 5, 4400, 900, 900 );
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_PROTOCOL_ERROR == Give( malformed, packet, sink ) );
            ASSERT_TRUE( 0 == sink.messages );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The receive limits take what is within them however close the packets come, and no more" )
    try
    {
        // packets of one message; the limit in thousandths of what they come to
        static const UInt32 Intervals[] = { 1, 7, 50, 150, 1000, 3000, 10000 };
        static const UInt32 Permilles[] = { 100, 990, 1000, 1010, 3000 };
        for ( size_t i=0; i<sizeof( Intervals ) / sizeof( Intervals[ 0 ] ); ++i )
        {
            for ( size_t p=0; p<sizeof( Permilles ) / sizeof( Permilles[ 0 ] ); ++p )
            {
                UInt32 interval = Intervals[ i ];
                UInt64 duration = interval < 50 ? 5000000 : 60000000;
                UInt32 limit = (UInt32) ( ( (UInt64) 1000000 * Permilles[ p ] / 1000 + interval - 1 ) / interval );
                for ( UInt32 kind=0; kind<2; ++kind )
                {
                    DRN::CDRNPolicyLimits limits;
                    limits.m_maxMessagesPerSecond = 0 == kind ? limit : 0;
                    limits.m_maxBytesPerSecond = 0 == kind ? 0 : limit;
                    DRN::CDRNLinkMonitor monitor;
                    monitor.Reset( limits, DRN::CDRNAnomalyThresholds(), 1000000 );
                    UInt64 taken = 0;
                    UInt64 refused = 0;
                    for ( UInt64 time=interval; time<=duration; time+=interval )
                    {
                        DRN::TDRNLinkAnomalyKind exceeded = DRN::DRN_ANOMALY_NONE;
                        if ( monitor.MayReceive( 1000000 + time, exceeded ) )
                        {
                            monitor.OnReceived( 1, 1 );
                            ++taken;
                        }
                        else
                            ++refused;
                    }
                    UInt64 most = limit + (UInt64) limit * duration / 1000000;
                    ASSERT_TRUE( taken <= most );
                    if ( Permilles[ p ] >= 1000 )
                        ASSERT_TRUE( 0 == refused );
                    if ( 0 != refused )
                        ASSERT_TRUE( taken + 2 >= most );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The receive limits earn nothing while time stands still or goes back, and a debt is paid with all the time that passes" )
    try
    {
        DRN::CDRNPolicyLimits limits;
        limits.m_maxMessagesPerSecond = 0;
        limits.m_maxBytesPerSecond = 1000;
        DRN::CDRNLinkMonitor monitor;
        DRN::TDRNLinkAnomalyKind exceeded = DRN::DRN_ANOMALY_NONE;
        monitor.Reset( limits, DRN::CDRNAnomalyThresholds(), 5000000 );
        ASSERT_TRUE( monitor.MayReceive( 5000000, exceeded ) );
        monitor.OnReceived( 1000, 1 );
        for ( UInt32 i=0; i<3000; ++i )
            ASSERT_FALSE( monitor.MayReceive( 5000000 - ( i % 3 ) * 1000000, exceeded ) );
        ASSERT_TRUE( DRN::DRN_LIMIT_BYTES_PER_SECOND == exceeded );
        for ( UInt32 i=1; i<1000; ++i )
            ASSERT_FALSE( monitor.MayReceive( 5000000 + i, exceeded ) || monitor.MayReceive( 5000000 + i - 1, exceeded ) );
        ASSERT_TRUE( monitor.MayReceive( 5001000, exceeded ) );

        // 1 is there, 4001 go: 4000 owed
        monitor.OnReceived( 4001, 1 );
        ASSERT_FALSE( monitor.MayReceive( 5001000 + 4000000, exceeded ) );
        ASSERT_TRUE( monitor.MayReceive( 5001000 + 4001000, exceeded ) );

        // however long the pause was, there is a second's worth
        ASSERT_TRUE( monitor.MayReceive( GUCEF_UINT64MAX / 2, exceeded ) );
        monitor.OnReceived( 999, 1 );
        ASSERT_TRUE( monitor.MayReceive( GUCEF_UINT64MAX / 2, exceeded ) );
        monitor.OnReceived( 1, 1 );
        ASSERT_FALSE( monitor.MayReceive( GUCEF_UINT64MAX / 2, exceeded ) );
        limits.m_maxBytesPerSecond = GUCEF_UINT32MAX;
        monitor.Reset( limits, DRN::CDRNAnomalyThresholds(), 5000000 );
        monitor.OnReceived( GUCEF_UINT32MAX, 1 );
        ASSERT_FALSE( monitor.MayReceive( 5000000, exceeded ) );
        ASSERT_TRUE( monitor.MayReceive( 5000000 + (UInt64) 3000000000u * 1000000, exceeded ) );

        // what is earned while there is a second's worth is gone, a part of a byte too
        limits.m_maxBytesPerSecond = 1000;
        monitor.Reset( limits, DRN::CDRNAnomalyThresholds(), 5000000 );
        ASSERT_TRUE( monitor.MayReceive( 5000999, exceeded ) );
        monitor.OnReceived( 1000, 1 );
        ASSERT_FALSE( monitor.MayReceive( 5001001, exceeded ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    PerformDRNLinkAcknowledgementTests();
}

/*-------------------------------------------------------------------------*/
