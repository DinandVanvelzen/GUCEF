/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNLeaderFigures.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNSessionTestAccess.h"
#include "TestDRNTestUtils.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ASSERT_TRUE(t)   GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t)  GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )
#define ERRORHERE        GUCEF_TESTFW_ERRORHERE

/*-------------------------------------------------------------------------*/

namespace {

typedef DRN::CDRNSessionTestAccess TAccess;

/** A time no clock has, whose difference with a real one does not fit 64 bits with a sign */
const UInt64 ExtremeTime = ( (UInt64) 1 << 63 ) + 5;

/*-------------------------------------------------------------------------*/

/**
 *  One end of a way between two links that the test works by hand: a packet arrives when the test delivers and its time
 *  has come. The packets are not encrypted, so the test reads and changes them.
 */
class CPipeEnd : public DRN::CIDRNChannel
{
    public:

    CPipeEnd( void )
        : DRN::CIDRNChannel(), other( GUCEF_NULL ), delayMs( 0 ), route( 0 ), sizeOnceConnected( 0 ), largest( 0 ), isBlocked( false ), statedLinkEpoch( 0 ), statedTimes( 0 )
        , probes( 0 ), probeReplies( 0 ), m_capabilities(), m_isConnected( true ), m_queue(), m_dueTimes(), m_pulseGenerator()
    {
        m_capabilities.m_isReliable = false;
        m_capabilities.m_isDatagram = true;
        m_capabilities.m_maxPacketSize = 1200;
    }

    virtual ~CPipeEnd() { SignalUpcomingObserverDestruction(); }

    CPipeEnd* other;
    UInt32 delayMs;                     /**< of what this end sends */
    UInt32 route;
    UInt32 sizeOnceConnected;           /**< unless 0: what a datagram holds, known only when the channel connects */
    UInt32 largest;                     /**< packet this end sent */
    bool isBlocked;                     /**< what this end sends is lost */
    UInt64 statedLinkEpoch;             /**< unless 0: in the place of the one in HELLO and WELCOME */
    UInt64 statedTimes;                 /**< unless 0: in the place of those in the header */
    UInt32 probes;                      /**< PROBE and PROBE_REPLY this end sent */
    UInt32 probeReplies;

    /** The transport neither loses nor changes the order, as a connection */
    void SetIsStream( void )
    {
        m_capabilities.m_isReliable = true;
        m_capabilities.m_isDatagram = false;
        m_capabilities.m_maxPacketSize = 0;
    }

    /** As a channel that is not connected yet, until FinishConnect() */
    void SetIsConnecting( UInt32 sizeAfter )
    {
        m_isConnected = false;
        sizeOnceConnected = sizeAfter;
    }

    void FinishConnect( void )
    {
        m_isConnected = true;
        m_capabilities.m_maxPacketSize = sizeOnceConnected;
        NotifyObservers( ChannelConnectedEvent );
    }

    /** Hands what is due to the link of this end */
    void Deliver( void )
    {
        while ( !m_queue.empty() && m_isConnected && DRN::CDRNClock::NowInMicroseconds() >= m_dueTimes[ 0 ] )
        {
            CORE::CDynamicBuffer packet( m_queue[ 0 ] );
            m_queue.erase( m_queue.begin() );
            m_dueTimes.erase( m_dueTimes.begin() );
            Receive( packet );
        }
    }

    void Receive( const CORE::CDynamicBuffer& packet )
    {
        CORE::CDynamicBuffer view;
        view.LinkTo( packet.GetConstBufferPtr(), packet.GetDataSize() );
        DRN::CDRNPacketEventData eventData( &view );
        NotifyObservers( PacketReceivedEvent, &eventData );
    }

    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_isConnected || GUCEF_NULL == other )
            return false;
        if ( size > largest )
            largest = size;
        CORE::CDynamicBuffer packet;
        Rewrite( data, size, packet );
        if ( isBlocked )
            return true;
        other->m_queue.push_back( packet );
        other->m_dueTimes.push_back( DRN::CDRNClock::NowInMicroseconds() + (UInt64) delayMs * 1000 );
        return true;
    }

    virtual bool Connect( const DRN::CDRNEndpoint& /* remote */ ) GUCEF_VIRTUAL_OVERRIDE                   { return true; }
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE                                                       { m_isConnected = false; }
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE                                           { return m_isConnected; }
    virtual const DRN::CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE        { return m_capabilities; }
    virtual DRN::CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE                        { return DRN::CDRNEndpoint( "pipe://127.0.0.1:1" ); }
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE                               { return "pipe"; }
    virtual UInt32 GetRouteNumber( void ) const GUCEF_VIRTUAL_OVERRIDE                                      { return route; }
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE         { m_pulseGenerator = pulseGenerator; }
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE                  { return m_pulseGenerator; }

    private:

    /** Copies the packet, with what the test states in it, and counts the probes */
    void Rewrite( const void* data, UInt32 size, CORE::CDynamicBuffer& packet )
    {
        DRN::CDRNWireReader reader( data, size );
        DRN::CDRNPacketHeader header;
        DRN::CDRNWireWriter writer( packet );
        if ( !DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
            return;
        if ( 0 != statedTimes )
        {
            header.sendTime = statedTimes;
            header.echoTime = 0 != header.ackSequence ? statedTimes : 0;
            header.echoHold = 0 != header.ackSequence ? statedTimes : 0;
        }
        DRN::CDRNPacketCodec::WriteHeader( writer, header );
        DRN::CDRNMessageView message;
        while ( reader.GetRemaining() > 0 && DRN::CDRNPacketCodec::ReadMessage( reader, message ) )
        {
            CORE::CDynamicBuffer payload;
            DRN::CDRNWireWriter payloadWriter( payload );
            const UInt8* bytes = message.payload;
            UInt32 payloadSize = message.payloadSize;
            if ( DRN::DRN_MSGCLASS_LINK == message.msgClass )
            {
                probes += DRN::DRN_LINK_PROBE == message.opcode ? 1 : 0;
                probeReplies += DRN::DRN_LINK_PROBE_REPLY == message.opcode ? 1 : 0;
                if ( 0 != statedLinkEpoch && ( DRN::DRN_LINK_HELLO == message.opcode || DRN::DRN_LINK_WELCOME == message.opcode ) )
                {
                    StateEpoch( message, payloadWriter );
                    bytes = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
                    payloadSize = payloadWriter.GetOffset();
                }
            }
            DRN::CDRNPacketCodec::WriteMessage( writer, message.msgClass, message.opcode, message.lane, message.laneSequence, bytes, payloadSize );
        }
        packet.SetDataSize( writer.GetOffset() );
    }

    void StateEpoch( const DRN::CDRNMessageView& message, DRN::CDRNWireWriter& writer ) const
    {
        DRN::CDRNWireReader reader( message.payload, message.payloadSize );
        UInt64 epoch = 0;
        if ( DRN::DRN_LINK_HELLO == message.opcode )
        {
            UInt8 major = 0, minor = 0;
            UInt32 features = 0;
            CORE::CString nodeId, service;
            reader.ReadUInt8( major );
            reader.ReadUInt8( minor );
            reader.ReadVarUInt32( features );
            reader.ReadString( nodeId );
            reader.ReadString( service );
            writer.WriteUInt8( major );
            writer.WriteUInt8( minor );
            writer.WriteVarUInt32( features );
            writer.WriteString( nodeId );
            writer.WriteString( service );
        }
        else
        {
            UInt32 linkId = 0;
            reader.ReadVarUInt32( linkId );
            writer.WriteVarUInt32( linkId );
        }
        reader.ReadVarUInt64( epoch );
        writer.WriteVarUInt64( statedLinkEpoch );
        writer.WriteBytes( message.payload + message.payloadSize - reader.GetRemaining(), reader.GetRemaining() );
    }

    DRN::CDRNChannelCapabilities m_capabilities;
    bool m_isConnected;
    GUCEF::vector< CORE::CDynamicBuffer > m_queue;
    GUCEF::vector< UInt64 > m_dueTimes;
    CORE::PulseGeneratorPtr m_pulseGenerator;
};

/*-------------------------------------------------------------------------*/

/** What a link tells of its end, and how many messages of the application came */
class CLinkEndRecorder : public CORE::CObserver
{
    public:

    CLinkEndRecorder( void ) : CORE::CObserver(), refused( 0 ), closed( 0 ), reason( DRN::DRN_LINKREASON_NONE ), text(), messages( 0 ) {}
    virtual ~CLinkEndRecorder() { SignalUpcomingObserverDestruction(); }

    UInt32 refused;
    UInt32 closed;
    DRN::TDRNLinkReason reason;         /**< of the first of the two events */
    CORE::CString text;
    UInt32 messages;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNPeerLink::MessageReceivedEvent == eventid )
            ++messages;
        bool isRefused = DRN::CDRNPeerLink::LinkRefusedEvent == eventid;
        if ( !isRefused && DRN::CDRNPeerLink::LinkClosedEvent != eventid )
            return;
        if ( 0 == refused + closed )
        {
            reason = static_cast< DRN::CDRNLinkClosedEventData* >( eventdata )->GetData().m_reason;
            text = static_cast< DRN::CDRNLinkClosedEventData* >( eventdata )->GetData().m_text;
        }
        ++( isRefused ? refused : closed );
    }
};

/*-------------------------------------------------------------------------*/

/** Two links over a pipe, without nodes. a connects, b accepts */
class CPipedLinks
{
    public:

    DRN::CDRNLinkSettings settingsA;
    DRN::CDRNLinkSettings settingsB;
    CPipeEnd* endA;
    CPipeEnd* endB;
    DRN::CDRNPeerLinkPtr a;
    DRN::CDRNPeerLinkPtr b;
    CLinkEndRecorder recorderA;
    CLinkEndRecorder recorderB;

    CPipedLinks( void )
        : settingsA(), settingsB(), endA( GUCEF_NEW CPipeEnd() ), endB( GUCEF_NEW CPipeEnd() ), a( GUCEF_NEW DRN::CDRNPeerLink() ), b( GUCEF_NEW DRN::CDRNPeerLink() )
        , recorderA(), recorderB(), m_channelA( endA ), m_channelB( endB )
    {
        endA->other = endB;
        endB->other = endA;
        settingsA.m_nodeId = "a";
        settingsB.m_nodeId = "b";
        settingsA.m_requireEncryption = settingsB.m_requireEncryption = false;
        settingsA.m_echoIntervalMs = settingsB.m_echoIntervalMs = 20;
        settingsA.m_linkTimeoutMs = settingsB.m_linkTimeoutMs = 120000;
        settingsA.m_handshakeTimeoutMs = settingsB.m_handshakeTimeoutMs = 20000;
    }

    ~CPipedLinks()
    {
        endA->other = GUCEF_NULL;
        endB->other = GUCEF_NULL;
    }

    bool Begin( void )
    {
        recorderA.SubscribeTo( a.GetPointerAlways() );
        recorderB.SubscribeTo( b.GetPointerAlways() );
        DRN::CIDRNAuthenticatorPtr authenticatorA( GUCEF_NEW DRN::CDRNAnonymousAuthenticator() );
        DRN::CIDRNAuthenticatorPtr authenticatorB( GUCEF_NEW DRN::CDRNAnonymousAuthenticator() );
        return b->StartAccept( m_channelB, settingsB, authenticatorB ) &&
               a->StartConnect( m_channelA, DRN::CDRNEndpoint( "pipe://127.0.0.1:1" ), settingsA, authenticatorA );
    }

    void Work( void )
    {
        endA->Deliver();
        endB->Deliver();
        UInt64 now = DRN::CDRNClock::NowInMicroseconds();
        a->Tick( now );
        b->Tick( now );
    }

    void WorkFor( UInt32 durationMs )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + durationMs;
        while ( DRN::CDRNClock::NowInMilliseconds() < end )
        {
            Work();
            MT::ThreadDelay( 1 );
        }
    }

    /** Until both ends are operational, or one of them closed */
    bool Link( void )
    {
        if ( !Begin() )
            return false;
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
        while ( !( a->IsOperational() && b->IsOperational() ) && !a->IsClosed() && !b->IsClosed() && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            Work();
            MT::ThreadDelay( 1 );
        }
        return a->IsOperational() && b->IsOperational();
    }

    private:

    DRN::CIDRNChannelPtr m_channelA;
    DRN::CIDRNChannelPtr m_channelB;
};

/*-------------------------------------------------------------------------*/

UInt64
GetAttribute( const DRN::CDRNPeerLink& link, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CDataNode telemetry( "link" );
    link.GetTelemetry( telemetry );
    return telemetry.GetAttributeValue( name ).AsUInt64();
}

/*-------------------------------------------------------------------------*/

/** The probe measures the whole way there and back, whatever times the other end states */
void
TestProbe( void )
{GUCEF_TRACE;

    CPipedLinks links;
    REQUIRE_TRUE( links.Link() );
    UInt32 rtt = 1;
    UInt32 variance = 1;

    // nobody asked for it: nothing goes out
    links.WorkFor( 100 );
    ASSERT_TRUE( 0 == links.endA->probes + links.endB->probes + links.endA->probeReplies + links.endB->probeReplies );
    ASSERT_FALSE( links.a->GetProbeRtt( rtt, variance ) );

    // only the one that wants to know asks, and the other one answers
    links.endA->delayMs = 15;
    links.endB->delayMs = 15;
    links.a->SetProbeInterval( 10 );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( links.endB->probeReplies < 20 && DRN::CDRNClock::NowInMilliseconds() < end )
        links.WorkFor( 5 );
    links.WorkFor( 50 );
    REQUIRE_TRUE( links.a->GetProbeRtt( rtt, variance ) );
    ASSERT_TRUE( rtt >= 30000 );
    ASSERT_TRUE( 0 == links.endB->probes && 0 == links.endA->probeReplies );
    ASSERT_FALSE( links.b->GetProbeRtt( rtt, variance ) );

    // a way that got longer, with an end that states it held everything for long
    links.endB->statedTimes = (UInt64) 1 << 40;
    links.endB->delayMs = 40;
    UInt32 replies = links.endB->probeReplies;
    while ( links.endB->probeReplies < replies + 60 && DRN::CDRNClock::NowInMilliseconds() < end )
        links.WorkFor( 5 );
    REQUIRE_TRUE( links.a->GetProbeRtt( rtt, variance ) );
    ASSERT_TRUE( rtt >= 45000 );

    links.a->SetProbeInterval( 0 );
    links.WorkFor( 100 );
    UInt32 probes = links.endA->probes;
    links.WorkFor( 60 );
    ASSERT_TRUE( links.endA->probes == probes );
}

/*-------------------------------------------------------------------------*/

/** A peer of an older protocol gets no probe */
void
TestProbeOfOlderPeer( void )
{GUCEF_TRACE;

    CPipedLinks links;
    links.settingsB.m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LOCKSTEP;
    REQUIRE_TRUE( links.Link() );
    links.a->SetProbeInterval( 1 );
    links.b->SetProbeInterval( 1 );
    links.WorkFor( 100 );
    ASSERT_TRUE( 0 == links.endA->probes && 0 == links.endB->probes );
}

/*-------------------------------------------------------------------------*/

/** After a change of the way the old figures stay until there are four of the new one, and none of the old one counts */
void
TestProbeOfNewRoute( void )
{GUCEF_TRACE;

    CPipedLinks links;
    REQUIRE_TRUE( links.Link() );
    links.a->SetProbeInterval( 10 );
    UInt32 before = 0;
    UInt32 variance = 0;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( links.endB->probeReplies < 20 && DRN::CDRNClock::NowInMilliseconds() < end )
        links.WorkFor( 2 );
    links.Work();
    REQUIRE_TRUE( links.a->GetProbeRtt( before, variance ) );

    links.endA->delayMs = 60;
    links.endB->delayMs = 60;
    ++links.endA->route;
    links.Work();
    REQUIRE_TRUE( links.a->GetProbeRtt( before, variance ) );
    UInt64 changed = DRN::CDRNClock::NowInMicroseconds();
    UInt32 rtt = before;
    while ( rtt == before && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        links.Work();
        REQUIRE_TRUE( links.a->GetProbeRtt( rtt, variance ) );
        MT::ThreadDelay( 1 );
    }
    // there and back, and three intervals between the first and the fourth probe
    ASSERT_TRUE( DRN::CDRNClock::NowInMicroseconds() - changed >= 120000 + 3 * 10000 - 5000 );
    ASSERT_TRUE( rtt >= 120000 );
}

/*-------------------------------------------------------------------------*/

/** The share of lost packets, of which those that come late after all are none */
void
TestLoss( void )
{GUCEF_TRACE;

    DRN::CDRNLatencyMeter meter;
    ASSERT_TRUE( 0 == meter.GetLossPermille() );
    DRN::CDRNPacketHeader header;
    UInt32 lost = 0;
    for ( UInt32 sequence=1; sequence<=200; ++sequence )
    {
        if ( 0 == sequence % 10 && sequence < 200 )
        {
            lost = 1;
            continue;
        }
        header.sequence = sequence;
        meter.OnPacketReceived( header, sequence * 1000, lost );
        lost = 0;
    }
    ASSERT_TRUE( ( 19 * 1000 ) / 200 == meter.GetLossPermille() );
    for ( UInt32 sequence=10; sequence<200; sequence+=10 )
    {
        header.sequence = sequence;
        meter.OnPacketReceived( header, 300000, 0 );
        meter.OnPacketReceived( header, 300000, 0 );
    }
    ASSERT_TRUE( 0 == meter.GetLossPermille() );
    header.sequence = 1201;
    meter.OnPacketReceived( header, 400000, 1000 );
    ASSERT_TRUE( 1000 >= meter.GetLossPermille() && 990 < meter.GetLossPermille() );
    meter.Reset();
    ASSERT_TRUE( 0 == meter.GetLossPermille() );

    CPipedLinks links;
    REQUIRE_TRUE( links.Link() );
    ASSERT_TRUE( 0 == links.a->GetLossPermille() );
    links.endB->isBlocked = true;
    links.WorkFor( 200 );
    links.endB->isBlocked = false;
    links.WorkFor( 200 );
    ASSERT_TRUE( links.a->GetLossPermille() > 0 && 0 == links.b->GetLossPermille() );
}

/*-------------------------------------------------------------------------*/

/** What was lost on the old way is not held against the new one, also without probes and when it shows later */
void
TestLossOfNewRoute( void )
{GUCEF_TRACE;

    CPipedLinks links;
    REQUIRE_TRUE( links.Link() );
    for ( UInt32 i=0; i<2; ++i )
    {
        links.endB->isBlocked = true;
        links.WorkFor( 200 );
        if ( 0 == i )
        {
            links.endB->isBlocked = false;
            links.WorkFor( 200 );
            ASSERT_TRUE( links.a->GetLossPermille() > 0 );
        }
        ++links.endA->route;
        links.Work();
        ASSERT_TRUE( 0 == links.a->GetLossPermille() );
        links.endB->isBlocked = false;
        links.WorkFor( 200 );
        ASSERT_TRUE( 0 == links.a->GetLossPermille() );
    }

    // the new way is counted
    links.endB->isBlocked = true;
    links.WorkFor( 200 );
    links.endB->isBlocked = false;
    links.WorkFor( 200 );
    ASSERT_TRUE( links.a->GetLossPermille() > 0 );
}

/*-------------------------------------------------------------------------*/

/** A channel that knows the size of its datagrams only when it is connected: smaller or larger, that size counts */
void
TestPacketSizeOnceConnected( void )
{GUCEF_TRACE;

    static const UInt32 Sizes[ 2 ] = { 900, 1400 };
    for ( UInt32 i=0; i<2; ++i )
    {
        CPipedLinks links;
        links.endA->SetIsConnecting( Sizes[ i ] );
        REQUIRE_TRUE( links.Begin() );
        links.WorkFor( 20 );
        ASSERT_TRUE( 0 == links.endA->largest );
        links.endA->FinishConnect();
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
        while ( !( links.a->IsOperational() && links.b->IsOperational() ) && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            links.Work();
            MT::ThreadDelay( 1 );
        }
        REQUIRE_TRUE( links.a->IsOperational() && links.b->IsOperational() );
        CORE::CDynamicBuffer message;
        message.SetDataSize( 20000 );
        memset( message.GetBufferPtr(), 7, message.GetDataSize() );
        REQUIRE_TRUE( links.a->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, message ) );
        while ( 0 == links.recorderB.messages && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            links.Work();
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( 1 == links.recorderB.messages );
        ASSERT_TRUE( links.endA->largest <= Sizes[ i ] && links.endA->largest > Sizes[ i ] - 200 );
    }
}

/*-------------------------------------------------------------------------*/

/** Times that no clock has are ignored, those of a real clock count on */
void
TestExtremeTimes( void )
{GUCEF_TRACE;

    DRN::CDRNLatencyMeter meter;
    DRN::CDRNPacketHeader header;
    for ( UInt32 i=0; i<3; ++i )
    {
        header.sequence = i + 1;
        header.ackSequence = i + 1;
        header.sendTime = 0 == i ? ExtremeTime : 1000;
        header.echoTime = 1 == i ? ExtremeTime : 1000;
        header.echoHold = 2 == i ? ExtremeTime : 0;
        meter.OnPacketReceived( header, 5000, 0 );
    }
    DRN::CDRNLatencyInfo info;
    meter.GetLatencyInfo( info );
    ASSERT_TRUE( 0 == info.sampleCount && !info.hasClockOffset );
    header.sequence = header.ackSequence = 4;
    header.echoHold = 1000;
    meter.OnPacketReceived( header, 5000, 0 );
    meter.GetLatencyInfo( info );
    ASSERT_TRUE( 1 == info.sampleCount && 3000 == info.smoothedRtt );

    DRN::CDRNPolicyLimits limits;
    DRN::CDRNAnomalyThresholds thresholds;
    thresholds.m_clockDriftPercent = 5;
    thresholds.m_clockWindowMs = 100;
    thresholds.m_clockSustainMs = 200;
    DRN::CDRNLinkMonitor monitor;
    monitor.Reset( limits, thresholds, 1000000 );
    DRN::CDRNLinkAnomaly anomaly;
    UInt32 found = 0;
    for ( UInt64 t=0; t<2000000; t+=10000 )
    {
        found += monitor.OnPacketTimed( 1000000 + t, t, t, anomaly ) ? 1 : 0;
        found += monitor.OnPacketTimed( 1000000 + t, t, ExtremeTime, anomaly ) ? 1 : 0;
        found += monitor.OnPacketTimed( 1000000 + t, t, ( (UInt64) 1 << 63 ) - 1 - t, anomaly ) ? 1 : 0;
    }
    ASSERT_TRUE( 0 == found );

    // over a link: it goes on without samples of the other end
    CPipedLinks links;
    REQUIRE_TRUE( links.Link() );
    links.endB->statedTimes = ExtremeTime;
    links.WorkFor( 100 );
    links.a->GetLatencyInfo( info );
    UInt32 samples = info.sampleCount;
    links.WorkFor( 200 );
    links.a->GetLatencyInfo( info );
    ASSERT_TRUE( info.sampleCount == samples && links.a->IsOperational() );
    ASSERT_TRUE( info.smoothedRtt < 20000000 );
}

/*-------------------------------------------------------------------------*/

/** A link epoch no clock has is a malformed handshake, on both ends */
void
TestExtremeEpochs( void )
{GUCEF_TRACE;

    {
        CPipedLinks links;
        links.endA->statedLinkEpoch = ExtremeTime;
        ASSERT_FALSE( links.Link() );
        links.WorkFor( 300 );
        ASSERT_TRUE( 1 == links.recorderA.refused && DRN::DRN_LINKREASON_PROTOCOL_ERROR == links.recorderA.reason );
        ASSERT_FALSE( links.b->IsOperational() );
    }
    {
        CPipedLinks links;
        links.endB->statedLinkEpoch = ExtremeTime;
        ASSERT_FALSE( links.Link() );
        ASSERT_TRUE( links.a->IsClosed() && DRN::DRN_LINKREASON_PROTOCOL_ERROR == links.recorderA.reason );
    }
    {
        CPipedLinks links;
        links.endA->statedLinkEpoch = links.endB->statedLinkEpoch = 77;
        ASSERT_TRUE( links.Link() );
    }
}

/*-------------------------------------------------------------------------*/

/** The reason of a REFUSE or a CLOSE is one of those there are */
void
TestReasons( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<5; ++i )
    {
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter payloadWriter( payload );
        if ( i < 4 )
        {
            static const UInt32 reasons[ 4 ] = { 9999, 0, DRN::DRN_LINKREASON_BANNED, DRN::DRN_LINKREASON_BANNED };
            payloadWriter.WriteVarUInt32( reasons[ i ] );
            payloadWriter.WriteString( "why" );
        }
        UInt32 size = payloadWriter.GetOffset();
        if ( 3 == i )
            size -= 2;      // cut off in the text
        CORE::CDynamicBuffer packet;
        DRN::CDRNWireWriter writer( packet );
        DRN::CDRNPacketHeader header;
        header.sequence = 1;
        DRN::CDRNPacketCodec::WriteHeader( writer, header );
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_REFUSE, DRN::DRN_LANE_UNRELIABLE, 0, payload.GetConstBufferPtr(), size );
        packet.SetDataSize( writer.GetOffset() );

        CPipedLinks links;
        REQUIRE_TRUE( links.Begin() );
        links.endA->Receive( packet );
        REQUIRE_TRUE( 1 == links.recorderA.refused );
        ASSERT_TRUE( ( 2 == i ? DRN::DRN_LINKREASON_BANNED : DRN::DRN_LINKREASON_REFUSED_BY_PEER ) == links.recorderA.reason );
        ASSERT_TRUE( i < 3 ? links.recorderA.text == "why" : links.recorderA.text.IsNULLOrEmpty() );
        ASSERT_TRUE( links.a->IsClosed() );
    }
}

/*-------------------------------------------------------------------------*/

/** Packets held back for the receive limits give their memory back when they are used, also while others wait */
void
TestDeferredMemory( void )
{GUCEF_TRACE;

    CPipedLinks links;
    links.endA->SetIsStream();
    links.endB->SetIsStream();
    links.settingsB.m_limits.m_maxMessagesPerSecond = 1000;
    links.settingsB.m_limits.m_maxBytesPerSecond = 0;
    REQUIRE_TRUE( links.Link() );
    CORE::CDynamicBuffer message;
    message.SetBufferSize( 1000, false );
    message.SetDataSize( 1000 );
    memset( message.GetBufferPtr(), 7, 1000 );

    UInt32 sent = 0;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 60000;
    bool wasDeferred = false;
    while ( ( links.recorderB.messages < 3000 || GetAttribute( *links.b, "deferredPackets" ) < 100 ) && DRN::CDRNClock::NowInMilliseconds() < end && !links.b->IsClosed() )
    {
        // there are always some waiting, and never many
        while ( sent - links.recorderB.messages < 400 )
        {
            REQUIRE_TRUE( links.a->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, message ) );
            links.a->Flush();
            ++sent;
        }
        links.Work();
        MT::ThreadDelay( 1 );
        UInt64 waiting = GetAttribute( *links.b, "deferredBytes" );
        wasDeferred = wasDeferred || waiting > 0;
        REQUIRE_TRUE( GetAttribute( *links.b, "deferredMemoryBytes" ) <= 2 * waiting + 200000 );
    }
    ASSERT_TRUE( wasDeferred && links.recorderB.messages >= 3000 && links.b->IsOperational() );
}

/*-------------------------------------------------------------------------*/

/** A peer that acknowledges nothing: the link closes when too much waits, and not before */
void
TestBacklog( void )
{GUCEF_TRACE;

    CORE::CDynamicBuffer message;
    message.SetBufferSize( 1000, false );
    message.SetDataSize( 1000 );
    memset( message.GetBufferPtr(), 7, 1000 );
    for ( UInt32 i=0; i<3; ++i )
    {
        CPipedLinks links;
        links.settingsA.m_limits.m_maxMessageSize = 1 == i ? 200000 : 2000;     // the second one: two of the largest messages fit
        links.settingsB.m_limits.m_maxMessageSize = links.settingsA.m_limits.m_maxMessageSize;
        links.settingsA.m_maxSendBacklogBytes = 2 == i ? 0 : 100000;
        REQUIRE_TRUE( links.Link() );

        // who takes what is sent gets much more than the limit
        for ( UInt32 n=0; n<300; ++n )
        {
            REQUIRE_TRUE( links.a->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, message ) );
            UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
            while ( links.a->GetKeptSendBytes() > 50000 && DRN::CDRNClock::NowInMilliseconds() < end )
                links.WorkFor( 1 );
        }
        links.WorkFor( 50 );
        ASSERT_TRUE( links.a->IsOperational() );

        links.endB->isBlocked = true;
        UInt32 taken = 0;
        while ( taken < 1000 && links.a->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, message ) )
            ++taken;
        ASSERT_TRUE( 2 == i ? 1000 == taken : ( 0 == i ? taken > 40 && taken <= 100 : taken > 300 && taken <= 400 ) );
        links.a->Tick( DRN::CDRNClock::NowInMicroseconds() );
        ASSERT_TRUE( ( 2 == i ) == links.a->IsOperational() );
        if ( 2 == i )
            continue;
        links.WorkFor( 500 );
        ASSERT_TRUE( links.a->IsClosed() && DRN::DRN_LINKREASON_LIMIT_EXCEEDED == links.recorderA.reason );
    }
}

/*-------------------------------------------------------------------------*/

/** The length of a frame has 32 bits: more of them are no length */
void
TestFrameLength( void )
{GUCEF_TRACE;

    static const UInt8 frame[ 11 ] = { DRN::CDRNStreamFramer::FrameMagic0, DRN::CDRNStreamFramer::FrameMagic1, 0x84, 0x80, 0x80, 0x80, 0x10, 1, 2, 3, 4 };
    static const UInt8 good[ 11 ] = { DRN::CDRNStreamFramer::FrameMagic0, DRN::CDRNStreamFramer::FrameMagic1, 0x84, 0x80, 0x80, 0x80, 0x00, 1, 2, 3, 4 };
    const UInt8* packet = GUCEF_NULL;
    UInt32 size = 0;
    DRN::CDRNStreamFramer framer;
    framer.BeginChunk( frame, sizeof( frame ) );
    ASSERT_TRUE( DRN::CDRNStreamFramer::FRAME_ERROR == framer.NextPacket( packet, size ) );
    framer.Reset();
    framer.BeginChunk( good, sizeof( good ) );
    ASSERT_TRUE( DRN::CDRNStreamFramer::FRAME_PACKET == framer.NextPacket( packet, size ) && 4 == size );
    framer.EndChunk();
}

/*-------------------------------------------------------------------------*/

class CFigureSource : public DRN::CIDRNLeaderFigureSource
{
    public:
    TFigureMap given;
    virtual void GetFigures( TFigureMap& figures ) GUCEF_VIRTUAL_OVERRIDE { figures = given; }
};

/*-------------------------------------------------------------------------*/

class CFigureGroup
{
    public:
    CTestDRNLeadershipGroup group;

    CFigureGroup( DRN::TDRNTopology topology, const CORE::CString& name, const CORE::CString& channelType )
        : group( topology, name, channelType )
    {
        group.sessionSettings.m_leaderElection.m_measureIntervalMs = 100;
    }

    static DRN::CDRNFigureService& GetService( DRN::CDRNSession& session )
    {
        return *static_cast< DRN::CDRNFigureService* >( TAccess::SwapPart( session, DRN::DRN_SESSION_FIGURES, GUCEF_NULL ) );
    }

    bool Get( UInt32 index, UInt32 ofIndex, DRN::CDRNLeaderFigures& figures )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return GetService( group[ index ] ).GetFigures( group[ ofIndex ].GetLocalPeerId(), figures );
    }

    /** Whether every member has the figures of every other one, with a measured link to each */
    bool AreComplete( void )
    {
        UInt32 count = group.GetSize();
        for ( UInt32 i=0; i<count; ++i )
        {
            for ( UInt32 n=0; n<count; ++n )
            {
                DRN::CDRNLeaderFigures figures;
                if ( !Get( i, n, figures ) || figures.m_links.size() != count - 1 )
                    return false;
                for ( UInt32 l=0; l<figures.m_links.size(); ++l )
                {
                    if ( !figures.m_links[ l ].m_hasSample )
                        return false;
                }
            }
        }
        return true;
    }

    bool WaitUntilComplete( void )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
        while ( !AreComplete() )
        {
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            DRNTEST::PumpFor( 5 );
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Every member has the figures of all: the measured links, the machine and what the application adds */
void
TestFiguresOfAll( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CFigureSource source;
    CFigureGroup g( topology, "figures-all", "udp" );
    source.given[ "speed" ] = 700;
    source.given[ "power" ] = 5000;
    source.given[ "" ] = 1;
    CORE::CString longName;
    for ( UInt32 i=0; i<DRN::DRN_MAX_LEADERSHIP_NAME + 1; ++i )
        longName += "n";
    source.given[ longName ] = 1;
    REQUIRE_TRUE( g.group.Start( 3 ) );
    g.group[ 1 ].SetLeaderFigureSource( &source );
    REQUIRE_TRUE( g.WaitUntilComplete() );
    UInt32 slow = 0;
    UInt32 fast = 0;
    CORE::GetCpuCoreMaxClocks( slow, fast );
    for ( UInt32 i=0; i<3; ++i )
    {
        DRN::CDRNLeaderFigures figures;
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
        do
        {
            DRNTEST::PumpFor( 5 );
            REQUIRE_TRUE( g.Get( i, 1, figures ) );
        }
        while ( figures.m_added.empty() && DRN::CDRNClock::NowInMilliseconds() < end );
        ASSERT_TRUE( 2 == figures.m_added.size() && 700 == figures.m_added[ "speed" ] && 1000 == figures.m_added[ "power" ] );
        ASSERT_TRUE( figures.m_peerId == g.group[ 1 ].GetLocalPeerId() && figures.m_isEligible );
        ASSERT_TRUE( figures.m_cores > 0 && figures.m_ramMiB > 0 );
        ASSERT_TRUE( figures.m_slowMHz == slow && figures.m_fastMHz == fast );
        const DRN::CDRNLeaderLinkFigures* link = figures.FindLink( g.group[ 0 ].GetLocalPeerId() );
        REQUIRE_TRUE( GUCEF_NULL != link );
        ASSERT_TRUE( link->m_channelType == "udp" && link->m_isDirect && link->m_hasSample && !link->m_isIncoming );
        ASSERT_TRUE( g.Get( i, 0, figures ) );
        link = figures.FindLink( g.group[ 1 ].GetLocalPeerId() );
        ASSERT_TRUE( GUCEF_NULL != link && link->m_isIncoming );

        MT::CScopeMutex lock( g.group[ i ].GetNode().GetLock() );
        DRN::TDRNLeaderFiguresVector all;
        CFigureGroup::GetService( g.group[ i ] ).GetAllFigures( all );
        REQUIRE_TRUE( 3 == all.size() );
        ASSERT_TRUE( all[ 0 ].m_peerId < all[ 1 ].m_peerId && all[ 1 ].m_peerId < all[ 2 ].m_peerId );
    }

    // who left has none any more
    UInt32 left = g.group[ 2 ].GetLocalPeerId();
    g.group[ 2 ].Leave();
    REQUIRE_TRUE( g.group.WaitUntilLinked( 2 ) );
    MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
    DRN::CDRNLeaderFigures figures;
    ASSERT_FALSE( CFigureGroup::GetService( g.group[ 0 ] ).GetFigures( left, figures ) );
    g.group[ 1 ].SetLeaderFigureSource( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

/** The end that accepted a link tries the other direction: it reports who can be reached, and only it */
void
TestReachOfOther( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CFigureGroup g( topology, "figures-reach", "udp" );
    REQUIRE_TRUE( g.group.Prepare() && g.group.Prepare() && g.group.Prepare() );

    // the address the last one tells of itself is one where nobody listens
    g.group[ 2 ].GetNode().SetAdvertisedEndpoints( DRN::CDRNEndpointList( DRNTEST::LoopbackEndpoint( "udp", DRNTEST::NextTestPort() ) ) );
    REQUIRE_TRUE( g.group.Host() && g.group.Join( 1 ) && g.group.Join( 2 ) );
    REQUIRE_TRUE( g.WaitUntilComplete() );
    UInt32 id1 = g.group[ 1 ].GetLocalPeerId();
    UInt32 id2 = g.group[ 2 ].GetLocalPeerId();
    DRN::CDRNLeaderFigures figures;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    bool isReached = false;
    while ( !isReached && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        DRNTEST::PumpFor( 5 );
        isReached = g.Get( 2, 0, figures ) && GUCEF_NULL != figures.FindLink( id1 ) && figures.FindLink( id1 )->m_isOtherReachable;
    }
    ASSERT_TRUE( isReached && figures.FindLink( id1 )->m_isIncoming );

    // time for the other attempt to fail too
    DRNTEST::PumpFor( 1000 );
    REQUIRE_TRUE( g.Get( 1, 0, figures ) && GUCEF_NULL != figures.FindLink( id2 ) );
    ASSERT_TRUE( figures.FindLink( id2 )->m_isIncoming && !figures.FindLink( id2 )->m_isOtherReachable );
    REQUIRE_TRUE( g.Get( 0, 1, figures ) && GUCEF_NULL != figures.FindLink( g.group[ 0 ].GetLocalPeerId() ) );
    ASSERT_FALSE( figures.FindLink( g.group[ 0 ].GetLocalPeerId() )->m_isIncoming || figures.FindLink( g.group[ 0 ].GetLocalPeerId() )->m_isOtherReachable );

    // the connection of the attempt is gone, those of the session are there
    ASSERT_TRUE( g.group.WaitUntilLinked( 3 ) );
    ASSERT_TRUE( 1 == g.group[ 1 ].GetNode().GetLinkCount( true ) - 1 );
    ASSERT_TRUE( g.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** Figures that cannot be are not taken */
void
TestFalseFigures( void )
{GUCEF_TRACE;

    CFigureGroup g( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "figures-false", "mem" );
    REQUIRE_TRUE( g.group.Start( 3 ) );
    REQUIRE_TRUE( g.WaitUntilComplete() );
    UInt32 from = g.group[ 1 ].GetLocalPeerId();
    MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
    DRN::CDRNFigureService& service = CFigureGroup::GetService( g.group[ 0 ] );
    DRN::CDRNLeaderFigures good;
    REQUIRE_TRUE( service.GetFigures( from, good ) && 2 == good.m_links.size() );
    for ( UInt32 i=0; i<10; ++i )
    {
        DRN::CDRNLeaderFigures figures( good );
        figures.m_ramMiB = 123456 + i;
        switch ( i )
        {
            case 1: figures.m_peerId = g.group[ 2 ].GetLocalPeerId(); break;
            case 2: figures.m_links[ 0 ].m_peerId = 0; break;
            case 3: figures.m_links[ 1 ].m_peerId = figures.m_links[ 0 ].m_peerId; break;
            case 4: figures.m_links[ 1 ].m_peerId = DRN::DRN_MAX_PEER_ID + 1; break;
            case 5: figures.m_links[ 1 ].m_peerId = from; figures.m_links.erase( figures.m_links.begin() ); break;
            case 6: figures.m_added[ "speed" ] = 1001; break;
            case 7: figures.m_added[ "" ] = 1; break;
            case 8: break;      // cut off
            case 9: figures.m_added[ "speed" ] = 1000; break;
            default: break;
        }
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        figures.Write( writer );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() - ( 8 == i ? 1 : 0 ) );
        bool isGood = 0 == i || 9 == i;
        ASSERT_TRUE( isGood == service.OnPartMessage( from, DRN::DRN_SESSION_FIGURES, reader ) );
        DRN::CDRNLeaderFigures kept;
        ASSERT_TRUE( service.GetFigures( from, kept ) );
        ASSERT_TRUE( kept.m_ramMiB == ( 9 == i ? 123465u : 123456u ) );
    }
    CORE::CDynamicBuffer unknown;
    DRN::CDRNWireWriter writer( unknown );
    good.m_peerId = 99;
    good.Write( writer );
    DRN::CDRNWireReader reader( unknown.GetConstBufferPtr(), writer.GetOffset() );
    DRN::CDRNLeaderFigures kept;
    service.OnPartMessage( 99, DRN::DRN_SESSION_FIGURES, reader );
    ASSERT_FALSE( service.GetFigures( 99, kept ) );
}

/*-------------------------------------------------------------------------*/

/** A session without an election measures and sends nothing of this */
void
TestNoElectionNoFigures( void )
{GUCEF_TRACE;

    CFigureGroup g( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "figures-none", "mem" );
    g.group.sessionSettings.m_leaderElection.m_enabled = false;
    REQUIRE_TRUE( g.group.Prepare() && g.group.Prepare() );
    REQUIRE_TRUE( g.group.Host() );
    REQUIRE_TRUE( g.group.Join( 1 ) );
    DRNTEST::PumpFor( 400 );
    for ( UInt32 i=0; i<2; ++i )
    {
        MT::CScopeMutex lock( g.group[ i ].GetNode().GetLock() );
        UInt32 rtt = 0;
        UInt32 variance = 0;
        DRN::CDRNPeerLinkPtr link = g.group[ i ].GetLinkToMember( g.group[ 1 - i ].GetLocalPeerId() );
        REQUIRE_TRUE( !link.IsNULL() );
        ASSERT_FALSE( link->GetProbeRtt( rtt, variance ) );
        DRN::TDRNLeaderFiguresVector all;
        CFigureGroup::GetService( g.group[ i ] ).GetAllFigures( all );
        ASSERT_TRUE( all.empty() );
    }
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeaderFiguresTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderFigures" );

    GUCEF_TESTFW_TESTCASE( "Figures: Every member has those of all: links, machine and application" )
    try
    {
        TestFiguresOfAll( DRN::DRN_TOPOLOGY_CLIENT_SERVER );
        TestFiguresOfAll( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Figures: The end that accepted a link reports whether the other one can be reached" )
    try
    {
        TestReachOfOther( DRN::DRN_TOPOLOGY_CLIENT_SERVER );
        TestReachOfOther( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Figures: Those that cannot be are refused" )
    try
    {
        TestFalseFigures();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Figures: A session without an election has none" )
    try
    {
        TestNoElectionNoFigures();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probe: Measures there and back without the word of the other end, when asked to" )
    try
    {
        TestProbe();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probe: Only peers that know it get one" )
    try
    {
        TestProbeOfOlderPeer();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probe: A new way is measured from the start, the old figures stay until then" )
    try
    {
        TestProbeOfNewRoute();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: The share of lost packets, late ones not counted" )
    try
    {
        TestLoss();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: The share of lost packets starts again on a new way" )
    try
    {
        TestLossOfNewRoute();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: The size of datagrams counts as it is once the channel connected" )
    try
    {
        TestPacketSizeOnceConnected();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: Times that no clock has are ignored" )
    try
    {
        TestExtremeTimes();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: A handshake with a link epoch that no clock has is refused" )
    try
    {
        TestExtremeEpochs();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: A peer refuses with a reason there is" )
    try
    {
        TestReasons();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: Packets that wait for the receive limits keep no memory once used" )
    try
    {
        TestDeferredMemory();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: What waits for a peer that takes nothing is limited" )
    try
    {
        TestBacklog();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Link: The length of a frame has 32 bits" )
    try
    {
        TestFrameLength();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
