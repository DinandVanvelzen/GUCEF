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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H
#include "TestDRNControlledMachinery.h"
#define GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNCONTROLLEDMACHINERY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#include "CTCPClientSocket.h"
#define GUCEF_COMCORE_CTCPCLIENTSOCKET_H
#endif /* GUCEF_COMCORE_CTCPCLIENTSOCKET_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNTESTUTILS_H
#include "TestDRNTestUtils.h"
#define GUCEF_DRN_TESTAPP_TESTDRNTESTUTILS_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNTESTUTILS_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#include "TestDRNLinkHalves.h"
#define GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H ? */

#include "TestDRNLinkSender.h"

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

/** The numbers of a run, the same on every machine */
class CRunChance
{
    public:

    CRunChance( UInt32 seed ) : m_state( (UInt64) seed * 2654435761u + 88172645 ) {}

    UInt32 Below( UInt32 bound )
    {
        m_state ^= m_state << 13;
        m_state ^= m_state >> 7;
        m_state ^= m_state << 17;
        return (UInt32) ( ( m_state >> 16 ) % bound );
    }

    private:

    UInt64 m_state;
};

/*-------------------------------------------------------------------------*/

/** Sums up what happened in a run: two runs with the same value did the same in the same order */
class CRunDigest
{
    public:

    CRunDigest( void ) : m_low( 2166136261u ), m_high( 40389 ) {}

    void AddBytes( const void* data, UInt32 size )
    {
        const UInt8* bytes = static_cast< const UInt8* >( data );
        for ( UInt32 i=0; i<size; ++i )
        {
            m_low = ( m_low ^ bytes[ i ] ) * 16777619u;
            m_high = ( m_high + bytes[ i ] ) * 69069u + 1;
        }
    }

    void Add( UInt64 value )
    {
        for ( UInt32 i=0; i<8; ++i )
        {
            UInt8 byte = (UInt8) ( value >> ( 8 * i ) );
            AddBytes( &byte, 1 );
        }
    }

    UInt32 GetLow( void ) const { return m_low; }
    UInt32 GetHigh( void ) const { return m_high; }

    private:

    UInt32 m_low;
    UInt32 m_high;
};

/*-------------------------------------------------------------------------*/

/** A packet under way */
class CRunPacket
{
    public:

    UInt64 arrival;
    UInt8 kind;
    CORE::CDynamicBuffer data;
};

typedef GUCEF::vector< CRunPacket > TRunPackets;

/*-------------------------------------------------------------------------*/

/** One end of a run */
class CRunEnd : public DRN::CIDRNLinkMessageSink
{
    public:

    CLinkHalves halves;
    TRunPackets coming;
    CRunDigest* digest;

    CRunEnd( void ) : DRN::CIDRNLinkMessageSink(), halves(), coming(), digest( GUCEF_NULL ) {}
    virtual ~CRunEnd() {}

    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        digest->Add( message.lane );
        digest->Add( message.msgClass );
        digest->Add( message.opcode );
        digest->Add( message.packetKind );
        digest->Add( message.payloadSize );
        digest->AddBytes( message.payload, message.payloadSize );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  Two ends talk for five seconds of simulated time over a way that loses, delays, overtakes and repeats packets, and is
 *  dead for half a second: messages on all lanes, with fragments, in packets of all kinds
 *  @param stats what both ends counted
 */
static void
RunHalves( UInt32 seed, bool isStream, UInt32 firstSequence, CRunDigest& digest, DRN::CDRNLinkStats* stats )
{
    CRunChance chance( seed );
    CRunEnd ends[ 2 ];
    CORE::CDynamicBuffer payload( 8192, true );
    UInt8* bytes = static_cast< UInt8* >( payload.GetBufferPtr() );
    UInt32 lossPermille = isStream ? 0 : 20 + chance.Below( 150 );
    UInt32 repeatPermille = isStream ? 0 : chance.Below( 60 );
    UInt32 delay = 5000 + chance.Below( 60000 );
    UInt32 jitter = isStream ? 0 : chance.Below( 30000 );
    for ( UInt32 e=0; e<2; ++e )
    {
        ends[ e ].digest = &digest;
        ends[ e ].halves.Reset( isStream, isStream ? 0 : 1150, firstSequence );
    }
    for ( UInt64 now=1000; now<5000000; now+=1000 )
    {
        for ( UInt32 e=0; e<2; ++e )
        {
            CRunEnd& end = ends[ e ];
            CRunEnd& other = ends[ 1 - e ];

            // what arrived, the packet with the earliest time first
            while ( !end.coming.empty() )
            {
                size_t first = 0;
                for ( size_t i=1; i<end.coming.size(); ++i )
                    if ( end.coming[ i ].arrival < end.coming[ first ].arrival )
                        first = i;
                if ( end.coming[ first ].arrival > now )
                    break;
                CRunPacket packet( end.coming[ first ] );
                end.coming.erase( end.coming.begin() + first );
                const UInt8* data = static_cast< const UInt8* >( packet.data.GetConstBufferPtr() );
                if ( DRN::DRN_PACKETKIND_PLAIN == packet.kind )
                {
                    UInt32 refused = 0;
                    digest.Add( end.halves.ProcessPlainPacket( data, packet.data.GetDataSize(), end, refused ) );
                    digest.Add( refused );
                }
                else
                {
                    DRN::CDRNPacketHeader header;
                    UInt32 lostBefore = 0;
                    digest.Add( end.halves.ProcessPacket( data, packet.data.GetDataSize(), now, 42000, end, header, lostBefore, packet.kind ) );
                    digest.Add( lostBefore );
                }
            }

            // silence in the last second, for the repeats of what is left
            if ( now < 4000000 && 0 == chance.Below( 3 ) )
            {
                UInt32 count = 1 + chance.Below( 4 );
                for ( UInt32 i=0; i<count; ++i )
                {
                    UInt8 lane = (UInt8) chance.Below( DRN::DRN_LANE_COUNT );
                    bool isReliable = DRN::DRNIsReliableLane( lane );
                    UInt32 size = chance.Below( isReliable && 0 == chance.Below( 12 ) ? 6000 : 400 );
                    for ( UInt32 n=0; n<size; ++n )
                        bytes[ n ] = (UInt8) ( now / 1000 + n * 7 + i );
                    UInt32 split = 0 == size ? 0 : chance.Below( size );
                    UInt8 kind = (UInt8) ( 0 == chance.Below( 4 ) ? chance.Below( DRN::DRN_PACKETKIND_COUNT ) : (UInt32) DRN::DRN_PACKETKIND_AEAD );
                    digest.Add( end.halves.QueueMessage( lane, DRN::DRN_MSGCLASS_APP, chance.Below( 300 ), bytes, split, bytes + split, size - split, kind ) ? 1 : 0 );
                }
            }

            end.halves.CheckRetransmits( now, 80000, 2000000 );
            bool force = end.halves.IsAckDue( now, 5000, 16 );
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            UInt8 kind = DRN::DRN_PACKETKIND_AEAD;
            while ( end.halves.BuildPacket( now, force, packet, packetSize, kind ) )
            {
                force = false;
                digest.Add( now );
                digest.Add( kind );
                digest.Add( packetSize );
                digest.AddBytes( packet, packetSize );
                if ( chance.Below( 1000 ) < lossPermille || ( !isStream && now >= 2000000 && now < 2500000 ) )
                    continue;
                UInt32 copies = chance.Below( 1000 ) < repeatPermille ? 2 : 1;
                for ( UInt32 c=0; c<copies; ++c )
                {
                    CRunPacket sent;
                    sent.arrival = now + delay + ( 0 != jitter ? chance.Below( jitter ) : 0 );
                    sent.kind = kind;
                    sent.data.CopyFrom( 0, packetSize, packet );
                    other.coming.push_back( sent );
                }
            }
            digest.Add( end.halves.GetUnackedCount() );
        }
    }
    for ( UInt32 e=0; e<2; ++e )
    {
        const DRN::CDRNLinkStats counted = ends[ e ].halves.GetStats();
        const UInt64 values[] = { counted.m_packetsSent, counted.m_packetsReceived, counted.m_bytesSent, counted.m_bytesReceived, counted.m_messagesSent,
                                  counted.m_messagesReceived, counted.m_packetsLost, counted.m_duplicatePackets, counted.m_tooOldPackets, counted.m_staleMessages,
                                  counted.m_duplicateMessages, counted.m_packetsAcked, counted.m_messagesResent, counted.m_fragmentedMessages, counted.m_windowRefusedPackets };
        for ( size_t i=0; i<sizeof( values ) / sizeof( values[ 0 ] ); ++i )
            digest.Add( values[ i ] );
        stats[ e ] = counted;
    }
}

/*-------------------------------------------------------------------------*/

/** A run and what it has to come to. A struct: the table is set up with aggregate initialisation */
struct SExpectedRun
{
    UInt32 seed;
    bool isStream;
    UInt32 firstSequence;
    UInt32 low;
    UInt32 high;
};

static const SExpectedRun ExpectedRuns[] =
{
    { 1, false, 0x00000001u, 0x2C4FB828u, 0xBC0D7D85u },
    { 2, false, 0xFFFFFFF0u, 0x577197CDu, 0xC3EAAFA7u },
    { 3, false, 0x0000004Du, 0x57725618u, 0xC9D1B261u },
    { 4, false, 0x7FFFFFF0u, 0x8B3645E0u, 0xA230D018u },
    { 5, false, 0x000003E8u, 0x081D78ADu, 0x48A7BD5Du },
    { 6, false, 0xFFFFFF00u, 0x0E03C729u, 0x48190A73u },
    { 7, true, 0x00000001u, 0xF1C4AF03u, 0x8F9D13FAu },
    { 8, true, 0xFFFFFFF0u, 0xED233898u, 0xDC354930u }
};
static const UInt32 ExpectedRunCount = sizeof( ExpectedRuns ) / sizeof( ExpectedRuns[ 0 ] );

/*-------------------------------------------------------------------------*/

/** What the halves of a CWatchedMachinery were told, and what they have to answer */
class CWatch
{
    public:

    DRN::CDRNLinkPlan plan;             /**< of the last Reset() or ApplyPlan() of a sender */
    UInt32 senders;
    UInt32 receivers;
    UInt32 operational;                 /**< calls of SetOperational( true ) */
    UInt32 notOperational;
    UInt32 pathChanges;
    UInt32 passes;                      /**< calls of EndPass() */
    bool refusesPlan;                   /**< Reset() of a sender fails */
    bool makesNoReceiver;
    bool givesUp;                       /**< Tick() of a sender says that the link has to close */
    bool refusesAcknowledgement;
    UInt32 notSent;                     /**< calls of OnPacketNotSent() */
    UInt32 notSentTooLarge;
    bool areAcksAuthenticated;          /**< the last SetAcksAuthenticated() */
    UInt32 authenticatedBefore;         /**< calls of SetAcksAuthenticated( true ) before SetOperational( true ) */

    CWatch( void )
        : plan(), senders( 0 ), receivers( 0 ), operational( 0 ), notOperational( 0 ), pathChanges( 0 ), passes( 0 )
        , refusesPlan( false ), makesNoReceiver( false ), givesUp( false ), refusesAcknowledgement( false )
        , notSent( 0 ), notSentTooLarge( 0 ), areAcksAuthenticated( false ), authenticatedBefore( 0 ) {}
};

static CWatch g_watch;

/*-------------------------------------------------------------------------*/

class CWatchedSender : public DRN::CDRNBalancedLinkSender
{
    public:

    virtual bool Reset( UInt64 now, UInt64 linkEpoch, const DRN::CDRNLinkPlan& plan, DRN::CIDRNLinkReceiver& receiver, const DRN::CIDRNLatencyMeter& meter ) GUCEF_VIRTUAL_OVERRIDE
    {
        g_watch.plan = plan;
        return DRN::CDRNBalancedLinkSender::Reset( now, linkEpoch, plan, receiver, meter ) && !g_watch.refusesPlan;
    }

    virtual void ApplyPlan( const DRN::CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {
        g_watch.plan = plan;
        DRN::CDRNBalancedLinkSender::ApplyPlan( plan );
    }

    virtual void SetOperational( bool isOperational ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++( isOperational ? g_watch.operational : g_watch.notOperational );
        DRN::CDRNBalancedLinkSender::SetOperational( isOperational );
    }

    virtual void SetAcksAuthenticated( bool areAuthenticated ) GUCEF_VIRTUAL_OVERRIDE
    {
        g_watch.areAcksAuthenticated = areAuthenticated;
        if ( areAuthenticated && 0 == g_watch.operational )
            ++g_watch.authenticatedBefore;
        DRN::CDRNBalancedLinkSender::SetAcksAuthenticated( areAuthenticated );
    }

    virtual bool OnPacketNotSent( UInt64 now, UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++( 0 != maxPacketSize ? g_watch.notSentTooLarge : g_watch.notSent );
        return DRN::CDRNBalancedLinkSender::OnPacketNotSent( now, maxPacketSize );
    }

    virtual void OnPathChanged( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++g_watch.pathChanges;
        DRN::CDRNBalancedLinkSender::OnPathChanged( now );
    }

    virtual bool Tick( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE
    {
        return DRN::CDRNBalancedLinkSender::Tick( now ) && !g_watch.givesUp;
    }

    virtual bool OnAcknowledged( UInt64 now, const DRN::CDRNPacketHeader& header, const DRN::CDRNAckRanges* ranges ) GUCEF_VIRTUAL_OVERRIDE
    {
        return DRN::CDRNBalancedLinkSender::OnAcknowledged( now, header, ranges ) && !g_watch.refusesAcknowledgement;
    }
};

/*-------------------------------------------------------------------------*/

class CWatchedReceiver : public DRN::CDRNBalancedLinkReceiver
{
    public:

    virtual void EndPass( UInt64 now, DRN::CIDRNLinkMessageSink& sink ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++g_watch.passes;
        DRN::CDRNBalancedLinkReceiver::EndPass( now, sink );
    }
};

/*-------------------------------------------------------------------------*/

/** A machinery of an application whose halves say what the link does with them */
class CWatchedMachinery : public DRN::CDRNBalancedMachinery
{
    public:

    virtual DRN::CIDRNLinkSenderPtr CreateLinkSender( const DRN::CDRNLinkPlan& /* plan */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++g_watch.senders;
        return DRN::CIDRNLinkSenderPtr( GUCEF_NEW CWatchedSender() );
    }

    virtual DRN::CIDRNLinkReceiverPtr CreateLinkReceiver( const DRN::CDRNLinkPlan& /* plan */ ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( g_watch.makesNoReceiver )
            return DRN::CIDRNLinkReceiverPtr();
        ++g_watch.receivers;
        return DRN::CIDRNLinkReceiverPtr( GUCEF_NEW CWatchedReceiver() );
    }
};

static CORE::CTFactory< DRN::CIDRNMachinery, CWatchedMachinery, MT::CMutex > g_watchedFactory;
static CORE::CTFactory< DRN::CIDRNMachinery, DRN::CDRNBalancedMachinery, MT::CMutex > g_plainFactory;

/*-------------------------------------------------------------------------*/

/** Keeps the sequences it is given */
class CSequenceMeter : public DRN::CDRNLatencyMeter
{
    public:

    GUCEF::vector< UInt32 > sequences;

    virtual void OnPacketSent( UInt32 sequence, UInt64 localSendTime, UInt32 packetSize ) GUCEF_VIRTUAL_OVERRIDE
    {
        sequences.push_back( sequence );
        DRN::CDRNLatencyMeter::OnPacketSent( sequence, localSendTime, packetSize );
    }
};

/*-------------------------------------------------------------------------*/

/** One end of a way without delay: a packet arrives when the test delivers */
class CDirectChannel : public DRN::CIDRNChannel
{
    public:

    CDirectChannel* other;
    UInt32 route;
    DRN::CIDRNLatencyMeter* meter;              /**< not owned, unless GUCEF_NULL the one the link uses */
    UInt32 sent;                                /**< packets */
    UInt32 refused;                             /**< packets larger than a stream takes */
    bool takesNothing;                          /**< SendPacket() fails */
    GUCEF::vector< UInt32 > sequences;          /**< of the packets, which are not encrypted */

    /** As a connection */
    void SetIsStream( bool isReliable = true )
    {
        m_capabilities.m_isReliable = isReliable;
        m_capabilities.m_isDatagram = false;
        m_capabilities.m_maxPacketSize = 0;
    }

    CDirectChannel( void )
        : DRN::CIDRNChannel(), other( GUCEF_NULL ), route( 0 ), meter( GUCEF_NULL ), sent( 0 ), refused( 0 ), takesNothing( false ), sequences(), m_capabilities(), m_isConnected( true ), m_queue(), m_pulseGenerator()
    {
        m_capabilities.m_isReliable = false;
        m_capabilities.m_isDatagram = true;
        m_capabilities.m_maxPacketSize = 1200;
    }

    virtual ~CDirectChannel() { SignalUpcomingObserverDestruction(); }

    void Deliver( void )
    {
        while ( !m_queue.empty() && m_isConnected )
        {
            CORE::CDynamicBuffer packet( m_queue[ 0 ] );
            m_queue.erase( m_queue.begin() );
            DRN::CDRNPacketEventData eventData( &packet );
            NotifyObservers( PacketReceivedEvent, &eventData );
        }
    }

    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !m_isConnected || GUCEF_NULL == other || takesNothing )
            return false;
        if ( size > DRN::DRN_MAX_STREAM_PACKET_SIZE )
        {
            ++refused;
            return false;
        }
        ++sent;
        DRN::CDRNWireReader reader( data, size );
        DRN::CDRNPacketHeader header;
        if ( DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
            sequences.push_back( header.sequence );
        CORE::CDynamicBuffer packet;
        packet.CopyFrom( 0, size, data );
        other->m_queue.push_back( packet );
        return true;
    }

    virtual bool Connect( const DRN::CDRNEndpoint& /* remote */ ) GUCEF_VIRTUAL_OVERRIDE                { return true; }
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE                                                    { m_isConnected = false; }
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE                                        { return m_isConnected; }
    virtual const DRN::CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE     { return m_capabilities; }
    virtual DRN::CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE                     { return DRN::CDRNEndpoint( "direct://127.0.0.1:1" ); }
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE                            { return "direct"; }
    virtual UInt32 GetRouteNumber( void ) const GUCEF_VIRTUAL_OVERRIDE                                   { return route; }
    virtual DRN::CIDRNLatencyMeter* GetLatencyMeter( void ) GUCEF_VIRTUAL_OVERRIDE                        { return meter; }
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE      { m_pulseGenerator = pulseGenerator; }
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE               { return m_pulseGenerator; }

    private:

    DRN::CDRNChannelCapabilities m_capabilities;
    bool m_isConnected;
    GUCEF::vector< CORE::CDynamicBuffer > m_queue;
    CORE::PulseGeneratorPtr m_pulseGenerator;
};

/*-------------------------------------------------------------------------*/

/** Counts the messages of a link by the bytes of their payload, and why it closed */
class CLinkEnd : public CORE::CObserver
{
    public:

    DRN::CDRNPeerLinkPtr link;
    CDirectChannel* channel;            /**< owned by the link and the pointer of the pair */
    UInt32 messages;
    UInt64 payloadBytes;
    UInt32 latencyUpdates;
    Float64 limit;                              /**< the last one reported as exceeded */
    UInt32 closed;
    DRN::TDRNLinkReason reason;
    GUCEF::vector< UInt32 > opcodes;            /**< of the messages */
    bool ticksOnMessage;                        /**< the link is ticked from within the event of a message */

    CLinkEnd( void )
        : CORE::CObserver(), link( GUCEF_NEW DRN::CDRNPeerLink() ), channel( GUCEF_NEW CDirectChannel() ), messages( 0 ), payloadBytes( 0 ), latencyUpdates( 0 ), limit( 0 ), closed( 0 ), reason( DRN::DRN_LINKREASON_NONE )
        , opcodes(), ticksOnMessage( false )
        , m_channel( channel )
    {
        SubscribeTo( link.GetPointerAlways() );
    }

    virtual ~CLinkEnd() { SignalUpcomingObserverDestruction(); }

    const DRN::CIDRNChannelPtr& GetChannel( void ) const { return m_channel; }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNPeerLink::MessageReceivedEvent == eventid )
        {
            ++messages;
            payloadBytes += static_cast< DRN::CDRNLinkMessageEventData* >( eventdata )->GetData().m_payload.GetDataSize();
            opcodes.push_back( static_cast< DRN::CDRNLinkMessageEventData* >( eventdata )->GetData().m_opcode );
            if ( ticksOnMessage )
                link->Tick( DRN::CDRNClock::NowInMicroseconds() );
        }
        if ( DRN::CDRNPeerLink::PeerLimitExceededEvent == eventid )
            limit = static_cast< DRN::CDRNLinkAnomalyEventData* >( eventdata )->GetData().m_threshold;
        if ( DRN::CDRNPeerLink::LatencyUpdateEvent == eventid )
            ++latencyUpdates;
        if ( DRN::CDRNPeerLink::LinkClosedEvent == eventid )
        {
            ++closed;
            reason = static_cast< DRN::CDRNLinkClosedEventData* >( eventdata )->GetData().m_reason;
        }
    }

    private:

    DRN::CIDRNChannelPtr m_channel;
};

/*-------------------------------------------------------------------------*/

/** Two links without nodes. ends[ 0 ] connects, ends[ 1 ] accepts */
class CLinkEnds
{
    public:

    CLinkEnd ends[ 2 ];
    DRN::CDRNLinkSettings settings[ 2 ];

    CLinkEnds( void )
        : ends(), settings()
    {
        ends[ 0 ].channel->other = ends[ 1 ].channel;
        ends[ 1 ].channel->other = ends[ 0 ].channel;
        settings[ 0 ].m_nodeId = "a";
        settings[ 1 ].m_nodeId = "b";
        settings[ 0 ].m_requireEncryption = settings[ 1 ].m_requireEncryption = false;
    }

    ~CLinkEnds()
    {
        ends[ 0 ].channel->other = GUCEF_NULL;
        ends[ 1 ].channel->other = GUCEF_NULL;
    }

    void SetIsStream( bool isReliable = true )
    {
        ends[ 0 ].channel->SetIsStream( isReliable );
        ends[ 1 ].channel->SetIsStream( isReliable );
    }

    bool StartAccept( void )
    {
        DRN::CIDRNAuthenticatorPtr authenticator( GUCEF_NEW DRN::CDRNAnonymousAuthenticator() );
        return ends[ 1 ].link->StartAccept( ends[ 1 ].GetChannel(), settings[ 1 ], authenticator );
    }

    bool StartConnect( void )
    {
        DRN::CIDRNAuthenticatorPtr authenticator( GUCEF_NEW DRN::CDRNAnonymousAuthenticator() );
        return ends[ 0 ].link->StartConnect( ends[ 0 ].GetChannel(), DRN::CDRNEndpoint( "direct://127.0.0.1:1" ), settings[ 0 ], authenticator );
    }

    void Work( void )
    {
        for ( UInt32 e=0; e<2; ++e )
        {
            ends[ e ].channel->Deliver();
            ends[ e ].link->Tick( DRN::CDRNClock::NowInMicroseconds() );
        }
    }

    bool Link( void )
    {
        if ( !StartAccept() || !StartConnect() )
            return false;
        for ( UInt32 i=0; i<100 && !( ends[ 0 ].link->IsOperational() && ends[ 1 ].link->IsOperational() ); ++i )
            Work();
        return ends[ 0 ].link->IsOperational() && ends[ 1 ].link->IsOperational();
    }

    /**
     *  Messages on all lanes from both ends, and whether they arrived
     *  @param largeSize of one more on lane 0, more than a packet holds unless the halves do not cut messages
     */
    bool Talk( UInt32 largeSize = 20000 )
    {
        CORE::CDynamicBuffer payload( largeSize, true );
        payload.Clear( false );
        payload.SetDataSize( largeSize );
        UInt32 messages[ 2 ] = { ends[ 0 ].messages, ends[ 1 ].messages };
        UInt64 payloadBytes[ 2 ] = { ends[ 0 ].payloadBytes, ends[ 1 ].payloadBytes };
        for ( UInt32 e=0; e<2; ++e )
        {
            for ( UInt8 lane=0; lane<DRN::DRN_LANE_COUNT; ++lane )
                if ( !ends[ e ].link->Send( lane, DRN::DRN_MSGCLASS_APP, 5, payload.GetConstBufferPtr(), 100 ) )
                    return false;
            if ( !ends[ e ].link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, payload.GetConstBufferPtr(), largeSize ) )
                return false;
        }
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
        for ( ;; )
        {
            Work();
            bool isComplete = true;
            for ( UInt32 e=0; e<2; ++e )
                if ( ends[ e ].messages - messages[ e ] != DRN::DRN_LANE_COUNT + 1u || ends[ e ].payloadBytes - payloadBytes[ e ] != DRN::DRN_LANE_COUNT * 100u + largeSize )
                    isComplete = false;
            if ( isComplete )
                return true;
            if ( DRN::CDRNClock::NowInMilliseconds() > end )
                return false;
            MT::ThreadDelay( 1 );
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Sends the first of two parts of a message on lane 1 from ends[ 0 ], in a packet of its own; the rest never comes */
static bool
SendFirstFragment( CLinkEnds& links, UInt32 group, UInt32 messageSize )
{GUCEF_TRACE;

    UInt32 bytes = messageSize / 2;
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter fragment( payload );
    const UInt32 values[] = { group, 0, 2, messageSize, 0 };
    for ( UInt32 i=0; i<5; ++i )
        fragment.WriteVarUInt32( values[ i ] );
    fragment.WriteUInt8( DRN::DRN_MSGCLASS_APP );
    fragment.WriteVarUInt32( 5 );
    for ( UInt32 i=0; i<bytes; ++i )
        fragment.WriteUInt8( 7 );
    CORE::CDynamicBuffer packet;
    DRN::CDRNWireWriter writer( packet );
    DRN::CDRNPacketHeader header;
    header.sequence = links.ends[ 0 ].link->GetNextSequence() + 10 + group;
    DRN::CDRNPacketCodec::WriteHeader( writer, header );
    DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_FRAGMENT, DRN::DRN_LANE_RELIABLE_UNORDERED, group - 1, payload.GetConstBufferPtr(), fragment.GetOffset() );
    return links.ends[ 0 ].channel->SendPacket( packet.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

static void
RegisterWatchedMachinery( void )
{GUCEF_TRACE;

    DRN::CDRNGlobal::Instance()->GetMachineryFactory().RegisterConcreteFactory( "watched", &g_watchedFactory );
    g_watch = CWatch();
}

/*-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------*/

void
PerformDRNLinkSenderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LinkSender" );

    GUCEF_TESTFW_TESTCASE( "Without a congestion controller the halves of the balanced machinery send packets and hand over messages as pinned here" )
    try
    {
        DRN::CDRNLinkStats all;
        for ( UInt32 i=0; i<ExpectedRunCount; ++i )
        {
            const SExpectedRun& run = ExpectedRuns[ i ];
            CRunDigest digest;
            DRN::CDRNLinkStats stats[ 2 ];
            RunHalves( run.seed, run.isStream, run.firstSequence, digest, stats );
            ASSERT_TRUE( run.low == digest.GetLow() );
            ASSERT_TRUE( run.high == digest.GetHigh() );
            all.m_duplicatePackets += stats[ 0 ].m_duplicatePackets;
            all.m_staleMessages += stats[ 0 ].m_staleMessages;
            all.m_duplicateMessages += stats[ 0 ].m_duplicateMessages;
            all.m_messagesResent += stats[ 0 ].m_messagesResent;
            all.m_fragmentedMessages += stats[ 0 ].m_fragmentedMessages;
            all.m_packetsLost += stats[ 0 ].m_packetsLost;
        }

        // the runs do reach what they are for
        ASSERT_TRUE( all.m_duplicatePackets > 100 && all.m_staleMessages > 100 && all.m_duplicateMessages > 100 );
        ASSERT_TRUE( all.m_messagesResent > 1000 && all.m_fragmentedMessages > 100 && all.m_packetsLost > 1000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link works with the halves of every machinery, also when the two ends have different ones" )
    try
    {
        RegisterControlledMachineries();
        RegisterWatchedMachinery();
        static const char* const Pairs[][ 2 ] = { { "balanced", "balanced" }, { "latency", "latency" }, { "throughput", "throughput" }, { "latency", "throughput" },
                                                  { "watched", "balanced" }, { "controlled balanced", "controlled balanced" }, { "controlled latency", "controlled throughput" } };
        for ( size_t i=0; i<sizeof( Pairs ) / sizeof( Pairs[ 0 ] ); ++i )
        {
            CLinkEnds links;
            links.settings[ 0 ].m_plan.m_machinery = Pairs[ i ][ 0 ];
            links.settings[ 1 ].m_plan.m_machinery = Pairs[ i ][ 1 ];
            ASSERT_TRUE( links.Link() );
            bool isControlled = 0 == links.settings[ 0 ].m_plan.m_machinery.HasSubstr( "controlled" );
            ASSERT_TRUE( links.Talk( isControlled ? 500 : 20000 ) );
        }
        ASSERT_TRUE( 1 == g_watch.senders && 1 == g_watch.receivers );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link tells its halves when it is operational, when a pass ends and when the path changes" )
    try
    {
        RegisterWatchedMachinery();
        CLinkEnds links;
        links.settings[ 0 ].m_plan.m_machinery = "watched";
        ASSERT_TRUE( links.StartAccept() && links.StartConnect() );
        ASSERT_TRUE( 0 == g_watch.operational );
        for ( UInt32 i=0; i<100 && !links.ends[ 0 ].link->IsOperational(); ++i )
            links.Work();
        ASSERT_TRUE( links.ends[ 0 ].link->IsOperational() && 1 == g_watch.operational );
        ASSERT_TRUE( links.Talk() );

        UInt32 passes = g_watch.passes;
        links.Work();
        ASSERT_TRUE( passes + 1 == g_watch.passes && 0 == g_watch.pathChanges );
        links.ends[ 0 ].channel->route = 7;
        links.Work();
        links.Work();
        ASSERT_TRUE( 1 == g_watch.pathChanges );

        UInt32 before = g_watch.notOperational;
        links.ends[ 0 ].link->Close();
        ASSERT_TRUE( before < g_watch.notOperational && 1 == g_watch.operational );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link closes when its sender gives up, and when its sender refuses an acknowledgement" )
    try
    {
        RegisterWatchedMachinery();
        {
            CLinkEnds links;
            links.settings[ 0 ].m_plan.m_machinery = "watched";
            ASSERT_TRUE( links.Link() );
            g_watch.givesUp = true;
            links.Work();
            ASSERT_TRUE( 1 == links.ends[ 0 ].closed && DRN::DRN_LINKREASON_LINK_TIMEOUT == links.ends[ 0 ].reason );
        }
        RegisterWatchedMachinery();
        {
            CLinkEnds links;
            links.settings[ 0 ].m_plan.m_machinery = "watched";
            ASSERT_TRUE( links.Link() );
            g_watch.refusesAcknowledgement = true;
            ASSERT_TRUE( links.ends[ 0 ].link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, "x", 1 ) );
            UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
            while ( 0 == links.ends[ 0 ].closed && DRN::CDRNClock::NowInMilliseconds() < end )
            {
                links.Work();
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( 1 == links.ends[ 0 ].closed && DRN::DRN_LINKREASON_PROTOCOL_ERROR == links.ends[ 0 ].reason );
        }
        g_watch = CWatch();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link tells its sender that acknowledgements are authentic once it works with encryption, and what its channel did not take" )
    try
    {
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            RegisterWatchedMachinery();
            CLinkEnds links;
            links.settings[ 0 ].m_plan.m_machinery = "watched";
            for ( UInt32 e=0; e<2; ++e )
                links.settings[ e ].m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
            if ( 1 == kind )
            {
                ASSERT_TRUE( EnsureCryptoCodecPluginLoaded() );
                for ( UInt32 e=0; e<2; ++e )
                {
                    links.settings[ e ].m_requireEncryption = true;
                    links.settings[ e ].m_haveStaticKey = true;
                    links.settings[ e ].m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES;
                    ASSERT_TRUE( DRN::CDRNCrypto::GenerateKeyAgreementKeyPair( links.settings[ e ].m_staticPrivateKey, links.settings[ e ].m_staticPublicKey ) );
                    links.settings[ e ].m_ciphers.push_back( "chacha20-poly1305" );
                }
            }
            ASSERT_TRUE( links.Link() );
            ASSERT_TRUE( ( 1 == kind ) == g_watch.areAcksAuthenticated && 0 == g_watch.authenticatedBefore );
            const DRN::CDRNPolicyLimits& limits = links.settings[ 0 ].m_limits;
            ASSERT_TRUE( 0 != limits.m_maxMessagesPerSecond && limits.m_maxMessagesPerSecond == g_watch.plan.m_peerMessagesPerSecond && limits.m_maxBytesPerSecond == g_watch.plan.m_peerBytesPerSecond );
            ASSERT_TRUE( 0 != limits.m_maxFragmentGroups && ( 1 == kind ? 512u : 64u ) == g_watch.plan.m_peerFragmentGroups && limits.m_maxFragmentBytes == g_watch.plan.m_peerFragmentBytes );

            links.ends[ 0 ].channel->takesNothing = true;
            ASSERT_TRUE( links.ends[ 0 ].link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, "x", 1 ) );
            links.ends[ 0 ].link->Flush();
            ASSERT_TRUE( g_watch.notSent > 0 && 0 == g_watch.notSentTooLarge );
            links.ends[ 0 ].channel->takesNothing = false;
            UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
            while ( 0 == links.ends[ 1 ].messages && DRN::CDRNClock::NowInMilliseconds() < end )
            {
                links.Work();
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( 1 == links.ends[ 1 ].messages );

            links.ends[ 0 ].link->Close();
            ASSERT_FALSE( g_watch.areAcksAuthenticated );
        }
        g_watch = CWatch();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link asks for a pulse every millisecond while its pacer holds back what is due before the next pass, and lets go of it" )
    try
    {
        CLinkEnds links;
        CORE::PulseGeneratorPtr generator = ( GUCEF_NEW CORE::CPulseGenerator() )->CreateSharedPtr();
        links.ends[ 0 ].channel->SetPulseGenerator( generator );
        ASSERT_TRUE( links.Link() );
        links.Work();
        UInt32 before = generator->GetNrOfPeriodicPulseRequestors();

        // a budget for several links goes to the sender as well
        DRN::CDRNLinkPlan plan;
        plan.m_fixedBytesPerSecond = 200000;
        DRN::CIDRNCongestionControllerPtr controller( GUCEF_NEW DRN::CDRNFixedController() );
        controller->Start( 0, plan );
        DRN::CDRNPathBudget budget;
        budget.Reset( controller );
        links.ends[ 0 ].link->SetPathBudget( &budget, budget.AddConnection( 0, DRN::DRN_UNLIMITED, 25000, true ) );
        ASSERT_TRUE( 200000 == links.ends[ 0 ].link->GetSendRate() );
        links.ends[ 0 ].link->SetPathBudget( GUCEF_NULL, 0 );
        ASSERT_TRUE( 200000 != links.ends[ 0 ].link->GetSendRate() );

        links.ends[ 0 ].link->SetMaxSendRate( 1000000 );
        ASSERT_TRUE( 1000000 >= links.ends[ 0 ].link->GetSendRate() );
        CORE::CDynamicBuffer payload( 100000, true );
        payload.Clear( false );
        payload.SetDataSize( 100000 );
        ASSERT_TRUE( links.ends[ 0 ].link->Send( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, 5, payload.GetConstBufferPtr(), 100000 ) );
        links.Work();
        ASSERT_TRUE( links.ends[ 0 ].link->GetSendBacklogBytes() > 0 );
        ASSERT_TRUE( before + 1 == generator->GetNrOfPeriodicPulseRequestors() && 1 == generator->GetRequiredPulseDeltaInMilliSecs() );

        // for a while after the last one was needed, as the next ones are often close
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
        while ( links.ends[ 0 ].link->GetSendBacklogBytes() > 0 && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            links.Work();
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( before + 1 == generator->GetNrOfPeriodicPulseRequestors() );
        while ( before != generator->GetNrOfPeriodicPulseRequestors() && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            links.Work();
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( before == generator->GetNrOfPeriodicPulseRequestors() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The settings of a link hold unless the application set a value of the plan" )
    try
    {
        RegisterWatchedMachinery();
        static const DRN::TDRNPlanValueOrigin Origins[] = { DRN::DRN_PLANORIGIN_DEFAULT, DRN::DRN_PLANORIGIN_MACHINERY, DRN::DRN_PLANORIGIN_PRESET,
                                                            DRN::DRN_PLANORIGIN_BASE_SETTING, DRN::DRN_PLANORIGIN_SETTING, DRN::DRN_PLANORIGIN_CONNECTION };
        for ( size_t i=0; i<sizeof( Origins ) / sizeof( Origins[ 0 ] ); ++i )
        {
            CLinkEnds links;
            DRN::CDRNLinkSettings& settings = links.settings[ 1 ];
            settings.m_plan.m_machinery = "watched";
            settings.m_ackDelayMs = 7;
            settings.m_ackEveryPackets = 9;
            settings.m_minRetransmitTimeoutMs = 33;
            settings.m_plan.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, CORE::CVariant( (UInt32) 1500 ), Origins[ i ] );
            settings.m_plan.m_values.Set( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS, CORE::CVariant( (UInt32) 3 ), Origins[ i ] );
            settings.m_plan.m_values.Set( DRN::DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, CORE::CVariant( (UInt32) 21000 ), Origins[ i ] );
            ASSERT_TRUE( links.StartAccept() );
            bool isOfApplication = Origins[ i ] >= DRN::DRN_PLANORIGIN_BASE_SETTING;
            ASSERT_TRUE( ( isOfApplication ? 1500u : 7000u ) == g_watch.plan.m_ackDelayUs );
            ASSERT_TRUE( ( isOfApplication ? 3u : 9u ) == g_watch.plan.m_ackEveryPackets );
            ASSERT_TRUE( ( isOfApplication ? 21000u : 33000u ) == g_watch.plan.m_minRetransmitTimeoutUs );
            ASSERT_TRUE( !g_watch.plan.m_transportIsReliable && 0 != g_watch.plan.m_maxPacketSize && settings.m_firstSequence == g_watch.plan.m_firstSequence );
        }
        ASSERT_TRUE( "balanced" == DRN::CDRNLinkSettings().m_plan.m_machinery );

        // the controller that a machinery proposes is for datagrams: a stream has its own, unless somebody named one
        // (kind 2: a connection that loses packets, which the link has to measure itself)
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            for ( size_t i=0; i<sizeof( Origins ) / sizeof( Origins[ 0 ] ); ++i )
            {
                CLinkEnds links;
                if ( 0 != kind )
                    links.SetIsStream( 1 == kind );
                DRN::CDRNLinkSettings& settings = links.settings[ 1 ];
                settings.m_plan.m_machinery = "watched";
                settings.m_plan.m_controller = "fixed";
                settings.m_plan.m_values.Set( DRN::DRN_PLANVALUE_CONTROLLER, CORE::CString( "fixed" ), Origins[ i ] );
                ASSERT_TRUE( links.StartAccept() );
                bool isOfStream = 1 == kind && Origins[ i ] < DRN::DRN_PLANORIGIN_PRESET;
                ASSERT_TRUE( g_watch.plan.m_controller == ( isOfStream ? "transport" : "fixed" ) );
            }
            static const char* const InCode[] = { "model", "fixed", "none" };
            for ( UInt32 i=0; i<3; ++i )
            {
                CLinkEnds links;
                if ( 0 != kind )
                    links.SetIsStream( 1 == kind );
                links.settings[ 1 ].m_plan.m_machinery = "watched";
                links.settings[ 1 ].m_plan.m_controller = InCode[ i ];
                ASSERT_TRUE( links.StartAccept() );
                ASSERT_TRUE( g_watch.plan.m_controller == ( 1 == kind && 0 == i ? "transport" : InCode[ i ] ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Time that goes back lets a sender repeat nothing" )
    try
    {
        CLinkHalves halves;
        halves.Reset( false, 1150, 1 );
        ASSERT_TRUE( halves.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 ) );
        const UInt8* packet = GUCEF_NULL;
        UInt32 packetSize = 0;
        ASSERT_TRUE( halves.BuildPacket( 500000, false, packet, packetSize ) );
        halves.CheckRetransmits( 499000, 80000 );
        ASSERT_FALSE( halves.BuildPacket( 500000, false, packet, packetSize ) );
        halves.CheckRetransmits( 579999, 80000 );
        ASSERT_FALSE( halves.BuildPacket( 579999, false, packet, packetSize ) );
        halves.CheckRetransmits( 580000, 80000 );
        ASSERT_TRUE( halves.BuildPacket( 580000, false, packet, packetSize ) && 1 == halves.GetStats().m_messagesResent );

        // a packet overtaken by the one that is acknowledged, at a time before it was sent
        CLinkHalves peer;
        CRunDigest digest;
        CRunEnd sink;
        sink.digest = &digest;
        halves.Reset( false, 1150, 1 );
        peer.Reset( false, 1150, 1 );
        DRN::CDRNPacketHeader header;
        UInt32 lostBefore = 0;
        for ( UInt32 i=0; i<2; ++i )
        {
            ASSERT_TRUE( halves.QueueMessage( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, 1, "abcd", 4, GUCEF_NULL, 0 ) );
            ASSERT_TRUE( halves.BuildPacket( 500000, false, packet, packetSize ) );
        }
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == peer.ProcessPacket( packet, packetSize, 500000, 100000, sink, header, lostBefore ) );
        ASSERT_TRUE( peer.BuildPacket( 500000, true, packet, packetSize ) );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == halves.ProcessPacket( packet, packetSize, 499000, 100000, sink, header, lostBefore ) );
        ASSERT_FALSE( halves.BuildPacket( 500000, false, packet, packetSize ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link whose tick has a time before its last packet sends no echo and tells no latency for it" )
    try
    {
        CLinkEnds links;
        links.settings[ 0 ].m_latencyUpdateIntervalMs = 1;
        ASSERT_TRUE( links.Link() && links.Talk() );
        for ( UInt32 i=0; i<10; ++i )
        {
            links.Work();
            MT::ThreadDelay( 2 );
        }
        ASSERT_TRUE( links.ends[ 0 ].link->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, 5, "x", 1 ) );
        links.Work();
        UInt32 sent = links.ends[ 0 ].channel->sent;
        UInt32 updates = links.ends[ 0 ].latencyUpdates;
        links.ends[ 0 ].link->Tick( DRN::CDRNClock::NowInMicroseconds() - 10000 );
        ASSERT_TRUE( sent == links.ends[ 0 ].channel->sent );
        ASSERT_TRUE( updates > 0 && updates == links.ends[ 0 ].latencyUpdates && 0 == links.ends[ 0 ].closed );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The latency meter gets the sequence every packet left with, also at the wrap" )
    try
    {
        CLinkEnds links;
        CSequenceMeter meter;
        links.ends[ 0 ].channel->meter = &meter;
        links.settings[ 0 ].m_firstSequence = 0xFFFFFFFD;
        ASSERT_TRUE( links.Link() );
        for ( UInt32 i=0; i<8; ++i )
        {
            ASSERT_TRUE( links.ends[ 0 ].link->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, 5, "x", 1 ) );
            links.ends[ 0 ].link->Flush();
        }
        const GUCEF::vector< UInt32 >& sequences = links.ends[ 0 ].channel->sequences;
        ASSERT_TRUE( sequences.size() > 8 && 0xFFFFFFFD == sequences[ 0 ] && 0xFFFFFFFF == sequences[ 2 ] && 1 == sequences[ 3 ] );
        ASSERT_TRUE( sequences == meter.sequences );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A sender refuses a message no receiver takes, and has the largest one arrive" )
    try
    {
        static const UInt32 Most = 16 * 1024 * 1024;
        CORE::CDynamicBuffer payload( Most + 1, true );
        payload.SetDataSize( Most + 1 );
        payload.Clear( true );
        const UInt8* bytes = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
        CRunDigest digest;
        CRunEnd a, b;
        a.digest = b.digest = &digest;
        a.halves.Reset( false, 1150, 1 );
        b.halves.Reset( false, 1150, 1 );
        for ( UInt8 lane=0; lane<2; ++lane )
        {
            ASSERT_FALSE( a.halves.QueueMessage( lane, DRN::DRN_MSGCLASS_APP, 1, bytes, Most + 1, GUCEF_NULL, 0 ) );
            ASSERT_FALSE( a.halves.QueueMessage( lane, DRN::DRN_MSGCLASS_APP, 1, bytes, Most, bytes, 1 ) );
            ASSERT_FALSE( a.halves.QueueMessage( lane, DRN::DRN_MSGCLASS_APP, 1, bytes, 100, bytes, 0xFFFFFFFF ) );
        }
        ASSERT_FALSE( a.halves.QueueMessage( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, 1, bytes, 100, bytes, 0xFFFFFFFF ) );
        ASSERT_TRUE( 0 == a.halves.GetUnackedCount() && 0 == a.halves.GetStats().m_messagesSent && Most == a.halves.GetSender().GetMaxPayload( DRN::DRN_LANE_RELIABLE_ORDERED ) );

        ASSERT_TRUE( a.halves.QueueMessage( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, bytes, Most - 5, bytes, 5 ) );
        UInt64 now = 1000;
        for ( UInt32 pass=0; pass<1000 && a.halves.GetUnackedCount() > 0; ++pass )
        {
            now += 1000;
            for ( UInt32 way=0; way<2; ++way )
            {
                CRunEnd& from = 0 == way ? a : b;
                CRunEnd& to = 0 == way ? b : a;
                const UInt8* packet = GUCEF_NULL;
                UInt32 packetSize = 0;
                while ( from.halves.BuildPacket( now, false, packet, packetSize ) )
                {
                    DRN::CDRNPacketHeader header;
                    UInt32 lostBefore = 0;
                    ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == to.halves.ProcessPacket( packet, packetSize, now, 100000, to, header, lostBefore ) );
                    const UInt8* acknowledgement = GUCEF_NULL;
                    UInt32 acknowledgementSize = 0;
                    if ( to.halves.IsAckDue( now, 5000, 16 ) && to.halves.BuildPacket( now, true, acknowledgement, acknowledgementSize ) )
                        from.halves.ProcessPacket( acknowledgement, acknowledgementSize, now, 100000, from, header, lostBefore );
                }
            }
        }
        ASSERT_TRUE( 0 == a.halves.GetUnackedCount() && 1 == b.halves.GetStats().m_messagesReceived );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link without a limit on messages refuses one that is too large on every channel, and goes on" )
    try
    {
        static const UInt32 Most = 16 * 1024 * 1024;
        CORE::CDynamicBuffer payload( Most + 1, true );
        payload.SetDataSize( Most + 1 );
        payload.Clear( true );
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CLinkEnds links;
            links.settings[ 0 ].m_limits.m_maxMessageSize = links.settings[ 1 ].m_limits.m_maxMessageSize = 0;
            if ( 1 == kind )
                links.SetIsStream();
            ASSERT_TRUE( links.Link() );
            DRN::CDRNPeerLink& link = *links.ends[ 0 ].link;
            ASSERT_FALSE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, payload.GetConstBufferPtr(), Most + 1 ) );
            if ( 1 == kind )
                ASSERT_FALSE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, payload.GetConstBufferPtr(), Most ) );
            ASSERT_TRUE( links.Talk() && 0 == links.ends[ 0 ].closed && 0 == links.ends[ 1 ].closed );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What is queued on a stream beyond the largest packet leaves in several, and arrives" )
    try
    {
        // without a controller packets are filled, with one a large message goes alone and the next when the transport took it
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CLinkEnds links;
            links.SetIsStream();
            if ( 0 == kind )
                links.settings[ 0 ].m_plan.m_controller = DRN::CDRNNoController::ControllerName;
            links.settings[ 0 ].m_limits.m_maxBytesPerSecond = links.settings[ 1 ].m_limits.m_maxBytesPerSecond = 0;
            ASSERT_TRUE( links.Link() );
            DRN::CDRNPeerLink& link = *links.ends[ 0 ].link;
            const UInt32 most = link.GetMaxUnfragmentedPayload();
            CORE::CDynamicBuffer payload( most, true );
            payload.SetDataSize( most );
            payload.Clear( true );

            // the second is the largest there is, the last three fit one packet
            const UInt32 sizes[] = { 10 * 1024 * 1024, most, 9 * 1024 * 1024, 5 * 1024 * 1024, 100 };
            UInt32 messages = links.ends[ 1 ].messages;
            UInt64 payloadBytes = links.ends[ 1 ].payloadBytes;
            UInt64 expected = 0;
            for ( UInt32 i=0; i<5; ++i )
            {
                ASSERT_TRUE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, payload.GetConstBufferPtr(), sizes[ i ] ) );
                expected += sizes[ i ];
            }
            UInt32 sent = links.ends[ 0 ].channel->sent;
            link.Flush();
            ASSERT_TRUE( ( 0 == kind ? 3u : 1u ) == links.ends[ 0 ].channel->sent - sent && 0 == links.ends[ 0 ].channel->refused );
            for ( UInt32 i=0; i<10; ++i )
                links.Work();
            ASSERT_TRUE( 5 == links.ends[ 1 ].messages - messages && expected == links.ends[ 1 ].payloadBytes - payloadBytes );
            ASSERT_TRUE( links.Talk() && 0 == links.ends[ 1 ].closed && 0 == links.ends[ 0 ].channel->refused );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link closes for the limit when a peer sends a fragment of a message that is too large" )
    try
    {
        CLinkEnds links;
        links.settings[ 0 ].m_limits.m_maxMessageSize = links.settings[ 1 ].m_limits.m_maxMessageSize = 0;
        ASSERT_TRUE( links.Link() );
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter fragment( payload );
        const UInt32 values[] = { 1, 0, 20000, 16 * 1024 * 1024 + 1, 0 };
        for ( UInt32 i=0; i<5; ++i )
            fragment.WriteVarUInt32( values[ i ] );
        fragment.WriteUInt8( DRN::DRN_MSGCLASS_APP );
        fragment.WriteVarUInt32( 5 );
        for ( UInt32 i=0; i<900; ++i )
            fragment.WriteUInt8( 7 );
        CORE::CDynamicBuffer packet;
        DRN::CDRNWireWriter writer( packet );
        DRN::CDRNPacketHeader header;
        header.sequence = links.ends[ 0 ].link->GetNextSequence() + 100;
        DRN::CDRNPacketCodec::WriteHeader( writer, header );
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_FRAGMENT, DRN::DRN_LANE_RELIABLE_UNORDERED, 0, payload.GetConstBufferPtr(), fragment.GetOffset() );
        ASSERT_TRUE( links.ends[ 0 ].channel->SendPacket( packet.GetConstBufferPtr(), writer.GetOffset() ) );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
        while ( 0 == links.ends[ 1 ].closed && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            links.Work();
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( 1 == links.ends[ 1 ].closed && DRN::DRN_LINKREASON_LIMIT_EXCEEDED == links.ends[ 1 ].reason );
        ASSERT_TRUE( 16.0 * 1024 * 1024 == links.ends[ 1 ].limit );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link whose start fails closes, and tells it" )
    try
    {
        RegisterWatchedMachinery();
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            for ( UInt32 e=0; e<2; ++e )
            {
                CLinkEnds links;
                links.settings[ e ].m_plan.m_machinery = 0 == kind ? "no such machinery" : "watched";
                g_watch.makesNoReceiver = 1 == kind;
                g_watch.refusesPlan = 2 == kind;
                ASSERT_FALSE( 0 == e ? links.StartConnect() : links.StartAccept() );
                CLinkEnd& end = links.ends[ e ];
                ASSERT_TRUE( DRN::CDRNPeerLink::LINKSTATE_CLOSED == end.link->GetState() && end.link->IsClosed() && ( 0 == e ) == end.link->IsInitiator() );
                ASSERT_TRUE( 1 == end.closed && DRN::DRN_LINKREASON_LOCAL_ERROR == end.reason && !end.channel->IsConnected() );
                ASSERT_TRUE( "direct" == end.link->GetRemoteEndpoint().GetChannelType() );

                // it stays closed, whatever is done with it
                g_watch.makesNoReceiver = g_watch.refusesPlan = false;
                links.settings[ e ].m_plan.m_machinery = "balanced";
                ASSERT_FALSE( 0 == e ? links.StartConnect() : links.StartAccept() );
                end.link->Tick( DRN::CDRNClock::NowInMicroseconds() );
                end.link->Flush();
                end.link->Close();
                ASSERT_FALSE( end.link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, "x", 1 ) );
                ASSERT_TRUE( 1 == end.closed && 0 == end.link->GetStats().m_packetsSent );
            }
        }

        // without a channel
        for ( UInt32 e=0; e<2; ++e )
        {
            DRN::CDRNPeerLinkPtr link( GUCEF_NEW DRN::CDRNPeerLink() );
            DRN::CDRNLinkSettings settings;
            DRN::CIDRNAuthenticatorPtr authenticator( GUCEF_NEW DRN::CDRNAnonymousAuthenticator() );
            ASSERT_FALSE( 0 == e ? link->StartConnect( DRN::CIDRNChannelPtr(), DRN::CDRNEndpoint( "direct://" ), settings, authenticator )
                                 : link->StartAccept( DRN::CIDRNChannelPtr(), settings, authenticator ) );
            ASSERT_TRUE( link->IsClosed() && DRN::DRN_LINKREASON_LOCAL_ERROR == link->GetCloseReason() );
        }

        // a link that works is not touched by another start
        CLinkEnds links;
        ASSERT_TRUE( links.Link() );
        ASSERT_FALSE( links.StartAccept() || links.StartConnect() );
        ASSERT_TRUE( 0 == links.ends[ 0 ].closed && 0 == links.ends[ 1 ].closed && links.Talk() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links that do not start leave nothing at a node: it takes the next peer, and a connector fails at once" )
    try
    {
        g_watch = CWatch();
        DRN::CDRNMachineryFactory& machineries = DRN::CDRNGlobal::Instance()->GetMachineryFactory();
        machineries.RegisterConcreteFactory( DRN::CDRNBalancedMachinery::MachineryName, &g_watchedFactory );
        g_watch.refusesPlan = true;

        DRN::CDRNNodeSettings settings;
        settings.m_handshakeTimeoutMs = settings.m_connectTimeoutMs = 20000;
        settings.m_securityPolicy.m_requireEncryption = false;
        settings.m_securityPolicy.m_limits.m_maxPendingHandshakes = 3;
        settings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute = 0;
        DRN::CDRNNode node;
        DRN::CDRNNode peer;
        CLinkRecorder nodeEvents;
        CLinkRecorder peerEvents;
        ASSERT_TRUE( node.SetSettings( settings ) && peer.SetSettings( settings ) );
        nodeEvents.WatchNode( node );
        peerEvents.WatchNode( peer );
        UInt16 port = NextTestPort();
        ASSERT_TRUE( node.Listen( LoopbackEndpoint( "tcp", port ) ) );

        // accepting: more than may be pending
        GUCEF::vector< COMCORE::CTCPClientSocket* > clients;
        for ( UInt32 i=0; i<8; ++i )
        {
            clients.push_back( GUCEF_NEW COMCORE::CTCPClientSocket( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false ) );
            clients[ i ]->ConnectTo( LoopbackHost(), port );
        }
        ASSERT_TRUE( PumpUntil( nodeEvents.closedCount, 8, 5000 ) );
        ASSERT_TRUE( DRN::DRN_LINKREASON_LOCAL_ERROR == nodeEvents.lastClosedReason );
        ASSERT_TRUE( 0 == node.GetPendingHandshakeCount() && 0 == node.GetRefusedAcceptCount() );
        for ( UInt32 i=0; i<clients.size(); ++i )
        {
            clients[ i ]->Close();
            GUCEF_DELETE clients[ i ];
        }

        // connecting: it does not wait for its time, and nothing stays
        for ( UInt32 i=0; i<5; ++i )
        {
            DRN::CDRNConnectorPtr connector = peer.Connect( DRN::CDRNEndpointList( LoopbackEndpoint( "tcp", port ) ) );
            ASSERT_TRUE( connector->IsDone() && !connector->HasSucceeded() );
        }
        ASSERT_TRUE( 5 == peerEvents.closedCount && DRN::DRN_LINKREASON_LOCAL_ERROR == peerEvents.lastClosedReason );
        PumpFor( 50 );
        CORE::CDataNode telemetry;
        node.GetTelemetry( telemetry );
        ASSERT_TRUE( 0 == telemetry.GetAttributeValueOrChildValueByName( "links" ).AsUInt32( 77, true ) );
        CORE::CDataNode peerTelemetry;
        peer.GetTelemetry( peerTelemetry );
        ASSERT_TRUE( 0 == peerTelemetry.GetAttributeValueOrChildValueByName( "links" ).AsUInt32( 77, true ) );

        // links can start again: both sides work
        g_watch.refusesPlan = false;
        DRN::CDRNConnectorPtr connector = peer.Connect( DRN::CDRNEndpointList( LoopbackEndpoint( "tcp", port ) ) );
        ASSERT_TRUE( PumpUntil( nodeEvents.operationalCount, 1, 5000 ) && PumpUntil( peerEvents.operationalCount, 1, 5000 ) );
        ASSERT_TRUE( connector->HasSucceeded() );
        connector.Unlink();
        peer.Stop();
        node.Stop();
        machineries.RegisterConcreteFactory( DRN::CDRNBalancedMachinery::MachineryName, &g_plainFactory );
        g_watch = CWatch();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link holds its peer to the receive limits of its settings" )
    try
    {
        // what the peer may send, with the limit of the receiving end: the message size, the messages under way and their bytes
        for ( UInt32 kind=0; kind<4; ++kind )
        {
            for ( UInt32 over=0; over<2; ++over )
            {
                CLinkEnds links;
                links.settings[ 0 ].m_limits.m_maxMessageSize = 0;
                DRN::CDRNPolicyLimits& limits = links.settings[ 1 ].m_limits;
                limits.m_maxMessageSize = kind < 2 ? 5000 - over : 0;
                limits.m_maxFragmentGroups = 2 == kind ? 2 - over : 0;
                limits.m_maxFragmentBytes = 3 == kind ? 10000 - over : 0;
                if ( 0 == kind )
                    links.SetIsStream();
                ASSERT_TRUE( links.Link() );
                UInt32 messages = links.ends[ 1 ].messages;
                if ( kind < 2 )
                {
                    CORE::CDynamicBuffer payload( 5000, true );
                    payload.Clear( false );
                    payload.SetDataSize( 5000 );
                    ASSERT_TRUE( links.ends[ 0 ].link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, payload ) );
                    links.ends[ 0 ].link->Flush();
                }
                else
                {
                    ASSERT_TRUE( SendFirstFragment( links, 1, 5000 ) && SendFirstFragment( links, 2, 5000 ) );
                }
                UInt64 end = DRN::CDRNClock::NowInMilliseconds() + ( 0 != over ? 5000 : 50 );
                while ( 0 == links.ends[ 1 ].closed && DRN::CDRNClock::NowInMilliseconds() < end )
                {
                    links.Work();
                    MT::ThreadDelay( 1 );
                }
                ASSERT_TRUE( over == links.ends[ 1 ].closed );
                if ( 0 != over )
                {
                    static const UInt32 Limits[] = { 4999, 4999, 1, 9999 };
                    ASSERT_TRUE( DRN::DRN_LINKREASON_LIMIT_EXCEEDED == links.ends[ 1 ].reason && (Float64) Limits[ kind ] == links.ends[ 1 ].limit );
                    ASSERT_TRUE( messages == links.ends[ 1 ].messages );
                }
                else
                if ( kind < 2 )
                    ASSERT_TRUE( messages + 1 == links.ends[ 1 ].messages );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The figures a link gives of what waits and what fits" )
    try
    {
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CLinkEnds links;
            links.settings[ 0 ].m_limits.m_maxMessageSize = 3000;
            if ( 0 == kind )
                links.SetIsStream();
            ASSERT_TRUE( links.Link() );
            for ( UInt32 i=0; i<5; ++i )
                links.Work();
            DRN::CDRNPeerLink& link = *links.ends[ 0 ].link;
            ASSERT_TRUE( 0 == kind ? 3000 == link.GetMaxUnfragmentedPayload() : ( link.GetMaxUnfragmentedPayload() > 1000 && link.GetMaxUnfragmentedPayload() < 1200 ) );
            UInt64 keptBefore = link.GetKeptSendBytes();
            UInt32 backlogBefore = link.GetSendBacklogBytes();
            char payload[ 500 ];
            memset( payload, 0, sizeof( payload ) );
            ASSERT_TRUE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, payload, 500 ) );
            UInt64 kept = link.GetKeptSendBytes() - keptBefore;
            ASSERT_TRUE( kept >= 500 && kept < 520 );

            // what waits for an acknowledgement only does not count as waiting to be sent
            ASSERT_TRUE( kept == link.GetSendBacklogBytes() - backlogBefore );
            link.Flush();
            ASSERT_TRUE( link.GetSendBacklogBytes() <= backlogBefore );
            ASSERT_TRUE( ( 0 == kind ? 0 : kept ) == link.GetKeptSendBytes() - keptBefore );
        }

        // times too long for microseconds in 32 bits count as the longest
        RegisterWatchedMachinery();
        CLinkEnds links;
        links.settings[ 1 ].m_plan.m_machinery = "watched";
        links.settings[ 1 ].m_ackDelayMs = 4294968;
        links.settings[ 1 ].m_minRetransmitTimeoutMs = 4294967;
        ASSERT_TRUE( links.StartAccept() );
        ASSERT_TRUE( GUCEF_UINT32MAX == g_watch.plan.m_ackDelayUs && 4294967000u == g_watch.plan.m_minRetransmitTimeoutUs );

        // the loss is counted by the link and by the meter of its channel
        CLinkEnds metered;
        CSequenceMeter meter;
        metered.ends[ 1 ].channel->meter = &meter;
        ASSERT_TRUE( metered.Link() );
        ASSERT_TRUE( 0 == metered.ends[ 1 ].link->GetLossPermille() && 0 == meter.GetLossPermille() );
        ASSERT_TRUE( SendFirstFragment( metered, 1, 5000 ) );
        metered.ends[ 1 ].channel->Deliver();
        ASSERT_TRUE( metered.ends[ 1 ].link->GetLossPermille() > 0 && meter.GetLossPermille() > 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Before the round trip is known a sender waits before it takes a packet for lost, and repeats at a pace that grows on a working link only" )
    try
    {
        DRN::CDRNLinkPlan plan;
        plan.m_transportIsReliable = false;
        plan.m_maxPacketSize = 1150;
        plan.m_minRetransmitTimeoutUs = 20000;
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            DRN::CDRNUnpacedLinkSender sender;
            DRN::CDRNBalancedLinkReceiver receiver;
            DRN::CDRNLatencyMeter meter;
            receiver.Reset( 0, plan, sender );
            ASSERT_TRUE( sender.Reset( 0, 0, plan, receiver, meter ) );
            sender.SetOperational( 0 != kind );
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            UInt8 packetKind = 0;
            for ( UInt32 i=0; i<2; ++i )
            {
                ASSERT_TRUE( sender.QueueMessage( DRN::CDRNOutgoingMessage( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, 1, DRN::DRN_SENDCLASS_INTERACTIVE, "abcd", 4 ) ) );
                ASSERT_TRUE( sender.BuildPacket( 1000, false, packet, packetSize, packetKind ) );
            }

            // the second of two packets is acknowledged
            DRN::CDRNPacketHeader header;
            header.ackSequence = 2;
            ASSERT_TRUE( sender.OnAcknowledged( 20999, header, GUCEF_NULL ) );
            ASSERT_FALSE( sender.BuildPacket( 20999, false, packet, packetSize, packetKind ) );
            ASSERT_TRUE( sender.OnAcknowledged( 21000, header, GUCEF_NULL ) );
            ASSERT_TRUE( sender.BuildPacket( 21000, false, packet, packetSize, packetKind ) );

            // nothing more comes
            static const UInt32 Waits[ 2 ][ 6 ] = { { 200000, 200000, 200000, 200000, 200000, 200000 }, { 200000, 400000, 800000, 1600000, 2000000, 2000000 } };
            UInt64 time = 21000;
            for ( UInt32 i=0; i<6; ++i )
            {
                time += Waits[ kind ][ i ];
                ASSERT_TRUE( sender.Tick( time - 1 ) );
                ASSERT_FALSE( sender.BuildPacket( time - 1, false, packet, packetSize, packetKind ) );
                ASSERT_TRUE( sender.Tick( time ) );
                ASSERT_TRUE( sender.BuildPacket( time, false, packet, packetSize, packetKind ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A link that is ticked while it hands over a message of a packet that was held back keeps the order" )
    try
    {
        CLinkEnds links;
        links.SetIsStream();
        links.settings[ 1 ].m_limits.m_maxMessagesPerSecond = 200;
        links.settings[ 1 ].m_limits.m_sustainedLimitSeconds = 0;
        ASSERT_TRUE( links.Link() );
        DRN::CDRNPeerLink& link = *links.ends[ 0 ].link;
        CLinkEnd& end = links.ends[ 1 ];
        end.ticksOnMessage = true;
        char payload[ 3000 ];
        memset( payload, 'p', sizeof( payload ) );
        UInt32 opcode = 1000;
        for ( UInt32 i=0; i<200; ++i )
            ASSERT_TRUE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, opcode++, payload, 1 ) );
        link.Flush();
        end.channel->Deliver();
        ASSERT_TRUE( 200 == end.opcodes.size() );
        for ( UInt32 p=0; p<5; ++p )
        {
            for ( UInt32 i=0; i<4; ++i )
                ASSERT_TRUE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, opcode++, payload, 3000 - 500 * p ) );
            link.Flush();
        }
        end.channel->Deliver();
        ASSERT_TRUE( 200 == end.opcodes.size() );
        UInt64 stop = DRN::CDRNClock::NowInMilliseconds() + 5000;
        while ( end.opcodes.size() < 220 && 0 == end.closed && DRN::CDRNClock::NowInMilliseconds() < stop )
        {
            links.Work();
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( 220 == end.opcodes.size() && 0 == end.closed );
        bool isInOrder = true;
        for ( UInt32 i=0; i<end.opcodes.size(); ++i )
            isInOrder = isInOrder && 1000 + i == end.opcodes[ i ];
        ASSERT_TRUE( isInOrder );
        ASSERT_TRUE( links.Talk() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A message that no packet takes is refused and closes nothing, however much waits" )
    try
    {
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            CLinkEnds links;
            const UInt32 maxMessageSize = 0 == kind ? 20 * 1024 * 1024 : 10000;
            links.settings[ 0 ].m_limits.m_maxMessageSize = maxMessageSize;
            links.settings[ 0 ].m_maxSendBacklogBytes = 1;
            if ( 0 == kind )
                links.SetIsStream();
            ASSERT_TRUE( links.Link() );
            for ( UInt32 i=0; i<5; ++i )
                links.Work();
            DRN::CDRNPeerLink& link = *links.ends[ 0 ].link;
            CORE::CDynamicBuffer payload( maxMessageSize, true );
            payload.SetDataSize( maxMessageSize );
            payload.Clear( true );
            const void* bytes = payload.GetConstBufferPtr();

            // a limit of twice the largest message, of which three quarters wait
            const UInt32 part = 0 == kind ? 10 * 1024 * 1024 : 5000;
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, bytes, part ) );
            const UInt8 lane = 0 == kind ? (UInt8) DRN::DRN_LANE_RELIABLE_ORDERED : (UInt8) DRN::DRN_LANE_UNRELIABLE;
            ASSERT_FALSE( link.Send( lane, DRN::DRN_MSGCLASS_APP, 5, bytes, maxMessageSize ) );
            link.Tick( DRN::CDRNClock::NowInMicroseconds() );
            ASSERT_TRUE( link.IsOperational() && 0 == links.ends[ 0 ].closed );
            if ( 0 == kind )
                continue;

            // one that would go does close it
            ASSERT_FALSE( link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 5, bytes, maxMessageSize ) );
            link.Tick( DRN::CDRNClock::NowInMicroseconds() );
            ASSERT_FALSE( link.IsOperational() );
            ASSERT_TRUE( DRN::DRN_LINKREASON_LIMIT_EXCEEDED == link.GetCloseReason() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Queues and buffers stay within what 32 bits address" )
    try
    {
        ASSERT_TRUE( 64 == DRN::CDRNWireWriter::GetGrownSize( 0, 1 ) && 64 == DRN::CDRNWireWriter::GetGrownSize( 0, 64 ) );
        ASSERT_TRUE( 128 == DRN::CDRNWireWriter::GetGrownSize( 64, 65 ) && 1600 == DRN::CDRNWireWriter::GetGrownSize( 100, 1000 ) );
        ASSERT_TRUE( 0x80000000 == DRN::CDRNWireWriter::GetGrownSize( 64, 0x7FFFFFFF ) && 0x80000000 == DRN::CDRNWireWriter::GetGrownSize( 64, 0x80000000 ) );
        ASSERT_TRUE( 0x80000001 == DRN::CDRNWireWriter::GetGrownSize( 64, 0x80000001 ) && GUCEF_UINT32MAX == DRN::CDRNWireWriter::GetGrownSize( 0x80000000, GUCEF_UINT32MAX ) );
        ASSERT_TRUE( 0xD0000000 == DRN::CDRNWireWriter::GetGrownSize( 0xC0000000, 0xD0000000 ) );

        const UInt32 most = DRN::CDRNBalancedLinkSender::MaxQueueSize;
        ASSERT_TRUE( DRN::CDRNBalancedLinkSender::FitsInQueue( 0, 0 ) && DRN::CDRNBalancedLinkSender::FitsInQueue( most - DRN::DRN_MAX_MESSAGE_HEADER_SIZE - 100, 100 ) );
        ASSERT_FALSE( DRN::CDRNBalancedLinkSender::FitsInQueue( most - DRN::DRN_MAX_MESSAGE_HEADER_SIZE - 100, 101 ) );
        ASSERT_FALSE( DRN::CDRNBalancedLinkSender::FitsInQueue( most, 0 ) || DRN::CDRNBalancedLinkSender::FitsInQueue( GUCEF_UINT32MAX, GUCEF_UINT32MAX ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
