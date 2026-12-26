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

#include <algorithm>
#include <exception>

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_CDRNBALANCEDMACHINERY_H
#include "gucefDRN_CDRNBalancedMachinery.h"
#define GUCEF_DRN_CDRNBALANCEDMACHINERY_H
#endif /* GUCEF_DRN_CDRNBALANCEDMACHINERY_H ? */

#ifndef GUCEF_DRN_CDRNLATENCYMACHINERY_H
#include "gucefDRN_CDRNLatencyMachinery.h"
#define GUCEF_DRN_CDRNLATENCYMACHINERY_H
#endif /* GUCEF_DRN_CDRNLATENCYMACHINERY_H ? */

#ifndef GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H
#include "gucefDRN_CDRNThroughputMachinery.h"
#define GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H
#endif /* GUCEF_DRN_CDRNTHROUGHPUTMACHINERY_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#include "TestDRNSimulatedJitter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H ? */

#include "TestDRNLinkParts.h"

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
#define REQUIRE_TRUE(t) do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

namespace {

/*-------------------------------------------------------------------------*/

/** What one end of a path got */
class CPathMessage
{
    public:

    UInt32 opcode;
    UInt32 size;
    UInt64 time;            /**< when it arrived */
    UInt64 made;            /**< when it was queued, as its payload says */
};

typedef GUCEF::vector< CPathMessage > TPathMessages;

/*-------------------------------------------------------------------------*/

/** Leaves out a sequence after so many packets with files as the test says */
class CSkippingSender : public DRN::CDRNBalancedLinkSender
{
    public:

    UInt32 interval;

    CSkippingSender( void ) : DRN::CDRNBalancedLinkSender(), interval( 1000000 ) {}

    protected:

    virtual UInt32 DrawSkipInterval( void ) GUCEF_VIRTUAL_OVERRIDE { return interval; }
};

/*-------------------------------------------------------------------------*/

/** Notes what the sender tells it, and says that the peer waits as long as the test wants */
class CToldReceiver : public DRN::CDRNBalancedLinkReceiver
{
    public:

    UInt32 peerAckWait;             /**< 0 = as the receiver says */
    bool isUrgent;
    UInt64 bytesPerSecond;

    CToldReceiver( void ) : DRN::CDRNBalancedLinkReceiver(), peerAckWait( 0 ), isUrgent( false ), bytesPerSecond( 0 ) {}

    virtual void SetAckConditions( bool urgent, UInt64 rate ) GUCEF_VIRTUAL_OVERRIDE
    {
        isUrgent = urgent;
        bytesPerSecond = rate;
        DRN::CDRNBalancedLinkReceiver::SetAckConditions( urgent, rate );
    }

    virtual UInt32 GetPeerAckWait( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0 != peerAckWait ? peerAckWait : DRN::CDRNBalancedLinkReceiver::GetPeerAckWait();
    }
};

/*-------------------------------------------------------------------------*/

/** The halves of one end */
class CPathEnd : public DRN::CIDRNLinkMessageSink
{
    public:

    CSkippingSender sender;
    CToldReceiver receiver;
    DRN::CDRNLatencyMeter meter;
    TPathMessages messages;
    UInt64 now;
    UInt64 nextPass;
    UInt8 builtKind;        /**< of the last packet */
    UInt32 closedFor;       /**< packets that would have closed the link */
    UInt32 overLimit;       /**< packets that were above a limit for messages in parts */

    CPathEnd( void ) : DRN::CIDRNLinkMessageSink(), sender(), receiver(), meter(), messages(), now( 0 ), nextPass( 0 ), builtKind( DRN::DRN_PACKETKIND_AEAD ), closedFor( 0 ), overLimit( 0 )
    {
        messages.reserve( 100000 );
    }

    virtual ~CPathEnd() {}

    bool Start( const DRN::CDRNLinkPlan& plan )
    {
        receiver.Reset( 0, plan, sender );
        if ( !sender.Reset( 0, 0, plan, receiver, meter ) )
            return false;
        receiver.SetPreAuthRestricted( false );
        sender.SetOperational( true );
        return true;
    }

    bool Queue( UInt32 sendClass, UInt8 lane, UInt32 opcode, UInt32 size, UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD )
    {
        UInt8 payload[ 8000 ];
        memset( payload, (int) opcode, sizeof( payload ) );
        memcpy( payload, &now, sizeof( now ) );
        UInt8 msgClass = DRN::DRN_SENDCLASS_BACKGROUND == sendClass ? DRN::DRN_MSGCLASS_BULK : DRN::DRN_MSGCLASS_APP;
        DRN::CDRNOutgoingMessage message( lane, msgClass, opcode, (UInt8) sendClass, payload, size );
        message.m_packetKind = packetKind;
        return sender.QueueMessage( message );
    }

    bool QueueFile( UInt32 opcode, UInt32 size = 1000 )
    {
        return Queue( DRN::DRN_SENDCLASS_BACKGROUND, DRN::DRN_LANE_RELIABLE_UNORDERED, opcode, size );
    }

    /** A part of a stream: state that does not leave under the least rate */
    bool QueueStream( UInt32 opcode, UInt32 size )
    {
        UInt8 payload[ 1000 ];
        memset( payload, (int) opcode, sizeof( payload ) );
        memcpy( payload, &now, sizeof( now ) );
        return sender.QueueMessage( DRN::CDRNOutgoingMessage( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_STREAM, opcode, DRN::DRN_SENDCLASS_STATE, payload, size ) );
    }

    bool Build( const UInt8*& packet, UInt32& packetSize, bool force = false )
    {
        return sender.BuildPacket( now, force, packet, packetSize, builtKind );
    }

    /** The packets that leave when nothing arrives */
    UInt32 BuildAll( void )
    {
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        UInt32 packets = 0;
        while ( packets < 10000 && Build( packet, packetSize ) )
            ++packets;
        return packets;
    }

    void Take( const UInt8* packet, UInt32 packetSize, UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD )
    {
        DRN::CDRNPacketHeader header;
        UInt32 lostBefore = 0;
        UInt32 refused = 0;
        if ( DRN::CDRNLinkReliability::PACKET_PROTOCOL_ERROR == receiver.ProcessPacket( now, packet, packetSize, packetKind, *this, header, lostBefore, refused ) )
            ++closedFor;
        if ( DRN::CDRNLinkReliability::LIMIT_NONE != receiver.GetLimitViolation() )
            ++overLimit;
    }

    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::DRN_MSGCLASS_LINK == message.msgClass )
            return true;
        CPathMessage arrived;
        arrived.opcode = message.opcode;
        arrived.size = message.payloadSize;
        arrived.time = now;
        arrived.made = 0;
        if ( message.payloadSize >= sizeof( arrived.made ) )
            memcpy( &arrived.made, message.payload, sizeof( arrived.made ) );
        messages.push_back( arrived );
        return true;
    }

    /** The longest time between queueing and arriving of 99 of 100 messages of this opcode that were queued from then on */
    UInt64 GetAge( UInt32 opcode, UInt64 from = 0 ) const
    {
        GUCEF::vector< UInt64 > ages;
        for ( size_t i=0; i<messages.size(); ++i )
            if ( messages[ i ].opcode == opcode && messages[ i ].made >= from )
                ages.push_back( messages[ i ].time - messages[ i ].made );
        if ( ages.empty() )
            return 0;
        std::sort( ages.begin(), ages.end() );
        return ages[ ( ages.size() - 1 ) * 99 / 100 ];
    }

    UInt32 Count( UInt32 opcode ) const
    {
        UInt32 count = 0;
        for ( size_t i=0; i<messages.size(); ++i )
            if ( messages[ i ].opcode == opcode )
                ++count;
        return count;
    }
};

/*-------------------------------------------------------------------------*/

/** Two ends and the lines between them, in a time of their own. ends[ 0 ] sends, passes are 5 ms apart as a node has them, or 1 ms when the sender asks for it */
class CPath
{
    public:

    CPathEnd ends[ 2 ];
    CSimulatedBottleneck lines[ 2 ];    /**< lines[ e ] is the way from ends[ e ] */
    UInt64 now;
    UInt32 passUs;                      /**< an application that lets its links work only this often, 0 = as a node */
    UInt32 endPassUs[ 2 ];              /**< an end that reads and sends only this often, 0 = as a node */
    UInt32 takes;                       /**< the size of the packets that the channel of ends[ 0 ] takes, 0 = any */
    UInt32 refused;                     /**< packets that were larger */
    bool knowsArrival;                  /**< with passUs: a packet has the time at which it arrived, not that at which it is read */

    CPath( void ) : now( 1000 ), passUs( 0 ), takes( 0 ), refused( 0 ), knowsArrival( true ) { endPassUs[ 0 ] = endPassUs[ 1 ] = 0; }

    bool IsAway( UInt32 e ) const { return 0 != endPassUs[ e ] && now < ends[ e ].nextPass; }

    void Pass( UInt32 e )
    {
        CPathEnd& end = ends[ e ];
        end.receiver.EndPass( now, end );
        if ( now < end.nextPass )
            return;
        end.sender.Tick( now );
        bool force = end.receiver.IsAckDue( now );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        while ( end.Build( packet, packetSize, force ) )
        {
            force = false;
            if ( 0 == e && 0 != takes && packetSize > takes )
            {
                ++refused;
                if ( end.sender.OnPacketNotSent( now, takes ) )
                    continue;
                break;
            }
            lines[ e ].Send( now, 0, packet, packetSize, end.builtKind );
        }
        bool isQuick = end.sender.HasQueuedOutput() && end.sender.GetNextTime( now ) < now + 4000;
        end.nextPass = now + ( 0 != endPassUs[ e ] ? endPassUs[ e ] : ( isQuick ? 1000 : 5000 ) );
    }

    /** As a link does it between the packets that wait: the header of one reports no more than 33 of them */
    void SendAcknowledgement( UInt32 e )
    {
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ends[ e ].now = now;
        if ( ends[ e ].Build( packet, packetSize, true ) )
            lines[ e ].Send( now, 0, packet, packetSize );
    }

    /** One millisecond, or one pass of a slow application */
    void Step( void )
    {
        now += 0 != passUs ? passUs : 1000;
        for ( UInt32 e=0; e<2; ++e )
        {
            ends[ e ].now = now;
            if ( IsAway( e ) )
                continue;
            const CSimulatedPacket* packet = GUCEF_NULL;
            while ( GUCEF_NULL != ( packet = lines[ 1 - e ].Receive( now ) ) )
            {
                ends[ e ].now = 0 != passUs && knowsArrival ? packet->arrivalTime : now;
                ends[ e ].Take( packet->GetData(), packet->GetSize(), packet->packetKind );
                if ( 0 != passUs && ends[ e ].receiver.IsAckDue( now ) )
                    SendAcknowledgement( e );
            }
            ends[ e ].now = now;
        }
        for ( UInt32 e=0; e<2; ++e )
            if ( !IsAway( e ) )
                Pass( e );
    }
};

/*-------------------------------------------------------------------------*/

static DRN::CDRNLinkPlan
PathPlan( const CORE::CString& controller, UInt64 fixedBytesPerSecond = DRN::DRN_UNLIMITED )
{GUCEF_TRACE;

    DRN::CDRNLinkPlan plan;
    plan.m_controller = controller;
    plan.m_fixedBytesPerSecond = fixedBytesPerSecond;
    plan.m_transportIsReliable = false;
    plan.m_maxPacketSize = 1150;
    return plan;
}

/*-------------------------------------------------------------------------*/

/** The opcodes and lanes of a packet, and its sequence */
static UInt32
ReadOpcodes( const UInt8* packet, UInt32 packetSize, GUCEF::vector< UInt32 >& opcodes )
{GUCEF_TRACE;

    opcodes.clear();
    DRN::CDRNWireReader reader( packet, packetSize );
    DRN::CDRNPacketHeader header;
    if ( !DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
        return 0;
    DRN::CDRNMessageView message;
    while ( reader.GetRemaining() > 0 && DRN::CDRNPacketCodec::ReadMessage( reader, message ) )
        opcodes.push_back( message.opcode );
    return header.sequence;
}

/*-------------------------------------------------------------------------*/

static void
TestSenderOnPath( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: a file fills the line with a short queue, and little more than what is lost goes again" )
    try
    {
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 2500000, 10000, 65536, 0 == kind ? 0 : 0.02 );
                path.lines[ e ].SetSeed( 11 + e );
                REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            }
            for ( UInt32 i=0; i<3000; ++i )
                ASSERT_TRUE( path.ends[ 0 ].QueueFile( 1 ) );
            UInt64 start = path.now;
            while ( path.ends[ 1 ].messages.size() < 3000 && path.now < start + 10000000 )
                path.Step();
            UInt64 tookUs = path.now - start;
            DRN::CDRNLinkStats stats;
            path.ends[ 0 ].sender.AddStats( stats );
            const CSimulatedBottleneck::CFlowStats& flow = path.lines[ 0 ].GetStats( 0 );
            UInt64 lost = flow.packetsLost + flow.packetsDropped;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "3 MB over 20 Mbit/s: " << tookUs / 1000 << " ms, " << lost << " packets lost, " << stats.m_messagesResent << " messages sent again, longest queue " <<
                       path.lines[ 0 ].TakeMaxQueueDelay() / 1000 << " ms" );
            ASSERT_TRUE( 3000 == path.ends[ 1 ].messages.size() && tookUs < 1500000 );
            ASSERT_TRUE( stats.m_messagesResent <= lost + lost / 2 + 10 );
            ASSERT_TRUE( path.lines[ 0 ].TakeMaxQueueDelay() < 40000 );
            for ( UInt32 i=0; i<300; ++i )
                path.Step();
            ASSERT_TRUE( 0 == path.ends[ 0 ].sender.GetUnackedCount() && 0 == path.ends[ 0 ].sender.GetKeptBytes() && 0 == path.ends[ 0 ].closedFor );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a file keeps its rate when the application lets its links work a few times a second only" )
    try
    {
        // acknowledgements have their effect after two passes, which the round trip does not show; or it does, and is
        // longer than it was while the passes were quick, which is no queue
        static const UInt32 Passes[] = { 16000, 33000, 50000, 75000 };
        for ( UInt32 i=0; i<7; ++i )
        {
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 2500000, 10000, 262144, 0 );
                REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            }
            path.knowsArrival = i < 4;
            for ( UInt32 ms=0; ms<1000 && !path.knowsArrival; ++ms )
            {
                if ( 0 == ms % 20 )
                    ASSERT_TRUE( path.ends[ 0 ].QueueFile( 2, 100 ) );
                path.Step();
            }
            path.passUs = Passes[ i % 4 ];
            for ( UInt64 end = path.now + 5000000; path.now < end; path.Step() )
                while ( path.ends[ 0 ].sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 500000 )
                    ASSERT_TRUE( path.ends[ 0 ].QueueFile( 1 ) );
            UInt32 bytesPerSecond = path.ends[ 1 ].Count( 1 ) * 1000 / 5;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "A file over 20 Mbit/s with passes of " << path.passUs << " us" << ( path.knowsArrival ? "" : " after quick ones" ) << ": " << bytesPerSecond << " bytes/s" );
            ASSERT_TRUE( bytesPerSecond > ( path.knowsArrival ? 1250000u : 1000000u ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: messages of a game wait little beside a file on the same link, which still has the rest of the line" )
    try
    {
        CPath path;
        for ( UInt32 e=0; e<2; ++e )
        {
            path.lines[ e ].Configure( 625000, 10000, 65536, 0 );
            REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        }
        for ( UInt32 i=0; i<20000; ++i )
        {
            path.Step();
            if ( 0 == i % 16 )
                ASSERT_TRUE( path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 7, 200 ) );
            if ( 0 == i % 100 )
                ASSERT_TRUE( path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 8, 60 ) );
            while ( path.ends[ 0 ].sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 100000 )
                ASSERT_TRUE( path.ends[ 0 ].QueueFile( 1 ) );
        }
        UInt64 stateAge = path.ends[ 1 ].GetAge( 7 );
        UInt64 eventAge = path.ends[ 1 ].GetAge( 8 );
        UInt32 fileBytes = path.ends[ 1 ].Count( 1 ) * 1000;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Beside a file on 5 Mbit/s: state " << stateAge << " us, events " << eventAge << " us (99 of 100), file " << fileBytes / 20 << " bytes/s" );
        ASSERT_TRUE( stateAge < 31000 && eventAge < 31000 );
        ASSERT_TRUE( path.ends[ 1 ].Count( 7 ) >= 1248 && path.ends[ 1 ].Count( 8 ) >= 199 );
        ASSERT_TRUE( fileBytes / 20 > 500000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: sending and acknowledging allocates nothing once warm" )
    try
    {
        CPath path;
        for ( UInt32 e=0; e<2; ++e )
        {
            path.lines[ e ].Configure( 2500000, 10000, 65536, 0.01 );
            path.lines[ e ].SetSeed( 5 + e );
            REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        }
        UInt32 allocations = 0;

        // the packets of the lines get their buffers first
        UInt8 filler[ 1200 ];
        memset( filler, 0, sizeof( filler ) );
        for ( UInt32 e=0; e<2; ++e )
        {
            path.lines[ e ].Configure( 0, 10000, 65536, 0 );
            for ( UInt32 i=0; i<1000; ++i )
                path.lines[ e ].Send( 0, 0, filler, sizeof( filler ) );
            while ( GUCEF_NULL != path.lines[ e ].Receive( 20000 ) ) {}
            path.lines[ e ].Configure( 2500000, 10000, 65536, 0.01 );
        }
        path.now = 20000;
        for ( UInt32 i=0; i<30000; ++i )
        {
            if ( 20000 == i )
                StartAllocationCounting();
            path.Step();
            if ( 0 == i % 16 )
                path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 7, 200 );
            if ( 0 == i % 100 )
                path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 8, 800 );
            while ( path.ends[ 0 ].sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 100000 )
                path.ends[ 0 ].QueueFile( 1 );
        }
        allocations = StopAllocationCounting();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Allocations in 10 s of 20 Mbit/s: " << allocations << " " << GetCountedAllocationStacks() );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSenderOrder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: what can leave goes in the order it was queued on all lanes, control first and files last; when more waits the classes share" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        end.QueueFile( 1, 100 );
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 2, 100 );
        end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 3, 100 );
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 4, 100 );
        end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 5, 100 );
        end.Queue( DRN::DRN_SENDCLASS_CONTROL, DRN::DRN_LANE_UNRELIABLE, 6, 100 );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        end.sender.Tick( end.now );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ReadOpcodes( packet, packetSize, opcodes );
        static const UInt32 Expected[] = { 6, 2, 3, 4, 5, 1 };
        REQUIRE_TRUE( 6 == opcodes.size() );
        for ( UInt32 i=0; i<6; ++i )
            ASSERT_TRUE( Expected[ i ] == opcodes[ i ] );
        ASSERT_FALSE( end.sender.HasQueuedOutput() );

        // 100 kB of either class at 100 kB/s: two of state for one that is interactive
        CPathEnd busy;
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 100000 );
        plan.m_leastLatencyBytesPerSecond = 0;
        REQUIRE_TRUE( busy.Start( plan ) );
        busy.now = 1000;
        for ( UInt32 i=0; i<200; ++i )
            busy.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 500 );
        for ( UInt32 i=0; i<200; ++i )
            busy.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_RELIABLE_UNORDERED, 3, 500 );
        UInt32 counts[ 4 ] = { 0, 0, 0, 0 };
        for ( UInt32 i=0; i<100; ++i, busy.now += 5000 )
        {
            busy.sender.Tick( busy.now );
            while ( busy.Build( packet, packetSize ) )
            {
                ReadOpcodes( packet, packetSize, opcodes );
                for ( size_t n=0; n<opcodes.size(); ++n )
                    ++counts[ opcodes[ n ] & 3 ];
            }
        }
        ASSERT_TRUE( counts[ 2 ] > 20 && counts[ 3 ] > counts[ 2 ] * 3 / 2 && counts[ 3 ] < counts[ 2 ] * 5 / 2 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: while a link closes nothing is held back, in the order of the queue, and files stay behind" )
    try
    {
        CPathEnd end;
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 100 );
        REQUIRE_TRUE( end.Start( plan ) );
        end.now = 1000;
        for ( UInt32 i=0; i<20; ++i )
        {
            end.QueueFile( 1, 1000 );
            end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 2, 1000 );
        }
        end.sender.SetOperational( false );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        UInt32 packets = 0;
        while ( packets < 100 && end.Build( packet, packetSize ) )
        {
            ++packets;
            ReadOpcodes( packet, packetSize, opcodes );
            ASSERT_TRUE( 1 == opcodes.size() && 2 == opcodes[ 0 ] );
        }
        ASSERT_TRUE( 20 == packets );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a smaller packet size splits what is queued again, and what arrives is whole" )
    try
    {
        CPathEnd ends[ 2 ];
        for ( UInt32 e=0; e<2; ++e )
        {
            REQUIRE_TRUE( ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            ends[ e ].now = 1000;
        }
        ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 5000 );
        ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 900 );
        UInt32 partsBefore = ends[ 0 ].sender.GetUnackedCount();
        ends[ 0 ].sender.SetMaxPacketSize( 600 );
        ASSERT_TRUE( ends[ 0 ].sender.GetUnackedCount() > partsBefore + 4 );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        UInt32 packets = 0;
        for ( ; packets < 100 && ends[ 0 ].Build( packet, packetSize ); ++packets )
        {
            ASSERT_TRUE( packetSize <= 600 );
            ends[ 1 ].Take( packet, packetSize );
        }
        ends[ 1 ].receiver.EndPass( 1000, ends[ 1 ] );
        ASSERT_TRUE( packets >= 10 && 2 == ends[ 1 ].messages.size() );
        ASSERT_TRUE( 1 == ends[ 1 ].Count( 1 ) && 1 == ends[ 1 ].Count( 2 ) );
        for ( size_t i=0; i<ends[ 1 ].messages.size(); ++i )
            ASSERT_TRUE( ( 1 == ends[ 1 ].messages[ i ].opcode ? 5000u : 900u ) == ends[ 1 ].messages[ i ].size );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSenderAcknowledgement( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: silence brings a doubled probe filled with what waits longest for an acknowledgement" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        for ( UInt32 i=0; i<8; ++i )
        {
            end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 10 + i, 200 );
            REQUIRE_TRUE( end.Build( packet, packetSize ) );
        }
        UInt64 due = end.sender.GetNextTime( end.now );
        ASSERT_TRUE( due > end.now + 10000 && due < end.now + 1000000 );
        end.now = due - 1000;
        end.sender.Tick( end.now );
        ASSERT_TRUE( 0 == end.BuildAll() );
        end.now = due;
        end.sender.Tick( end.now );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( 5 == opcodes.size() && 10 == opcodes[ 0 ] && 14 == opcodes[ 4 ] );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        UInt32 last = ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( 5 == opcodes.size() && 15 == opcodes[ 0 ] && 17 == opcodes[ 2 ] && 10 == opcodes[ 3 ] );
        ASSERT_TRUE( 0 == end.BuildAll() );

        // the answer to the probes settles all of it, whatever became of the packets before
        DRN::CDRNPacketHeader header;
        header.ackSequence = last;
        header.ackBits = 1;
        end.now += 20000;
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
        ASSERT_TRUE( 0 == end.sender.GetUnackedCount() );
        end.sender.Tick( end.now );
        ASSERT_TRUE( 0 == end.BuildAll() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: an acknowledgement of a packet never sent, or of a sequence left out, is refused only when it is certain who sent it" )
    try
    {
        for ( UInt32 kind=0; kind<4; ++kind )
        {
            bool isAuthenticated = 0 != ( kind & 1 );
            bool hasRanges = 0 != ( kind & 2 );
            CPathEnd end;
            end.sender.interval = 3;
            REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            end.sender.SetAcksAuthenticated( isAuthenticated );
            end.now = 1000;
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            GUCEF::vector< UInt32 > opcodes;
            GUCEF::vector< UInt32 > sequences;

            // what the peer has goes back to packets with the keys only
            static const UInt32 Before = 40;
            for ( UInt32 i=0; i<Before; ++i )
            {
                end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 50 );
                REQUIRE_TRUE( end.Build( packet, packetSize ) );
                DRN::CDRNPacketHeader header;
                header.ackSequence = end.sender.GetLastSequence();
                end.now += 1000;
                ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
            }

            // packets without files leave nothing out
            for ( UInt32 i=0; i<14; ++i )
            {
                if ( i < 5 )
                    end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 500 );
                else
                    end.QueueFile( 1, 200 );
                REQUIRE_TRUE( end.Build( packet, packetSize ) );
                sequences.push_back( ReadOpcodes( packet, packetSize, opcodes ) );
            }
            ASSERT_TRUE( Before + 5 == sequences[ 4 ] );
            ASSERT_TRUE( Before + ( isAuthenticated ? 17u : 14u ) == sequences[ 13 ] );

            UInt32 wrong = Before + ( isAuthenticated ? 8 : 15 );
            ASSERT_TRUE( !isAuthenticated || ( Before + 7 == sequences[ 6 ] && Before + 9 == sequences[ 7 ] ) );
            for ( UInt32 i=0; i<2; ++i, wrong = 1000 )
            {
                DRN::CDRNPacketHeader header;
                DRN::CDRNAckRanges ranges;
                if ( hasRanges )
                    ranges.Insert( wrong );
                else
                    header.ackSequence = wrong;
                ASSERT_TRUE( isAuthenticated != end.sender.OnAcknowledged( end.now, header, hasRanges ? &ranges : GUCEF_NULL ) );
            }
            ASSERT_TRUE( 14 == end.sender.GetUnackedCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: nothing measured from acknowledgements that anybody could send stays once they are authentic" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        const UInt64 rateAtFirst = end.sender.GetSendRate( 0 );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        end.now = 1000;
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        end.now = 1500;
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ASSERT_TRUE( end.sender.WasSentAt( 1, 1000 ) && end.sender.WasSentAt( 2, 1500 ) );
        ASSERT_FALSE( end.sender.WasSentAt( 1, 1500 ) || end.sender.WasSentAt( 3, 0 ) || end.sender.WasSentAt( 0, 0 ) );

        end.now = 41000;
        DRN::CDRNPacketHeader header;
        header.ackSequence = 1;
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
        ASSERT_TRUE( 40000 == end.sender.GetSmoothedRtt() && end.sender.GetSendRate( 0 ) != rateAtFirst );
        end.sender.SetAcksAuthenticated( true );
        ASSERT_TRUE( 0 == end.sender.GetSmoothedRtt() && end.sender.GetSendRate( 0 ) == rateAtFirst );

        // what left before is still acknowledged, and says nothing of the path
        end.now = 42000;
        header.ackSequence = 2;
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
        ASSERT_TRUE( 0 == end.sender.GetUnackedCount() && 0 == end.sender.GetSmoothedRtt() );
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        end.now += 20000;
        header.ackSequence = 3;
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
        ASSERT_TRUE( 20000 == end.sender.GetSmoothedRtt() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: what is lost on a path takes no room on the next one, and messages other than files have their least rate there" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        for ( UInt32 i=0; i<400; ++i )
            end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 500 );
        for ( ; end.now < 5000000; end.now += 5000 )
        {
            end.sender.Tick( end.now );
            end.BuildAll();
        }
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ASSERT_FALSE( end.Build( packet, packetSize ) );
        const UInt32 before = end.sender.GetNextSequence();

        // half a second without an answer: a first window and the least rate, and not one of them only
        end.sender.OnPathChanged( end.now );
        UInt32 bytes = 0;
        while ( bytes < 100000 && end.Build( packet, packetSize ) )
            bytes += packetSize;
        ASSERT_TRUE( bytes > 0 && bytes < 20000 );
        for ( UInt64 stop = end.now + 500000; end.now < stop; end.now += 5000 )
        {
            end.sender.Tick( end.now );
            while ( bytes < 100000 && end.Build( packet, packetSize ) )
                bytes += packetSize;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "In half a second on the next path: " << bytes << " bytes" );
        ASSERT_TRUE( bytes > 16000 );

        // all of it is acknowledged late: neither path counts what the other one carried
        DRN::CDRNAckRanges ranges;
        for ( UInt32 i=1; i<end.sender.GetNextSequence(); ++i )
            ranges.Insert( i );
        DRN::CDRNPacketHeader header;
        ASSERT_TRUE( before < end.sender.GetNextSequence() );
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, &ranges ) );
        end.sender.Tick( end.now );
        ASSERT_TRUE( end.Build( packet, packetSize ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: ranges settle packets far behind the 33 of a header" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNFixedController::ControllerName, 100000000 ) ) );
        for ( UInt32 i=0; i<200; ++i )
        {
            end.now = 1000 + i * 1000;
            end.sender.Tick( end.now );
            end.QueueFile( 1 );
            end.BuildAll();
        }
        ASSERT_TRUE( 200 == end.sender.GetUnackedCount() );
        DRN::CDRNAckRanges ranges;
        for ( UInt32 i=1; i<=200; ++i )
            if ( 50 != i )
                ranges.Insert( i );
        DRN::CDRNPacketHeader header;
        header.ackSequence = 200;
        header.ackBits = 0xFFFFFFFF;
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, &ranges ) );
        ASSERT_TRUE( 1 == end.sender.GetUnackedCount() );
        ASSERT_TRUE( 1 == end.BuildAll() );
        DRN::CDRNLinkStats stats;
        end.sender.AddStats( stats );
        ASSERT_TRUE( 1 == stats.m_messagesResent );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: when more packets in a row are lost than a header reaches back, they go again while others keep arriving" )
    try
    {
        CPath path;
        for ( UInt32 e=0; e<2; ++e )
        {
            path.lines[ e ].Configure( 2500000, 10000, 262144, 0 );
            DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 2000000 );
            plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
            REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
        }
        CPathEnd& sender = path.ends[ 0 ];

        // far enough apart for the peer to know that each acknowledgement of it arrived: all is told when the loss begins
        for ( UInt32 ms=0; ms<400; ++ms )
        {
            if ( 0 == ms % 100 )
                ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 50 ) );
            path.Step();
        }
        path.lines[ 0 ].Configure( 2500000, 10000, 262144, 1 );
        for ( UInt32 i=0; i<80; ++i )
            ASSERT_TRUE( sender.QueueFile( 1, 1050 ) );
        UInt32 steps = 0;
        while ( sender.sender.HasQueuedOutput() && steps < 100 )
        {
            path.Step();
            ++steps;
        }
        const UInt32 lost = (UInt32) path.lines[ 0 ].GetStats( 0 ).packetsLost;
        ASSERT_TRUE( lost > 64 && steps < 100 );
        path.lines[ 0 ].Configure( 2500000, 10000, 262144, 0 );
        for ( UInt32 ms=0; ms<300; ++ms )
        {
            if ( 0 == ms % 10 )
                ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 50 ) );
            path.Step();
        }
        ASSERT_TRUE( 80 == path.ends[ 1 ].Count( 1 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a packet that the link could not send goes again at once, and which packets ask for an acknowledgement is told" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 100 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ASSERT_TRUE( end.sender.IsLastAckWanted() );
        ASSERT_TRUE( 0 == end.BuildAll() );
        end.sender.OnPacketNotSent( end.now, 0 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( 1 == opcodes.size() && 1 == opcodes[ 0 ] );
        end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 2, 100 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ASSERT_FALSE( end.sender.IsLastAckWanted() );
        ASSERT_FALSE( end.sender.RequestSizeTest( 1400 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSenderPeer( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: the wait that the peer announces is no reason for a probe" )
    try
    {
        UInt64 due[ 2 ] = { 0, 0 };
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CPathEnd end;
            REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            end.receiver.peerAckWait = 0 == kind ? 5000 : 105000;
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;

            // a round trip of 20 ms first
            for ( UInt32 i=1; i<=10; ++i )
            {
                end.now = i * 30000;
                end.sender.Tick( end.now );
                end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 );
                REQUIRE_TRUE( end.Build( packet, packetSize ) );
                if ( 10 == i )
                    break;
                DRN::CDRNPacketHeader header;
                header.ackSequence = end.sender.GetLastSequence();
                end.now += 20000;
                ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
            }
            due[ kind ] = end.sender.GetNextTime( end.now ) - end.now;
        }
        ASSERT_TRUE( due[ 0 ] >= 20000 && due[ 0 ] < 100000 );
        ASSERT_TRUE( due[ 1 ] > 120000 && due[ 1 ] < 250000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a peer without ranges is asked for an acknowledgement when unreliable messages had to wait" )
    try
    {
        CPathEnd end;
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 20000 );
        plan.m_leastLatencyBytesPerSecond = 0;
        REQUIRE_TRUE( end.Start( plan ) );
        end.now = 1000;
        end.sender.Tick( end.now );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        UInt32 packets = 0;
        end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 1, 900 );
        for ( ; packets < 100 && end.Build( packet, packetSize ); ++packets )
        {
            ASSERT_FALSE( end.sender.IsLastAckWanted() );
            end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 1, 900 );
        }
        ASSERT_TRUE( packets > 0 && packets < 100 );
        end.now += 100000;
        end.sender.Tick( end.now );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ASSERT_TRUE( end.sender.IsLastAckWanted() );
        GUCEF::vector< UInt32 > opcodes;
        ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( 2 == opcodes.size() && 1 == opcodes[ 0 ] && DRN::DRN_LINK_ECHO == opcodes[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: files that wait for acknowledgements leave room in the window of the lane for other messages" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNFixedController::ControllerName, 1000000000 ) ) );
        for ( UInt32 i=0; i<1500; ++i )
            end.QueueFile( 1, 100 );
        for ( UInt32 i=0; i<20; ++i )
        {
            end.now += 1000;
            end.sender.Tick( end.now );
            end.BuildAll();
        }
        ASSERT_TRUE( end.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) > 0 );
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 100 );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( 1 == opcodes.size() && 2 == opcodes[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: after a while without any acknowledgement the rate starts again from below, and everything arrives" )
    try
    {
        CPath path;
        for ( UInt32 e=0; e<2; ++e )
        {
            path.lines[ e ].Configure( 2500000, 10000, 65536, 0 );
            path.lines[ e ].SetSeed( 7 + e );
            REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        }
        for ( UInt32 i=0; i<6000; ++i )
            path.ends[ 0 ].QueueFile( 1 );
        for ( UInt32 i=0; i<1500; ++i )
            path.Step();
        UInt64 before = path.ends[ 0 ].sender.GetSendRate( path.now );
        path.lines[ 0 ].Configure( 2500000, 10000, 65536, 1 );
        for ( UInt32 i=0; i<2000; ++i )
            path.Step();
        UInt64 during = path.ends[ 0 ].sender.GetSendRate( path.now );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Rate before and after 2 s in which nothing arrives: " << before << ", " << during );
        ASSERT_TRUE( before > 1500000 && during < before / 2 );
        path.lines[ 0 ].Configure( 2500000, 10000, 65536, 0 );
        for ( UInt32 i=0; i<5000 && path.ends[ 1 ].messages.size() < 6000; ++i )
            path.Step();
        ASSERT_TRUE( 6000 == path.ends[ 1 ].messages.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** @return the messages of this opcode that arrived within the last second */
static UInt32
CountRecent( const CPath& path, UInt32 opcode )
{GUCEF_TRACE;

    UInt32 count = 0;
    const TPathMessages& messages = path.ends[ 1 ].messages;
    for ( size_t i=0; i<messages.size(); ++i )
        if ( opcode == messages[ i ].opcode && messages[ i ].time + 1000000 > path.now )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static void
TestLeastRate( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: messages other than files have a least rate that ends while much is lost, and comes back" )
    try
    {
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            // the controller allows next to nothing
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 1000 );
                plan.m_leastLatencyBytesPerSecond = 0 == kind ? 20000 : 0;
                path.lines[ e ].Configure( 1250000, 10000, 65536, 0 );
                path.lines[ e ].SetSeed( 3 + e );
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
            }
            for ( UInt32 i=0; i<20; ++i )
                path.ends[ 0 ].QueueFile( 1 );
            UInt32 before = 0, during = 0, after = 0;
            for ( UInt32 i=0; i<40000; ++i )
            {
                // 30 kB/s, more than the least rate
                if ( 0 == i % 10 )
                    path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 7, 300 );
                if ( 0 == i % 100 )
                    path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 8, 20 );
                if ( 5000 == i )
                {
                    before = CountRecent( path, 7 );
                    path.lines[ 0 ].Configure( 1250000, 10000, 65536, 0.5 );
                }
                if ( 20000 == i )
                {
                    during = CountRecent( path, 7 );
                    path.lines[ 0 ].Configure( 1250000, 10000, 65536, 0 );
                }
                path.Step();
            }
            after = CountRecent( path, 7 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Messages of 300 bytes per second with a controller that gives 1000 bytes: " << before << ", with half of the packets lost " << during << ", without loss again " << after );
            if ( 0 == kind )
            {
                ASSERT_TRUE( before >= 40 && before <= 70 );
                ASSERT_TRUE( during <= 5 );
                ASSERT_TRUE( after >= 40 );
            }
            else
                ASSERT_TRUE( before <= 4 && after <= 4 );

            // no part of it for files, and what was dropped for its age is counted
            ASSERT_TRUE( path.ends[ 1 ].Count( 1 ) <= 20 );
            ASSERT_TRUE( path.ends[ 0 ].sender.GetExpiredMessageCount() > 500 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: an unreliable message that cannot leave is dropped after a quarter of a second, a reliable one never" )
    try
    {
        CPathEnd end;
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 100 );
        plan.m_leastLatencyBytesPerSecond = 0;
        REQUIRE_TRUE( end.Start( plan ) );
        end.now = 1000;
        end.sender.Tick( end.now );
        while ( end.sender.GetSendAllowance( end.now, DRN::DRN_SENDCLASS_STATE ) > 0 )
        {
            end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 1, 1000 );
            REQUIRE_TRUE( end.BuildAll() > 0 );
        }
        end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 2, 1000 );
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 3, 1000 );
        ASSERT_TRUE( 0 == end.BuildAll() );
        end.now += 1000;
        end.sender.Tick( end.now );
        end.now += 250000;
        end.sender.Tick( end.now );
        ASSERT_TRUE( 0 == end.sender.GetExpiredMessageCount() && end.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_STATE ) > 1000 );
        end.now += 1000;
        end.sender.Tick( end.now );
        ASSERT_TRUE( 1 == end.sender.GetExpiredMessageCount() && 0 == end.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_STATE ) );
        ASSERT_TRUE( end.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_INTERACTIVE ) > 1000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSenderLimits( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: the node and a shared budget limit the rate" )
    try
    {
        CPathEnd end;
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 1000000 );
        REQUIRE_TRUE( end.Start( plan ) );
        ASSERT_TRUE( 1000000 == end.sender.GetSendRate( 0 ) );
        end.sender.SetMaxSendRate( 300000 );
        ASSERT_TRUE( 300000 == end.sender.GetSendRate( 0 ) );
        end.sender.SetMaxSendRate( DRN::DRN_UNLIMITED );

        DRN::CDRNPathBudget budget;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNFixedController() );
        plan.m_fixedBytesPerSecond = 200000;
        controller->Start( 0, plan );
        budget.Reset( controller );
        UInt32 first = budget.AddConnection( 0, DRN::DRN_UNLIMITED, 25000, true );
        UInt32 second = budget.AddConnection( 1, DRN::DRN_UNLIMITED, 25000, true );
        end.sender.SetPathBudget( &budget, second );
        ASSERT_TRUE( 200000 == end.sender.GetSendRate( 0 ) );

        // acknowledgements of the peer are wanted quickly while the first one sends
        end.now = 1000;
        end.sender.Tick( end.now );
        budget.SetActive( first, end.now, true );
        budget.OnPacketSent( first, end.now, 1000, 1000, false );
        end.QueueFile( 1 );
        end.sender.Tick( end.now );
        ASSERT_TRUE( budget.IsBehindOthers( second ) && !budget.IsBehindOthers( first ) );
        ASSERT_TRUE( end.receiver.isUrgent );
        end.sender.SetPathBudget( GUCEF_NULL, 0 );
        ASSERT_TRUE( 1000000 == end.sender.GetSendRate( 0 ) );
        end.sender.Tick( end.now );
        ASSERT_FALSE( end.receiver.isUrgent );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: it stays below the messages and bytes per second that the peer accepts, and comes close to them" )
    try
    {
        // limits by the peer's own count: a second worth at once and its rate after that
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            CPath path;
            DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
            if ( 0 == kind )
                plan.m_peerMessagesPerSecond = 2000;
            else
                plan.m_peerBytesPerSecond = 500000;
            plan.m_transportIsReliable = 2 == kind;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 0, 10000, 65536, 0 );
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
            }
            DRN::CDRNPolicyLimits limits;
            limits.m_maxMessagesPerSecond = plan.m_peerMessagesPerSecond;
            limits.m_maxBytesPerSecond = plan.m_peerBytesPerSecond;
            DRN::CDRNLinkMonitor monitor;
            monitor.Reset( limits, DRN::CDRNAnomalyThresholds(), path.now );
            const UInt64 start = path.now;
            UInt32 above = 0;
            UInt32 messagesBefore = 0;
            UInt64 bytes = 0;
            for ( UInt32 i=0; i<10000; ++i )
            {
                path.now += 1000;
                CPathEnd& from = path.ends[ 0 ];
                CPathEnd& to = path.ends[ 1 ];
                from.now = to.now = path.now;
                while ( from.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 200000 )
                    from.QueueFile( 1, 0 == kind ? 100 : 1000 );
                if ( 0 == i % 5 )
                {
                    from.sender.Tick( path.now );
                    from.sender.OnTransportQueue( path.now, 0 );
                    const UInt8* packet = GUCEF_NULL;
                    UInt32 packetSize = 0;
                    while ( from.Build( packet, packetSize ) )
                        path.lines[ 0 ].Send( path.now, 0, packet, packetSize );
                    to.sender.Tick( path.now );
                    to.receiver.EndPass( path.now, to );
                    while ( to.Build( packet, packetSize ) )
                        path.lines[ 1 ].Send( path.now, 0, packet, packetSize );
                }
                const CSimulatedPacket* packet = GUCEF_NULL;
                while ( GUCEF_NULL != ( packet = path.lines[ 1 ].Receive( path.now ) ) )
                    from.Take( packet->GetData(), packet->GetSize() );
                while ( GUCEF_NULL != ( packet = path.lines[ 0 ].Receive( path.now ) ) )
                {
                    DRN::TDRNLinkAnomalyKind exceeded = DRN::DRN_ANOMALY_NONE;
                    if ( !monitor.MayReceive( path.now, exceeded ) )
                        ++above;
                    to.Take( packet->GetData(), packet->GetSize() );
                    bytes += packet->GetSize();
                    monitor.OnReceived( packet->GetSize(), (UInt32) to.messages.size() - messagesBefore );
                    messagesBefore = (UInt32) to.messages.size();
                }
            }
            UInt64 perSecond = ( 0 == kind ? path.ends[ 1 ].messages.size() : bytes ) * 1000000 / ( path.now - start );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Per second against a peer with a limit: " << perSecond << ", packets above it " << above );
            ASSERT_TRUE( 0 == above );
            ASSERT_TRUE( perSecond > ( 0 == kind ? 1700u : 420000u ) && perSecond < ( 0 == kind ? 2000u : 500000u ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: the peer never has more unfinished messages, or bytes of them, than it accepts" )
    try
    {
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                plan.m_peerFragmentGroups = 0 == kind ? 8 : 0;
                plan.m_peerFragmentBytes = 0 == kind ? 0 : 40000;
                path.lines[ e ].Configure( 6250000, 20000, 200000, 0.05 );
                path.lines[ e ].SetSeed( 21 + e );
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
                path.ends[ e ].receiver.SetReceiveLimits( 0, plan.m_peerFragmentGroups, plan.m_peerFragmentBytes );
            }
            for ( UInt32 i=0; i<300; ++i )
            {
                path.ends[ 0 ].QueueFile( 1, 5000 );
                path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 3000 );
                path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 3, 4000 );
            }
            UInt64 end = path.now + 60000000;
            while ( path.ends[ 1 ].messages.size() < 900 && path.now < end )
                path.Step();
            ASSERT_TRUE( 0 == path.ends[ 1 ].overLimit && 0 == path.ends[ 1 ].closedFor );
            ASSERT_TRUE( 900 == path.ends[ 1 ].messages.size() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: messages in parts fill a long path to a peer with the default limits, and one of an older version gets no more than it takes" )
    try
    {
        for ( UInt32 kind=0; kind<4; ++kind )
        {
            const bool isOlder = 0 != ( kind & 1 );
            const DRN::CDRNPolicyLimits limits;
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                if ( !isOlder )
                    plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
                plan.m_peerFragmentGroups = limits.GetPeerFragmentGroups( !isOlder );
                plan.m_peerFragmentBytes = limits.m_maxFragmentBytes;
                path.lines[ e ].Configure( 12500000, 50000, 625000, kind < 2 ? 0 : 0.002 );
                path.lines[ e ].SetSeed( 31 + e );
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
                path.ends[ e ].receiver.SetReceiveLimits( 0, isOlder ? 64 : limits.m_maxFragmentGroups, limits.m_maxFragmentBytes );
            }
            UInt32 most = 0;
            UInt32 before = 0;
            for ( UInt32 ms=0; ms<6000; ++ms )
            {
                while ( path.ends[ 0 ].sender.GetKeptBytes() < 4000000 )
                    ASSERT_TRUE( path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 8000 ) );
                path.Step();
                if ( path.ends[ 1 ].receiver.GetOpenFragmentGroups() > most )
                    most = path.ends[ 1 ].receiver.GetOpenFragmentGroups();
                if ( 2000 == ms )
                    before = path.ends[ 1 ].Count( 1 );
            }
            const UInt32 bytesPerSecond = ( path.ends[ 1 ].Count( 1 ) - before ) * 2000;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Messages of 8000 bytes over 100 Mbit/s with 100 ms" << ( isOlder ? ", older peer" : "" ) << ( kind < 2 ? "" : ", loss" ) << ": " << bytesPerSecond << " bytes/s, at most " << most << " unfinished" );
            ASSERT_TRUE( 0 == path.ends[ 1 ].overLimit && 0 == path.ends[ 0 ].closedFor && 0 == path.ends[ 1 ].closedFor );
            ASSERT_TRUE( bytesPerSecond > ( isOlder ? ( kind < 2 ? 3500000u : 2400000u ) : ( kind < 2 ? 8000000u : 4500000u ) ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: with the limits that a policy proposes for 1 Gbit/s it sends as fast as without limits" )
    try
    {
        static const UInt32 Sizes[] = { 1000, 8000 };
        for ( UInt32 i=0; i<2; ++i )
        {
            UInt64 rates[ 3 ] = { 0, 0, 0 };
            for ( UInt32 kind=0; kind<3; ++kind )
            {
                DRN::CDRNSecurityPolicy policy;
                if ( 1 == kind )
                    ASSERT_TRUE( policy.SetLimitsForReceiveRate( 125000000 ) );
                CPath path;
                for ( UInt32 e=0; e<2; ++e )
                {
                    DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                    plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
                    if ( kind < 2 )
                    {
                        plan.m_peerMessagesPerSecond = policy.m_limits.m_maxMessagesPerSecond;
                        plan.m_peerBytesPerSecond = policy.m_limits.m_maxBytesPerSecond;
                    }
                    path.lines[ e ].Configure( 125000000, 500, 1000000, 0 );
                    REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
                }
                UInt64 before = 0;
                for ( UInt32 ms=0; ms<1000; ++ms )
                {
                    while ( path.ends[ 0 ].sender.GetKeptBytes() < 2000000 )
                        ASSERT_TRUE( path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, Sizes[ i ] ) );
                    path.Step();
                    if ( 500 == ms )
                        before = path.ends[ 1 ].messages.size();
                }
                rates[ kind ] = ( path.ends[ 1 ].messages.size() - before ) * 2 * Sizes[ i ];
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Messages of " << Sizes[ i ] << " bytes over 1 Gbit/s: " << rates[ 0 ] << " bytes/s with the default limits, " << rates[ 1 ] << " with those for the rate, " << rates[ 2 ] << " without" );
            ASSERT_TRUE( rates[ 1 ] >= rates[ 2 ] * 98 / 100 && rates[ 0 ] < rates[ 1 ] * 3 / 4 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: on a stream little waits in the transport, so that a small message goes before a file" )
    try
    {
        CPathEnd end;
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNTransportController::ControllerName );
        plan.m_transportIsReliable = true;
        plan.m_maxPacketSize = 0;
        REQUIRE_TRUE( end.Start( plan ) );
        end.now = 1000;
        for ( UInt32 i=0; i<1000; ++i )
            ASSERT_TRUE( end.QueueFile( 1, 1000 ) );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        UInt32 bytes = 0;
        while ( bytes < 2000000 && end.Build( packet, packetSize ) )
            bytes += packetSize;
        ASSERT_TRUE( bytes > 16000 && bytes < 200000 );
        ASSERT_TRUE( 0 == end.sender.GetSendAllowance( end.now, DRN::DRN_SENDCLASS_BACKGROUND ) );
        ASSERT_TRUE( end.sender.HasQueuedOutput() );

        // nothing more until the transport has room, and then what is urgent
        end.now += 1000;
        end.sender.OnTransportQueue( end.now, bytes );
        ASSERT_FALSE( end.Build( packet, packetSize ) );
        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 100 );
        end.now += 1000;
        end.sender.OnTransportQueue( end.now, 0 );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        GUCEF::vector< UInt32 > opcodes;
        ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( !opcodes.empty() && 2 == opcodes[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: the controller \"none\" gives every machinery the sender without rate control" )
    try
    {
        static const char* Machineries[] = { "balanced", "latency", "throughput" };
        for ( UInt32 i=0; i<3; ++i )
        {
            DRN::CIDRNMachineryPtr machinery( DRN::CDRNGlobal::Instance()->GetMachineryFactory().Create( Machineries[ i ] ) );
            REQUIRE_TRUE( !machinery.IsNULL() );
            DRN::CIDRNLinkSenderPtr with = machinery->CreateLinkSender( PathPlan( DRN::CDRNModelController::ControllerName ) );
            DRN::CIDRNLinkSenderPtr without = machinery->CreateLinkSender( PathPlan( DRN::CDRNNoController::ControllerName ) );
            ASSERT_TRUE( GUCEF_NULL != dynamic_cast< DRN::CDRNBalancedLinkSender* >( with.GetPointerAlways() ) );
            ASSERT_TRUE( GUCEF_NULL != dynamic_cast< DRN::CDRNUnpacedLinkSender* >( without.GetPointerAlways() ) );
        }
        CPathEnd end;
        ASSERT_FALSE( end.Start( PathPlan( "there is no such controller" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** What an application sees of its messages while it keeps a backlog of reliable ones in the same send class */
class CBacklogFigures
{
    public:

    UInt64 stateAge;            /**< of 99 of 100 */
    UInt64 stateGap;            /**< the longest time without state */
    UInt64 eventAge;
    UInt32 states;
    UInt32 events;
    UInt32 backlogBytes;        /**< arrived per second */

    CBacklogFigures( void ) : stateAge( 0 ), stateGap( 0 ), eventAge( 0 ), states( 0 ), events( 0 ), backlogBytes( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/** @param statesPerSend how many messages of 200 bytes the application sends 60 times a second */
static CBacklogFigures
RunBesideBacklog( UInt64 bytesPerSecond, UInt32 delayUs, Float64 loss, UInt32 statesPerSend )
{GUCEF_TRACE;

    static const UInt32 Seconds = 8;
    CPath path;
    for ( UInt32 e=0; e<2; ++e )
    {
        path.lines[ e ].Configure( bytesPerSecond, delayUs, 131072, loss );
        path.lines[ e ].SetSeed( 21 + e );
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
        plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
        REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
    }
    CPathEnd& sender = path.ends[ 0 ];
    for ( UInt32 i=0; i<Seconds * 1000; ++i )
    {
        while ( sender.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_INTERACTIVE ) < 2000000 )
            sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 1000 );
        if ( 0 == i % 1000 )
            sender.Queue( DRN::DRN_SENDCLASS_CONTROL, DRN::DRN_LANE_RELIABLE_ORDERED, 4, 20 );      // a link has some of its own as well
        for ( UInt32 n=0; 0 == i % 16 && n<statesPerSend; ++n )
            sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_UNRELIABLE, 2, 200 );
        if ( 0 == i % 100 )
            sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 3, 60 );
        path.Step();
    }

    CBacklogFigures figures;
    const CPathEnd& receiver = path.ends[ 1 ];
    figures.stateAge = receiver.GetAge( 2, 1000000 );
    figures.eventAge = receiver.GetAge( 3, 1000000 );
    figures.states = receiver.Count( 2 );
    figures.events = receiver.Count( 3 );
    figures.backlogBytes = receiver.Count( 1 ) * 1000 / Seconds;
    UInt64 last = 0;
    for ( size_t i=0; i<receiver.messages.size(); ++i )
    {
        if ( 2 != receiver.messages[ i ].opcode )
            continue;
        const UInt64 gap = receiver.messages[ i ].time - last;
        figures.stateGap = gap > figures.stateGap ? gap : figures.stateGap;
        last = receiver.messages[ i ].time;
    }
    figures.stateGap = path.now - last > figures.stateGap ? path.now - last : figures.stateGap;
    ASSERT_TRUE( 0 == path.ends[ 0 ].closedFor && 0 == path.ends[ 1 ].closedFor );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Beside a reliable backlog of its class, " << bytesPerSecond << " bytes/s, " << delayUs << " us one way, loss " << loss << ": state " << figures.states << " messages, " <<
               figures.stateAge << " us (99 of 100), longest gap " << figures.stateGap << " us, events " << figures.events << ", " << figures.eventAge << " us, backlog " << figures.backlogBytes << " bytes/s" );
    return figures;
}

/*-------------------------------------------------------------------------*/

static void
TestSenderShares( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: state and events go on beside any reliable backlog of the same send class, which goes on too" )
    try
    {
        static const UInt64 Rates[] = { 625000, 2500000, 12500000 };
        for ( UInt32 i=0; i<6; ++i )
        {
            const UInt64 rate = Rates[ i / 2 ];
            const bool isLossy = 0 != i % 2;
            CBacklogFigures figures = RunBesideBacklog( rate, 30000, isLossy ? 0.01 : 0, 1 );
            ASSERT_TRUE( figures.states >= ( isLossy ? 480u : 494u ) && figures.stateAge < 80000 && figures.stateGap < 200000 );
            ASSERT_TRUE( figures.events >= 78 && figures.eventAge < ( isLossy ? 250000u : 90000u ) );

            // without loss the lane window is what a long fast path leaves it
            const UInt64 least = rate / 2 < 5000000 ? rate / 2 : 5000000;
            ASSERT_TRUE( figures.backlogBytes > least );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: when more state comes than can leave, what arrives is recent, and the reliable messages of its class keep their share" )
    try
    {
        // 10 Mbit/s of state for a line of 5
        CBacklogFigures figures = RunBesideBacklog( 625000, 30000, 0, 100 );
        ASSERT_TRUE( figures.stateAge < 150000 && figures.stateGap < 150000 );
        ASSERT_TRUE( figures.backlogBytes > 150000 && figures.backlogBytes < 350000 && figures.states > 6000 );
        ASSERT_TRUE( figures.events >= 78 && figures.eventAge < 90000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: while there is room for all, messages of a class go in the order in which they were queued, whatever their lanes" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        static const UInt8 Lanes[] = { DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_LANE_UNRELIABLE, DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_LANE_UNRELIABLE, DRN::DRN_LANE_RELIABLE_ORDERED };
        for ( UInt32 i=0; i<6; ++i )
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, Lanes[ i ], i, 100 ) );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ReadOpcodes( packet, packetSize, opcodes );
        ASSERT_TRUE( 6 == opcodes.size() );
        for ( UInt32 i=0; i<opcodes.size(); ++i )
            ASSERT_TRUE( i == opcodes[ i ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: an unreliable message leaves however far the passes of the application are apart" )
    try
    {
        static const UInt32 Passes[] = { 100000, 300000, 1000000 };
        for ( UInt32 i=0; i<3; ++i )
        {
            CPathEnd end;
            REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            UInt32 packets = 0;
            for ( UInt32 n=0; n<20; ++n )
            {
                end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 1, 100 );
                end.now += Passes[ i ];
                end.sender.Tick( end.now );
                packets += end.BuildAll();
            }
            ASSERT_TRUE( 20 == packets && 0 == end.sender.GetExpiredMessageCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: the limits that are set hold for the least rate too, and with 0 no message leaves" )
    try
    {
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            CPathEnd end;
            DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
            if ( 0 == kind )
                plan.m_maxBytesPerSecond = 5000;
            REQUIRE_TRUE( end.Start( plan ) );
            UInt64 bytes = 0;
            for ( UInt32 ms=0; ms<20000; ms+=5 )
            {
                end.now += 5000;
                if ( 0 != kind )
                    end.sender.SetMaxSendRate( 1 == kind ? 5000 : 0 );
                if ( 0 == ms % 20 )
                    end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 1, 400 );
                end.sender.Tick( end.now );
                const UInt8* packet = GUCEF_NULL;
                UInt32 packetSize = 0;
                while ( end.Build( packet, packetSize ) )
                {
                    if ( ms >= 5000 )
                        bytes += packetSize + plan.m_packetOverhead;
                    DRN::CDRNPacketHeader header;
                    header.ackSequence = end.sender.GetLastSequence();
                    ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
                }
            }
            ASSERT_TRUE( bytes / 15 <= ( 2 == kind ? 0u : 5500u ) && ( 2 == kind || bytes / 15 > 4000 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: the memory of a burst is given back, except for what a full path needs" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNFixedController::ControllerName, 1000000000 ) ) );
        static const UInt32 Bursts[] = { 20000, 1500, 20000 };
        UInt32 allocations[ 3 ] = { 0, 0, 0 };
        for ( UInt32 round=0; round<3; ++round )
        {
            if ( IsAllocationCountingAvailable() )
                StartAllocationCounting();
            for ( UInt32 i=0; i<Bursts[ round ]; ++i )
                ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 1500 ) );
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            while ( 0 != end.sender.GetUnackedCount() && end.now < 60000000 )
            {
                end.now += 1000;
                end.sender.Tick( end.now );
                while ( end.Build( packet, packetSize ) )
                {
                    DRN::CDRNPacketHeader header;
                    header.ackSequence = end.sender.GetLastSequence();
                    ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
                }
            }
            if ( IsAllocationCountingAvailable() )
                allocations[ round ] = StopAllocationCounting();
            ASSERT_TRUE( 0 == end.sender.GetUnackedCount() );
        }
        if ( IsAllocationCountingAvailable() )
        {
            // what was given back is allocated once more
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Allocations for bursts of 20000, 1500 and 20000 messages: " << allocations[ 0 ] << ", " << allocations[ 1 ] << ", " << allocations[ 2 ] );
            ASSERT_TRUE( allocations[ 1 ] < 100 && allocations[ 2 ] > 15000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOrderedBacklog( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: a control message behind files on the ordered lane does not let them leave under the least rate" )
    try
    {
        // the controller allows next to nothing
        UInt32 packets[ 2 ];
        for ( UInt32 hasControl=0; hasControl<2; ++hasControl )
        {
            CPathEnd end;
            DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNFixedController::ControllerName, 1000 );
            plan.m_leastLatencyBytesPerSecond = 20000;
            REQUIRE_TRUE( end.Start( plan ) );
            end.now = 1000;
            for ( UInt32 i=0; i<200; ++i )
                ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_BACKGROUND, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 1000 ) );
            if ( 0 != hasControl )
                ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_CONTROL, DRN::DRN_LANE_RELIABLE_ORDERED, 2, 20 ) );
            packets[ hasControl ] = 0;
            for ( UInt32 i=0; i<100; ++i )
            {
                end.now += 1000;
                end.sender.Tick( end.now );
                packets[ hasControl ] += end.BuildAll();
            }
        }
        ASSERT_TRUE( packets[ 0 ] <= 20 && packets[ 0 ] == packets[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: files on the ordered lane fill the line without a burst when control messages wait behind them, and events pass" )
    try
    {
        static const UInt64 Rates[] = { 125000, 625000, 2500000 };
        for ( UInt32 i=0; i<6; ++i )
        {
            const UInt64 rate = Rates[ i / 2 ];
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( rate, 20000, 32768, 0 );
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                plan.m_features = 0 != i % 2 ? DRN::DRN_FEATURE_ACK_RANGES : 0;
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
            }
            CPathEnd& sender = path.ends[ 0 ];
            UInt64 most = 0;
            UInt64 sentBefore = 0;
            UInt64 droppedAtFirst = 0;
            for ( UInt32 ms=0; ms<10000; ++ms )
            {
                while ( sender.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < rate / 2 )
                    REQUIRE_TRUE( sender.Queue( DRN::DRN_SENDCLASS_BACKGROUND, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 1000 ) );
                if ( 0 == ms % 1000 )
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_CONTROL, DRN::DRN_LANE_RELIABLE_ORDERED, 2, 20 ) );
                if ( 0 == ms % 100 )
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 3, 60 ) );
                path.Step();
                if ( 3000 == ms )
                    droppedAtFirst = path.lines[ 0 ].GetStats( 0 ).packetsDropped;
                if ( 9 == ms % 10 )
                {
                    const UInt64 sent = path.lines[ 0 ].GetStats( 0 ).bytesSent;
                    most = ms > 3000 && sent - sentBefore > most ? sent - sentBefore : most;
                    sentBefore = sent;
                }
            }
            const UInt64 dropped = path.lines[ 0 ].GetStats( 0 ).packetsDropped - droppedAtFirst;
            const CPathEnd& receiver = path.ends[ 1 ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Files on the ordered lane with control messages, " << rate << " bytes/s: " << receiver.Count( 1 ) * 100 << " bytes/s, at most " << most << " bytes in 10 ms, " << dropped <<
                       " packets dropped, control " << receiver.GetAge( 2 ) << " us, events " << receiver.GetAge( 3 ) << " us" );
            ASSERT_TRUE( most < 6000 + rate * 3 / 100 );
            ASSERT_TRUE( dropped < 50 );
            ASSERT_TRUE( receiver.Count( 1 ) * 100 > rate * 7 / 10 );
            ASSERT_TRUE( receiver.Count( 2 ) >= 8 && receiver.GetAge( 2 ) < 2500000 );
            ASSERT_TRUE( receiver.Count( 3 ) >= 97 && receiver.GetAge( 3 ) < 200000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: files on the ordered lane do not hold up a stream while a control message waits behind them" )
    try
    {
        for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
        {
            static const UInt64 Rate = 125000;
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( Rate, 20000, 32768, 0 );
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                plan.m_features = 0 != hasRanges ? DRN::DRN_FEATURE_ACK_RANGES : 0;
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
            }
            CPathEnd& sender = path.ends[ 0 ];
            for ( UInt32 ms=0; ms<8000; ++ms )
            {
                while ( sender.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 2 * Rate )
                    REQUIRE_TRUE( sender.Queue( DRN::DRN_SENDCLASS_BACKGROUND, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 1000 ) );
                if ( 100 == ms % 2000 )
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_CONTROL, DRN::DRN_LANE_RELIABLE_ORDERED, 2, 20 ) );
                if ( 0 == ms % 100 )
                    ASSERT_TRUE( sender.QueueStream( 3, 360 ) );
                path.Step();
            }
            const CPathEnd& receiver = path.ends[ 1 ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "A stream beside files on the ordered lane" << ( 0 != hasRanges ? " with ranges" : "" ) << ": " << receiver.Count( 3 ) << " of 80, " << receiver.GetAge( 3 ) <<
                       " us, files " << receiver.Count( 1 ) / 8 << " kB/s, control " << receiver.Count( 2 ) << " of 4" );
            ASSERT_TRUE( receiver.Count( 3 ) >= 77 && receiver.GetAge( 3 ) < 150000 );
            ASSERT_TRUE( receiver.Count( 1 ) * 1000 / 8 > Rate * 7 / 10 );
            ASSERT_TRUE( receiver.Count( 2 ) >= 2 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSenderPublic( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: public messages reach the rate that the path carries, though nobody acknowledges their packets" )
    try
    {
        // 12 Mbit/s of messages on a line of 100, and on one of 5 that carries less, with a few reliable messages beside them and without
        for ( UInt32 i=0; i<8; ++i )
        {
            const bool isAlone = i >= 4;
            const UInt8 packetKind = i % 4 < 2 ? (UInt8) DRN::DRN_PACKETKIND_PLAIN : (UInt8) DRN::DRN_PACKETKIND_MAC;
            const bool isSlow = 0 != i % 2;
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( isSlow ? 625000 : 12500000, 20000, 65536, 0 );
                REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            }
            for ( UInt32 n=0; n<10000; ++n )
            {
                for ( UInt32 m=0; m<3 && 0 == n % 2; ++m )
                    ASSERT_TRUE( path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 1, 1000, packetKind ) );
                if ( 0 == n % 100 && !isAlone )
                    ASSERT_TRUE( path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 60 ) );
                path.Step();
            }
            const UInt32 arrived = path.ends[ 1 ].Count( 1 );
            const UInt64 age = path.ends[ 1 ].GetAge( 1, 1000000 );
            const UInt64 queue = path.lines[ 0 ].TakeMaxQueueDelay();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Public messages in packets of kind " << (UInt32) packetKind << ( isAlone ? " alone" : " beside others" ) << ( isSlow ? " on 5 Mbit/s: " : " on 100 Mbit/s: " ) << arrived << " of 15000, " << age << " us (99 of 100), longest queue " << queue << " us" );
            ASSERT_TRUE( ( isAlone || path.ends[ 1 ].Count( 2 ) >= 98 ) && 0 == path.ends[ 1 ].closedFor );
            if ( isSlow )
                ASSERT_TRUE( arrived > 3600 && queue < 105000 );
            else
                ASSERT_TRUE( arrived > 14700 && age < 30000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSenderRefusals( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: what a channel refuses for its size holds up nothing else, and goes when the channel takes it again" )
    try
    {
        // told: the application's own size for the channel, or the one that the refusal tells
        for ( UInt32 told=0; told<2; ++told )
        {
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 2500000, 10000, 65536, 0 );
                REQUIRE_TRUE( path.ends[ e ].Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            }
            CPathEnd& sender = path.ends[ 0 ];
            for ( UInt32 i=0; i<200; ++i )
                path.Step();

            // three that left at the old size and are lost, and one that is refused before it ever left
            path.lines[ 0 ].Configure( 2500000, 10000, 65536, 1 );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 100, 1050 ) );
            path.Step();
            for ( UInt32 i=0; i<5; ++i )
                path.Step();
            path.lines[ 0 ].Configure( 2500000, 10000, 65536, 0 );
            path.takes = 900;
            if ( 0 != told )
                sender.sender.SetMaxPacketSize( 900 );
            ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 101, 1050 ) );
            for ( UInt32 i=0; i<10000; ++i )
            {
                if ( 0 == i % 20 )
                {
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 102, 50 ) );
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 103, 50 ) );
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 104, 100 ) );
                }
                path.Step();
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Behind messages that are too large for the channel: " << path.ends[ 1 ].Count( 102 ) << " and " << path.ends[ 1 ].Count( 103 ) << " of 500, " << path.refused << " packets refused" );
            ASSERT_TRUE( path.ends[ 1 ].Count( 102 ) >= 497 && path.ends[ 1 ].Count( 103 ) >= 497 && path.ends[ 1 ].Count( 104 ) >= 497 );
            ASSERT_TRUE( 1 == path.ends[ 1 ].Count( 101 ) && 0 == path.ends[ 1 ].Count( 100 ) );
            ASSERT_TRUE( path.refused > 0 && path.refused <= 20 );
            ASSERT_TRUE( path.ends[ 1 ].GetAge( 102 ) < 40000 );

            path.takes = 0;
            for ( UInt32 i=0; i<1500; ++i )
                path.Step();
            ASSERT_TRUE( 3 == path.ends[ 1 ].Count( 100 ) && 500 == path.ends[ 1 ].Count( 102 ) && 500 == path.ends[ 1 ].Count( 103 ) );
            ASSERT_TRUE( 0 == sender.sender.GetUnackedCount() && 0 == sender.sender.GetKeptBytes() && !sender.sender.HasQueuedOutput() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: numbers that a peer took from packets without the keys end nothing and acknowledge nothing, later ones that were never sent do" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        end.sender.SetAcksAuthenticated( true );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 ) );
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        const UInt32 first = end.sender.GetLastSequence();
        DRN::CDRNPacketHeader header;
        header.ackSequence = first + 10;
        header.ackBits = 0xFFFFFFFF;
        end.now += 20000;
        ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
        ASSERT_TRUE( 1 == end.sender.GetUnackedCount() && 0 == end.sender.GetSmoothedRtt() );
        header.ackBits = 0;
        for ( UInt32 i=0; i<40; ++i )
        {
            header.ackSequence = end.sender.GetLastSequence();
            ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
            end.now += 20000;
            end.sender.Tick( end.now );
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 ) );
            REQUIRE_TRUE( end.Build( packet, packetSize ) );
        }
        ASSERT_TRUE( 1 == end.sender.GetUnackedCount() );
        header.ackSequence = end.sender.GetNextSequence() + 10;
        ASSERT_FALSE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a peer that only acknowledges packets without the keys for seconds ends the link, one that comes back to its own does not" )
    try
    {
        for ( UInt32 comesBack=0; comesBack<2; ++comesBack )
        {
            CPathEnd end;
            REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
            end.now = 1000;
            end.sender.SetAcksAuthenticated( true );
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 100 ) );
            REQUIRE_TRUE( end.Build( packet, packetSize ) );
            const UInt32 own = end.sender.GetLastSequence();
            DRN::CDRNPacketHeader header;
            UInt32 answered = 0;
            for ( UInt32 i=0; i<50; ++i )
            {
                end.now += 100000;
                header.ackSequence = 0 != comesBack && 0 == i % 15 ? own : own + 5000;
                if ( !end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) )
                    break;
                ++answered;
            }
            ASSERT_TRUE( 0 != comesBack ? 50 == answered : ( answered >= 20 && answered <= 22 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a time of a packet without the keys changes nothing of what is measured with them" )
    try
    {
        UInt32 arrived[ 2 ];
        UInt64 ages[ 2 ];
        for ( UInt32 forged=0; forged<2; ++forged )
        {
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 2500000, 10000, 65536, 0 );
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
                path.endPassUs[ e ] = 0 == e ? 33000 : 0;
            }
            CPathEnd& sender = path.ends[ 0 ];
            DRN::CDRNPacketHeader header;
            header.sendTime = 0 != forged ? (UInt64) 1 << 60 : 1000;
            ASSERT_TRUE( sender.sender.OnAcknowledged( path.now, header, GUCEF_NULL ) );
            sender.sender.SetAcksAuthenticated( true );
            for ( UInt32 ms=0; ms<5000; ++ms )
            {
                while ( sender.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 500000 )
                    ASSERT_TRUE( sender.QueueFile( 1 ) );
                if ( 0 == ms % 16 )
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 2, 200 ) );
                path.Step();
            }
            arrived[ forged ] = path.ends[ 1 ].Count( 1 );
            ages[ forged ] = path.ends[ 1 ].GetAge( 2 );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Files behind a time of a packet without the keys: " << arrived[ 0 ] << " and " << arrived[ 1 ] << " messages, state " << ages[ 0 ] << " and " << ages[ 1 ] << " us" );
        ASSERT_TRUE( arrived[ 0 ] > 5000 && ages[ 0 ] < 90000 );
        ASSERT_TRUE( arrived[ 1 ] > arrived[ 0 ] - arrived[ 0 ] / 100 && arrived[ 1 ] < arrived[ 0 ] + arrived[ 0 ] / 100 && ages[ 0 ] == ages[ 1 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: when a packet is refused for its size, the small messages that were in it go with the next one" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNModelController::ControllerName ) ) );
        end.now = 1000;
        ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 60 ) );
        ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 2, 900 ) );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        GUCEF::vector< UInt32 > opcodes;
        REQUIRE_TRUE( end.Build( packet, packetSize ) );
        ReadOpcodes( packet, packetSize, opcodes );
        REQUIRE_TRUE( 2 == opcodes.size() && packetSize > 900 );
        end.sender.OnPacketNotSent( end.now, 900 );
        bool hasLeft = false;
        for ( UInt32 i=0; i<10 && !hasLeft; ++i )
        {
            end.now += 1000;
            end.sender.Tick( end.now );
            while ( !hasLeft && end.Build( packet, packetSize ) )
            {
                ASSERT_TRUE( packetSize <= 900 );
                ReadOpcodes( packet, packetSize, opcodes );
                for ( UInt32 n=0; n<opcodes.size(); ++n )
                    hasLeft = hasLeft || 1 == opcodes[ n ];
            }
        }
        ASSERT_TRUE( hasLeft );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: acknowledgements do not hold up the messages of an end that receives much, and count for a limit that is set" )
    try
    {
        for ( UInt32 isLimited=0; isLimited<2; ++isLimited )
        {
            CPathEnd end;
            DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
            plan.m_leastLatencyBytesPerSecond = 0;
            if ( 0 != isLimited )
                plan.m_maxBytesPerSecond = 100000;
            REQUIRE_TRUE( end.Start( plan ) );
            end.now = 1000;
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            UInt32 bytes = 0;
            for ( UInt32 i=0; i<( 0 != isLimited ? 500u : 2000u ); ++i )
            {
                REQUIRE_TRUE( end.Build( packet, packetSize, true ) );
                bytes += packetSize;
            }
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 200 ) );
            UInt32 waitedMs = 0;
            while ( waitedMs < 1000 && !end.Build( packet, packetSize ) )
            {
                end.now += 1000;
                end.sender.Tick( end.now );
                ++waitedMs;
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "A message behind " << bytes << " bytes of acknowledgements" << ( 0 != isLimited ? " at a limit" : "" ) << ": " << waitedMs << " ms" );
            if ( 0 == isLimited )
                ASSERT_TRUE( 0 == waitedMs );
            else
                ASSERT_TRUE( waitedMs >= 50 && waitedMs <= 400 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: a message in parts on the ordered lane counts for the limit of the peer until all before it arrived" )
    try
    {
        // in groups, and in bytes
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CPathEnd end;
            DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
            if ( 0 == kind )
                plan.m_peerFragmentGroups = 1;
            else
                plan.m_peerFragmentBytes = 8000;
            REQUIRE_TRUE( end.Start( plan ) );
            end.now = 1000;
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 1, 50 ) );
            REQUIRE_TRUE( end.Build( packet, packetSize ) );
            const UInt32 missing = end.sender.GetLastSequence();
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_ORDERED, 2, 4000 ) );
            const UInt32 parts = end.BuildAll();
            ASSERT_TRUE( parts >= 4 );

            // the peer has all of it, but not what comes before it
            DRN::CDRNPacketHeader header;
            header.ackSequence = end.sender.GetLastSequence();
            header.ackBits = ( 1u << ( parts - 1 ) ) - 1;
            end.now += 5000;
            ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
            ASSERT_TRUE( 1 == end.sender.GetUnackedCount() );
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 3, 4000 ) );
            GUCEF::vector< UInt32 > opcodes;
            while ( end.Build( packet, packetSize ) )
            {
                ReadOpcodes( packet, packetSize, opcodes );
                ASSERT_TRUE( 1 == opcodes.size() && 1 == opcodes[ 0 ] );        // the lost one again, no other
            }
            header.ackSequence = missing == end.sender.GetLastSequence() - parts ? missing : end.sender.GetLastSequence();
            header.ackBits = 0;
            end.now += 5000;
            ASSERT_TRUE( end.sender.OnAcknowledged( end.now, header, GUCEF_NULL ) );
            ASSERT_TRUE( 4 == end.BuildAll() || end.sender.GetUnackedCount() >= 4 );
            ASSERT_FALSE( end.sender.HasQueuedOutput() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sender: when no more packets can be under way it asks for no pass before an acknowledgement or a loss is due" )
    try
    {
        CPathEnd end;
        REQUIRE_TRUE( end.Start( PathPlan( DRN::CDRNFixedController::ControllerName, 1000000000 ) ) );
        end.now = 1000;
        UInt32 packets = 0;
        for ( UInt32 i=0; i<DRN::CDRNLossRecovery::MaxInFlight + 100; ++i )
        {
            end.now += 1;
            ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 2, 20 ) );
            if ( 0 == i )
                ASSERT_TRUE( end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 1, 20 ) );
            packets += end.BuildAll();
        }
        ASSERT_TRUE( DRN::CDRNLossRecovery::MaxInFlight == packets && end.sender.HasQueuedOutput() );
        ASSERT_TRUE( end.sender.GetNextTime( end.now ) > end.now + 20000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** What a file of 10 seconds does to a path */
class CFileFigures
{
    public:

    UInt64 bytesPerSecond;      /**< in the last 8 seconds */
    UInt64 packetsBack;         /**< in all of them */
    UInt64 eventAge;            /**< of 99 of 100 */
    UInt64 toldRate;            /**< what the sender of the end that receives the file said last of its path */

    CFileFigures( void ) : bytesPerSecond( 0 ), packetsBack( 0 ), eventAge( 0 ), toldRate( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  @param isPeerTalking the end that receives the file has a small message for each picture
 *  @param longerWayBackUs from the third second on the way back takes so much longer
 */
static CFileFigures
RunFile( const DRN::CIDRNMachinery& machinery, bool hasRanges, UInt64 bytesPerSecond, UInt64 bytesPerSecondBack, Float64 loss, bool isPeerTalking, UInt32 seed, UInt32 jitterUs = 0, UInt32 longerWayBackUs = 0 )
{GUCEF_TRACE;

    DRN::CDRNPlanValues values;
    machinery.GetDefaultValues( values );
    CSimulatedJitter jitter;
    jitter.Configure( jitterUs, true );
    jitter.SetSeed( seed );
    CPath path;
    if ( 0 != jitterUs )
        path.lines[ 1 ].AddFilter( jitter );
    for ( UInt32 e=0; e<2; ++e )
    {
        const UInt64 rate = 0 == e ? bytesPerSecond : bytesPerSecondBack;
        path.lines[ e ].Configure( rate, 20000, (UInt32) ( bytesPerSecond / 20 ), loss );
        path.lines[ e ].SetSeed( seed + e );
        DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
        plan.m_features = hasRanges ? DRN::DRN_FEATURE_ACK_RANGES : 0;
        plan.m_ackDelayUs = (UInt32) values.GetNumber( DRN::DRN_PLANVALUE_ACK_DELAY_US, plan.m_ackDelayUs );
        plan.m_ackEveryPackets = (UInt32) values.GetNumber( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS, plan.m_ackEveryPackets );
        plan.m_allowedQueueUs = (UInt32) values.GetNumber( DRN::DRN_PLANVALUE_ALLOWED_QUEUE_US, plan.m_allowedQueueUs );
        REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
        path.endPassUs[ e ] = 1000;
    }
    if ( 0 != longerWayBackUs )
        path.lines[ 1 ].AddChange( path.now + 3000000, bytesPerSecondBack, 20000 + longerWayBackUs, (UInt32) ( bytesPerSecond / 20 ), loss );
    CFileFigures figures;
    UInt32 before = 0;
    for ( UInt32 ms=0; ms<10000; ++ms )
    {
        while ( path.ends[ 0 ].sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 200000 )
            path.ends[ 0 ].QueueFile( 1 );
        if ( 0 == ms % 100 )
            path.ends[ 0 ].Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 2, 60 );
        if ( isPeerTalking && 0 == ms % 16 )
            path.ends[ 1 ].Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 3, 40 );
        path.Step();
        if ( 1999 == ms )
            before = path.ends[ 1 ].Count( 1 );
    }
    figures.bytesPerSecond = (UInt64) ( path.ends[ 1 ].Count( 1 ) - before ) * 1000 / 8;
    figures.packetsBack = path.lines[ 1 ].GetStats( 0 ).packetsSent;
    figures.eventAge = path.ends[ 1 ].GetAge( 2 );
    figures.toldRate = path.ends[ 1 ].receiver.bytesPerSecond;
    ASSERT_TRUE( 0 == path.ends[ 0 ].closedFor && 0 == path.ends[ 1 ].closedFor );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "A file with " << machinery.GetMachineryName() << ( hasRanges ? ", ranges, " : ", no ranges, " ) << bytesPerSecond << " and back " << bytesPerSecondBack << " bytes/s, loss " << loss <<
               ( isPeerTalking ? ", messages back: " : ": " ) << figures.bytesPerSecond << " bytes/s, " << figures.packetsBack << " packets back, events " << figures.eventAge << " us (99 of 100)" );
    return figures;
}

/*-------------------------------------------------------------------------*/

static void
TestFileAcknowledgement( void )
{GUCEF_TRACE;

    const DRN::CDRNBalancedMachinery balanced;
    const DRN::CDRNLatencyMachinery latency;
    const DRN::CDRNThroughputMachinery throughput;

    GUCEF_TESTFW_TESTCASE( "Acknowledgement: with every preset a file is as fast with ranges as without them, also when the path loses packets, and needs fewer packets back" )
    try
    {
        const DRN::CIDRNMachinery* const machineries[] = { &balanced, &latency, &throughput };
        for ( UInt32 i=0; i<12; ++i )
        {
            const UInt64 rate = 0 == ( i & 1 ) ? 2500000 : 12500000;
            const Float64 loss = 0 == ( i & 2 ) ? 0 : 0.01;
            const DRN::CIDRNMachinery& machinery = *machineries[ i / 4 ];
            CFileFigures figures[ 2 ];
            for ( UInt32 seed=0; seed<2; ++seed )
            {
                for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
                {
                    const CFileFigures run = RunFile( machinery, 0 != hasRanges, rate, rate, loss, true, 31 + 2 * seed );
                    figures[ hasRanges ].bytesPerSecond += run.bytesPerSecond / 2;
                    figures[ hasRanges ].packetsBack += run.packetsBack / 2;
                }
            }
            ASSERT_TRUE( figures[ 1 ].bytesPerSecond >= figures[ 0 ].bytesPerSecond / 100 * 97 );
            ASSERT_TRUE( figures[ 1 ].bytesPerSecond >= rate / 100 * ( loss > 0 && rate > 5000000 ? 60 : 85 ) );
            if ( 0 == ( i & 2 ) )
                ASSERT_TRUE( figures[ 1 ].packetsBack < figures[ 0 ].packetsBack );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Acknowledgement: a slow way back leaves a file most of its rate, whether or not the end that receives it says anything" )
    try
    {
        for ( UInt32 i=0; i<4; ++i )
        {
            const CFileFigures figures = RunFile( balanced, true, 2500000, 8000, i < 2 ? 0 : 0.01, 0 != i % 2, 51 );
            ASSERT_TRUE( figures.bytesPerSecond > 1600000 );
            ASSERT_TRUE( figures.eventAge < 250000 );
        }

        // a delay that varies is no queue
        const CFileFigures steady = RunFile( balanced, true, 2500000, 2500000, 0, true, 51 );
        const CFileFigures varying = RunFile( balanced, true, 2500000, 2500000, 0, true, 51, 20000 );
        ASSERT_TRUE( varying.bytesPerSecond >= steady.bytesPerSecond / 100 * 97 );
        ASSERT_TRUE( varying.packetsBack >= steady.packetsBack / 2 );

        // a way that becomes longer looks like a queue for some seconds. Without messages back only the acknowledgements tell of what arrived
        for ( UInt32 i=0; i<2; ++i )
        {
            const DRN::CIDRNMachinery& machinery = 0 == i ? (const DRN::CIDRNMachinery&) balanced : throughput;
            const CFileFigures silent = RunFile( machinery, true, 2500000, 2500000, 0, false, 51 );
            const CFileFigures longer = RunFile( machinery, true, 2500000, 2500000, 0, false, 51, 0, 12000 );
            ASSERT_TRUE( longer.bytesPerSecond >= silent.bytesPerSecond / 100 * 90 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Acknowledgement: the receiver is told what its path carries once files filled it, and nothing when little was sent" )
    try
    {
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            static const UInt64 Rate = 100000;
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 0 == e ? 2500000 : Rate, 20000, 32768, 0 );
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
            }
            CPathEnd& end = path.ends[ 1 ];
            bool isEverTold = false;
            for ( UInt32 ms=0; ms<6000; ++ms )
            {
                // small messages all the time, a few larger ones together now and then, or files
                if ( 0 == ms % 16 )
                    end.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 3, 40 );
                if ( 1 == kind && 500 == ms % 1000 )
                    for ( UInt32 n=0; n<20; ++n )
                        end.Queue( DRN::DRN_SENDCLASS_INTERACTIVE, DRN::DRN_LANE_RELIABLE_UNORDERED, 4, 1000 );
                while ( 2 == kind && end.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 20000 )
                    end.QueueFile( 1 );
                path.Step();
                isEverTold = isEverTold || DRN::DRN_UNLIMITED != end.receiver.bytesPerSecond;
            }
            ASSERT_TRUE( isEverTold == ( 2 == kind ) );
            if ( 2 == kind )
                ASSERT_TRUE( end.receiver.bytesPerSecond > Rate * 7 / 10 && end.receiver.bytesPerSecond < Rate * 13 / 10 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSlowPasses( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Sender: a file fills most of the line, and a game beside it waits little, when one end or both work once per picture only" )
    try
    {
        // the passes of the sender and of the receiver, 0 = as a node
        static const UInt32 Passes[][ 2 ] = { { 16000, 16000 }, { 0, 16000 }, { 16000, 0 }, { 33000, 33000 }, { 0, 33000 } };
        for ( UInt32 i=0; i<10; ++i )
        {
            const bool hasGame = 0 != i % 2;
            CPath path;
            for ( UInt32 e=0; e<2; ++e )
            {
                path.lines[ e ].Configure( 2500000, 10000, 65536, 0 );
                DRN::CDRNLinkPlan plan = PathPlan( DRN::CDRNModelController::ControllerName );
                plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
                REQUIRE_TRUE( path.ends[ e ].Start( plan ) );
                path.endPassUs[ e ] = Passes[ i / 2 ][ e ];
            }
            CPathEnd& sender = path.ends[ 0 ];
            for ( UInt32 ms=0; ms<10000; ++ms )
            {
                while ( sender.sender.GetQueuedBytes( DRN::DRN_SENDCLASS_BACKGROUND ) < 500000 )
                    ASSERT_TRUE( sender.QueueFile( 1 ) );
                if ( hasGame && 0 == ms % 16 )
                    ASSERT_TRUE( sender.Queue( DRN::DRN_SENDCLASS_STATE, DRN::DRN_LANE_UNRELIABLE, 2, 200 ) );
                path.Step();
            }
            const UInt32 bytesPerSecond = path.ends[ 1 ].Count( 1 ) * 100;
            const UInt64 age = path.ends[ 1 ].GetAge( 2 );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Passes of " << path.endPassUs[ 0 ] << " and " << path.endPassUs[ 1 ] << " us" << ( hasGame ? " with a game: " : ": " ) << bytesPerSecond << " bytes/s, state " << age << " us (99 of 100)" );
            ASSERT_TRUE( bytesPerSecond > ( i < 6 ? 1900000u : 1200000u ) );
            ASSERT_TRUE( age < 10000 + 2 * 33000 + 35000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------*/

void
PerformDRNLinkPartsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LinkParts" );

    TestSenderOnPath();
    TestSenderOrder();
    TestSenderAcknowledgement();
    TestSenderPeer();
    TestLeastRate();
    TestSenderLimits();
    TestSenderShares();
    TestOrderedBacklog();
    TestSenderPublic();
    TestSenderRefusals();
    TestFileAcknowledgement();
    TestSlowPasses();
}

/*-------------------------------------------------------------------------*/
