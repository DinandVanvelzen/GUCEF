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
#include <new>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#include "TestDRNAllocationCounter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNALLOCATIONCOUNTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#include "TestDRNLinkHalves.h"
#define GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

#include "TestDRNLinkAcknowledgement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE        GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)   GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t)  GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

namespace {

static const UInt8 MinorWithFeatures = DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES;
static const UInt8 MinorWithoutFeatures = DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;

/*-------------------------------------------------------------------------*/

static UInt64 g_simulatedNow = 0;

static UInt64
GetSimulatedNow( void )
{GUCEF_TRACE;

    return g_simulatedNow;
}

/*-------------------------------------------------------------------------*/

/** While it exists the clocks of the module stand still but for what the test adds to g_simulatedNow */
class CSimulatedTime
{
    public:

    CSimulatedTime( void )
    {GUCEF_TRACE;

        g_simulatedNow = 10000000;
        DRN::CDRNClock::SetTimeSource( &GetSimulatedNow );
    }

    ~CSimulatedTime()
    {GUCEF_TRACE;

        DRN::CDRNClock::SetTimeSource( GUCEF_NULL );
    }
};

/*-------------------------------------------------------------------------*/

/** The receiver of a link that lets the test at it. It can collect the messages until the end of the pass */
class CObservedReceiver : public DRN::CDRNBalancedLinkReceiver          ,
                          private DRN::CIDRNLinkMessageSink
{
    public:

    UInt32 features;                    /**< of the last plan */
    UInt32 plansApplied;
    bool isCollecting;
    UInt32 handedOverAtEnd;             /**< messages of EndPass() */
    bool keepsConditions;               /**< those that the test set, whatever the sender tells */

    CObservedReceiver( bool collects )
        : DRN::CDRNBalancedLinkReceiver(), DRN::CIDRNLinkMessageSink(), features( 0 ), plansApplied( 0 ), isCollecting( collects ), handedOverAtEnd( 0 ), keepsConditions( false )
        , m_sink( GUCEF_NULL ), m_isRestricted( false ), m_collected() {}

    virtual ~CObservedReceiver() {}

    virtual void ApplyPlan( const DRN::CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {
        features = plan.m_features;
        ++plansApplied;
        DRN::CDRNBalancedLinkReceiver::ApplyPlan( plan );
    }

    void KeepConditions( bool isUrgent, UInt64 bytesPerSecond )
    {
        keepsConditions = true;
        DRN::CDRNBalancedLinkReceiver::SetAckConditions( isUrgent, bytesPerSecond );
    }

    virtual void SetAckConditions( bool isUrgent, UInt64 bytesPerSecond ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !keepsConditions )
            DRN::CDRNBalancedLinkReceiver::SetAckConditions( isUrgent, bytesPerSecond );
    }

    virtual void SetPreAuthRestricted( bool restricted ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_isRestricted = restricted;
        DRN::CDRNBalancedLinkReceiver::SetPreAuthRestricted( restricted );
    }

    virtual DRN::CDRNLinkReliability::TPacketResult ProcessPacket( UInt64 now, const UInt8* packet, UInt32 packetSize, UInt8 packetKind, DRN::CIDRNLinkMessageSink& sink,
                                                                   DRN::CDRNPacketHeader& header, UInt32& lostBefore, UInt32& refusedMessages ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !isCollecting || m_isRestricted )
            return DRN::CDRNBalancedLinkReceiver::ProcessPacket( now, packet, packetSize, packetKind, sink, header, lostBefore, refusedMessages );
        m_sink = &sink;
        return DRN::CDRNBalancedLinkReceiver::ProcessPacket( now, packet, packetSize, packetKind, *this, header, lostBefore, refusedMessages );
    }

    virtual void EndPass( UInt64 now, DRN::CIDRNLinkMessageSink& sink ) GUCEF_VIRTUAL_OVERRIDE
    {
        DRN::CDRNBalancedLinkReceiver::EndPass( now, sink );
        handedOverAtEnd += (UInt32) m_collected.size();
        HandOver( sink );
    }

    private:

    class CCollected
    {
        public:
        DRN::CDRNMessageView view;
        CORE::CDynamicBuffer payload;
    };

    bool HandOver( DRN::CIDRNLinkMessageSink& sink )
    {
        GUCEF::vector< CCollected > messages;
        messages.swap( m_collected );
        for ( size_t i=0; i<messages.size(); ++i )
        {
            messages[ i ].view.payload = static_cast< const UInt8* >( messages[ i ].payload.GetConstBufferPtr() );
            if ( !sink.OnLinkMessage( messages[ i ].view ) )
                return false;
        }
        return true;
    }

    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::DRN_MSGCLASS_LINK == message.msgClass )
            return HandOver( *m_sink ) && m_sink->OnLinkMessage( message );
        m_collected.push_back( CCollected() );
        m_collected.back().view = message;
        m_collected.back().payload.CopyFrom( 0, message.payloadSize, message.payload );
        return true;
    }

    DRN::CIDRNLinkMessageSink* m_sink;
    bool m_isRestricted;
    GUCEF::vector< CCollected > m_collected;
};

/*-------------------------------------------------------------------------*/

static GUCEF::vector< CObservedReceiver* > g_receivers;      /**< in the order in which links made them, not owned */
static bool g_collect = false;

/** "balanced" with a receiver the test gets at */
class CObservedMachinery : public DRN::CDRNBalancedMachinery
{
    public:

    virtual DRN::CIDRNLinkReceiverPtr CreateLinkReceiver( const DRN::CDRNLinkPlan& /* plan */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        g_receivers.push_back( GUCEF_NEW CObservedReceiver( g_collect ) );
        return DRN::CIDRNLinkReceiverPtr( g_receivers.back() );
    }
};

static CORE::CTFactory< DRN::CIDRNMachinery, CObservedMachinery, MT::CMutex > g_observedFactory;

/*-------------------------------------------------------------------------*/

/** One end of a path in simulated time */
class CPathChannel : public DRN::CIDRNChannel
{
    public:

    CSimulatedBottleneck* outgoing;             /**< not owned */
    CSimulatedBottleneck* incoming;             /**< not owned */
    CPathChannel* peer;                         /**< not owned */
    CPathChannel* direct;                       /**< not owned: packets go to this one at once, from within SendPacket(); GUCEF_NULL = over the path */
    UInt32 packets;                             /**< sent */
    UInt64 bytes;
    UInt32 dropNext;                            /**< so many packets are lost before they reach the path */
    UInt32 tamperAt;                            /**< the packet with this number, from 1 on, is changed; 0 = none */
    UInt32 tamperFromEnd;                       /**< which byte: 0 = the last one */
    CORE::CDynamicBuffer tamperPattern;         /**< when not empty: the last byte of the first place where this is found, instead */
    UInt8 tamperValue;
    bool isTampered;
    GUCEF::vector< DRN::CDRNPacketHeader > lost;    /**< of the packets dropped by dropNext: anybody on the way can read it */
    UInt32 refuseNext;                          /**< so many packets are not taken */
    CSimulatedRandom* trouble;                  /**< not owned */
    UInt32 troublePercent;                      /**< so many packets are lost, come twice or late */

    CPathChannel( void )
        : DRN::CIDRNChannel(), outgoing( GUCEF_NULL ), incoming( GUCEF_NULL ), peer( GUCEF_NULL ), direct( GUCEF_NULL ), packets( 0 ), bytes( 0 ), dropNext( 0 ), tamperAt( 0 ), tamperFromEnd( 0 )
        , tamperPattern(), tamperValue( 0 ), isTampered( false )
        , lost(), refuseNext( 0 ), trouble( GUCEF_NULL ), troublePercent( 0 ), m_capabilities(), m_isConnected( true ), m_changed(), m_view(), m_eventData( &m_view ), m_pulseGenerator()
    {
        m_capabilities.m_isReliable = false;
        m_capabilities.m_isDatagram = true;
        m_capabilities.m_maxPacketSize = 1200;
    }

    virtual ~CPathChannel() { SignalUpcomingObserverDestruction(); }

    void SetStream( void )
    {
        m_capabilities.m_isReliable = true;
        m_capabilities.m_isDatagram = false;
    }

    void Deliver( void )
    {
        for ( size_t i=0; i<m_late.size() && m_isConnected; )
        {
            if ( m_late[ i ].time > g_simulatedNow )
            {
                ++i;
                continue;
            }
            CORE::CDynamicBuffer bytesOfPacket( m_late[ i ].data );
            m_late.erase( m_late.begin() + i );
            Give( bytesOfPacket.GetConstBufferPtr(), bytesOfPacket.GetDataSize() );
        }
        while ( m_isConnected )
        {
            const CSimulatedPacket* packet = incoming->Receive( g_simulatedNow );
            if ( GUCEF_NULL == packet )
                return;
            Give( packet->GetData(), packet->GetSize() );
        }
    }

    void Give( const void* data, UInt32 size )
    {
        m_view.LinkTo( data, size );
        NotifyObservers( PacketReceivedEvent, &m_eventData );
    }

    void Disconnect( void )
    {
        m_isConnected = false;
        NotifyObservers( ChannelDisconnectedEvent );
    }

    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_isConnected )
            return false;
        if ( refuseNext > 0 )
        {
            --refuseNext;
            return false;
        }
        ++packets;
        bytes += size;
        if ( packets == tamperAt )
        {
            m_changed.SetDataSize( 0 );
            m_changed.CopyFrom( 0, size, data );
            UInt8* changed = static_cast< UInt8* >( m_changed.GetBufferPtr() );
            UInt32 patternSize = tamperPattern.GetDataSize();
            UInt32 place = size - 1 - tamperFromEnd;
            for ( UInt32 i=0; 0 != patternSize && i + patternSize <= size; ++i )
            {
                if ( 0 == memcmp( changed + i, tamperPattern.GetConstBufferPtr(), patternSize ) )
                {
                    place = i + patternSize - 1;
                    break;
                }
            }
            isTampered = changed[ place ] != tamperValue;
            changed[ place ] = tamperValue;
            data = changed;
        }
        if ( dropNext > 0 )
        {
            --dropNext;
            CORE::CDynamicBuffer copy;
            copy.CopyFrom( 0, size, data );
            static_cast< UInt8* >( copy.GetBufferPtr() )[ 0 ] = DRN::DRN_PROTOCOL_ID;
            DRN::CDRNWireReader reader( copy.GetConstBufferPtr(), size );
            DRN::CDRNPacketHeader header;
            if ( DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
                lost.push_back( header );
            return true;
        }
        if ( GUCEF_NULL != trouble && trouble->GetBelow( 100 ) < troublePercent )
        {
            UInt32 kind = trouble->GetBelow( 3 );
            if ( 0 == kind )
                return true;
            CLate late;
            late.time = g_simulatedNow + 30000 + trouble->GetBelow( 150000 );
            late.data.CopyFrom( 0, size, data );
            peer->m_late.push_back( late );
            if ( 1 == kind )
                return true;
        }
        if ( GUCEF_NULL != direct )
            direct->Give( data, size );
        else
        {
            PauseFailingAllocation( true );
            outgoing->Send( g_simulatedNow, 0, data, size );
            PauseFailingAllocation( false );
        }
        return true;
    }

    virtual bool Connect( const DRN::CDRNEndpoint& /* remote */ ) GUCEF_VIRTUAL_OVERRIDE                { return true; }
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE                                                    { m_isConnected = false; }
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE                                        { return m_isConnected; }
    virtual const DRN::CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE     { return m_capabilities; }
    virtual DRN::CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE                     { return DRN::CDRNEndpoint( "path://127.0.0.1:1" ); }
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE                            { return "path"; }
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE      { m_pulseGenerator = pulseGenerator; }
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE               { return m_pulseGenerator; }

    private:

    class CLate
    {
        public:
        UInt64 time;
        CORE::CDynamicBuffer data;
    };

    GUCEF::vector< CLate > m_late;              /**< on their way to this end, later than the others */
    DRN::CDRNChannelCapabilities m_capabilities;
    bool m_isConnected;
    CORE::CDynamicBuffer m_changed;
    CORE::CDynamicBuffer m_view;
    DRN::CDRNPacketEventData m_eventData;
    CORE::PulseGeneratorPtr m_pulseGenerator;
};

/*-------------------------------------------------------------------------*/

/** Whether a payload made by FillPayload() is what it was */
static bool
IsPayload( const CORE::CDynamicBuffer& payload, UInt32 number )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
    for ( UInt32 i=0; i<payload.GetDataSize(); ++i )
        if ( bytes[ i ] != (UInt8) ( number * 31 + i ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static void
FillPayload( UInt8* bytes, UInt32 size, UInt32 number )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<size; ++i )
        bytes[ i ] = (UInt8) ( number * 31 + i );
}

/*-------------------------------------------------------------------------*/

/** Takes the messages of a link, which are numbered by their opcode */
class CPathEnd : public CORE::CObserver
{
    public:

    DRN::CDRNPeerLinkPtr link;
    CPathChannel* channel;                      /**< owned by the link and by this object */
    CObservedReceiver* receiver;                /**< of the link, NULL before it starts */
    UInt32 messages;
    UInt64 payloadBytes;
    UInt32 wrong;                               /**< with other bytes than were sent, or twice */
    UInt32 weakMessages;                        /**< not of kind AEAD */
    UInt32 limitsExceeded;
    UInt32 closed;
    DRN::TDRNLinkReason reason;
    UInt32 answersBelow;                        /**< a message with a number below this is answered with the next one and a flush, from within its event */

    CPathEnd( void )
        : CORE::CObserver(), link( GUCEF_NEW DRN::CDRNPeerLink() ), channel( GUCEF_NEW CPathChannel() ), receiver( GUCEF_NULL ), messages( 0 ), payloadBytes( 0 ), wrong( 0 ), weakMessages( 0 ), limitsExceeded( 0 )
        , closed( 0 ), reason( DRN::DRN_LINKREASON_NONE ), answersBelow( 0 ), m_channel( channel ), m_seen()
    {
        m_seen.resize( 70000, 0 );
        SubscribeTo( link.GetPointerAlways() );
    }

    virtual ~CPathEnd() { SignalUpcomingObserverDestruction(); }

    const DRN::CIDRNChannelPtr& GetChannel( void ) const { return m_channel; }

    void ForgetSeen( void ) { memset( &m_seen[ 0 ], 0, m_seen.size() ); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNPeerLink::MessageReceivedEvent == eventid )
        {
            const DRN::CDRNLinkMessage& message = static_cast< const DRN::CDRNLinkMessageEventData* >( eventdata )->GetData();
            UInt32 number = message.m_opcode;
            ++messages;
            payloadBytes += message.m_payload.GetDataSize();
            if ( DRN::DRN_PACKETKIND_AEAD != message.m_packetKind )
                ++weakMessages;
            if ( number < answersBelow )
            {
                UInt8 answer[ 900 ];
                UInt32 size = 100 + ( number + 1 ) % 700;
                FillPayload( answer, size, number + 1 );
                link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, number + 1, answer, size );
                link->Flush();
            }
            if ( number != message.m_opcode || number >= m_seen.size() || 0 != m_seen[ number ] || !IsPayload( message.m_payload, number ) )
                ++wrong;
            else
                m_seen[ number ] = 1;
        }
        if ( DRN::CDRNPeerLink::PeerLimitExceededEvent == eventid )
            ++limitsExceeded;
        if ( DRN::CDRNPeerLink::LinkClosedEvent == eventid )
        {
            ++closed;
            reason = static_cast< DRN::CDRNLinkClosedEventData* >( eventdata )->GetData().m_reason;
        }
    }

    private:

    DRN::CIDRNChannelPtr m_channel;
    GUCEF::vector< UInt8 > m_seen;
};

/*-------------------------------------------------------------------------*/

/** Two links over a path in simulated time. ends[ 0 ] connects, ends[ 1 ] accepts; ways[ e ] takes what ends[ e ] sends */
class CPathLinks
{
    public:

    CSimulatedTime time;
    CSimulatedBottleneck ways[ 2 ];
    CPathEnd ends[ 2 ];
    DRN::CDRNLinkSettings settings[ 2 ];
    CORE::CString secret;                       /**< empty = anonymous */

    explicit CPathLinks( bool isEncrypted, bool collects = false )
        : time(), ways(), ends(), settings(), secret()
    {GUCEF_TRACE;

        g_receivers.clear();
        g_collect = collects;
        DRN::CDRNGlobal::Instance()->GetMachineryFactory().RegisterConcreteFactory( "observed", &g_observedFactory );
        for ( UInt32 e=0; e<2; ++e )
        {
            ways[ e ].Configure( 0, 30000, 0, 0.0 );
            ways[ e ].SetSeed( 17 + e );
            ends[ e ].channel->outgoing = &ways[ e ];
            ends[ e ].channel->incoming = &ways[ 1 - e ];
            ends[ e ].channel->peer = ends[ 1 - e ].channel;
            DRN::CDRNLinkSettings& s = settings[ e ];
            s.m_nodeId = 0 == e ? "a" : "b";
            s.m_plan.m_machinery = "observed";
            s.m_protocolMinor = MinorWithFeatures;
            s.m_requireEncryption = isEncrypted;
            s.m_limits.m_maxMessagesPerSecond = 0;
            s.m_limits.m_maxBytesPerSecond = 0;
            if ( isEncrypted )
            {
                s.m_ciphers.push_back( DRN::CDRNSecurityPolicy().m_ciphers.front() );
                s.m_haveStaticKey = DRN::CDRNCrypto::GenerateKeyAgreementKeyPair( s.m_staticPrivateKey, s.m_staticPublicKey );
            }
        }
    }

    ~CPathLinks()
    {GUCEF_TRACE;

        g_receivers.clear();
        g_collect = false;
    }

    /** Both ends take what arrived and do a pass, then time goes on */
    void Work( UInt32 stepUs = 1000 )
    {GUCEF_TRACE;

        for ( UInt32 e=0; e<2; ++e )
        {
            ends[ e ].channel->Deliver();
            ends[ e ].link->Tick( g_simulatedNow );
        }
        g_simulatedNow += stepUs;
    }

    void WorkFor( UInt32 milliseconds, UInt32 stepUs = 1000 )
    {GUCEF_TRACE;

        for ( UInt64 end = g_simulatedNow + (UInt64) milliseconds * 1000; g_simulatedNow < end; )
            Work( stepUs );
    }

    bool AreOperational( void ) const { return ends[ 0 ].link->IsOperational() && ends[ 1 ].link->IsOperational(); }

    DRN::CIDRNAuthenticatorPtr MakeAuthenticator( void ) const
    {GUCEF_TRACE;

        if ( secret.IsNULLOrEmpty() )
            return DRN::CIDRNAuthenticatorPtr( GUCEF_NEW DRN::CDRNAnonymousAuthenticator() );
        DRN::CDRNSharedSecretAuthenticator* authenticator = GUCEF_NEW DRN::CDRNSharedSecretAuthenticator();
        authenticator->SetSecret( secret );
        return DRN::CIDRNAuthenticatorPtr( authenticator );
    }

    bool Start( void )
    {GUCEF_TRACE;

        if ( !ends[ 1 ].link->StartAccept( ends[ 1 ].GetChannel(), settings[ 1 ], MakeAuthenticator() ) ||
             !ends[ 0 ].link->StartConnect( ends[ 0 ].GetChannel(), DRN::CDRNEndpoint( "path://127.0.0.1:1" ), settings[ 0 ], MakeAuthenticator() ) )
            return false;
        if ( 2 != g_receivers.size() )
            return false;
        ends[ 1 ].receiver = g_receivers[ 0 ];
        ends[ 0 ].receiver = g_receivers[ 1 ];
        return true;
    }

    bool Link( UInt32 milliseconds = 1000 )
    {GUCEF_TRACE;

        if ( !Start() )
            return false;
        for ( UInt32 i=0; i<milliseconds && !AreOperational(); ++i )
            Work();
        if ( !AreOperational() )
            return false;
        WorkFor( 200 );
        return true;
    }

    bool Send( UInt32 e, UInt8 lane, UInt32 number, UInt32 size = 64, UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD, UInt8 msgClass = DRN::DRN_MSGCLASS_APP )
    {GUCEF_TRACE;

        UInt8 payload[ 1100 ];
        FillPayload( payload, size, number );
        return ends[ e ].link->Send( lane, msgClass, number, payload, size, packetKind );
    }
};

/*-------------------------------------------------------------------------*/

/** A packet as anybody can make it who has no keys */
class CForgedPacket
{
    public:

    DRN::CDRNPacketHeader header;

    explicit CForgedPacket( UInt32 sequence )
        : header(), m_messages() { header.sequence = sequence; }

    void Clear( void ) { m_messages.clear(); }

    void Add( UInt8 msgClass, UInt32 opcode, UInt8 lane, UInt32 laneSequence, const void* payload, UInt32 size )
    {GUCEF_TRACE;

        CMessage message;
        message.msgClass = msgClass;
        message.opcode = opcode;
        message.lane = lane;
        message.laneSequence = laneSequence;
        if ( size > 0 )
            message.payload.CopyFrom( 0, size, payload );
        m_messages.push_back( message );
    }

    /** Lane 0 from here on */
    void SetFirstLaneSequence( UInt32 laneSequence )
    {GUCEF_TRACE;

        for ( size_t i=0; i<m_messages.size(); ++i )
            if ( DRN::DRN_LANE_RELIABLE_ORDERED == m_messages[ i ].lane )
                m_messages[ i ].laneSequence = laneSequence++;
    }

    void Give( CPathChannel& channel ) const
    {GUCEF_TRACE;

        CORE::CDynamicBuffer packet;
        DRN::CDRNWireWriter writer( packet );
        DRN::CDRNPacketCodec::WriteHeader( writer, header );
        for ( size_t i=0; i<m_messages.size(); ++i )
            DRN::CDRNPacketCodec::WriteMessage( writer, m_messages[ i ].msgClass, m_messages[ i ].opcode, m_messages[ i ].lane, m_messages[ i ].laneSequence,
                                                m_messages[ i ].payload.GetConstBufferPtr(), m_messages[ i ].payload.GetDataSize() );
        channel.Give( packet.GetConstBufferPtr(), writer.GetOffset() );
    }

    private:

    class CMessage
    {
        public:
        UInt8 msgClass;
        UInt32 opcode;
        UInt8 lane;
        UInt32 laneSequence;
        CORE::CDynamicBuffer payload;
    };

    GUCEF::vector< CMessage > m_messages;
};

/*-------------------------------------------------------------------------*/

/** A sink that has no use for the messages */
class CNoSink : public DRN::CIDRNLinkMessageSink
{
    public:

    UInt32 messages;
    UInt32 linkMessages;

    CNoSink( void ) : DRN::CIDRNLinkMessageSink(), messages( 0 ), linkMessages( 0 ) {}
    virtual ~CNoSink() {}
    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++( DRN::DRN_MSGCLASS_LINK == message.msgClass ? linkMessages : messages );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** Halves by themselves, with a peer that takes ranges */
static void
EnableRanges( CLinkHalves& halves )
{GUCEF_TRACE;

    DRN::CDRNLinkPlan plan;
    plan.m_ackDelayUs = 5000;
    plan.m_ackEveryPackets = 16;
    plan.m_minRetransmitTimeoutUs = 50000;
    plan.m_features = DRN::DRN_FEATURE_ACK_RANGES;
    halves.GetReceiver().ApplyPlan( plan );
    halves.GetSender().ApplyPlan( plan );
}

/*-------------------------------------------------------------------------*/

/** @return false when from had no packet or to did not take it */
static bool
PassPacket( CLinkHalves& from, CLinkHalves& to, UInt64 now, bool force, bool isLost, CNoSink& sink, UInt32* packetSize = GUCEF_NULL )
{GUCEF_TRACE;

    const UInt8* packet = GUCEF_NULL;
    UInt32 size = 0;
    if ( !from.GetSender().Tick( now ) || !from.BuildPacket( now, force, packet, size ) )
        return false;
    if ( GUCEF_NULL != packetSize )
        *packetSize = size;
    if ( isLost )
        return true;
    DRN::CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    UInt32 refused = 0;
    return DRN::CDRNLinkReliability::PACKET_ACCEPTED == to.GetReceiver().ProcessPacket( now, packet, size, DRN::DRN_PACKETKIND_AEAD, sink, header, lostBefore, refused );
}

/*-------------------------------------------------------------------------*/

static bool
QueueReliable( CLinkHalves& halves )
{GUCEF_TRACE;

    return halves.QueueMessage( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
}

/*-------------------------------------------------------------------------*/

/** A packet with a DRN_LINK_ACK_RANGES of these numbers, as a peer can write it, given to halves as packetKind */
static DRN::CDRNLinkReliability::TPacketResult
GiveRanges( CLinkHalves& halves, UInt32 sequence, const UInt32* numbers, UInt32 count, UInt32 cutBytes = 0, UInt32 copies = 1, UInt8 lane = DRN::DRN_LANE_UNRELIABLE, UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD, UInt32* linkMessages = GUCEF_NULL )
{GUCEF_TRACE;

    UInt8 payload[ 1024 ];
    UInt32 size = 0;
    for ( UInt32 i=0; i<count; ++i )
        size += DRN::CDRNWireWriter::EncodeVarUInt64( numbers[ i ], payload + size );
    size = size > cutBytes ? size - cutBytes : 0;
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    DRN::CDRNPacketHeader header;
    header.sequence = sequence;
    DRN::CDRNPacketCodec::WriteHeader( writer, header );
    for ( UInt32 i=0; i<copies; ++i )
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ACK_RANGES, lane, i, payload, size );
    CNoSink sink;
    UInt32 lostBefore = 0;
    UInt32 refused = 0;
    DRN::CDRNLinkReliability::TPacketResult result = halves.GetReceiver().ProcessPacket( 1000000, static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset(), packetKind, sink, header, lostBefore, refused );
    if ( GUCEF_NULL != linkMessages )
        *linkMessages = sink.linkMessages;
    return result;
}

/*-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------*/

void
PerformDRNLinkAcknowledgementTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LinkAcknowledgement" );

    GUCEF_TESTFW_TESTCASE( "The window of the packets received gives the ranges of what it has, at the wrap too" )
    try
    {
        static const UInt32 Starts[] = { 1, 5000, 0xFFFFFFF0u, 0xFFFFFC00u, 0x7FFFFFF0u };
        static const UInt32 Chances[] = { 0, 20, 300, 900 };
        CSimulatedRandom random;
        GUCEF::vector< UInt32 > seen;
        for ( size_t i=0; i<20; ++i )
        {
            DRN::CDRNSequenceWindow window;
            DRN::CDRNAckRanges ranges;
            window.GetRanges( 1024, ranges );
            ASSERT_TRUE( ranges.IsEmpty() );
            seen.clear();
            UInt32 sequence = Starts[ i % 5 ];
            for ( UInt32 n=0; n<1500; ++n )
            {
                if ( random.GetNext() % 1000 >= Chances[ i / 5 ] || 0 == n )
                {
                    UInt32 gap = 0;
                    window.Accept( sequence, gap );
                    seen.push_back( sequence );
                }
                if ( 0 == ++sequence )
                    sequence = 1;
                if ( 0 != n % 97 )
                    continue;

                UInt32 span = 0 == n % 2 ? 1024 : 1 + n % 700;
                window.GetRanges( span, ranges );
                ASSERT_TRUE( ranges.GetNewest() == window.GetHighest() );
                UInt32 oldestTold = ranges.GetRange( ranges.GetRangeCount() - 1 ).GetOldest();
                bool isFull = DRN::CDRNAckRanges::MaxRanges == ranges.GetRangeCount();
                UInt32 right = 0;
                UInt32 first = seen.size() > 1024 ? (UInt32) seen.size() - 1024 : 0;
                UInt32 checked = 0;
                for ( UInt32 k=first; k<seen.size(); ++k )
                {
                    UInt32 distance = window.GetHighest() - seen[ k ];
                    bool isTold = distance < span && ( !isFull || distance <= window.GetHighest() - oldestTold );
                    ++checked;
                    if ( isTold == ranges.Contains( seen[ k ] ) )
                        ++right;
                }
                ASSERT_TRUE( right == checked );
                UInt32 told = 0;
                for ( UInt32 k=0; k<ranges.GetRangeCount(); ++k )
                    told += ranges.GetRange( k ).length;
                UInt32 expected = 0;
                for ( UInt32 k=first; k<seen.size(); ++k )
                    if ( ranges.Contains( seen[ k ] ) )
                        ++expected;
                ASSERT_TRUE( told == expected );
            }
        }

        // a peer that sends a packet with the sequence 0 changes nothing
        DRN::CDRNSequenceWindow window;
        DRN::CDRNAckRanges ranges;
        UInt32 gap = 0;
        window.Accept( 0xFFFFFFFFu, gap );
        window.Accept( 0, gap );
        window.GetRanges( 1024, ranges );
        ASSERT_TRUE( 1 == ranges.GetRangeCount() && ranges.Contains( 0xFFFFFFFFu ) );
        window.Accept( 1, gap );
        window.Accept( 2, gap );
        window.GetRanges( 1024, ranges );
        ASSERT_TRUE( 2 == ranges.GetRangeCount() && 2 == ranges.GetRange( 0 ).length && 1 == ranges.GetRange( 1 ).length );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "With a peer that takes ranges an acknowledgement waits until it is due, and unreliable messages ask for one" )
    try
    {
        CLinkHalves a, b;
        CNoSink sink;
        a.Reset( false, 1150, 1 );
        b.Reset( false, 1150, 1 );
        EnableRanges( a );
        EnableRanges( b );
        DRN::CIDRNLinkReceiver& receiver = b.GetReceiver();

        // an echo asks for nothing
        a.QueueMessage( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, GUCEF_NULL, 0, GUCEF_NULL, 0 );
        ASSERT_TRUE( PassPacket( a, b, 10000, false, false, sink ) );
        ASSERT_TRUE( !receiver.IsAckDue( 1000000 ) && DRN::DRN_TIME_NEVER == receiver.GetNextAckTime() );

        a.QueueMessage( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
        ASSERT_TRUE( PassPacket( a, b, 20000, false, false, sink ) );
        ASSERT_TRUE( !receiver.IsAckDue( 24999 ) && receiver.IsAckDue( 25000 ) && 25000 == receiver.GetNextAckTime() );
        ASSERT_FALSE( PassPacket( b, a, 24000, false, false, sink ) );
        ASSERT_TRUE( PassPacket( b, a, 25000, true, false, sink ) );
        ASSERT_TRUE( 2 == a.GetStats().m_packetsAcked && !receiver.IsAckDue( 1000000 ) );

        for ( UInt32 i=0; i<16; ++i )
        {
            ASSERT_FALSE( receiver.IsAckDue( 30000 ) );
            QueueReliable( a );
            ASSERT_TRUE( PassPacket( a, b, 30000, false, false, sink ) );
        }
        ASSERT_TRUE( receiver.IsAckDue( 30000 ) && PassPacket( b, a, 30000, true, false, sink ) );

        // beside a connection that goes first
        receiver.SetAckConditions( true, DRN::DRN_UNLIMITED );
        QueueReliable( a );
        ASSERT_TRUE( PassPacket( a, b, 40000, false, false, sink ) );
        ASSERT_TRUE( !receiver.IsAckDue( 40999 ) && receiver.IsAckDue( 41000 ) );
        QueueReliable( a );
        ASSERT_TRUE( PassPacket( a, b, 40000, false, false, sink ) && receiver.IsAckDue( 40000 ) );
        ASSERT_TRUE( PassPacket( b, a, 40000, true, false, sink ) );

        // a slow way back: a twentieth of 100000 bytes a second is a packet of 100 bytes per 20 ms, also when packets are missing
        receiver.SetAckConditions( true, 100000 );
        for ( UInt32 i=0; i<40; ++i )
        {
            QueueReliable( a );
            ASSERT_TRUE( PassPacket( a, b, 50000, false, 7 == i, sink ) );
        }
        ASSERT_TRUE( !receiver.IsAckDue( 59999 ) && receiver.IsAckDue( 60000 ) && 60000 == receiver.GetNextAckTime() );
        receiver.SetAckConditions( false, 0 );
        ASSERT_TRUE( !receiver.IsAckDue( 139999 ) && receiver.IsAckDue( 140000 ) );
        receiver.SetAckConditions( false, DRN::DRN_UNLIMITED );
        ASSERT_TRUE( receiver.IsAckDue( 52000 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "While a reliable message is missing acknowledgements come sooner, and at once when it arrives" )
    try
    {
        static const DRN::TDRNLane Lanes[] = { DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_LANE_RELIABLE_ORDERED };
        for ( UInt32 n=0; n<2; ++n )
        {
            CLinkHalves a, b;
            CNoSink sink;
            a.Reset( false, 1150, 1 );
            b.Reset( false, 1150, 1 );
            EnableRanges( a );
            EnableRanges( b );
            DRN::CIDRNLinkReceiver& receiver = b.GetReceiver();

            CORE::CDynamicBuffer late;
            const UInt8* packet = GUCEF_NULL;
            UInt32 size = 0;
            a.QueueMessage( Lanes[ n ], DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
            ASSERT_TRUE( a.BuildPacket( 10000, false, packet, size ) );
            late.CopyFrom( 0, size, packet );
            a.QueueMessage( Lanes[ n ], DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
            ASSERT_TRUE( PassPacket( a, b, 10000, false, false, sink ) );
            ASSERT_TRUE( !receiver.IsAckDue( 10999 ) && receiver.IsAckDue( 11000 ) );
            ASSERT_TRUE( PassPacket( b, a, 11000, true, false, sink ) );
            for ( UInt32 i=0; i<8; ++i )
            {
                ASSERT_FALSE( receiver.IsAckDue( 12000 ) );
                a.QueueMessage( Lanes[ n ], DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
                ASSERT_TRUE( PassPacket( a, b, 12000, false, false, sink ) );
            }
            ASSERT_TRUE( receiver.IsAckDue( 12000 ) && PassPacket( b, a, 12000, true, false, sink ) );

            DRN::CDRNPacketHeader header;
            UInt32 lostBefore = 0;
            UInt32 refused = 0;
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == receiver.ProcessPacket( 13000, static_cast< const UInt8* >( late.GetConstBufferPtr() ), late.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, sink, header, lostBefore, refused ) );
            ASSERT_TRUE( receiver.IsAckDue( 13000 ) && PassPacket( b, a, 13000, true, false, sink ) );
            a.QueueMessage( Lanes[ n ], DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
            ASSERT_TRUE( PassPacket( a, b, 20000, false, false, sink ) );
            ASSERT_TRUE( !receiver.IsAckDue( 24999 ) && receiver.IsAckDue( 25000 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ranges tell of packets far older than the header reaches, until the peer knows, and again when one comes late" )
    try
    {
        static const UInt32 First[] = { 1, 0xFFFFFF80u };
        for ( UInt32 f=0; f<2; ++f )
        {
            for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
            {
                CLinkHalves a, b;
                CNoSink sink;
                a.Reset( false, 1150, First[ f ] );
                b.Reset( false, 1150, First[ f ] );
                if ( 0 != hasRanges )
                {
                    EnableRanges( a );
                    EnableRanges( b );
                }
                CORE::CDynamicBuffer late;
                for ( UInt32 i=0; i<300; ++i )
                {
                    QueueReliable( a );
                    if ( 150 == i )
                    {
                        const UInt8* packet = GUCEF_NULL;
                        UInt32 size = 0;
                        ASSERT_TRUE( a.BuildPacket( 10000 + i, false, packet, size ) );
                        late.CopyFrom( 0, size, packet );
                        continue;
                    }
                    ASSERT_TRUE( PassPacket( a, b, 10000 + i, false, 10 == i || 11 == i, sink ) );
                }
                UInt32 size = 0;
                ASSERT_TRUE( PassPacket( b, a, 11000, true, false, sink, &size ) );
                ASSERT_TRUE( ( 0 != hasRanges ? 297u : 33u ) == a.GetStats().m_packetsAcked );
                ASSERT_TRUE( size < 60 );
                if ( 0 == hasRanges )
                    continue;

                // once a acknowledged that packet, the header says the rest
                QueueReliable( a );
                ASSERT_TRUE( PassPacket( a, b, 12000, false, false, sink ) );
                UInt32 sizeAfter = 0;
                ASSERT_TRUE( PassPacket( b, a, 17000, true, false, sink, &sizeAfter ) );
                ASSERT_TRUE( sizeAfter + 14 < size && 298 == a.GetStats().m_packetsAcked );

                // the one that was only late
                DRN::CDRNPacketHeader header;
                UInt32 lostBefore = 0;
                UInt32 refused = 0;
                ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == b.GetReceiver().ProcessPacket( 18000, static_cast< const UInt8* >( late.GetConstBufferPtr() ), late.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, sink, header, lostBefore, refused ) );
                ASSERT_TRUE( b.GetReceiver().IsAckDue( 23000 ) && PassPacket( b, a, 23000, true, false, sink ) );
                ASSERT_TRUE( 299 == a.GetStats().m_packetsAcked );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A packet that comes late while the peer is being told that it is missing is told too" )
    try
    {
        CLinkHalves a, b;
        CNoSink sink;
        a.Reset( false, 1150, 1 );
        b.Reset( false, 1150, 1 );
        EnableRanges( a );
        EnableRanges( b );
        CORE::CDynamicBuffer late;
        for ( UInt32 i=0; i<100; ++i )
        {
            QueueReliable( a );
            const UInt8* packet = GUCEF_NULL;
            UInt32 size = 0;
            if ( 20 != i )
            {
                ASSERT_TRUE( PassPacket( a, b, 10000, false, false, sink ) );
                continue;
            }
            ASSERT_TRUE( a.BuildPacket( 10000, false, packet, size ) );
            late.CopyFrom( 0, size, packet );
        }
        ASSERT_TRUE( PassPacket( b, a, 11000, true, false, sink ) && 99 == a.GetStats().m_packetsAcked );
        DRN::CDRNPacketHeader header;
        UInt32 lostBefore = 0;
        UInt32 refused = 0;
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == b.GetReceiver().ProcessPacket( 12000, static_cast< const UInt8* >( late.GetConstBufferPtr() ), late.GetDataSize(), DRN::DRN_PACKETKIND_AEAD, sink, header, lostBefore, refused ) );
        QueueReliable( a );
        ASSERT_TRUE( PassPacket( a, b, 12000, false, false, sink ) );
        ASSERT_TRUE( PassPacket( b, a, 17000, true, false, sink ) );
        ASSERT_TRUE( 101 == a.GetStats().m_packetsAcked );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "However many packets are missing, the ranges stay within their number, and the newest ones go" )
    try
    {
        CLinkHalves a, b;
        CNoSink sink;
        a.Reset( false, 1150, 1 );
        b.Reset( false, 1150, 1 );
        EnableRanges( a );
        EnableRanges( b );
        for ( UInt32 i=0; i<3000; ++i )
        {
            a.QueueMessage( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 );
            ASSERT_TRUE( PassPacket( a, b, 10000 + i, false, 0 == i % 2, sink ) );
        }
        UInt32 size = 0;
        ASSERT_TRUE( PassPacket( b, a, 20000, true, false, sink, &size ) );
        ASSERT_TRUE( size < 110 && DRN::CDRNAckRanges::MaxRanges == a.GetStats().m_packetsAcked );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ranges of a hostile peer are refused, or count for no more than was sent" )
    try
    {
        static const UInt32 Overlap[] = { 50, 0, 0, 2, 0, 10, 0, 10 };
        static const UInt32 GapFirst[] = { 50, 0, 0, 1, 3, 10 };
        static const UInt32 BelowZero[] = { 50, 0, 0, 1, 0, 60 };
        static const UInt32 NoRange[] = { 50, 0, 0, 0 };
        static const UInt32 NoLength[] = { 50, 0, 0, 1, 0, 0 };
        static const UInt32 NoNewest[] = { 0, 0, 0, 1, 0, 1 };
        static const UInt32 TooLong[] = { 200000, 0, 0, 1, 0, 65537 };
        static const UInt32 TooWide[] = { 200000, 0, 0, 2, 0, 1, 65535, 1 };
        static const UInt32 Trailing[] = { 50, 0, 0, 1, 0, 10, 1 };
        static const UInt32 Good[] = { 50, 300, 7, 2, 0, 10, 5, 20 };
        UInt32 many[ 4 + 2 * 33 ] = { 500, 0, 0, 33 };
        for ( UInt32 i=0; i<33; ++i )
        {
            many[ 4 + 2 * i ] = 0 == i ? 0 : 1;
            many[ 5 + 2 * i ] = 1;
        }
        typedef DRN::CDRNLinkReliability R;
        CLinkHalves a;
        CNoSink sink;
        a.Reset( false, 1150, 1 );
        EnableRanges( a );
        for ( UInt32 i=0; i<50; ++i )
        {
            QueueReliable( a );
            const UInt8* packet = GUCEF_NULL;
            UInt32 size = 0;
            ASSERT_TRUE( a.BuildPacket( 10000, false, packet, size ) );
        }
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, Overlap, 8 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, GapFirst, 6 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, BelowZero, 6 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, NoRange, 4 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, NoLength, 6 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, NoNewest, 6 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, TooLong, 6 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, TooWide, 8 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, Trailing, 7 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, many, 4 + 2 * 33 ) );
        for ( UInt32 cut=1; cut<=9; ++cut )
            ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, Good, 8, cut ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, Good, 8, 0, 2 ) );
        ASSERT_TRUE( R::PACKET_MALFORMED == GiveRanges( a, 1, Good, 8, 0, 1, DRN::DRN_LANE_RELIABLE_UNORDERED ) );
        ASSERT_TRUE( 0 == a.GetStats().m_packetsAcked && 0 == a.GetStats().m_packetsReceived );

        // in a packet without encryption, on a protected link, it is no message for the receiver: the link refuses it
        UInt32 linkMessages = 0;
        ASSERT_TRUE( R::PACKET_ACCEPTED == GiveRanges( a, 1, Good, 8, 0, 1, DRN::DRN_LANE_UNRELIABLE, DRN::DRN_PACKETKIND_MAC, &linkMessages ) );
        ASSERT_TRUE( 1 == linkMessages && 0 == a.GetStats().m_packetsAcked );

        // packets that were never sent: older ones than the first are nothing, newer ones are an invention
        static const UInt32 Older[] = { 0xFFFFFFF0u, 0, 0, 1, 0, 65536 };
        ASSERT_TRUE( R::PACKET_ACCEPTED == GiveRanges( a, 2, Older, 6 ) && 0 == a.GetStats().m_packetsAcked );
        ASSERT_TRUE( R::PACKET_ACCEPTED == GiveRanges( a, 3, Good, 8, 0, 1, DRN::DRN_LANE_UNRELIABLE, DRN::DRN_PACKETKIND_AEAD, &linkMessages ) );
        ASSERT_TRUE( 0 == linkMessages && 30 == a.GetStats().m_packetsAcked );
        static const UInt32 Beyond[] = { 51, 0, 0, 1, 0, 1 };
        ASSERT_TRUE( R::PACKET_PROTOCOL_ERROR == GiveRanges( a, 4, Beyond, 6 ) );

        // a peer that has no such feature sent nothing this side reads
        CLinkHalves older;
        older.Reset( false, 1150, 1 );
        ASSERT_TRUE( R::PACKET_ACCEPTED == GiveRanges( older, 1, Overlap, 8, 0, 1, DRN::DRN_LANE_UNRELIABLE, DRN::DRN_PACKETKIND_AEAD, &linkMessages ) && 1 == linkMessages );

        // nothing was sent at all
        CLinkHalves quiet;
        quiet.Reset( false, 1150, 1 );
        EnableRanges( quiet );
        ASSERT_TRUE( R::PACKET_PROTOCOL_ERROR == GiveRanges( quiet, 1, Beyond, 6 ) );

        // the longest range there is
        CLinkHalves wide;
        wide.Reset( false, 1150, 100000 );
        EnableRanges( wide );
        QueueReliable( wide );
        const UInt8* packet = GUCEF_NULL;
        UInt32 size = 0;
        ASSERT_TRUE( wide.BuildPacket( 10000, false, packet, size ) );
        static const UInt32 Widest[] = { 100000, 0, 0, 1, 0, 65536 };
        ASSERT_TRUE( R::PACKET_ACCEPTED == GiveRanges( wide, 1, Widest, 6 ) );
        ASSERT_TRUE( 1 == wide.GetStats().m_packetsAcked && 0 == wide.GetUnackedCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A burst of 1000 messages without loss repeats nothing, between encrypted links with and without the feature" )
    try
    {
        static const UInt8 Minors[] = { 5, 6, MinorWithFeatures };
        for ( UInt32 i=0; i<9; ++i )
        {
            CPathLinks links( true );
            links.settings[ 0 ].m_protocolMinor = Minors[ i % 3 ];
            links.settings[ 1 ].m_protocolMinor = Minors[ i / 3 ];
            REQUIRE_TRUE( links.Link() );
            bool haveRanges = MinorWithFeatures == Minors[ i % 3 ] && MinorWithFeatures == Minors[ i / 3 ];
            for ( UInt32 e=0; e<2; ++e )
            {
                ASSERT_TRUE( ( haveRanges ? DRN::DRN_FEATURE_ACK_RANGES : DRN::DRN_FEATURE_NONE ) == ( DRN::DRN_FEATURE_ACK_RANGES & links.ends[ e ].receiver->features ) );
                ASSERT_TRUE( Minors[ 0 == e ? i / 3 : i % 3 ] == links.ends[ e ].link->GetRemoteProtocolMinor() );
                ASSERT_TRUE( haveRanges == ( DRN::CDRNLinkReliability::DefaultAckWait != links.ends[ e ].receiver->GetPeerAckWait() ) );
                for ( UInt32 n=0; n<1000; ++n )
                    ASSERT_TRUE( links.Send( e, 0 == n % 2 ? DRN::DRN_LANE_RELIABLE_ORDERED : DRN::DRN_LANE_RELIABLE_UNORDERED, n, 100 + n % 900 ) );
            }
            links.WorkFor( 1000 );
            for ( UInt32 e=0; e<2; ++e )
            {
                ASSERT_TRUE( 1000 == links.ends[ e ].messages && 0 == links.ends[ e ].wrong && 0 == links.ends[ e ].closed );
                ASSERT_TRUE( 0 == links.ends[ e ].link->GetStats().m_messagesResent );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "One acknowledgement for 64 packets repeats nothing, encrypted or not, and a peer without the feature gets one for 32 at the latest" )
    try
    {
        static const UInt8 Minors[][ 2 ] = { { MinorWithFeatures, MinorWithFeatures }, { MinorWithFeatures, MinorWithoutFeatures }, { MinorWithoutFeatures, MinorWithFeatures } };
        const UInt32 Count = 6400;
        for ( UInt32 i=0; i<6; ++i )
        {
            CPathLinks links( i < 3 );
            for ( UInt32 e=0; e<2; ++e )
            {
                links.settings[ e ].m_protocolMinor = Minors[ i % 3 ][ e ];
                links.settings[ e ].m_plan.m_values.Set( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS, (UInt32) 64 );
                links.settings[ e ].m_plan.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 20000 );
            }
            REQUIRE_TRUE( links.Link() );
            const UInt64 before = links.ends[ 1 ].link->GetStats().m_packetsSent;
            for ( UInt32 n=0; n<Count; ++n )
            {
                ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_UNORDERED, n, 1000 ) );
                if ( 39 == n % 40 )
                    links.Work( 5000 );     // more in one pass than a header tells of
            }
            links.WorkFor( 1000 );
            ASSERT_TRUE( Count == links.ends[ 1 ].messages && 0 == links.ends[ 1 ].wrong && 0 == links.ends[ 0 ].closed );
            ASSERT_TRUE( 0 == links.ends[ 0 ].link->GetStats().m_messagesResent && 0 == links.ends[ 0 ].link->GetUnackedCount() );
            const UInt32 back = (UInt32) ( links.ends[ 1 ].link->GetStats().m_packetsSent - before );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Packets back for " << Count << ": " << back << ", minors " << (UInt32) Minors[ i % 3 ][ 0 ] << " and " << (UInt32) Minors[ i % 3 ][ 1 ] );
            ASSERT_TRUE( 0 == i % 3 ? back < Count / 32 : back >= Count / 32 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "With half of the acknowledgements lost, ranges keep packets that arrived from being sent again" )
    try
    {
        UInt64 resent[ 2 ] = { 0, 0 };
        for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
        {
            CPathLinks links( true );
            for ( UInt32 e=0; e<2; ++e )
            {
                links.settings[ e ].m_firstSequence = 0xFFFFFC00u;
                links.settings[ e ].m_protocolMinor = 0 != hasRanges ? MinorWithFeatures : MinorWithoutFeatures;
            }
            REQUIRE_TRUE( links.Link() );
            links.ways[ 1 ].Configure( 0, 30000, 0, 0.5 );
            UInt32 number = 0;
            for ( UInt32 ms=0; ms<800; ++ms )
            {
                for ( UInt32 i=0; i<10; ++i, ++number )
                {
                    ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_UNORDERED, number ) );
                    links.ends[ 0 ].link->Flush();
                }
                links.Work();
            }

            // half of the answers to the last probes are lost as well, and each probe waits twice as long as the one before
            links.WorkFor( 4000 );
            ASSERT_TRUE( number == links.ends[ 1 ].messages && 0 == links.ends[ 1 ].wrong );
            ASSERT_TRUE( 0 == links.ends[ 0 ].link->GetUnackedCount() );
            ASSERT_TRUE( links.ends[ 0 ].link->GetNextSequence() < 0x80000000u );
            resent[ hasRanges ] = links.ends[ 0 ].link->GetStats().m_messagesResent;
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Sent again of 8000 messages: " << resent[ 0 ] << " without ranges, " << resent[ 1 ] << " with" );

        // a probe is filled with messages that wait for their acknowledgement: two packets of them when a few acknowledgements in a row are lost
        ASSERT_TRUE( resent[ 1 ] <= 200 );
        ASSERT_TRUE( resent[ 0 ] > 3 * resent[ 1 ] / 2 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Everything arrives over a path that loses in both directions, with public data in packets of another kind beside it" )
    try
    {
        CPathLinks links( true );
        for ( UInt32 e=0; e<2; ++e )
        {
            links.settings[ e ].m_allowPublicItems = true;
            links.settings[ e ].m_firstSequence = 0xFFFFFE00u;
        }
        REQUIRE_TRUE( links.Link() );
        links.ways[ 0 ].Configure( 0, 30000, 0, 0.05 );
        links.ways[ 1 ].Configure( 0, 30000, 0, 0.2 );
        UInt32 numbers[ 2 ] = { 0, 0 };
        for ( UInt32 ms=0; ms<1500; ++ms )
        {
            for ( UInt32 e=0; e<2; ++e )
            {
                for ( UInt32 i=0; i<3; ++i, ++numbers[ e ] )
                {
                    bool isPublic = 0 != i;
                    ASSERT_TRUE( links.Send( e, DRN::DRN_LANE_RELIABLE_UNORDERED, numbers[ e ], 64, isPublic ? DRN::DRN_PACKETKIND_MAC : DRN::DRN_PACKETKIND_AEAD, isPublic ? DRN::DRN_MSGCLASS_STREAM : DRN::DRN_MSGCLASS_APP ) );
                    links.ends[ e ].link->Flush();
                }
            }
            links.Work();
        }
        links.WorkFor( 3000 );
        for ( UInt32 e=0; e<2; ++e )
        {
            ASSERT_TRUE( numbers[ e ] == links.ends[ 1 - e ].messages && 0 == links.ends[ 1 - e ].wrong && 0 == links.ends[ e ].link->GetUnackedCount() );
            ASSERT_TRUE( numbers[ e ] / 3 * 2 == links.ends[ 1 - e ].weakMessages );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Data that only travels in packets without encryption gets its ranges in packets of their own" )
    try
    {
        CPathLinks links( true );
        for ( UInt32 e=0; e<2; ++e )
            links.settings[ e ].m_allowPublicItems = true;
        REQUIRE_TRUE( links.Link() );
        links.ways[ 1 ].Configure( 0, 30000, 0, 0.5 );
        UInt32 number = 0;
        for ( UInt32 ms=0; ms<1000; ++ms )
        {
            for ( UInt32 i=0; i<4; ++i, ++number )
            {
                ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_UNORDERED, number, 64, DRN::DRN_PACKETKIND_MAC, DRN::DRN_MSGCLASS_STREAM ) );
                links.ends[ 0 ].link->Flush();
            }

            // the other end sends public data all the time as well, which carries acknowledgements but cannot carry ranges
            if ( 0 == ms % 2 )
                ASSERT_TRUE( links.Send( 1, DRN::DRN_LANE_UNRELIABLE, ms, 64, DRN::DRN_PACKETKIND_MAC, DRN::DRN_MSGCLASS_STREAM ) );
            links.Work();
        }
        links.WorkFor( 1500 );
        ASSERT_TRUE( number == links.ends[ 1 ].messages && 0 == links.ends[ 1 ].wrong );
        UInt64 resent = links.ends[ 0 ].link->GetStats().m_messagesResent;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Public data: sent again " << resent << " of " << number );

        // two probes filled with messages that wait for their acknowledgement, when a few acknowledgements in a row are lost
        ASSERT_TRUE( resent <= 200 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "After a time without acknowledgements all packets that arrived are told soon, also when packets that cannot carry ranges go back all the time" )
    try
    {
        for ( UInt32 hasPublic=0; hasPublic<2; ++hasPublic )
        {
            CPathLinks links( true );
            for ( UInt32 e=0; e<2; ++e )
                links.settings[ e ].m_allowPublicItems = true;
            REQUIRE_TRUE( links.Link() );
            links.ways[ 1 ].Configure( 0, 30000, 0, 1.0 );
            for ( UInt32 number=0; number<100; ++number )
            {
                ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_UNORDERED, number ) );
                links.ends[ 0 ].link->Flush();
            }
            links.WorkFor( 50 );
            links.ways[ 1 ].Configure( 0, 30000, 0, 0.0 );
            UInt32 ms = 0;
            for ( ; ms<3000 && links.ends[ 0 ].link->GetUnackedCount() > 0; ++ms )
            {
                if ( 0 != hasPublic )
                    ASSERT_TRUE( links.Send( 1, DRN::DRN_LANE_UNRELIABLE, ms, 64, DRN::DRN_PACKETKIND_MAC, DRN::DRN_MSGCLASS_STREAM ) );
                links.Work();
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "All acknowledged after " << ms << " ms" << ( 0 != hasPublic ? ", public data went back" : "" ) );
            ASSERT_TRUE( ms < 250 && 100 == links.ends[ 1 ].messages );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Features that somebody on the path removes from the handshake end it when there is encryption or a secret, and break nothing without" )
    try
    {
        // what is changed: features of HELLO, minor of HELLO, features of CHALLENGE, and the minor in it
        for ( UInt32 change=0; change<4; ++change )
        {
            for ( UInt32 security=0; security<3; ++security )
            {
                CPathLinks links( 0 == security );
                if ( 1 == security )
                    links.secret = "a secret of both";
                for ( UInt32 e=0; e<2; ++e )
                    links.settings[ e ].m_handshakeTimeoutMs = 700;
                CPathChannel& channel = *links.ends[ change < 2 ? 0 : 1 ].channel;
                static const UInt8 HelloFeatures[] = { DRN::DRN_PROTOCOL_VERSION_MAJOR, MinorWithFeatures, DRN::DRN_FEATURE_ACK_RANGES | DRN::DRN_FEATURE_GRID_RUNS | DRN::DRN_FEATURE_COMMIT_NUMBERS };
                static const UInt8 ChallengeMinor[] = { 1, 'b', MinorWithFeatures };
                channel.tamperAt = 1;
                if ( change < 2 )
                    channel.tamperPattern.CopyFrom( 0, 0 == change ? 3 : 2, HelloFeatures );
                if ( 3 == change )
                    channel.tamperPattern.CopyFrom( 0, 3, ChallengeMinor );
                channel.tamperValue = 0 == change % 2 ? 0 : 6;
                bool isLinked = links.Link( 1000 );
                ASSERT_TRUE( channel.isTampered );

                // encryption or a secret: the transcript of the handshake differs. Without both anybody on the path can change
                // everything: one side may take the feature for agreed then, and what is sent arrives all the same. An acceptor that
                // answers a lower minor leaves its features out, which the connector misses
                ASSERT_TRUE( isLinked == ( 2 == security && 1 != change ) );
                if ( !isLinked )
                {
                    ASSERT_TRUE( !links.ends[ 0 ].link->IsOperational() && !links.ends[ 1 ].link->IsOperational() );
                    if ( 1 == security && 1 != change )
                        ASSERT_TRUE( DRN::DRN_LINKREASON_AUTH_FAILED == links.ends[ 1 ].reason );
                    continue;
                }
                for ( UInt32 n=0; n<200; ++n )
                    ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, n, 500 ) && links.Send( 1, DRN::DRN_LANE_RELIABLE_ORDERED, n, 500 ) );
                links.WorkFor( 500 );
                ASSERT_TRUE( 200 == links.ends[ 0 ].messages && 200 == links.ends[ 1 ].messages );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The halves learn of the features when the peer has authenticated, not before" )
    try
    {
        CPathLinks links( true );
        ASSERT_TRUE( links.ends[ 1 ].link->StartAccept( links.ends[ 1 ].GetChannel(), links.settings[ 1 ], links.MakeAuthenticator() ) );
        ASSERT_TRUE( links.ends[ 0 ].link->StartConnect( links.ends[ 0 ].GetChannel(), DRN::CDRNEndpoint( "path://127.0.0.1:1" ), links.settings[ 0 ], links.MakeAuthenticator() ) );
        CObservedReceiver& acceptor = *g_receivers[ 0 ];
        CObservedReceiver& connector = *g_receivers[ 1 ];
        while ( !links.AreOperational() && g_simulatedNow < 11000000 )
        {
            ASSERT_TRUE( links.ends[ 1 ].link->IsOperational() == ( 0 != acceptor.features ) );
            ASSERT_TRUE( links.ends[ 0 ].link->IsOperational() == ( 0 != connector.features ) );
            links.Work();
        }
        ASSERT_TRUE( links.AreOperational() && 0 != acceptor.features && 0 != connector.features );
        ASSERT_TRUE( 2 == acceptor.plansApplied && 2 == connector.plansApplied );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The peer is told the longest wait for an acknowledgement, with the time between two passes in it, and when it changes" )
    try
    {
        CPathLinks links( true );
        REQUIRE_TRUE( links.Link() );
        CObservedReceiver& receiver = *links.ends[ 1 ].receiver;
        const CObservedReceiver& peer = *links.ends[ 0 ].receiver;
        links.WorkFor( 2000 );
        ASSERT_TRUE( 4000 == peer.GetPeerAckWait() );

        // told once: an idle link has nothing but its echoes
        UInt32 packets = links.ends[ 1 ].channel->packets;
        links.WorkFor( 2000 );
        ASSERT_TRUE( links.ends[ 1 ].channel->packets - packets <= 2000 / links.settings[ 1 ].m_echoIntervalMs + 1 );

        links.WorkFor( 400, 40000 );
        ASSERT_TRUE( 53000 == peer.GetPeerAckWait() );
        links.WorkFor( 3000 );
        ASSERT_TRUE( peer.GetPeerAckWait() >= 4000 && peer.GetPeerAckWait() <= 28000 );

        receiver.KeepConditions( false, 8000 );
        links.WorkFor( 400 );
        ASSERT_TRUE( peer.GetPeerAckWait() >= 126000 && peer.GetPeerAckWait() <= 135000 );
        receiver.KeepConditions( false, DRN::DRN_UNLIMITED );
        links.WorkFor( 400, 200000 );
        links.WorkFor( 400 );
        ASSERT_TRUE( DRN::CDRNLinkReliability::MaxAckWait == peer.GetPeerAckWait() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What a peer announces as its longest wait is believed up to a limit" )
    try
    {
        static const UInt32 Announced[] = { 3000, 4000000000u, 0 };
        static const UInt32 Believed[] = { 3000, DRN::CDRNLinkReliability::MaxAckWait, 0 };
        CLinkHalves a, b;
        CNoSink sink;
        a.Reset( false, 1150, 1 );
        b.Reset( false, 1150, 1 );
        ASSERT_TRUE( DRN::CDRNLinkReliability::DefaultAckWait == b.GetReceiver().GetPeerAckWait() );
        UInt8 payload[ 10 ];
        const UInt32 opcode = DRN::CDRNLinkReliability::AckWaitOpcode;

        // without the feature it is a message this side does not know
        a.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LINK, opcode, payload, DRN::CDRNWireWriter::EncodeVarUInt64( 9000, payload ), GUCEF_NULL, 0 );
        ASSERT_TRUE( PassPacket( a, b, 10000, false, false, sink ) );
        UInt32 waitUs = 0;
        ASSERT_TRUE( 1 == sink.linkMessages && DRN::CDRNLinkReliability::DefaultAckWait == b.GetReceiver().GetPeerAckWait() && !b.GetReceiver().TakeAckWait( 10000, waitUs ) );
        EnableRanges( a );
        EnableRanges( b );
        for ( UInt32 i=0; i<3; ++i )
        {
            a.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LINK, opcode, payload, DRN::CDRNWireWriter::EncodeVarUInt64( Announced[ i ], payload ), GUCEF_NULL, 0 );
            ASSERT_TRUE( PassPacket( a, b, 20000, false, false, sink ) && Believed[ i ] == b.GetReceiver().GetPeerAckWait() );
        }
        a.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_LINK, opcode, GUCEF_NULL, 0, GUCEF_NULL, 0 );
        ASSERT_TRUE( PassPacket( a, b, 20000, false, false, sink ) && 0 == b.GetReceiver().GetPeerAckWait() && 1 == sink.linkMessages );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Acknowledgements come quickly beside a connection that goes first, and take a small part of a slow way back" )
    try
    {
        // packets and bytes per second on the way back, with the 28 bytes of UDP and IP: 2000 packets a second come
        static const bool Urgent[] = { false, true, false, false };
        static const UInt64 Rates[] = { DRN::DRN_UNLIMITED, DRN::DRN_UNLIMITED, 100000, 20000 };
        UInt32 packets[ 4 ];
        UInt64 bytes[ 4 ];
        for ( UInt32 i=0; i<4; ++i )
        {
            CPathLinks links( true );
            links.settings[ 1 ].m_ackDelayMs = 5;
            REQUIRE_TRUE( links.Link() );
            links.ends[ 1 ].receiver->KeepConditions( Urgent[ i ], Rates[ i ] );
            links.WorkFor( 1500 );
            UInt32 packetsBefore = links.ends[ 1 ].channel->packets;
            UInt64 bytesBefore = links.ends[ 1 ].channel->bytes;
            UInt32 number = 0;
            for ( UInt32 ms=0; ms<2000; ++ms )
            {
                for ( UInt32 n=0; n<2; ++n, ++number )
                    ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_UNORDERED, number, 1000 ) );
                links.Work( 500 );
                links.Work( 500 );
            }
            packets[ i ] = ( links.ends[ 1 ].channel->packets - packetsBefore ) / 2;
            bytes[ i ] = ( links.ends[ 1 ].channel->bytes - bytesBefore ) / 2 + 28 * packets[ i ];
            links.WorkFor( 1000 );
            ASSERT_TRUE( number == links.ends[ 1 ].messages && 0 == links.ends[ 0 ].link->GetStats().m_messagesResent );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Acknowledgements per second: " << packets[ i ] << " packets, " << bytes[ i ] << " bytes" );
        }
        ASSERT_TRUE( packets[ 0 ] >= 120 && packets[ 0 ] <= 210 );
        ASSERT_TRUE( packets[ 1 ] >= 900 );
        ASSERT_TRUE( bytes[ 2 ] <= 5000 && packets[ 2 ] >= 40 );
        ASSERT_TRUE( bytes[ 3 ] <= 1000 && packets[ 3 ] >= 9 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Messages that a receiver hands over at the end of a pass count against the receive limits" )
    try
    {
        for ( UInt32 collects=0; collects<2; ++collects )
        {
            CPathLinks links( true, 0 != collects );
            links.settings[ 1 ].m_limits.m_maxMessagesPerSecond = 100;
            REQUIRE_TRUE( links.Link() );
            links.WorkFor( 1000 );
            UInt32 number = 0;
            for ( UInt32 burst=0; burst<5; ++burst )
            {
                for ( UInt32 i=0; i<100; ++i, ++number )
                    ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_UNRELIABLE, number, 4 ) );
                links.Work();
            }
            links.WorkFor( 40 );
            ASSERT_TRUE( ( 0 != collects ) == ( 0 != links.ends[ 1 ].receiver->handedOverAtEnd ) );
            ASSERT_TRUE( links.ends[ 1 ].messages >= 100 && links.ends[ 1 ].messages <= 200 && 0 == links.ends[ 1 ].wrong );
            ASSERT_TRUE( links.ends[ 1 ].limitsExceeded > 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What a receiver collected is handed over before the link closes, whoever closes it" )
    try
    {
        for ( UInt32 way=0; way<3; ++way )
        {
            CPathLinks links( true, true );
            links.settings[ 0 ].m_allowPublicItems = links.settings[ 1 ].m_allowPublicItems = true;
            REQUIRE_TRUE( links.Link() );
            CPathEnd& end = links.ends[ 1 ];
            for ( UInt32 n=0; n<20; ++n )
                ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, n, 300, n < 5 ? DRN::DRN_PACKETKIND_MAC : DRN::DRN_PACKETKIND_AEAD, n < 5 ? DRN::DRN_MSGCLASS_STREAM : DRN::DRN_MSGCLASS_APP ) );
            if ( 0 == way )
                links.ends[ 0 ].link->Close();
            else
                links.ends[ 0 ].link->Flush();
            g_simulatedNow += 31000;
            end.channel->Deliver();
            if ( 0 == way )
            {
                // the peer closed: its last message ends the link at once
                ASSERT_TRUE( 1 == end.closed && DRN::DRN_LINKREASON_REMOTE_CLOSED == end.reason && 20 == end.messages && 5 == end.weakMessages );
                continue;
            }
            ASSERT_TRUE( 0 == end.messages && 0 == end.receiver->handedOverAtEnd );
            if ( 1 == way )
            {
                end.channel->Disconnect();
                ASSERT_TRUE( 1 == end.closed && DRN::DRN_LINKREASON_CHANNEL_LOST == end.reason && 20 == end.messages && 5 == end.weakMessages );
                continue;
            }

            // this side closed: the messages are for nobody any more, but the receiver does not keep them
            end.link->Close();
            end.link->Tick( g_simulatedNow );
            ASSERT_TRUE( 0 == end.closed && 20 == end.receiver->handedOverAtEnd && 0 == end.messages );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A message stays as it is while packets arrive from within its event, and nothing is allocated for them" )
    try
    {
        CPathLinks links( true );
        REQUIRE_TRUE( links.Link() );
        static const UInt32 Depth = 30;
        for ( UInt32 e=0; e<2; ++e )
            links.ends[ e ].channel->direct = links.ends[ 1 - e ].channel;
        // the records of the packets that were sent are a ring, each has been used after some rounds
        static const UInt32 Rounds = 300;
        for ( UInt32 round=0; round<Rounds; ++round )
        {
            for ( UInt32 e=0; e<2; ++e )
            {
                links.ends[ e ].ForgetSeen();
                links.ends[ e ].messages = 0;
            }
            ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, 0, 100 ) );

            // a longer chain reaches a channel that is still delivering, which keeps a copy of the packet for later
            UInt32 depth = Rounds - 1 == round ? 1 : Depth;
            links.ends[ 0 ].answersBelow = links.ends[ 1 ].answersBelow = depth;
            if ( Rounds - 1 == round && IsAllocationCountingAvailable() )
                StartAllocationCounting();
            links.ends[ 0 ].link->Flush();
            if ( Rounds - 1 == round && IsAllocationCountingAvailable() )
            {
                UInt32 allocations = StopAllocationCounting();
                ASSERT_TRUE( 0 == allocations );
                if ( 0 != allocations )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Allocations: " << allocations << "\n" << GetCountedAllocationStacks() );
            }
            ASSERT_TRUE( depth + 1 == links.ends[ 0 ].messages + links.ends[ 1 ].messages );
            ASSERT_TRUE( 0 == links.ends[ 0 ].wrong && 0 == links.ends[ 1 ].wrong );
            links.WorkFor( 10 );
        }
        links.WorkFor( 300 );
        ASSERT_TRUE( 0 == links.ends[ 0 ].closed && 0 == links.ends[ 1 ].closed && 0 == links.ends[ 0 ].link->GetUnackedCount() && 0 == links.ends[ 1 ].link->GetUnackedCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A message that a tick hands over stays as it is while the answer to it brings another one" )
    try
    {
        CPathLinks links( true, true );
        REQUIRE_TRUE( links.Link() );
        CPathEnd& end = links.ends[ 1 ];
        for ( UInt32 e=0; e<2; ++e )
        {
            links.ends[ e ].channel->direct = links.ends[ 1 - e ].channel;
            links.ends[ e ].answersBelow = 2;
        }
        links.ends[ 0 ].receiver->isCollecting = false;
        ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, 0, 100 ) );
        links.ends[ 0 ].link->Flush();
        ASSERT_TRUE( 0 == end.messages );
        end.receiver->isCollecting = false;
        end.link->Tick( g_simulatedNow );
        ASSERT_TRUE( 1 == end.receiver->handedOverAtEnd && 2 == end.messages && 1 == links.ends[ 0 ].messages );
        ASSERT_TRUE( 0 == end.wrong && 0 == links.ends[ 0 ].wrong && 0 == end.weakMessages );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A message that was held back stays as it is while another one takes its place" )
    try
    {
        class CReentrantSink : public DRN::CIDRNLinkMessageSink
        {
            public:
            CLinkHalves* halves;
            const CORE::CDynamicBuffer* packet;
            UInt32 messages;
            UInt32 changed;

            CReentrantSink( void ) : DRN::CIDRNLinkMessageSink(), halves( GUCEF_NULL ), packet( GUCEF_NULL ), messages( 0 ), changed( 0 ) {}
            virtual ~CReentrantSink() {}
            virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
            {
                ++messages;
                if ( 2 == messages )
                {
                    DRN::CDRNPacketHeader header;
                    UInt32 lostBefore = 0;
                    UInt32 refused = 0;
                    halves->GetReceiver().ProcessPacket( 1000, static_cast< const UInt8* >( packet->GetConstBufferPtr() ), packet->GetDataSize(), DRN::DRN_PACKETKIND_AEAD, *this, header, lostBefore, refused );
                }
                if ( 4 != message.payloadSize || 0 != memcmp( message.payload, "abcd", 4 ) )
                    ++changed;
                return true;
            }
        };

        // lane sequence 1 is held back for 0; while it is handed over, the one that comes in its place in the ring arrives
        static const UInt32 LaneSequences[] = { 1, 0, 1 + DRN::DRN_RELIABLE_LANE_WINDOW };
        CORE::CDynamicBuffer packets[ 3 ];
        for ( UInt32 i=0; i<3; ++i )
        {
            DRN::CDRNWireWriter writer( packets[ i ] );
            DRN::CDRNPacketHeader header;
            header.sequence = i + 1;
            DRN::CDRNPacketCodec::WriteHeader( writer, header );
            DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, 1, DRN::DRN_LANE_RELIABLE_ORDERED, LaneSequences[ i ], 2 == i ? "wxyz" : "abcd", 4 );
            packets[ i ].SetDataSize( writer.GetOffset() );
        }
        CLinkHalves halves;
        halves.Reset( false, 1150, 1 );
        CReentrantSink sink;
        sink.halves = &halves;
        sink.packet = &packets[ 2 ];
        for ( UInt32 i=0; i<2; ++i )
        {
            DRN::CDRNPacketHeader header;
            UInt32 lostBefore = 0;
            UInt32 refused = 0;
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == halves.GetReceiver().ProcessPacket( 1000, static_cast< const UInt8* >( packets[ i ].GetConstBufferPtr() ), packets[ i ].GetDataSize(), DRN::DRN_PACKETKIND_AEAD, sink, header, lostBefore, refused ) );
        }
        ASSERT_TRUE( 2 == sink.messages && 0 == sink.changed && 3 == halves.GetStats().m_packetsReceived );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A message that was held back can be the one that ends the handshake" )
    try
    {
        class CEndingSink : public DRN::CIDRNLinkMessageSink
        {
            public:
            CLinkHalves* halves;
            UInt32 messages;

            CEndingSink( void ) : DRN::CIDRNLinkMessageSink(), halves( GUCEF_NULL ), messages( 0 ) {}
            virtual ~CEndingSink() {}
            virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
            {
                if ( 2 == ++messages )
                    halves->GetReceiver().SetPreAuthRestricted( false );
                return DRN::DRN_LINK_AUTH == message.opcode && 4 == message.payloadSize && 0 == memcmp( message.payload, "abcd", 4 );
            }
        };
        CLinkHalves halves;
        halves.Reset( false, 1150, 1 );
        halves.GetReceiver().SetPreAuthRestricted( true );
        CEndingSink sink;
        sink.halves = &halves;
        static const UInt32 LaneSequences[] = { 1, 2, 0 };
        for ( UInt32 i=0; i<3; ++i )
        {
            CORE::CDynamicBuffer packet;
            DRN::CDRNWireWriter writer( packet );
            DRN::CDRNPacketHeader header;
            header.sequence = i + 1;
            DRN::CDRNPacketCodec::WriteHeader( writer, header );
            DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_AUTH, DRN::DRN_LANE_RELIABLE_ORDERED, LaneSequences[ i ], "abcd", 4 );
            UInt32 lostBefore = 0;
            UInt32 refused = 0;
            ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == halves.GetReceiver().ProcessPacket( 1000, static_cast< const UInt8* >( packet.GetConstBufferPtr() ), writer.GetOffset(), DRN::DRN_PACKETKIND_AEAD, sink, header, lostBefore, refused ) );
        }
        ASSERT_TRUE( 3 == sink.messages );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "An acknowledgement that is due does not wait behind packets that cannot carry it" )
    try
    {
        static const UInt8 Kinds[] = { DRN::DRN_PACKETKIND_PLAIN, DRN::DRN_PACKETKIND_MAC };
        for ( UInt32 i=0; i<4; ++i )
        {
            CPathLinks links( true );
            for ( UInt32 e=0; e<2; ++e )
            {
                links.settings[ e ].m_protocolMinor = 0 == i / 2 ? MinorWithoutFeatures : MinorWithFeatures;
                links.settings[ e ].m_allowPublicItems = true;
                links.settings[ e ].m_publicItemProtection = DRN::DRN_PUBLICPROTECTION_NONE;
            }
            REQUIRE_TRUE( links.Link() );
            UInt64 sum = 0;
            UInt32 unanswered = 0;
            for ( UInt32 n=0; n<20; ++n )
            {
                ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, n ) );
                UInt64 start = g_simulatedNow;
                UInt64 answered = 0;
                for ( UInt32 pass=0; pass<20; ++pass )
                {
                    // what the end that acknowledges sends in a pass is queued before the tick of its link
                    links.ends[ 1 ].channel->Deliver();
                    links.Send( 1, DRN::DRN_LANE_UNRELIABLE, 1000 + n * 20 + pass, 100, Kinds[ i % 2 ], DRN::DRN_MSGCLASS_STREAM );
                    links.Work( 16000 );
                    if ( 0 == answered && 0 == links.ends[ 0 ].link->GetUnackedCount() )
                        answered = g_simulatedNow - start;
                }
                sum += answered;
                unanswered += 0 == answered ? 1 : 0;
            }
            ASSERT_TRUE( 20 == links.ends[ 1 ].messages && 0 == unanswered && 0 == links.ends[ 0 ].link->GetStats().m_messagesResent );
            ASSERT_TRUE( sum / 20 <= 100000 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "With slow passes an acknowledgement goes with the pass that took the packet, with quick ones not with every pass" )
    try
    {
        static const UInt32 Passes[] = { 1000, 5000, 5200, 16000, 50000, 75000 };
        for ( UInt32 p=0; p<6; ++p )
        {
            // one message at a time: how long until it is acknowledged, and whether it goes again
            UInt64 average[ 2 ] = { 0, 0 };
            for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
            {
                CPathLinks links( true );
                for ( UInt32 e=0; e<2; ++e )
                    links.settings[ e ].m_protocolMinor = 0 != hasRanges ? MinorWithFeatures : MinorWithoutFeatures;
                REQUIRE_TRUE( links.Link() );
                CSimulatedRandom random;
                UInt64 nextPass = g_simulatedNow;
                UInt64 warm = g_simulatedNow + 2000000;
                UInt64 start = 0;
                UInt64 nextSend = 0;
                UInt64 resentBefore = 0;
                UInt32 answers = 0;
                UInt32 number = 0;
                for ( UInt64 end = g_simulatedNow + 22000000; g_simulatedNow < end; g_simulatedNow += 200 )
                {
                    if ( g_simulatedNow < warm )
                        resentBefore = links.ends[ 0 ].link->GetStats().m_messagesResent;
                    links.ends[ 0 ].channel->Deliver();
                    if ( 0 != start && 0 == links.ends[ 0 ].link->GetUnackedCount() )
                    {
                        average[ hasRanges ] += g_simulatedNow - start;
                        ++answers;
                        start = 0;
                        nextSend = g_simulatedNow + 20000 + random.GetBelow( 100000 );
                    }
                    if ( 0 == start && g_simulatedNow >= nextSend )
                    {
                        ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, number++ ) );
                        start = g_simulatedNow;
                    }
                    links.ends[ 0 ].link->Tick( g_simulatedNow );
                    if ( g_simulatedNow >= nextPass )
                    {
                        links.ends[ 1 ].channel->Deliver();
                        links.ends[ 1 ].link->Tick( g_simulatedNow );
                        nextPass += Passes[ p ];
                    }
                }
                average[ hasRanges ] /= 0 != answers ? answers : 1;
                ASSERT_TRUE( answers > 50 && resentBefore == links.ends[ 0 ].link->GetStats().m_messagesResent );
            }
            ASSERT_TRUE( average[ 1 ] <= average[ 0 ] + 7500 );
            if ( Passes[ p ] > 7500 )
                ASSERT_TRUE( average[ 1 ] <= average[ 0 ] + 1500 );

            // a file: what goes back when an acknowledgement waits for a few packets
            UInt32 packets[ 2 ] = { 0, 0 };
            UInt64 bytes[ 2 ] = { 0, 0 };
            UInt64 resent[ 2 ] = { 0, 0 };
            for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
            {
                CPathLinks links( true );
                links.settings[ 1 ].m_ackDelayMs = 5;
                for ( UInt32 e=0; e<2; ++e )
                    links.settings[ e ].m_protocolMinor = 0 != hasRanges ? MinorWithFeatures : MinorWithoutFeatures;
                REQUIRE_TRUE( links.Link() );
                links.WorkFor( 1000, Passes[ p ] );
                packets[ hasRanges ] = links.ends[ 1 ].channel->packets;
                bytes[ hasRanges ] = links.ends[ 1 ].channel->bytes;
                UInt32 number = 0;
                for ( UInt64 start=g_simulatedNow; g_simulatedNow < start + 2000000; )
                {
                    for ( ; number < ( g_simulatedNow - start ) / 1000; ++number )
                        ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_UNORDERED, number, 1000 ) );
                    links.Work( Passes[ p ] );
                }
                packets[ hasRanges ] = links.ends[ 1 ].channel->packets - packets[ hasRanges ];
                bytes[ hasRanges ] = links.ends[ 1 ].channel->bytes - bytes[ hasRanges ];
                links.WorkFor( 1000, Passes[ p ] );
            resent[ hasRanges ] = links.ends[ 0 ].link->GetStats().m_messagesResent;
                ASSERT_TRUE( number == links.ends[ 1 ].messages );
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ACKPASS " << Passes[ p ] << " us: acknowledged after " << average[ 0 ] << " us with the header, " << average[ 1 ] << " us with ranges; 1000 packets/s for 2 s: back "
                << packets[ 0 ] << " packets " << bytes[ 0 ] << " bytes, " << packets[ 1 ] << " packets " << bytes[ 1 ] << " bytes; sent again " << resent[ 0 ] << ", " << resent[ 1 ] );
            ASSERT_TRUE( 0 == resent[ 1 ] );
            ASSERT_TRUE( packets[ 1 ] <= packets[ 0 ] + 5 );
            if ( Passes[ p ] < 7500 )
                ASSERT_TRUE( packets[ 1 ] <= packets[ 0 ] * 6 / 10 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What came without the keys during the handshake does nothing to the encrypted link after it" )
    try
    {
        // each is given to one end while the answer of its peer is still under way
        enum { AHEAD=0, CLOSE_HELD, ECHO_HELD, UNLOCKED, FRAGMENT, MEASURED, FLOOD, FORGERIES };
        static const UInt8 CloseText[] = { 1, 1, 'x' };
        static const UInt8 PartOfTwo[] = { 1, 0, 2, 10, 0, DRN::DRN_MSGCLASS_APP, 0, 'a', 'b', 'c', 'd', 'e' };
        for ( UInt32 i=0; i<FORGERIES * 4; ++i )
        {
            UInt32 what = i / 4;
            UInt32 victim = i % 2;
            CPathLinks links( true );
            for ( UInt32 e=0; e<2; ++e )
                links.settings[ e ].m_protocolMinor = 0 == i / 2 % 2 ? MinorWithoutFeatures : MinorWithFeatures;
            if ( FLOOD == what )
                links.settings[ victim ].m_limits.m_maxMessagesPerSecond = 60;
            REQUIRE_TRUE( links.Start() );
            links.Work();
            CPathChannel& channel = *links.ends[ victim ].channel;
            CForgedPacket forged( AHEAD == what ? 300 : 20 );
            switch ( what )
            {
                case CLOSE_HELD:
                {
                    forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_CLOSE, DRN::DRN_LANE_RELIABLE_ORDERED, 2, CloseText, 3 );
                    break;
                }
                case ECHO_HELD:
                {
                    forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_RELIABLE_ORDERED, 2, GUCEF_NULL, 0 );
                    break;
                }
                case UNLOCKED:
                case FRAGMENT:
                {
                    // the check of a packet takes a WELCOME for the end of the handshake
                    forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_RELIABLE_ORDERED, 0, GUCEF_NULL, 0 );
                    forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_WELCOME, DRN::DRN_LANE_RELIABLE_ORDERED, 1, "ab", 2 );
                    if ( FRAGMENT == what )
                        forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_FRAGMENT, DRN::DRN_LANE_RELIABLE_UNORDERED, 700, PartOfTwo, sizeof( PartOfTwo ) );
                    for ( UInt32 n=0; n<5 && UNLOCKED == what; ++n )
                        forged.Add( DRN::DRN_MSGCLASS_APP, n, DRN::DRN_LANE_RELIABLE_UNORDERED, n, "ab", 2 );
                    forged.Add( DRN::DRN_MSGCLASS_APP, 1, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, 0, "ab", 2 );
                    break;
                }
                default:
                {
                    forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_UNRELIABLE, 0, GUCEF_NULL, 0 );
                    break;
                }
            }
            if ( MEASURED == what )
            {
                forged.header.sendTime = 3000000000u;
                forged.header.ackSequence = 0x70000000;
                forged.header.echoTime = 0;
                forged.header.echoHold = 0;
            }

            // the acceptor has its keys now, the initiator 30 ms later: it is given the packet before and after that
            for ( UInt32 time=0; time<2; ++time )
            {
                links.WorkFor( 0 == time ? 40 : 35 );
                if ( links.ends[ victim ].link->IsOperational() )
                    continue;

                // a WELCOME before the CHALLENGE stops the handshake
                if ( 0 == victim && 0 == time && ( UNLOCKED == what || FRAGMENT == what ) )
                    continue;
                if ( UNLOCKED == what || FRAGMENT == what )
                    forged.SetFirstLaneSequence( 0 == victim ? time : 1 );
                for ( UInt32 n=0; n<( FLOOD == what ? 300u : 1u ); ++n )
                {
                    forged.Give( channel );
                    ++forged.header.sequence;
                }
            }
            links.WorkFor( 300 );
            ASSERT_TRUE( links.AreOperational() );
            if ( !links.AreOperational() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Not operational: forgery " << what << ", victim " << victim );
                continue;
            }
            links.ends[ victim ].limitsExceeded = 0;
            UInt8 large[ 3000 ];
            FillPayload( large, sizeof( large ), 40 );
            ASSERT_TRUE( links.ends[ 1 - victim ].link->Send( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, 40, large, sizeof( large ) ) );
            for ( UInt32 n=0; n<20; ++n )
                ASSERT_TRUE( links.Send( 1 - victim, 0 == n % 2 ? DRN::DRN_LANE_RELIABLE_ORDERED : DRN::DRN_LANE_RELIABLE_UNORDERED, n ) && links.Send( victim, DRN::DRN_LANE_RELIABLE_ORDERED, n ) );
            ASSERT_TRUE( links.Send( 1 - victim, DRN::DRN_LANE_UNRELIABLE_SEQUENCED, 41 ) );
            links.WorkFor( 1500 );
            ASSERT_TRUE( links.AreOperational() && 0 == links.ends[ 0 ].closed && 0 == links.ends[ 1 ].closed );
            ASSERT_TRUE( 22 == links.ends[ victim ].messages && 20 == links.ends[ 1 - victim ].messages && 0 == links.ends[ 0 ].wrong && 0 == links.ends[ 1 ].wrong );
            ASSERT_TRUE( 0 == links.ends[ 0 ].link->GetUnackedCount() && 0 == links.ends[ 1 ].link->GetUnackedCount() && 0 == links.ends[ victim ].limitsExceeded );
            if ( 22 != links.ends[ victim ].messages || !links.AreOperational() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Damage: forgery " << what << ", victim " << victim << ", messages " << links.ends[ victim ].messages );
            for ( UInt32 e=0; e<2; ++e )
            {
                DRN::CDRNLatencyInfo info;
                links.ends[ e ].link->GetLatencyInfo( info );
                ASSERT_TRUE( info.sampleCount > 3 && info.smoothedRtt >= 58000 && info.smoothedRtt <= 75000 );
                ASSERT_TRUE( info.clockOffset > -100000 && info.clockOffset < 100000 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A peer that was made to acknowledge what it never got loses no message by it" )
    try
    {
        // 0: numbers of packets to come, given before the initiator has the keys. 1: the same after that.
        // 2: somebody on the way takes the packets away and gives their numbers and times instead
        for ( UInt32 i=0; i<6; ++i )
        {
            UInt32 way = i / 2;
            CPathLinks links( true );
            for ( UInt32 e=0; e<2; ++e )
            {
                links.settings[ e ].m_protocolMinor = 0 != i % 2 ? MinorWithFeatures : MinorWithoutFeatures;
                links.ways[ e ].Configure( 0, 120000, 0, 0.0 );
            }
            REQUIRE_TRUE( links.Start() );
            CForgedPacket forged( 3 );
            forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_UNRELIABLE, 0, GUCEF_NULL, 0 );
            if ( 0 == way )
                links.WorkFor( 200 );
            while ( 0 != way && DRN::CDRNPeerLink::LINKSTATE_AUTH_SENT != links.ends[ 0 ].link->GetState() && g_simulatedNow < 11000000 )
                links.Work();
            for ( ; 2 != way && forged.header.sequence<20; ++forged.header.sequence )
            {
                forged.header.sendTime = 300000 + forged.header.sequence * 1000;
                forged.Give( *links.ends[ 0 ].channel );
            }
            if ( 2 == way )
                links.ways[ 1 ].Configure( 0, 600000, 0, 0.0 );
            while ( !links.ends[ 1 ].link->IsOperational() && g_simulatedNow < 12000000 )
                links.Work();
            ASSERT_TRUE( links.ends[ 1 ].link->IsOperational() && !links.ends[ 0 ].link->IsOperational() );
            links.ends[ 1 ].channel->dropNext = 10;
            for ( UInt32 n=0; n<10; ++n )
            {
                ASSERT_TRUE( links.Send( 1, DRN::DRN_LANE_RELIABLE_UNORDERED, n ) );
                links.ends[ 1 ].link->Flush();
            }
            ASSERT_TRUE( 10 == links.ends[ 1 ].channel->lost.size() );
            for ( size_t n=0; 2 == way && n<links.ends[ 1 ].channel->lost.size(); ++n )
            {
                forged.header.sequence = links.ends[ 1 ].channel->lost[ n ].sequence;
                forged.header.sendTime = links.ends[ 1 ].channel->lost[ n ].sendTime;
                forged.Give( *links.ends[ 0 ].channel );
            }
            links.WorkFor( 5000 );
            ASSERT_TRUE( links.AreOperational() && 10 == links.ends[ 0 ].messages && 0 == links.ends[ 0 ].wrong && 0 == links.ends[ 1 ].link->GetUnackedCount() );
            if ( 10 != links.ends[ 0 ].messages )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Lost: way " << way << ", messages " << links.ends[ 0 ].messages );
            DRN::CDRNLatencyInfo info;
            links.ends[ 1 ].link->GetLatencyInfo( info );
            ASSERT_TRUE( info.sampleCount > 0 && info.smoothedRtt >= 235000 && ( 2 == way || info.smoothedRtt <= 260000 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A packet without the keys does not cut the end of an encrypted link short" )
    try
    {
        CPathLinks links( true );
        links.settings[ 0 ].m_closeGraceMs = 1000;
        REQUIRE_TRUE( links.Link() );
        links.ends[ 0 ].channel->dropNext = 6;
        for ( UInt32 n=0; n<5; ++n )
        {
            ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, n ) );
            links.ends[ 0 ].link->Flush();
        }
        links.ends[ 0 ].link->Close();
        CForgedPacket forged( links.ends[ 1 ].link->GetNextSequence() );
        UInt32 laneSequence = 1;
        for ( ; laneSequence<8; ++laneSequence, ++forged.header.sequence )
        {
            static const UInt8 CloseText[] = { 1, 1, 'x' };
            forged.Clear();
            forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_CLOSE, DRN::DRN_LANE_UNRELIABLE, laneSequence, CloseText, 3 );
            forged.header.ackSequence = links.ends[ 0 ].link->GetNextSequence() - 1;
            forged.header.ackBits = 0xFFFFFFFFu;
            forged.Give( *links.ends[ 0 ].channel );
        }
        ASSERT_TRUE( 0 == links.ends[ 0 ].closed );
        links.WorkFor( 1000 );
        ASSERT_TRUE( 5 == links.ends[ 1 ].messages && 1 == links.ends[ 1 ].closed && DRN::DRN_LINKREASON_REMOTE_CLOSED == links.ends[ 1 ].reason );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Packets without the keys that a stream held back for the receive limits are not taken after those with them" )
    try
    {
        CPathLinks links( true );
        for ( UInt32 e=0; e<2; ++e )
        {
            links.ends[ e ].channel->SetStream();
            links.settings[ e ].m_limits.m_maxMessagesPerSecond = 10;
        }
        REQUIRE_TRUE( links.Start() );
        links.WorkFor( 40 );
        static const UInt8 CloseText[] = { 1, 1, 'x' };
        CForgedPacket forged( 20 );
        forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_UNRELIABLE, 0, GUCEF_NULL, 0 );
        for ( ; forged.header.sequence<40; ++forged.header.sequence )
            forged.Give( *links.ends[ 1 ].channel );
        forged.Clear();
        forged.Add( DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_CLOSE, DRN::DRN_LANE_RELIABLE_ORDERED, 3, CloseText, 3 );
        forged.Give( *links.ends[ 1 ].channel );
        ASSERT_TRUE( links.ends[ 1 ].link->GetDeferredPacketCount() > 5 );
        links.WorkFor( 100 );
        ASSERT_TRUE( links.AreOperational() && 0 == links.ends[ 1 ].link->GetDeferredPacketCount() );
        for ( UInt32 n=0; n<5; ++n )
            ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, n ) );
        links.WorkFor( 2000 );
        ASSERT_TRUE( links.AreOperational() && 5 == links.ends[ 1 ].messages );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A handshake whose packets are lost, repeated, late and out of order gives a link on which everything arrives once" )
    try
    {
        static const UInt8 Minors[] = { 5, 6, MinorWithFeatures };
        UInt32 linked = 0;
        CSimulatedRandom random;
        for ( UInt32 run=0; run<150; ++run )
        {
            CPathLinks links( 0 != run % 5 );
            for ( UInt32 e=0; e<2; ++e )
            {
                links.settings[ e ].m_protocolMinor = Minors[ random.GetBelow( 3 ) ];
                links.settings[ e ].m_firstSequence = 0 == random.GetBelow( 4 ) ? 0xFFFFFFFFu - random.GetBelow( 4 ) : 1;
                links.settings[ e ].m_handshakeTimeoutMs = 5000;
                links.ends[ e ].channel->trouble = &random;
                links.ends[ e ].channel->troublePercent = 10 + random.GetBelow( 40 );
            }
            REQUIRE_TRUE( links.Start() );
            UInt32 sent[ 2 ] = { 0, 0 };
            for ( UInt32 ms=0; ms<6000 && 0 == links.ends[ 0 ].closed + links.ends[ 1 ].closed; ++ms )
            {
                if ( links.AreOperational() && ( 30 == sent[ 0 ] && 30 == sent[ 1 ] ) )
                    break;

                // each end sends as soon as it can
                for ( UInt32 e=0; e<2; ++e )
                {
                    if ( links.ends[ e ].link->IsOperational() && sent[ e ] < 30 && 0 == ms % 3 )
                    {
                        ASSERT_TRUE( links.Send( e, 0 == sent[ e ] % 2 ? DRN::DRN_LANE_RELIABLE_ORDERED : DRN::DRN_LANE_RELIABLE_UNORDERED, sent[ e ] ) );
                        ++sent[ e ];
                    }
                }
                links.Work();
            }
            if ( !links.AreOperational() )
                continue;
            ++linked;
            links.ends[ 0 ].channel->troublePercent = 0;
            links.ends[ 1 ].channel->troublePercent = 0;
            links.WorkFor( 5000 );
            UInt64 resent[ 2 ];
            for ( UInt32 e=0; e<2; ++e )
            {
                ASSERT_TRUE( links.ends[ e ].link->IsOperational() && 30 == links.ends[ e ].messages && 0 == links.ends[ e ].wrong && 0 == links.ends[ e ].link->GetUnackedCount() );
                resent[ e ] = links.ends[ e ].link->GetStats().m_messagesResent;
            }

            // nothing goes on being repeated
            links.WorkFor( 1000 );
            ASSERT_TRUE( resent[ 0 ] == links.ends[ 0 ].link->GetStats().m_messagesResent && resent[ 1 ] == links.ends[ 1 ].link->GetStats().m_messagesResent );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Troubled handshakes: " << linked << " of 150 linked" );
        ASSERT_TRUE( linked >= 145 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Whatever is forged during the handshake, a link that is made after it works and ends for nobody without the keys" )
    try
    {
        static const UInt32 Opcodes[] = { DRN::DRN_LINK_ECHO, DRN::DRN_LINK_WELCOME, DRN::DRN_LINK_AUTH, DRN::DRN_LINK_PROBE, DRN::DRN_LINK_FRAGMENT, DRN::DRN_LINK_ACK_RANGES, DRN::CDRNLinkReliability::AckWaitOpcode, DRN::DRN_LINK_RELAY_PATHS };
        UInt32 linked = 0;
        CSimulatedRandom random;
        for ( UInt32 run=0; run<200; ++run )
        {
            CPathLinks links( true );
            for ( UInt32 e=0; e<2; ++e )
            {
                links.settings[ e ].m_protocolMinor = 0 == random.GetBelow( 3 ) ? MinorWithoutFeatures : MinorWithFeatures;
                links.settings[ e ].m_handshakeTimeoutMs = 2000;
                links.ways[ e ].Configure( 0, 30000 + random.GetBelow( 100000 ), 0, 0.05 );
            }
            REQUIRE_TRUE( links.Start() );
            UInt32 sent[ 2 ] = { 0, 0 };
            UInt32 rate = 1 + random.GetBelow( 150 );
            for ( UInt32 ms=0; ms<2500 && 0 == links.ends[ 0 ].closed + links.ends[ 1 ].closed; ++ms )
            {
                links.Work();
                if ( 40 == sent[ 0 ] && 40 == sent[ 1 ] )
                    break;
                for ( UInt32 e=0; e<2; ++e )
                {
                    if ( links.ends[ e ].link->IsOperational() && sent[ e ] < 40 )
                    {
                        ASSERT_TRUE( links.Send( e, 0 == sent[ e ] % 2 ? DRN::DRN_LANE_RELIABLE_ORDERED : DRN::DRN_LANE_RELIABLE_UNORDERED, sent[ e ] ) );
                        ++sent[ e ];
                    }
                    if ( ms < 30 || 0 != random.GetBelow( rate ) )
                        continue;
                    CForgedPacket forged( 1 + random.GetBelow( 0 == random.GetBelow( 4 ) ? 0x7FFFFFFFu : 60 ) );
                    forged.header.sendTime = random.GetBelow( 1000000 );
                    forged.header.ackSequence = random.GetBelow( 60 );
                    forged.header.ackBits = random.GetNext();
                    forged.header.echoTime = random.GetBelow( 1000000 );
                    forged.header.echoHold = random.GetBelow( 1000 );
                    for ( UInt32 n=random.GetBelow( 4 ); n>0; --n )
                    {
                        UInt8 payload[ 12 ];
                        for ( UInt32 b=0; b<12; ++b )
                            payload[ b ] = (UInt8) random.GetBelow( 4 );
                        bool isApp = 0 == random.GetBelow( 4 );
                        forged.Add( isApp ? DRN::DRN_MSGCLASS_APP : DRN::DRN_MSGCLASS_LINK, isApp ? n : Opcodes[ random.GetBelow( 8 ) ], (UInt8) random.GetBelow( 4 ), random.GetBelow( 6 ), payload, 1 + random.GetBelow( 12 ) );
                    }
                    forged.Give( *links.ends[ e ].channel );
                }
            }
            if ( !links.AreOperational() )
                continue;
            ++linked;
            links.WorkFor( 5000 );
            for ( UInt32 e=0; e<2; ++e )
            {
                ASSERT_TRUE( links.ends[ e ].link->IsOperational() && 40 == links.ends[ e ].messages && 0 == links.ends[ e ].wrong && 0 == links.ends[ e ].link->GetUnackedCount() );
                DRN::CDRNLatencyInfo info;
                links.ends[ e ].link->GetLatencyInfo( info );
                ASSERT_TRUE( info.minRtt >= 60000 && info.smoothedRtt < 280000 );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Handshakes with forged packets: " << linked << " of 200 linked" );
        ASSERT_TRUE( linked >= 20 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Acknowledging allocates nothing once warm, also with packets missing" )
    try
    {
        CPathLinks links( true );
        REQUIRE_TRUE( links.Link() );
        if ( !IsAllocationCountingAvailable() )
            GUCEF_TESTFW_SKIP( GetAllocationCountingUnavailableReason() );
        links.ways[ 0 ].Configure( 0, 30000, 0, 0.03 );
        links.ways[ 1 ].Configure( 0, 30000, 0, 0.03 );
        UInt32 allocations = 0;
        for ( UInt32 ms=0; ms<6000; ++ms )
        {
            if ( 5000 == ms )
                StartAllocationCounting();
            for ( UInt32 e=0; e<2; ++e )
                for ( UInt32 n=0; n<2; ++n )
                    links.Send( e, DRN::DRN_LANE_UNRELIABLE, ms * 2 + n, ms < 4000 ? 1100 : 600 );
            links.Work();
        }
        allocations = StopAllocationCounting();
        ASSERT_TRUE( 0 == allocations );
        if ( 0 != allocations )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Allocations: " << allocations << "\n" << GetCountedAllocationStacks() );
        ASSERT_TRUE( links.ends[ 0 ].messages > 11000 && 0 == links.ends[ 0 ].wrong && 0 == links.ends[ 1 ].wrong );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link allocates nothing once warm when its packets slowly get larger" )
    try
    {
        CPathLinks links( true );
        for ( UInt32 e=0; e<2; ++e )
            links.settings[ e ].m_allowPublicItems = true;
        REQUIRE_TRUE( links.Link() );
        if ( !IsAllocationCountingAvailable() )
            GUCEF_TESTFW_SKIP( GetAllocationCountingUnavailableReason() );

        // the packets of the ways get their buffers first
        UInt8 filler[ 1500 ];
        memset( filler, 0, sizeof( filler ) );
        for ( UInt32 e=0; e<2; ++e )
        {
            for ( UInt32 i=0; i<500; ++i )
                links.ways[ e ].Send( g_simulatedNow, 0, filler, sizeof( filler ) );
            while ( GUCEF_NULL != links.ways[ e ].Receive( g_simulatedNow + 1000000 ) ) {}
        }
        // a queue keeps room for the messages that wait, in steps of twice the size: what is counted is the way of the packets
        UInt32 allocations = 0;
        CORE::CString stacks;
        for ( UInt32 ms=0; ms<4000; ++ms )
        {
            const UInt32 size = ms < 1000 ? 32 : 32 + ( ms - 1000 ) / 3;
            for ( UInt32 e=0; e<2; ++e )
            {
                links.Send( e, 0 == ms % 2 ? DRN::DRN_LANE_UNRELIABLE : DRN::DRN_LANE_RELIABLE_ORDERED, ms, size );
                links.Send( e, DRN::DRN_LANE_RELIABLE_UNORDERED, 10000 + ms, size, DRN::DRN_PACKETKIND_MAC, DRN::DRN_MSGCLASS_STREAM );
            }
            if ( ms >= 1000 )
                StartAllocationCounting();
            links.Work();
            const UInt32 counted = ms >= 1000 ? StopAllocationCounting() : 0;
            if ( 0 != counted && 0 == allocations )
                stacks = GetCountedAllocationStacks();
            allocations += counted;
        }
        ASSERT_TRUE( 0 == allocations );
        if ( 0 != allocations )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Allocations: " << allocations << "\n" << stacks );
        links.WorkFor( 200 );
        for ( UInt32 e=0; e<2; ++e )
            ASSERT_TRUE( 8000 == links.ends[ e ].messages && 0 == links.ends[ e ].wrong );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Without memory a message is accepted as a whole or not at all, and a link that cannot send what it accepted closes" )
    try
    {
        if ( IsAllocationCountingAvailable() )
        {
            static const UInt32 Sizes[] = { 64, 900, 9000, 40000 };
            static const UInt8 Lanes[] = { DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_LANE_UNRELIABLE };
            CORE::CDynamicBuffer payload( 40000, false );
            payload.SetDataSize( 40000 );
            static const UInt32 SmallOnes = 4;
            UInt32 refused = 0;
            UInt32 closed = 0;
            UInt32 wentOn = 0;
            for ( UInt32 kind=0; kind<2 * 2 * 3 * 4 * 2 * 2; ++kind )
            {
                const bool isStream = 0 != kind % 2;
                const bool isFlush = 0 != kind / 2 % 2;
                const UInt8 lane = Lanes[ kind / 4 % 3 ];
                const UInt32 size = Sizes[ kind / 12 % 4 ];
                const bool isLasting = 0 != kind / 48 % 2;
                const bool isPaced = 0 == kind / 96;
                if ( DRN::DRN_LANE_UNRELIABLE == lane && size > 1000 && !isStream )
                    continue;
                bool isReached = true;
                for ( UInt32 number=1; isReached; ++number )
                {
                    CPathLinks links( true );
                    for ( UInt32 e=0; e<2 && !isPaced; ++e )
                        links.settings[ e ].m_plan.m_controller = "none";
                    if ( isStream )
                    {
                        links.ends[ 0 ].channel->SetStream();
                        links.ends[ 1 ].channel->SetStream();
                    }
                    REQUIRE_TRUE( links.Link() );
                    DRN::CDRNPeerLinkPtr link = links.ends[ 0 ].link;
                    ASSERT_TRUE( links.Send( 0, lane, 1 ) );
                    links.Work();
                    FillPayload( static_cast< UInt8* >( payload.GetBufferPtr() ), size, 2 );
                    bool isAccepted = false;
                    if ( !isFlush )
                        SetFailingAllocation( number );
                    if ( !isFlush && isLasting )
                        SetFurtherAllocationsFailing();
                    try
                    {
                        // several in one packet: what is in it already must not get lost with one that has no room
                        for ( UInt32 i=0; isFlush && i<SmallOnes; ++i )
                            ASSERT_TRUE( links.Send( 0, lane, 10 + i, 900 ) );
                        isAccepted = link->Send( lane, DRN::DRN_MSGCLASS_APP, 2, payload.GetConstBufferPtr(), size );
                        if ( isFlush )
                        {
                            SetFailingAllocation( number );
                            if ( isLasting )
                                SetFurtherAllocationsFailing();
                            link->Flush();
                        }
                    }
                    catch( const std::bad_alloc& )
                    {
                        SetFailingAllocation( 0 );
                        ERRORHERE;
                    }
                    isReached = SetFailingAllocation( 0 );
                    links.Send( 0, lane, 3 );
                    links.WorkFor( 1500 );
                    if ( !isAccepted )
                        ++refused;
                    if ( 0 != links.ends[ 0 ].closed )
                    {
                        ++closed;
                        ASSERT_TRUE( isReached && isAccepted && DRN::DRN_LINKREASON_LOCAL_ERROR == links.ends[ 0 ].reason );
                        continue;
                    }
                    ++wentOn;

                    // unreliable messages may be lost with their packet
                    const UInt32 expected = ( isAccepted ? 3 : 2 ) + ( isFlush ? SmallOnes : 0 );
                    const UInt64 expectedBytes = 2 * 64 + ( isAccepted ? size : 0 ) + ( isFlush ? SmallOnes * 900 : 0 );
                    const bool mayLose = isReached && isFlush && !isStream && DRN::DRN_LANE_UNRELIABLE == lane;
                    const bool isRight = 0 == links.ends[ 1 ].wrong && 0 == link->GetKeptSendBytes() &&
                        ( mayLose ? links.ends[ 1 ].messages <= expected && links.ends[ 1 ].messages + 1 >= expected : links.ends[ 1 ].messages == expected && links.ends[ 1 ].payloadBytes == expectedBytes );
                    if ( !isRight )
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, ( isPaced ? "" : "Without a controller, " ) << "Allocation " << number << " of " << ( isFlush ? "Flush" : "Send" ) << ( isStream ? " on a stream" : " in datagrams" ) << ", lane " << (UInt32) lane << ", " << size << " bytes: " <<
                            links.ends[ 1 ].messages << " of " << expected << " messages, " << links.ends[ 1 ].wrong << " wrong" );
                    ASSERT_TRUE( isRight );
                }
            }
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Without memory: " << refused << " messages refused, " << closed << " links closed, " << wentOn << " went on" );
            ASSERT_TRUE( refused > 10 && closed > 0 );
        }
    }
    catch( ... )
    {
        SetFailingAllocation( 0 );
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A stream that does not take a packet closes the link, which could not send it again" )
    try
    {
        for ( UInt32 isStream=0; isStream<2; ++isStream )
        {
            CPathLinks links( true );
            if ( 0 != isStream )
            {
                links.ends[ 0 ].channel->SetStream();
                links.ends[ 1 ].channel->SetStream();
            }
            REQUIRE_TRUE( links.Link() );
            links.ends[ 0 ].channel->refuseNext = 1;
            ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, 1 ) );
            links.ends[ 0 ].link->Flush();
            ASSERT_TRUE( 0 == links.ends[ 0 ].closed );
            ASSERT_TRUE( links.Send( 0, DRN::DRN_LANE_RELIABLE_ORDERED, 2 ) == ( 0 == isStream ) );
            links.WorkFor( 500 );
            if ( 0 != isStream )
                ASSERT_TRUE( 1 == links.ends[ 0 ].closed && DRN::DRN_LINKREASON_CHANNEL_ERROR == links.ends[ 0 ].reason && 0 == links.ends[ 1 ].messages );
            else
                ASSERT_TRUE( 0 == links.ends[ 0 ].closed && 2 == links.ends[ 1 ].messages && 0 == links.ends[ 1 ].wrong );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_PERF_TESTCASE( "Acknowledgements: bytes and processor time with and without ranges" )
    try
    {
        // 2 s of: a file one way; files both ways; states at 60 Hz both ways. Loss 0 and 2 %
        static const char* const Loads[] = { "one way, 4000 packets/s", "both ways, 2000 packets/s", "both ways, 60 states/s" };
        for ( UInt32 load=0; load<3; ++load )
        {
            for ( UInt32 loss=0; loss<2; ++loss )
            {
                for ( UInt32 hasRanges=0; hasRanges<2; ++hasRanges )
                {
                    UInt64 best = GUCEF_UINT64MAX;
                    UInt64 packets[ 2 ] = { 0, 0 };
                    UInt64 bytes[ 2 ] = { 0, 0 };
                    UInt64 resent = 0;
                    for ( UInt32 run=0; run<5; ++run )
                    {
                        CPathLinks links( true );
                        for ( UInt32 e=0; e<2; ++e )
                            links.settings[ e ].m_protocolMinor = 0 != hasRanges ? MinorWithFeatures : MinorWithoutFeatures;
                        REQUIRE_TRUE( links.Link() );
                        for ( UInt32 e=0; e<2; ++e )
                        {
                            links.ways[ e ].Configure( 0, 30000, 0, 0 != loss ? 0.02 : 0.0 );
                            packets[ e ] = links.ends[ e ].channel->packets;
                            bytes[ e ] = links.ends[ e ].channel->bytes;
                        }
                        UInt32 number = 0;
                        UInt64 start = MT::PrecisionTickCount();
                        for ( UInt32 ms=0; ms<2000; ++ms )
                        {
                            for ( UInt32 e=0; e<( 0 == load ? 1u : 2u ); ++e )
                            {
                                if ( 2 == load && 0 != ms % 16 )
                                    continue;
                                UInt32 count = 0 == load ? 4 : ( 1 == load ? 2 : 1 );
                                for ( UInt32 n=0; n<count; ++n )
                                    links.Send( e, 2 == load ? DRN::DRN_LANE_UNRELIABLE : DRN::DRN_LANE_RELIABLE_UNORDERED, number + n, 2 == load ? 200 : 1000 );
                            }
                            number += 4;
                            links.Work();
                        }
                        UInt64 took = MT::PrecisionTickCount() - start;
                        if ( took < best )
                            best = took;
                        resent = links.ends[ 0 ].link->GetStats().m_messagesResent;
                        for ( UInt32 e=0; e<2; ++e )
                        {
                            packets[ e ] = links.ends[ e ].channel->packets - packets[ e ];
                            bytes[ e ] = links.ends[ e ].channel->bytes - bytes[ e ];
                        }
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ACKCOST " << Loads[ load ] << ", loss " << ( 2 * loss ) << " %, " << ( 0 != hasRanges ? "ranges" : "header" ) << ": there " << packets[ 0 ] << " packets "
                        << bytes[ 0 ] << " bytes, back " << packets[ 1 ] << " packets " << bytes[ 1 ] << " bytes, sent again " << resent << ", " << ( best * 1000000 / MT::PrecisionTimerResolution() ) << " us" );
                }
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
