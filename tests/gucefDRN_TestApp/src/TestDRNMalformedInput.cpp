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
#include <stdlib.h>
#include <limits>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#include "TestDRNLinkHalves.h"
#define GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H ? */

#include "TestDRNAllocationCounter.h"
#include "TestDRNTestUtils.h"
#include "TestDRNMemoryChannel.h"
#include "TestDRNGroup.h"
#include "TestDRNLockstepGroup.h"
#include "TestDRNMalformedInput.h"

// the bytes the process has in use are asked from the C library, where it tells them
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    #include <malloc.h>
    #if defined( __GLIBC__ ) && defined( __GLIBC_PREREQ )
        #if __GLIBC_PREREQ( 2, 33 )
            #define DRNTEST_MALFORMED_KNOWS_HEAP
        #endif
    #endif
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

namespace {

/*-------------------------------------------------------------------------*/

#define ERRORHERE GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t) GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t) if ( !( t ) ) { ASSERT_TRUE( t ); throw 1; }

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< UInt8 > TBytes;

static const UInt32 HostPeer = 1;
static const UInt32 SpoiledPeer = 2;

static const UInt64 MaxHeapGrowthPerKind = 32 * 1024 * 1024;    /**< of all changes of one message together */
static const UInt64 MaxHeapGrowth = 64 * 1024 * 1024;          /**< of a whole test */
static const UInt32 MaxAllocationsPerMessage = 500;

/*-------------------------------------------------------------------------*/

/** The same numbers in every run with the same seed */
class CSeededRandom
{
    public:

    explicit CSeededRandom( UInt32 seed ) : m_state( 0 == seed ? 1 : seed ) {}

    UInt32 Next( void )
    {
        m_state ^= m_state << 13;
        m_state ^= m_state >> 17;
        m_state ^= m_state << 5;
        return m_state;
    }

    UInt32 Below( UInt32 limit ) { return 0 == limit ? 0 : ( Next() >> 8 ) % limit; }

    private:

    UInt32 m_state;
};

/*-------------------------------------------------------------------------*/

UInt64
GetHeapBytes( void )
{
    #ifdef DRNTEST_MALFORMED_KNOWS_HEAP
    if ( IsSanitizerBuild() )
        return 0;
    struct mallinfo2 info = mallinfo2();
    return (UInt64) info.uordblks + (UInt64) info.hblkhd;
    #else
    return 0;
    #endif
}

/*-------------------------------------------------------------------------*/

void
Assign( TBytes& bytes, const void* data, UInt32 size )
{
    const UInt8* from = static_cast< const UInt8* >( data );
    bytes.clear();
    if ( size > 0 )
        bytes.insert( bytes.end(), from, from + size );
}

/*-------------------------------------------------------------------------*/

/** The changes of a message of a size: cut before every byte, three extensions, every byte changed */
static const UInt32 ExtensionCount = 3;
UInt32 GetChangeCount( UInt32 size ) { return size + ExtensionCount + size; }

/*-------------------------------------------------------------------------*/

void
Change( const UInt8* data, UInt32 size, UInt32 change, CSeededRandom& random, TBytes& changed )
{
    Assign( changed, data, change < size ? change : size );
    if ( change < size )
        return;
    change -= size;
    if ( change < ExtensionCount )
    {
        static const UInt32 extraBytes[ ExtensionCount ] = { 1, 9, 70 };
        for ( UInt32 i=0; i<extraBytes[ change ]; ++i )
            changed.push_back( (UInt8) random.Next() );
        return;
    }
    change -= ExtensionCount;
    if ( change < size )
        changed[ change ] = (UInt8) ( changed[ change ] ^ ( 1 + random.Below( 255 ) ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether the message holds a number that its receiver takes although it stands for a great amount of memory. Such messages
 *  are not sent: with them the bounds on the memory of these tests would say nothing about all the others.
 */
bool
AsksForMuchMemory( UInt8 msgClass, UInt32 opcode, const UInt8* payload, UInt32 size )
{
    static const UInt32 largestId = 0xFFFF;
    DRN::CDRNWireReader reader( payload, size );
    UInt32 a = 0, b = 0;
    CORE::CString text;
    if ( DRN::DRN_MSGCLASS_SESSION == msgClass )
    {
        if ( DRN::DRN_SESSION_JOINED == opcode )
            return reader.ReadVarUInt32( a ) && reader.ReadString( text ) && reader.ReadVarUInt32( b ) && b > largestId;
        if ( DRN::DRN_SESSION_MEMBER_LIST == opcode )
        {
            if ( !reader.ReadVarUInt32( a ) )
                return false;
            while ( reader.ReadVarUInt32( b ) && reader.ReadString( text ) && reader.ReadString( text ) )
                if ( b > largestId )
                    return true;
            return b > largestId;
        }
        return ( DRN::DRN_SESSION_MEMBER_ADDED == opcode || DRN::DRN_SESSION_CONNECT_TO == opcode ) && reader.ReadVarUInt32( a ) && a > largestId;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** What the channels of type "changing-mem" do to the packets that pass. The nodes of these tests all work on the test's thread. */
class CChanger
{
    public:

    /** One change of one message of a handshake, for one connection */
    class CJob
    {
        public:
        UInt32 opcode;
        bool wholePacket;       /**< the packet with the message, else only its payload */
        UInt32 change;
        CJob( void ) : opcode( 0 ), wholePacket( false ), change( 0 ) {}
    };

    CSeededRandom random;
    UInt32 messagesPerMille;    /**< the share of the messages that is changed */
    UInt32 packetsPerMille;     /**< the share of the packets that is changed, header included */
    UInt32 connections;         /**< made so far */
    UInt32 spoiledConnection;   /**< the only one changed by share, counted from 1 */
    GUCEF::vector< CJob > jobs; /**< for the next connections, one each */
    UInt32 changedCount;
    UInt32 bindReplyPeerId;     /**< not 0: the peer id every answer to a BIND gets on its way from the relay */
    UInt32 payloadSizes[ 8 ];   /**< of the last message of the handshake per opcode */
    UInt32 packetSizes[ 8 ];

    CChanger( void ) : random( 1 ), jobs() { Reset( 1 ); }

    void Reset( UInt32 seed )
    {
        random = CSeededRandom( seed );
        messagesPerMille = 0;
        packetsPerMille = 0;
        connections = 0;
        spoiledConnection = 0;
        jobs.clear();
        changedCount = 0;
        bindReplyPeerId = 0;
        memset( payloadSizes, 0, sizeof( payloadSizes ) );
        memset( packetSizes, 0, sizeof( packetSizes ) );
    }
};

CChanger g_changer;

/*-------------------------------------------------------------------------*/

/** The connecting end of an in-memory connection that changes unprotected packets, both what it sends and what it gets */
class CChangingChannel : public DRN::CIDRNChannel
{
    public:

    CChangingChannel( void )
        : DRN::CIDRNChannel(), m_inner( GUCEF_NEW CDRNMemoryChannel() ), m_pulseGenerator(), m_connection( 0 ), m_job(), m_scratch(), m_changed(), m_view(), m_viewData( &m_view )
    {
    }

    virtual ~CChangingChannel()
    {
        SignalUpcomingObserverDestruction();
        UnsubscribeAllFromObserver();
        m_inner->Close();
    }

    virtual bool Connect( const DRN::CDRNEndpoint& remote ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_connection = ++g_changer.connections;
        if ( !g_changer.jobs.empty() )
        {
            m_job = g_changer.jobs.back();
            g_changer.jobs.pop_back();
        }
        SubscribeTo( m_inner.GetPointerAlways() );
        return m_inner->Connect( DRN::CDRNEndpoint( "mem", remote.GetAddress() ) );
    }

    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE { m_inner->Close(); }
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->IsConnected(); }
    virtual const DRN::CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->GetCapabilities(); }
    virtual DRN::CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->GetRemoteEndpoint(); }
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "changing-mem"; }
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE { m_pulseGenerator = pulseGenerator; m_inner->SetPulseGenerator( pulseGenerator ); }
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_pulseGenerator; }

    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE
    {
        const UInt8* packet = static_cast< const UInt8* >( data );
        Pass( packet, size, false );
        return m_inner->SendPacket( packet, size );
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CIDRNChannel::PacketReceivedEvent == eventid )
        {
            const CORE::CDynamicBuffer& received = static_cast< const DRN::CDRNPacketEventData* >( eventdata )->GetData();     // const: no private copy
            const UInt8* packet = static_cast< const UInt8* >( received.GetConstBufferPtr() );
            UInt32 size = received.GetDataSize();
            Pass( packet, size, true );
            m_view.LinkTo( packet, size );
            NotifyObservers( eventid, &m_viewData );
        }
        else
        if ( DRN::CIDRNChannel::ChannelConnectedEvent == eventid || DRN::CIDRNChannel::ChannelDisconnectedEvent == eventid || DRN::CIDRNChannel::ChannelErrorEvent == eventid )
            NotifyObservers( eventid, eventdata );
    }

    private:

    typedef CORE::CTSharedPtr< DRN::CIDRNChannel, MT::CMutex > TChannelPtr;

    /** Gives other bytes for the packet when it is one to change */
    void Pass( const UInt8*& packet, UInt32& size, bool incoming )
    {
        bool byShare = m_connection == g_changer.spoiledConnection && 0 != g_changer.messagesPerMille + g_changer.packetsPerMille;
        DRN::CDRNWireReader reader( packet, size );
        DRN::CDRNPacketHeader header;
        if ( 0 == size || !DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
            return;
        if ( byShare && g_changer.random.Below( 1000 ) < g_changer.packetsPerMille )
        {
            Take( packet, size, g_changer.random.Below( GetChangeCount( size ) ) );
            return;
        }

        CORE::CDynamicBuffer& rebuilt = m_scratch;
        rebuilt.SetDataSize( 0 );
        DRN::CDRNWireWriter writer( rebuilt );
        writer.WriteBytes( packet, reader.GetPosition() );
        bool any = false;
        DRN::CDRNMessageView message;
        while ( reader.GetRemaining() > 0 )
        {
            if ( !DRN::CDRNPacketCodec::ReadMessage( reader, message ) )
                return;
            const UInt8* payload = message.payload;
            UInt32 payloadSize = message.payloadSize;
            if ( DRN::DRN_MSGCLASS_LINK == message.msgClass && message.opcode <= DRN::DRN_LINK_WELCOME )
            {
                g_changer.payloadSizes[ message.opcode ] = payloadSize;
                g_changer.packetSizes[ message.opcode ] = size;
                if ( message.opcode == m_job.opcode )
                {
                    m_job.opcode = 0;
                    if ( m_job.wholePacket )
                    {
                        Take( packet, size, m_job.change );
                        return;
                    }
                    Change( payload, payloadSize, m_job.change, g_changer.random, m_changed );
                    payload = m_changed.empty() ? payload : &m_changed[ 0 ];
                    payloadSize = (UInt32) m_changed.size();
                    any = true;
                    ++g_changer.changedCount;
                }
            }
            else
            if ( 0 != g_changer.bindReplyPeerId && incoming && DRN::DRN_MSGCLASS_RELAY == message.msgClass && DRN::DRN_RELAY_BIND == message.opcode )
            {
                CORE::CDynamicBuffer reply;
                DRN::CDRNWireWriter replyWriter( reply );
                replyWriter.WriteVarUInt32( DRN::DRN_RELAY_BIND_OK );
                replyWriter.WriteVarUInt32( g_changer.bindReplyPeerId );
                replyWriter.WriteString( "realm" );
                Assign( m_changed, reply.GetConstBufferPtr(), replyWriter.GetOffset() );
                payload = &m_changed[ 0 ];
                payloadSize = (UInt32) m_changed.size();
                any = true;
            }
            else
            if ( byShare && payloadSize > 0 && g_changer.random.Below( 1000 ) < g_changer.messagesPerMille )
            {
                // the fields come first, what follows them is mostly data
                UInt32 change = g_changer.random.Below( GetChangeCount( payloadSize ) );
                if ( payloadSize > 40 && 0 != g_changer.random.Below( 4 ) )
                    change = g_changer.random.Below( 40 ) + ( 0 == g_changer.random.Below( 2 ) ? 0 : payloadSize + ExtensionCount );
                Change( payload, payloadSize, change, g_changer.random, m_changed );
                const UInt8* other = m_changed.empty() ? payload : &m_changed[ 0 ];
                if ( !AsksForMuchMemory( message.msgClass, message.opcode, other, (UInt32) m_changed.size() ) )
                {
                    payload = other;
                    payloadSize = (UInt32) m_changed.size();
                    any = true;
                    ++g_changer.changedCount;
                }
            }
            DRN::CDRNPacketCodec::WriteMessage( writer, message.msgClass, message.opcode, message.lane, message.laneSequence, payload, payloadSize );
        }
        if ( any && writer.GetOffset() <= m_inner->GetCapabilities().m_maxPacketSize )
        {
            packet = static_cast< const UInt8* >( rebuilt.GetConstBufferPtr() );
            size = writer.GetOffset();
        }
    }

    void Take( const UInt8*& packet, UInt32& size, UInt32 change )
    {
        Change( packet, size, change, g_changer.random, m_changed );
        if ( m_changed.empty() || m_changed.size() > m_inner->GetCapabilities().m_maxPacketSize )
            return;
        packet = &m_changed[ 0 ];
        size = (UInt32) m_changed.size();
        ++g_changer.changedCount;
    }

    TChannelPtr m_inner;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    UInt32 m_connection;
    CChanger::CJob m_job;
    CORE::CDynamicBuffer m_scratch;
    TBytes m_changed;
    CORE::CDynamicBuffer m_view;
    DRN::CDRNPacketEventData m_viewData;
};

/*-------------------------------------------------------------------------*/

CORE::CTFactory< DRN::CIDRNChannel, CChangingChannel, MT::CMutex > g_changingChannelFactory;
CORE::CTFactory< DRN::CIDRNChannelListener, CDRNMemoryChannelListener, MT::CMutex > g_changingListenerFactory;

class CChangingChannelRegistration
{
    public:

    CChangingChannelRegistration( void )
    {
        DRN::CDRNGlobal::Instance()->GetChannelFactory().RegisterConcreteFactory( "changing-mem", &g_changingChannelFactory );
        DRN::CDRNGlobal::Instance()->GetChannelListenerFactory().RegisterConcreteFactory( "changing-mem", &g_changingListenerFactory );
    }

    ~CChangingChannelRegistration()
    {
        DRN::CDRNGlobal::Instance()->GetChannelFactory().UnregisterConcreteFactory( "changing-mem" );
        DRN::CDRNGlobal::Instance()->GetChannelListenerFactory().UnregisterConcreteFactory( "changing-mem" );
    }
};

/*-------------------------------------------------------------------------*/

/** Links without packet protection, so that a changed packet gets past the cipher, and receive limits that do not get in the way */
DRN::CDRNNodeSettings
OpenNodeSettings( void )
{
    DRN::CDRNNodeSettings settings;
    settings.m_echoIntervalMs = 50;
    settings.m_pulseIntervalMs = 1;
    settings.m_securityPolicy.m_requireEncryption = false;
    settings.m_securityPolicy.m_ciphers.clear();
    settings.m_securityPolicy.m_limits.m_maxMessagesPerSecond = 100000000;
    settings.m_securityPolicy.m_limits.m_maxBytesPerSecond = 2000000000;
    settings.m_securityPolicy.m_limits.m_maxHandshakesPerAddressPerMinute = 1000000;
    return settings;
}

/*-------------------------------------------------------------------------*/

class CSmallProvider : public DRN::CIDRNResourceProvider
{
    public:

    static const UInt32 Size = 200000;

    virtual DRN::TDRNResourceStatus Resolve( const CORE::CString& name, DRN::CDRNResourceInfo& info ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( name != "some.bin" )
            return DRN::DRN_RESSTATUS_NOT_FOUND;
        info.name = name;
        info.size = Size;
        info.modifiedUtcMs = 1;
        info.revision = DRN::CDRNResourceInfo::MakeRevision( Size, 1 );
        return DRN::DRN_RESSTATUS_OK;
    }

    virtual DRN::TDRNResourceStatus Read( const CORE::CString& /* name */, const DRN::CDRNResourceInfo& /* resolved */, UInt64 offset, UInt32 size, void* destination, UInt32& bytesRead ) GUCEF_VIRTUAL_OVERRIDE
    {
        bytesRead = 0;
        if ( offset > Size )
            return DRN::DRN_RESSTATUS_OUT_OF_RANGE;
        bytesRead = Size - (UInt32) offset < size ? Size - (UInt32) offset : size;
        memset( destination, 0x35, bytesRead );
        return DRN::DRN_RESSTATUS_OK;
    }

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE { return "small"; }
};

/*-------------------------------------------------------------------------*/

/** Takes every transfer that is offered into memory, and lets go of it when it is over */
class CBulkTaker : public CORE::CObserver
{
    public:

    UInt32 offers;

    CBulkTaker( void ) : CORE::CObserver(), offers( 0 ) {}
    virtual ~CBulkTaker() { SignalUpcomingObserverDestruction(); }

    void Watch( DRN::CDRNSession& session ) { SubscribeTo( &session.GetBulkTransfers(), DRN::CDRNBulkTransferManager::IncomingTransferEvent ); }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNBulkTransferManager::IncomingTransferEvent != eventid )
            return;
        ++offers;
        const DRN::CDRNBulkTransferInfo& info = static_cast< const DRN::CDRNBulkTransferEventData* >( eventdata )->GetData();
        DRN::CDRNBulkTransfer* transfer = static_cast< DRN::CDRNBulkTransferManager* >( notifier )->GetIncoming( info.m_peerId, info.m_transferId );
        if ( GUCEF_NULL == transfer )
            return;
        // what an application does: it looks at the size it is offered
        if ( info.m_size > 1000000 )
            transfer->Reject( "too large" );
        else
            transfer->Accept();
    }
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< DRN::CDRNRpcTransportListener, MT::CMutex > TRpcListenerPtr;

/** A host, the member whose link carries the malformed messages and a member that has nothing to do with them, with items of every kind */
class CWorld
{
    public:

    CGroup group;
    CBulkTaker takers[ 3 ];
    TRpcListenerPtr rpcListener;
    UInt32 beat;
    UInt32 round;

    CWorld( void ) : group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "malformed", "changing-mem" ), rpcListener(), beat( 0 ), round( 0 )
    {
        group.nodeSettings = OpenNodeSettings();
        group.sessionSettings.m_publishLatency = false;
    }

    ~CWorld()
    {
        rpcListener.Unlink();
        group.Stop();
    }

    bool Start( void )
    {
        g_changer.spoiledConnection = g_changer.connections + 1;
        if ( !group.Start( 3 ) || !group[ 0 ].GetResources().RegisterProvider( "files", DRN::CIDRNResourceProviderPtr( GUCEF_NEW CSmallProvider() ),
                 DRN::CDRNResourceShareRules( DRN::CDRNResourceShareRules::WholeProvider, DRN::CDRNResourceShareRules::AnyRole ) ) )
            return false;
        for ( UInt32 i=0; i<3; ++i )
        {
            DRN::CDRNResourceTransferSettings resources = group[ i ].GetResources().GetSettings();
            resources.allowUnprotectedLinks = true;
            group[ i ].GetResources().SetSettings( resources );
            takers[ i ].Watch( group[ i ] );
        }
        rpcListener = TRpcListenerPtr( GUCEF_NEW DRN::CDRNRpcTransportListener( group[ 0 ] ) );
        return rpcListener->Listen( CORE::CUri() ) && GUCEF_NULL != DRN::CDRNRpcSessionComponent::Obtain( group[ 1 ] );
    }

    bool Publish( void )
    {
        return AddGrid( 0, "state", DRN::DRN_AUTHORITY_HOST, true ) && AddGrid( 0, "votes", DRN::DRN_AUTHORITY_PROPOSAL_VOTE, true ) &&
               AddGrid( 0, "fast", DRN::DRN_AUTHORITY_HOST, false ) && AddStream( 0, "log" ) &&
               AddGrid( 1, "own", DRN::DRN_AUTHORITY_OWNER, true ) && AddGrid( 1, "ownfast", DRN::DRN_AUTHORITY_OWNER, false ) && AddStream( 1, "ownlog" ) &&
               AddGrid( 2, "other", DRN::DRN_AUTHORITY_OWNER, true );
    }

    void Subscribe( void )
    {
        static const char* hostItems[] = { "state", "votes", "fast", "log" };
        static const char* ownItems[] = { "own", "ownfast", "ownlog" };
        for ( UInt32 i=0; i<4; ++i )
        {
            group[ 1 ].Subscribe( hostItems[ i ], HostPeer );
            group[ 2 ].Subscribe( hostItems[ i ], HostPeer );
        }
        for ( UInt32 i=0; i<3; ++i )
            group[ 0 ].Subscribe( ownItems[ i ], SpoiledPeer );
        group[ 0 ].Subscribe( "other", SpoiledPeer + 1 );
    }

    /** A round of everything the members do with each other */
    void Work( void )
    {
        ++round;
        SetSome( 0, "state", HostPeer );
        SetSome( 0, "fast", HostPeer );
        SetSome( 1, "own", SpoiledPeer );
        SetSome( 1, "ownfast", SpoiledPeer );
        Append( 0, "log", HostPeer );
        Append( 1, "ownlog", SpoiledPeer );

        // proposals that are voted on, each by the member that did not make it
        DRN::CDRNDataGrid* otherVotes = group[ 2 ].FindGrid( "votes", HostPeer );
        if ( GUCEF_NULL != otherVotes )
            otherVotes->SetValue( CORE::CVariant( "other motion" ), CORE::CVariant( round ) );
        DRN::CDRNDataGrid* votes = group[ 1 ].FindGrid( "votes", HostPeer );
        if ( GUCEF_NULL != votes )
        {
            votes->SetValue( CORE::CVariant( "motion" ), CORE::CVariant( round ) );
            votes->CastVote( round, true );
        }
        CORE::CDynamicBuffer data;
        data.SetDataSize( 3000 );
        memset( data.GetBufferPtr(), 0x41, 3000 );
        group[ 1 ].SendAppMessage( 0, DRN::DRN_LANE_RELIABLE_ORDERED, data.GetConstBufferPtr(), 40 );
        group[ 1 ].SendAppMessage( HostPeer, DRN::DRN_LANE_RELIABLE_UNORDERED, data.GetConstBufferPtr(), 3000 );
        group[ 0 ].SendAppMessage( SpoiledPeer, DRN::DRN_LANE_UNRELIABLE, data.GetConstBufferPtr(), 40 );
        group[ 0 ].SendAppMessage( SpoiledPeer, DRN::DRN_LANE_RELIABLE_ORDERED, data.GetConstBufferPtr(), 3000 );
        if ( 1 == round % 8 )
        {
            data.SetDataSize( 700 );
            group[ 1 ].GetBulkTransfers().OfferData( HostPeer, "up", data );
            group[ 0 ].GetBulkTransfers().OfferData( SpoiledPeer, "down", data );
            group[ 1 ].GetResources().Fetch( HostPeer, "files", "some.bin", DRN::CIDRNResourceSinkPtr( GUCEF_NEW DRN::CDRNMemoryResourceSink() ) );
            group[ 1 ].GetResources().Fetch( HostPeer, "files", "missing.bin", DRN::CIDRNResourceSinkPtr( GUCEF_NEW DRN::CDRNMemoryResourceSink() ) );
        }
        AskNamespace();
        SendRpc();
    }

    /** Whether the link with the malformed messages and its session go on */
    bool IsSpoiledMemberIn( void )
    {
        DRN::CDRNPeerLinkPtr atMember = group[ 1 ].GetLinkToMember( HostPeer );
        DRN::CDRNPeerLinkPtr atHost = group[ 0 ].GetLinkToMember( SpoiledPeer );
        return group[ 1 ].IsActive() && SpoiledPeer == group[ 1 ].GetLocalPeerId() && !atMember.IsNULL() && atMember->IsOperational() && !atHost.IsNULL() && atHost->IsOperational();
    }

    /** Whether the link is in one of the states it is meant to be in */
    bool IsSpoiledLinkDefined( void )
    {
        DRN::CDRNPeerLinkPtr link = group[ 0 ].GetLinkToMember( SpoiledPeer );
        return link.IsNULL() || link->IsOperational() || link->IsClosed() || DRN::CDRNPeerLink::LINKSTATE_CLOSING == link->GetState();
    }

    /** Whether the host and the other member still exchange values both ways */
    bool DoOthersWork( UInt32 timeoutInMs )
    {
        ++beat;
        DRN::CDRNDataGrid* fromHost = group[ 0 ].FindGrid( "state", HostPeer );
        DRN::CDRNDataGrid* fromOther = group[ 2 ].FindGrid( "other", SpoiledPeer + 1 );
        if ( GUCEF_NULL == fromHost || GUCEF_NULL == fromOther )
            return false;
        fromHost->SetValue( CORE::CVariant( "beat" ), CORE::CVariant( beat ) );
        fromOther->SetValue( CORE::CVariant( "beat" ), CORE::CVariant( beat ) );
        CGridCondition condition;
        condition.Expect( group[ 2 ], "state", HostPeer, CORE::CVariant( "beat" ), CORE::CVariant( beat ) );
        condition.Expect( group[ 0 ], "other", SpoiledPeer + 1, CORE::CVariant( "beat" ), CORE::CVariant( beat ) );
        return PumpUntil( condition, timeoutInMs );
    }

    private:

    bool AddGrid( UInt32 at, const CORE::CString& name, DRN::TDRNAuthority authority, bool reliable )
    {
        DRN::CDRNDataGridSettings settings;
        settings.m_name = name;
        settings.m_authority = authority;
        settings.m_reliable = reliable;
        settings.m_deltaAgainstAck = !reliable;
        settings.m_sendRateHz = 0;
        settings.m_capacity = 16;
        settings.m_votePolicy.timeoutMs = 200;
        settings.SetQuantisation( CORE::CVariant( "speed" ), DRN::CDRNQuantisation( 2, 0 ) );
        return GUCEF_NULL != group[ at ].CreateGrid( settings );
    }

    bool AddStream( UInt32 at, const CORE::CString& name )
    {
        DRN::CDRNDataStreamSettings settings;
        settings.name = name;
        settings.epoch = 77;
        settings.notify = DRN::DRN_NOTIFY_POLL;
        return GUCEF_NULL != group[ at ].CreateStream( settings );
    }

    void SetSome( UInt32 at, const CORE::CString& name, UInt32 owner )
    {
        DRN::CDRNDataGrid* grid = group[ at ].FindGrid( name, owner );
        if ( GUCEF_NULL == grid )
            return;
        grid->SetValue( CORE::CVariant( "speed" ), CORE::CVariant( (Float32) ( 1.5f * (Float32) round ) ) );
        grid->SetValue( CORE::CVariant( (UInt32) 7 ), CORE::CVariant( (UInt32) ( 100000 + round ) ) );
        grid->SetValue( CORE::CVariant( "text" ), CORE::CVariant( "round " + CORE::ToString( round ) ) );
        grid->SetValue( CORE::CVariant( "time" ), CORE::CVariant( CORE::CDateTime::NowUTCDateTime() ) );
        if ( 0 == round % 2 )
            grid->RemoveKey( CORE::CVariant( "passing" ) );
        else
            grid->SetValue( CORE::CVariant( "passing" ), CORE::CVariant( (Int32) -5 ) );
    }

    void Append( UInt32 at, const CORE::CString& name, UInt32 owner )
    {
        DRN::CDRNDataStream* stream = group[ at ].FindStream( name, owner );
        if ( GUCEF_NULL != stream )
            stream->AppendEntry( "entry", 5 );
        DRN::CDRNDataStream* replica = group[ 1 - at ].FindStream( name, owner );
        CORE::CDynamicBuffer entry;
        while ( GUCEF_NULL != replica && replica->ReadNextEntry( entry ) ) {}
    }

    void ToHost( UInt32 opcode, DRN::CDRNWireWriter& writer, CORE::CDynamicBuffer& buffer )
    {
        group[ 1 ].SendToMember( HostPeer, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RESOURCE, opcode, buffer.GetConstBufferPtr(), writer.GetOffset() );
    }

    void AskNamespace( void )
    {
        UInt32 id = 1000 + 10 * round;
        CORE::CDynamicBuffer buffer;
        { DRN::CDRNWireWriter writer( buffer ); DRN::CDRNNamespaceCodec::WriteHelloRequest( writer, id, DRN::DRN_NS_VERSION, 0 ); ToHost( DRN::DRN_RES_NS_HELLO, writer, buffer ); }
        { DRN::CDRNWireWriter writer( buffer ); DRN::CDRNNamespaceCodec::WriteSharesRequest( writer, id + 1 ); ToHost( DRN::DRN_RES_NS_SHARES, writer, buffer ); }
        {
            DRN::CDRNWireWriter writer( buffer );
            DRN::CDRNNamespaceCodec::WriteStatRequestHeader( writer, id + 2, "files", 2 );
            DRN::CDRNNamespaceCodec::WriteStatRequestItem( writer, "some.bin", CORE::CString::Empty );
            DRN::CDRNNamespaceCodec::WriteStatRequestItem( writer, "missing.bin", "r1" );
            ToHost( DRN::DRN_RES_NS_STAT, writer, buffer );
        }
        { DRN::CDRNWireWriter writer( buffer ); DRN::CDRNNamespaceCodec::WriteListRequest( writer, id + 3, "files", CORE::CString::Empty, CORE::CString::Empty, 100, CORE::CString::Empty ); ToHost( DRN::DRN_RES_NS_LIST, writer, buffer ); }
        { DRN::CDRNWireWriter writer( buffer ); DRN::CDRNNamespaceCodec::WriteOpenArchiveRequest( writer, id + 4, "files", "some.bin", "r1" ); ToHost( DRN::DRN_RES_NS_OPEN_ARCHIVE, writer, buffer ); }
        { DRN::CDRNWireWriter writer( buffer ); DRN::CDRNNamespaceCodec::WriteCloseArchiveRequest( writer, id + 5, "files", "some.bin" ); ToHost( DRN::DRN_RES_NS_CLOSE_ARCHIVE, writer, buffer ); }
    }

    void SendRpc( void )
    {
        UInt8 open = (UInt8) ( 1 + round % 100 );
        UInt32 opcode = DRN::DRNRpcOpcode( open, false );
        group[ 1 ].SendToMember( HostPeer, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RPC, DRN::DRN_RPC_OPCODE_OPEN, &open, 1 );
        group[ 1 ].SendToMember( HostPeer, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RPC, opcode, "\x01\x02\x03\x04\x05\x06\x07\x08", 8 );
        group[ 0 ].SendToMember( SpoiledPeer, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RPC, DRN::DRNRpcOpcode( open, true ), "\x01\x02\x03\x04", 4 );
        group[ 1 ].SendToMember( HostPeer, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RPC, opcode, GUCEF_NULL, 0 );
    }
};

/*-------------------------------------------------------------------------*/

/** A valid message and which way it goes */
class CSample
{
    public:

    bool toHost;
    UInt8 lane;
    UInt8 msgClass;
    UInt32 opcode;
    TBytes payload;

    CSample( void ) : toHost( true ), lane( 0 ), msgClass( 0 ), opcode( 0 ), payload() {}
};

typedef GUCEF::vector< CSample > TSamples;

/*-------------------------------------------------------------------------*/

UInt32
CountSamples( const TSamples& samples, bool toHost, UInt8 msgClass, UInt32 opcode )
{
    UInt32 count = 0;
    for ( size_t i=0; i<samples.size(); ++i )
        if ( samples[ i ].toHost == toHost && samples[ i ].msgClass == msgClass && ( samples[ i ].opcode == opcode || DRN::DRN_MSGCLASS_RPC == msgClass ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
AddSample( TSamples& samples, bool toHost, UInt8 msgClass, UInt32 opcode, const CORE::CDynamicBuffer& buffer, UInt32 size )
{
    CSample sample;
    sample.toHost = toHost;
    sample.msgClass = msgClass;
    sample.opcode = opcode;
    Assign( sample.payload, buffer.GetConstBufferPtr(), size );
    samples.push_back( sample );
}

/*-------------------------------------------------------------------------*/

/** The messages about membership and those about a lockstep run: a recording of a session that is there has none of them */
void
AddMembershipSamples( TSamples& samples )
{
    const CORE::CString endpoint = "mem://127.0.0.1:9";
    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        w.WriteString( "malformed" ); w.WriteVarUInt32( 0 ); w.WriteVarUInt32( 0 ); w.WriteString( "a node" ); w.WriteString( endpoint );
        AddSample( samples, true, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOIN, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 0 ); w.WriteString( "fine" ); w.WriteVarUInt32( SpoiledPeer ); w.WriteVarUInt32( 0 ); w.WriteUInt8( 0 ); w.WriteVarUInt32( HostPeer ); w.WriteVarUInt64( 5 );
        AddSample( samples, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOINED, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 3 );
        for ( UInt32 i=1; i<4; ++i ) { w.WriteVarUInt32( i ); w.WriteString( "a node" ); w.WriteString( endpoint ); }
        AddSample( samples, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_LIST, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteString( "a node" ); w.WriteString( endpoint ); w.WriteSizedBytes( "0123456789012345", 16 );
        AddSample( samples, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_ADDED, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteString( endpoint ); w.WriteSizedBytes( "0123456789012345", 16 );
        AddSample( samples, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_CONNECT_TO, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
        AddSample( samples, false, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_REMOVED, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( SpoiledPeer ); w.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
        AddSample( samples, true, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_LEAVE, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( DRN::CDRNLockstepProtocol::Version ); w.WriteVarUInt32( 1 ); w.WriteString( "content" ); w.WriteString( "name" ); w.WriteSizedBytes( "0123456789012345", 16 );
        AddSample( samples, true, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_HELLO, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 2 ); w.WriteSizedBytes( "0123456789012345", 16 ); DRN::CDRNLockstepSettings().Write( w );
        AddSample( samples, false, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_WELCOME, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteUInt8( 1 ); w.WriteString( "no" );
        AddSample( samples, false, DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_REFUSED, b, w.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

/** Records what the link of the spoiled member carries while everything is used, at most two different sizes of each message */
bool
RecordSamples( TSamples& samples )
{
    CORE::CString path = CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "drn_malformed_test.rec" );
    {
        CWorld world;
        DRN::CDRNSessionRecorder recorder;
        if ( !world.Start() || !recorder.Start( world.group[ 1 ], path, DRN::CDRNSessionRecorder::AllClassesMask ) || !world.Publish() )
            return false;
        PumpFor( 30 );
        world.Subscribe();
        PumpFor( 30 );
        for ( UInt32 i=0; i<9; ++i )
        {
            world.Work();
            PumpFor( 30 );
        }
        world.group[ 1 ].Unsubscribe( "log", HostPeer );
        world.group[ 0 ].GetBulkTransfers().OfferFile( SpoiledPeer, "gone", path );
        PumpFor( 250 );
        if ( !world.IsSpoiledMemberIn() || !world.DoOthersWork( 3000 ) )
            return false;
        recorder.Stop();
    }
    DRN::CDRNSessionRecordingReader reader;
    bool ok = reader.Open( path );
    DRN::CDRNRecordedMessage message;
    while ( ok && reader.ReadNext( message ) )
    {
        UInt32 size = message.payload.GetDataSize();
        UInt32 same = CountSamples( samples, message.outgoing, message.msgClass, message.opcode );
        if ( same >= 2 || ( 1 == same && samples.back().payload.size() == size ) )
            continue;
        AddSample( samples, message.outgoing, message.msgClass, message.opcode, message.payload, size );
        samples.back().lane = message.lane;
    }
    CORE::DeleteFile( path );
    AddMembershipSamples( samples );

    // these three have no turn in what is recorded above
    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( HostPeer ); w.WriteVarUInt32( SpoiledPeer ); w.WriteVarUInt32( HostPeer ); w.WriteVarUInt32( 1 ); w.WriteString( "no" );
        AddSample( samples, false, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CANCEL, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 1 );
        AddSample( samples, true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_CANCEL, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 ); w.WriteVarUInt32( 1 ); w.WriteVarUInt32( DRN::DRN_RESSTATUS_IO_ERROR ); w.WriteString( "no" );
        AddSample( samples, false, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_READ_END, b, w.GetOffset() );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/** Sends changed messages over the link of the spoiled member of a world, and makes a new world when that link or its session is over */
class CReplay
{
    public:

    CWorld* world;
    UInt32 sent;
    UInt32 leftOut;
    UInt32 worlds;
    UInt64 mostHeapGrowth;
    UInt32 mostAllocations;     /**< per message, over a batch */
    bool othersWorked;
    bool linksDefined;

    CReplay( void ) : world( GUCEF_NULL ), sent( 0 ), leftOut( 0 ), worlds( 0 ), mostHeapGrowth( 0 ), mostAllocations( 0 ), othersWorked( true ), linksDefined( true ) {}
    ~CReplay() { GUCEF_DELETE world; }

    bool NewWorld( void )
    {
        GUCEF_DELETE world;
        world = GUCEF_NEW CWorld();
        ++worlds;
        if ( !world->Start() || !world->Publish() )
            return false;
        PumpFor( 10 );
        world->Subscribe();
        world->Work();
        PumpFor( 10 );
        return world->IsSpoiledMemberIn();
    }

    /** All changes of the message, every byte 'rounds' times; of a long one the data is sampled. False when the test cannot go on. */
    bool SendChanged( const CSample& sample, UInt32 rounds, CSeededRandom& random )
    {
        const UInt32 size = (UInt32) sample.payload.size();
        const UInt32 wholeSize = 160;
        const UInt8* payload = 0 == size ? GUCEF_NULL : &sample.payload[ 0 ];
        UInt64 heapBefore = GetHeapBytes();
        UInt32 worldsBefore = worlds;
        TBytes changed;
        UInt32 inBatch = 0;
        UInt32 allocations = 0;
        for ( UInt32 r=0; r<rounds; ++r )
        {
            for ( UInt32 change=0; change<GetChangeCount( size ); ++change )
            {
                UInt32 at = change < size ? change : ( change < size + ExtensionCount ? 0 : change - size - ExtensionCount );
                if ( ( at > wholeSize && 0 != random.Below( 100 ) ) || ( r > 0 && change < size ) )
                    continue;
                Change( payload, size, change, random, changed );
                const UInt8* data = changed.empty() ? GUCEF_NULL : &changed[ 0 ];
                if ( AsksForMuchMemory( sample.msgClass, sample.opcode, data, (UInt32) changed.size() ) )
                {
                    ++leftOut;
                    continue;
                }
                DRN::CDRNPeerLinkPtr link = world->group[ sample.toHost ? 1 : 0 ].GetLinkToMember( sample.toHost ? HostPeer : SpoiledPeer );
                StartAllocationCounting();
                bool queued = !link.IsNULL() && link->Send( sample.lane, sample.msgClass, sample.opcode, data, (UInt32) changed.size() );
                allocations += StopAllocationCounting();
                if ( queued )
                    ++sent;
                if ( !queued || ++inBatch >= 24 )
                {
                    if ( !EndBatch( link, inBatch, allocations ) )
                        return false;
                    inBatch = 0;
                    allocations = 0;
                }
            }
        }
        DRN::CDRNPeerLinkPtr link = world->group[ sample.toHost ? 1 : 0 ].GetLinkToMember( sample.toHost ? HostPeer : SpoiledPeer );
        if ( !EndBatch( link, inBatch, allocations ) )
            return false;
        UInt64 heapAfter = GetHeapBytes();
        if ( worldsBefore == worlds && heapAfter > heapBefore && heapAfter - heapBefore > mostHeapGrowth )
            mostHeapGrowth = heapAfter - heapBefore;
        return true;
    }

    private:

    bool EndBatch( DRN::CDRNPeerLinkPtr& link, UInt32 count, UInt32 allocations )
    {
        CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        StartAllocationCounting();
        if ( !link.IsNULL() )
            link->Flush();
        for ( UInt32 i=0; i<2; ++i )
            pulse->ForceDirectPulse();
        allocations += StopAllocationCounting();
        if ( count > 0 && allocations / count > mostAllocations )
            mostAllocations = allocations / count;
        MT::ThreadDelay( 1 );
        // room in the window of the reliable lanes for the next ones
        for ( UInt32 i=0; i<300 && !link.IsNULL() && link->IsOperational() && link->GetUnackedCount() > 200; ++i )
        {
            pulse->ForceDirectPulse();
            MT::ThreadDelay( 1 );
        }
        link.Unlink();
        linksDefined = linksDefined && world->IsSpoiledLinkDefined();
        if ( world->IsSpoiledMemberIn() )
            return true;
        othersWorked = othersWorked && world->DoOthersWork( 5000 );
        return othersWorked && NewWorld();
    }
};

/*-------------------------------------------------------------------------*/

/** One of the functions that read what a peer sent, for bytes held in a block of exactly their size */
typedef bool ( *TReadFunction )( const UInt8* data, UInt32 size );

/*-------------------------------------------------------------------------*/

/** Gives the function the valid bytes, then every change of them; the count of changed ones it took, -1 when it refuses the valid ones */
Int32
ReadChanged( TReadFunction function, const CORE::CDynamicBuffer& valid, UInt32 size, UInt32 rounds, CSeededRandom& random )
{
    TBytes bytes;
    Assign( bytes, valid.GetConstBufferPtr(), size );
    if ( bytes.empty() || !function( &bytes[ 0 ], size ) )
        return -1;
    Int32 taken = 0;
    TBytes changed;
    for ( UInt32 r=0; r<rounds; ++r )
        for ( UInt32 change=0; change<GetChangeCount( size ); ++change )
        {
            Change( &bytes[ 0 ], size, change, random, changed );
            // a copy without room behind it: a read past the end is seen by a memory checker
            UInt8* exact = static_cast< UInt8* >( malloc( changed.empty() ? 1 : changed.size() ) );
            if ( !changed.empty() )
                memcpy( exact, &changed[ 0 ], changed.size() );
            if ( function( exact, (UInt32) changed.size() ) )
                ++taken;
            free( exact );
        }
    return taken;
}

/*-------------------------------------------------------------------------*/

bool ReadVariants( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    CORE::CVariant value;
    CORE::CDynamicBuffer buffer;
    const DRN::CDRNQuantisation quantisation( 3, 12 );
    while ( reader.GetRemaining() > 0 )
    {
        bool removed = false;
        if ( !DRN::CDRNVariantCodec::Read( reader, value, &removed ) )
            return false;
        // what was read is passed on by a member that serves others
        DRN::CDRNWireWriter writer( buffer );
        DRN::CDRNVariantCodec::Write( writer, value, &quantisation );
        DRN::CDRNVariantCodec::Quantise( value, quantisation );
        DRN::CDRNVariantCodec::Write( writer, value );
        value.AsString();
    }
    return true;
}

bool ReadHeaderAndMessages( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNPacketHeader header;
    DRN::CDRNMessageView message;
    bool ok = DRN::CDRNPacketCodec::ReadHeader( reader, header );
    while ( ok && reader.GetRemaining() > 0 )
        ok = DRN::CDRNPacketCodec::ReadMessage( reader, message );
    return ok;
}

bool ReadFrames( const UInt8* data, UInt32 size )
{
    // the bytes of a stream in pieces of every size up to 7
    bool ok = true;
    for ( UInt32 piece=1; piece<8; ++piece )
    {
        DRN::CDRNStreamFramer framer( 4096 );
        UInt32 packets = 0;
        DRN::CDRNStreamFramer::TFrameResult result = DRN::CDRNStreamFramer::FRAME_NEED_MORE_DATA;
        for ( UInt32 at=0; at<size && DRN::CDRNStreamFramer::FRAME_ERROR != result; at+=piece )
        {
            framer.BeginChunk( data + at, size - at < piece ? size - at : piece );
            const UInt8* packet = GUCEF_NULL;
            UInt32 packetSize = 0;
            UInt32 sum = 0;
            while ( DRN::CDRNStreamFramer::FRAME_PACKET == ( result = framer.NextPacket( packet, packetSize ) ) )
            {
                for ( UInt32 i=0; i<packetSize; ++i )
                    sum += packet[ i ];
                ++packets;
            }
            framer.EndChunk();
            if ( sum == 0xFFFFFFFF )
                return false;
        }
        ok = ok && DRN::CDRNStreamFramer::FRAME_ERROR != result && packets > 0;
    }
    return ok;
}

bool ReadLockstepSettings( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNLockstepSettings settings;
    return settings.Read( reader ) && 0 == reader.GetRemaining();
}

bool ReadLockstepRunInfo( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNLockstepRunInfo info;
    return info.Read( reader ) && 0 == reader.GetRemaining();
}

bool ReadLockstepTurn( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNLockstepTurn turn;
    DRN::CDRNLockstepSettings settings;
    return turn.Read( reader, settings );
}

bool ReadLockstepDesync( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNLockstepDesyncInfo info;
    return info.Read( reader );
}

bool ReadLockstepCommands( const UInt8* data, UInt32 size )
{
    return DRN::CDRNLockstepProtocol::AreCommandsValid( data, size, 16, 512, 4096 );
}

bool ReadNamespaceHello( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNNamespaceInfo info;
    return DRN::CDRNNamespaceCodec::ReadHelloBody( reader, info );
}

bool ReadNamespaceShares( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    UInt32 count = 0;
    bool ok = DRN::CDRNNamespaceCodec::ReadCount( reader, 5, 4096, count );
    for ( UInt32 i=0; ok && i<count; ++i )
    {
        DRN::CDRNNamespaceShareInfo share;
        ok = DRN::CDRNNamespaceCodec::ReadShare( reader, share );
    }
    return ok;
}

bool ReadNamespaceStat( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    UInt32 count = 0;
    bool ok = DRN::CDRNNamespaceCodec::ReadCount( reader, 1, 4096, count );
    for ( UInt32 i=0; ok && i<count; ++i )
    {
        DRN::CDRNNamespaceEntry entry;
        ok = DRN::CDRNNamespaceCodec::ReadStatItem( reader, entry );
    }
    return ok;
}

bool ReadNamespaceList( const UInt8* data, UInt32 size )
{
    DRN::CDRNWireReader reader( data, size );
    CORE::CString revision;
    CORE::CString cursor;
    UInt32 count = 0;
    bool ok = DRN::CDRNNamespaceCodec::ReadListHeader( reader, revision, cursor, count );
    for ( UInt32 i=0; ok && i<count; ++i )
    {
        DRN::CDRNNamespaceEntry entry;
        ok = DRN::CDRNNamespaceCodec::ReadListEntry( reader, entry );
    }
    return ok;
}

bool ReadTableSchema( const UInt8* data, UInt32 size )
{
    CORE::CVariantStream stream;
    stream.GetBuffer().CopyFrom( size, data );
    stream.ResetReadPosition();
    DRN::CDRNPublishedTableSchema schema;
    bool unsupported = false;
    return schema.Decode( stream, unsupported );
}

bool ReadTableMeta( const UInt8* data, UInt32 size )
{
    CORE::CVariantStream stream;
    stream.GetBuffer().CopyFrom( size, data );
    stream.ResetReadPosition();
    DRN::CDRNPublishedTableMeta meta;
    bool unsupported = false;
    return meta.Decode( stream, unsupported );
}

bool ReadToken( const UInt8* data, UInt32 size )
{
    CORE::CString session, userId, role;
    UInt64 expiry = 0;
    CORE::CDynamicBuffer policyHash;
    return DRN::CDRNTokenAuthenticator::ParseToken( "key", data, size, session, userId, role, expiry, &policyHash );
}

bool ReadLockstepLog( const UInt8* data, UInt32 size )
{
    DRN::CDRNLockstepLog log;
    return log.LoadFromBuffer( data, size );
}

/*-------------------------------------------------------------------------*/

DRN::CDRNNamespaceEntry
MakeEntry( const CORE::CString& name )
{
    DRN::CDRNNamespaceEntry entry;
    entry.name = name;
    entry.kind = DRN::DRN_NS_KIND_FILE;
    entry.status = DRN::DRN_RESSTATUS_OK;
    entry.size = 123456;
    entry.modifiedUtcMs = 1700000000000ull;
    entry.revision = "r-1";
    return entry;
}

/*-------------------------------------------------------------------------*/

/** The bytes the codec writes for a value, as hex text */
CORE::CString
Encoded( const CORE::CVariant& value, const DRN::CDRNQuantisation* quantisation = GUCEF_NULL )
{
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    DRN::CDRNVariantCodec::Write( writer, value, quantisation );
    return CORE::ConvertBytesToLowerHexString( buffer.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
Decode( const char* bytes, UInt32 size, CORE::CVariant& value )
{
    DRN::CDRNWireReader reader( bytes, size );
    return DRN::CDRNVariantCodec::Read( reader, value ) && 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

/** Runs a world whose link changes a share of what passes, a new world whenever that link or its session is over */
bool
RunChangedTraffic( UInt32 durationMs, UInt32 messagesPerMille, UInt32 packetsPerMille, UInt32 seed, UInt32& changed, UInt32& worlds, UInt64& heapGrowth )
{
    g_changer.Reset( seed );
    UInt64 start = DRN::CDRNClock::NowInMilliseconds();
    UInt64 heapBefore = GetHeapBytes();
    worlds = 0;
    heapGrowth = 0;
    bool ok = true;
    while ( ok && ( 0 == worlds || DRN::CDRNClock::NowInMilliseconds() - start < durationMs ) )
    {
        g_changer.messagesPerMille = 0;
        g_changer.packetsPerMille = 0;
        CWorld world;
        ++worlds;
        if ( !world.Start() || !world.Publish() )
            return false;
        PumpFor( 10 );
        world.Subscribe();
        PumpFor( 5 );
        g_changer.messagesPerMille = messagesPerMille;
        g_changer.packetsPerMille = packetsPerMille;
        UInt64 worldStart = DRN::CDRNClock::NowInMilliseconds();
        while ( world.IsSpoiledMemberIn() && DRN::CDRNClock::NowInMilliseconds() - start < durationMs && DRN::CDRNClock::NowInMilliseconds() - worldStart < 1000 )
        {
            world.Work();
            PumpFor( 6 );
        }
        ok = world.IsSpoiledLinkDefined() && world.DoOthersWork( 5000 );
        UInt64 heap = GetHeapBytes();
        if ( heap > heapBefore && heap - heapBefore > heapGrowth )
            heapGrowth = heap - heapBefore;
    }
    changed = g_changer.changedCount;
    g_changer.Reset( 1 );
    return ok;
}

/*-------------------------------------------------------------------------*/

/** Connects with one change per connection until every change of the four messages of a handshake had its turn */
bool
RunChangedHandshakes( UInt32 rounds, UInt32 seed, UInt32& attempts, UInt32& succeeded, bool& othersWorked )
{
    DRN::CDRNNodeSettings settings = OpenNodeSettings();
    settings.m_handshakeTimeoutMs = 150;
    settings.m_connectTimeoutMs = 300;
    settings.m_securityPolicy.m_limits.m_maxPendingHandshakes = 100000;
    CLinkedPair pair;
    DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "changing-mem", NextTestPort() );
    g_changer.Reset( seed );
    if ( !pair.Setup( settings, settings, endpoint, endpoint ) )
        return false;
    UInt32 payloadSizes[ 5 ];
    UInt32 packetSizes[ 5 ];
    memcpy( payloadSizes, g_changer.payloadSizes, sizeof( payloadSizes ) );
    memcpy( packetSizes, g_changer.packetSizes, sizeof( packetSizes ) );

    GUCEF::vector< CChanger::CJob > jobs;
    for ( UInt32 opcode=DRN::DRN_LINK_HELLO; opcode<=DRN::DRN_LINK_WELCOME; ++opcode )
    {
        if ( 0 == payloadSizes[ opcode ] )
            return false;
        for ( UInt32 whole=0; whole<2; ++whole )
            for ( UInt32 r=0; r<rounds; ++r )
                for ( UInt32 change=0; change<GetChangeCount( 0 == whole ? payloadSizes[ opcode ] : packetSizes[ opcode ] ); ++change )
                {
                    CChanger::CJob job;
                    job.opcode = opcode;
                    job.wholePacket = 0 != whole;
                    job.change = change;
                    jobs.push_back( job );
                }
    }

    DRN::CDRNNode node;
    if ( !node.SetSettings( settings ) )
        return false;
    attempts = 0;
    succeeded = 0;
    othersWorked = true;
    UInt32 payload = 5;
    GUCEF::vector< DRN::CDRNConnectorPtr > connectors;
    while ( attempts < jobs.size() )
    {
        connectors.clear();
        for ( UInt32 i=0; i<200 && attempts<jobs.size(); ++i )
        {
            g_changer.jobs.push_back( jobs[ attempts++ ] );
            connectors.push_back( node.Connect( DRN::CDRNEndpointList( endpoint ) ) );
            if ( connectors.back().IsNULL() )
                return false;
        }
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        bool done = false;
        while ( !done && DRN::CDRNClock::NowInMilliseconds() - start < 5000 )
        {
            PumpFor( 1 );
            done = true;
            for ( size_t i=0; i<connectors.size() && done; ++i )
                done = connectors[ i ]->IsDone();
        }
        if ( !done )
            return false;
        for ( size_t i=0; i<connectors.size(); ++i )
        {
            DRN::CDRNPeerLinkPtr link = connectors[ i ]->GetLink();
            if ( connectors[ i ]->HasSucceeded() )
                ++succeeded;
            if ( !link.IsNULL() )
                link->Close();
        }
        // the link that was there before goes on
        UInt32 before = pair.recorderB.messageCount;
        othersWorked = othersWorked && pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 9, &payload, sizeof( payload ) ) &&
                       PumpUntil( pair.recorderB.messageCount, before + 1, 3000 );
    }
    connectors.clear();
    g_changer.Reset( 1 );
    node.Stop();
    return true;
}

/*-------------------------------------------------------------------------*/

class CRelayBound : public CTestCondition
{
    public:
    DRN::CDRNNode& node;
    DRN::CDRNEndpoint relay;
    CORE::CString realm;
    CRelayBound( DRN::CDRNNode& n, const DRN::CDRNEndpoint& e, const CORE::CString& r ) : node( n ), relay( e ), realm( r ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return node.IsBoundAtRelay( relay, realm ); }
};

/*-------------------------------------------------------------------------*/

/** Keeps the last message that a CLinkHalves delivers */
class CMessageKeeper : public DRN::CIDRNLinkMessageSink
{
    public:

    UInt32 count;
    TBytes last;

    CMessageKeeper( void ) : count( 0 ), last() {}
    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++count;
        Assign( last, message.payload, message.payloadSize );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** The byte at a position of every message of the tests of fragments and transfers */
UInt8 PatternByte( UInt64 position ) { return (UInt8) ( 1 + position % 250 ); }

/*-------------------------------------------------------------------------*/

bool
IsPattern( const TBytes& bytes, UInt32 size )
{
    if ( bytes.size() != size )
        return false;
    for ( UInt32 i=0; i<size; ++i )
        if ( PatternByte( i ) != bytes[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Receives fragments made by hand, each in a packet of its own on lane 1 */
class CFragmentFeeder
{
    public:

    DRNTEST::CLinkHalves receiver;
    CMessageKeeper sink;

    explicit CFragmentFeeder( UInt32 maxFragmentBytes = 32 * 1024 * 1024 )
        : receiver(), sink(), m_sequence( 0 ), m_maxFragmentBytes( maxFragmentBytes ) { Reset(); }

    void Reset( void )
    {
        receiver.Reset( false, 1200, 1 );
        receiver.SetReceiveLimits( 16 * 1024 * 1024, 64, m_maxFragmentBytes );
        sink.count = 0;
        m_sequence = 0;
    }

    DRN::CDRNLinkReliability::TPacketResult Feed( UInt32 group, UInt32 index, UInt32 count, UInt32 totalSize, UInt32 offset, UInt32 bytes )
    {
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( group );
        writer.WriteVarUInt32( index );
        writer.WriteVarUInt32( count );
        writer.WriteVarUInt32( totalSize );
        writer.WriteVarUInt32( offset );
        writer.WriteUInt8( DRN::DRN_MSGCLASS_APP );
        writer.WriteVarUInt32( 1 );
        for ( UInt32 i=0; i<bytes; ++i )
            writer.WriteUInt8( PatternByte( (UInt64) offset + i ) );

        CORE::CDynamicBuffer packet;
        DRN::CDRNWireWriter packetWriter( packet );
        DRN::CDRNPacketHeader header;
        header.sequence = m_sequence + 1;
        header.sendTime = 1000 * (UInt64) header.sequence;
        DRN::CDRNPacketCodec::WriteHeader( packetWriter, header );
        DRN::CDRNPacketCodec::WriteMessage( packetWriter, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_FRAGMENT, DRN::DRN_LANE_RELIABLE_UNORDERED, m_sequence, payload.GetConstBufferPtr(), writer.GetOffset() );
        ++m_sequence;
        UInt32 lostBefore = 0;
        return receiver.ProcessPacket( static_cast< const UInt8* >( packet.GetConstBufferPtr() ), packetWriter.GetOffset(), 5000, 50000, sink, header, lostBefore );
    }

    /** Whether nothing is being joined and nothing was delivered */
    bool IsUntouched( void ) const { return 0 == receiver.GetOpenFragmentGroups() && 0 == receiver.GetOpenFragmentBytes() && 0 == sink.count; }

    private:

    UInt32 m_sequence;
    UInt32 m_maxFragmentBytes;
};

/*-------------------------------------------------------------------------*/

/** A member whose bulk messages to the host are made by hand */
class CBulkByHand
{
    public:

    CGroup group;

    CBulkByHand( void ) : group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "bulk", "mem" ), m_nextId( 1000 ) { group.nodeSettings = OpenNodeSettings(); }

    /** Offers a transfer whose bytes are the pattern, null if it does not arrive */
    DRN::CDRNBulkTransfer* Offer( UInt64 size )
    {
        UInt32 id = ++m_nextId;
        TBytes bytes;
        for ( UInt32 i=0; i<size && size <= 1000000; ++i )
            bytes.push_back( PatternByte( i ) );
        UInt8 digest[ CORE::CSha256::DigestSize ];
        CORE::CSha256::Hash( bytes.empty() ? GUCEF_NULL : &bytes[ 0 ], (UInt32) bytes.size(), digest );
        CORE::CDynamicBuffer body;
        DRN::CDRNWireWriter writer( body );
        WriteIds( writer, id );
        writer.WriteString( "by hand" );
        writer.WriteVarUInt64( size );
        writer.WriteBytes( digest, sizeof( digest ) );
        Send( DRN::DRN_BULK_OFFER, body, writer.GetOffset() );
        for ( UInt32 i=0; i<1000 && GUCEF_NULL == group[ 0 ].GetBulkTransfers().GetIncoming( SpoiledPeer, id ); ++i )
            PumpFor( 1 );
        return group[ 0 ].GetBulkTransfers().GetIncoming( SpoiledPeer, id );
    }

    void SendChunk( UInt64 offset, UInt32 size )
    {
        CORE::CDynamicBuffer body;
        DRN::CDRNWireWriter writer( body );
        WriteIds( writer, m_nextId );
        writer.WriteVarUInt64( offset );
        for ( UInt32 i=0; i<size; ++i )
            writer.WriteUInt8( PatternByte( offset + i ) );
        Send( DRN::DRN_BULK_CHUNK, body, writer.GetOffset() );
    }

    /** Whether all that was sent has arrived */
    bool Settle( void )
    {
        for ( UInt32 i=0; i<3000; ++i )
        {
            PumpFor( 1 );
            DRN::CDRNPeerLinkPtr link = group[ 1 ].GetLinkToMember( HostPeer );
            if ( !link.IsNULL() && 0 == link->GetUnackedCount() )
            {
                PumpFor( 2 );
                return true;
            }
        }
        return false;
    }

    private:

    UInt32 m_nextId;

    static void WriteIds( DRN::CDRNWireWriter& writer, UInt32 id )
    {
        writer.WriteVarUInt32( SpoiledPeer );
        writer.WriteVarUInt32( HostPeer );
        writer.WriteVarUInt32( SpoiledPeer );
        writer.WriteVarUInt32( id );
    }

    void Send( UInt32 opcode, const CORE::CDynamicBuffer& body, UInt32 size )
    {
        group[ 1 ].SendToMember( HostPeer, DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_BULK, opcode, body.GetConstBufferPtr(), size );
    }
};

/*-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
RunValueTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Malformed: Values are written with the documented type tags whatever byte order they are held in, and read back" )
    try
    {
        class CCase
        {
            public:
            const char* bytes;
            CORE::CVariant value;
        };
        CCase cases[ 12 ];
        cases[ 0 ].bytes = "0305";                      cases[ 0 ].value = CORE::CVariant( (UInt16) 5 );
        cases[ 1 ].bytes = "07ac02";                    cases[ 1 ].value = CORE::CVariant( (UInt32) 300 );
        cases[ 2 ].bytes = "0b01";                      cases[ 2 ].value = CORE::CVariant( (UInt64) 1 );
        cases[ 3 ].bytes = "0501";                      cases[ 3 ].value = CORE::CVariant( (Int16) -1 );
        cases[ 4 ].bytes = "0904";                      cases[ 4 ].value = CORE::CVariant( (Int32) 2 );
        cases[ 5 ].bytes = "0d03";                      cases[ 5 ].value = CORE::CVariant( (Int64) -2 );
        cases[ 6 ].bytes = "0f0000c03f";                cases[ 6 ].value = CORE::CVariant( (Float32) 1.5f );
        cases[ 7 ].bytes = "11000000000000f83f";        cases[ 7 ].value = CORE::CVariant( (Float64) 1.5 );
        cases[ 8 ].bytes = "01c8";                      cases[ 8 ].value = CORE::CVariant( (UInt8) 200 );
        cases[ 8 ].bytes = "01c801";
        cases[ 9 ].bytes = "0201";                      cases[ 9 ].value = CORE::CVariant( (Int8) -1 );
        cases[ 10 ].bytes = "1e01";                     cases[ 10 ].value = CORE::CVariant( true );
        cases[ 11 ].bytes = "e6500a323032342d30312d3032";  // other, date in days (80), "2024-01-02"
        REQUIRE_TRUE( cases[ 11 ].value.SetFromString( GUCEF_DATATYPE_LE_DATE_IN_DAYS_SINCE_UNIX_EPOCH, "2024-01-02" ) );
        for ( UInt32 i=0; i<12; ++i )
        {
            CORE::CVariant little( cases[ i ].value );
            CORE::CVariant big( cases[ i ].value );
            little.ToLittleEndian();
            big.ToBigEndian();
            ASSERT_TRUE( Encoded( little ) == cases[ i ].bytes );
            ASSERT_TRUE( Encoded( big ) == cases[ i ].bytes );

            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            DRN::CDRNVariantCodec::Write( writer, big );
            CORE::CVariant back;
            ASSERT_TRUE( Decode( static_cast< const char* >( buffer.GetConstBufferPtr() ), writer.GetOffset(), back ) );
            CORE::CVariant native( cases[ i ].value );
            native.ToNativeEndian();
            ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( native, back ) );
        }

        // quantised and compared in the other byte order
        const DRN::CDRNQuantisation twoDecimals( 2, 0 );
        CORE::CVariant bigFloat( (Float32) 1.256f );
        bigFloat.ToBigEndian();
        ASSERT_TRUE( Encoded( bigFloat, &twoDecimals ) == "e402fc01" );
        DRN::CDRNVariantCodec::Quantise( bigFloat, twoDecimals );
        ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( bigFloat, CORE::CVariant( (Float32) 1.26f ) ) );
        CORE::CVariant bigOne( (UInt32) 1 );
        CORE::CVariant bigTwo( (UInt32) 2 );
        bigOne.ToBigEndian();
        bigTwo.ToBigEndian();
        ASSERT_FALSE( DRN::CDRNVariantCodec::IsSame( bigOne, bigTwo ) );
        ASSERT_TRUE( DRN::CDRNVariantCodec::IsSame( bigOne, bigOne ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: Values that do not fit their type, their quantisation or their text are refused or kept whole" )
    try
    {
        // a number beyond the type of its tag
        CORE::CVariant value( (UInt32) 77 );
        ASSERT_FALSE( Decode( "\x01\x80\x02", 3, value ) );                 // uint8 256
        ASSERT_FALSE( Decode( "\x03\x80\x80\x04", 4, value ) );             // uint16 65536
        ASSERT_FALSE( Decode( "\x07\x80\x80\x80\x80\x10", 6, value ) );     // uint32 2^32
        ASSERT_FALSE( Decode( "\x02\x80\x02", 3, value ) );                 // int8 128
        ASSERT_FALSE( Decode( "\x05\x80\x80\x04", 4, value ) );             // int16 32768
        ASSERT_FALSE( Decode( "\x09\x80\x80\x80\x80\x10", 6, value ) );     // int32 2^31
        ASSERT_TRUE( 77 == value.AsUInt32() );
        ASSERT_TRUE( Decode( "\x01\xff\x01", 3, value ) && 255 == value.AsUInt32() );
        ASSERT_TRUE( Decode( "\x02\xff\x01", 3, value ) && -128 == value.AsInt32() );

        // floats that have no quantised form go whole, and stay as they are at the sender
        const DRN::CDRNQuantisation twoDecimals( 2, 0 );
        const DRN::CDRNQuantisation noByte( 258, 0 );
        const Float64 whole[] = { std::numeric_limits< Float64 >::quiet_NaN(), std::numeric_limits< Float64 >::infinity(), -std::numeric_limits< Float64 >::infinity(), 1.0e300, -1.0e18 };
        for ( UInt32 i=0; i<5; ++i )
        {
            CORE::CVariant before( whole[ i ] );
            ASSERT_TRUE( Encoded( before, &twoDecimals ) == Encoded( before ) );
            CORE::CVariant after( before );
            DRN::CDRNVariantCodec::Quantise( after, twoDecimals );
            ASSERT_TRUE( Encoded( after ) == Encoded( before ) );
        }
        CORE::CVariant normal( (Float64) 1.23456 );
        ASSERT_TRUE( Encoded( normal, &noByte ) == Encoded( normal ) );
        DRN::CDRNVariantCodec::Quantise( normal, noByte );
        ASSERT_TRUE( 1.23456 == normal.AsFloat64() );

        // another type in text: one that is not known or not that text leaves an empty value, never the one that was there
        value = (UInt32) 77;
        ASSERT_TRUE( Decode( "\xe6\xc8\x02xy", 5, value ) && !value.IsInitialized() );
        value = (UInt32) 77;
        ASSERT_TRUE( Decode( "\xe6\x50\x02xy", 5, value ) && !value.IsInitialized() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunReaderTests( UInt32 rounds )
{
    CSeededRandom random( 4242 );
    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        DRN::CDRNVariantCodec::Write( w, CORE::CVariant( (UInt32) 300 ) );
        DRN::CDRNVariantCodec::Write( w, CORE::CVariant( (Int64) -70000 ) );
        DRN::CDRNVariantCodec::Write( w, CORE::CVariant( (Float32) 1.5f ) );
        DRN::CDRNVariantCodec::Write( w, CORE::CVariant( (Float64) 1.0e10 ) );
        const DRN::CDRNQuantisation quantisation( 2, 0 );
        DRN::CDRNVariantCodec::Write( w, CORE::CVariant( (Float64) 12.34 ), &quantisation );
        DRN::CDRNVariantCodec::Write( w, CORE::CVariant( CORE::CString( "some text" ) ) );
        CORE::CVariant other;
        const GUCEF::UInt8 kinds[] = { GUCEF_DATATYPE_DATE_IN_DAYS_SINCE_UNIX_EPOCH, GUCEF_DATATYPE_INT32T2_FRACTION, GUCEF_DATATYPE_INT64_UINT8_DECIMAL };
        const char* texts[] = { "2024-01-02", "3/4", "12.50" };
        for ( UInt32 i=0; i<3; ++i )
        {
            ASSERT_TRUE( other.SetFromString( kinds[ i ], texts[ i ] ) );
            DRN::CDRNVariantCodec::Write( w, other );
        }
        other.Set( "\x01\x02\x03", 3, GUCEF_DATATYPE_BINARY_BLOB );
        DRN::CDRNVariantCodec::Write( w, other );
        DRN::CDRNVariantCodec::WriteRemoved( w );
        ASSERT_TRUE( ReadChanged( ReadVariants, b, w.GetOffset(), 40 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        DRN::CDRNPacketHeader header;
        header.sequence = 70000;
        header.sendTime = 123456789;
        header.ackSequence = 300;
        header.ackBits = 0x5555;
        header.echoTime = 5000000;
        header.echoHold = 250;
        DRN::CDRNPacketCodec::WriteHeader( w, header );
        DRN::CDRNPacketCodec::WriteMessage( w, DRN::DRN_MSGCLASS_APP, 1, 0, 200, "payload", 7 );
        DRN::CDRNPacketCodec::WriteMessage( w, DRN::DRN_MSGCLASS_REPL, 300, 3, 0, "more", 4 );
        ASSERT_TRUE( ReadChanged( ReadHeaderAndMessages, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        UInt8 frameHeader[ DRN::CDRNStreamFramer::MaxFrameHeaderSize ];
        const UInt32 sizes[] = { 3, 200, 1 };
        TBytes packet( 200, 0x47 );
        for ( UInt32 i=0; i<3; ++i )
        {
            w.WriteBytes( frameHeader, DRN::CDRNStreamFramer::WriteFrameHeader( sizes[ i ], frameHeader ) );
            w.WriteBytes( &packet[ 0 ], sizes[ i ] );
        }
        ASSERT_TRUE( ReadChanged( ReadFrames, b, w.GetOffset(), rounds, random ) >= 0 );
    }

    DRN::CDRNLockstepSettings lockstepSettings;
    lockstepSettings.SetContentId( "content" );
    DRN::CDRNLockstepRunInfo runInfo;
    {
        DRN::CDRNWireWriter w( b );
        lockstepSettings.Write( w );
        ASSERT_TRUE( ReadChanged( ReadLockstepSettings, b, w.GetOffset(), 10 * rounds, random ) >= 0 );
        for ( UInt32 i=1; i<4; ++i )
        {
            if ( 1 == i )
                w.WriteVarUInt32( 3 );
            w.WriteVarUInt32( i ); w.WriteString( "name" ); w.WriteVarUInt32( i ); w.WriteBool( true ); w.WriteVarUInt32( 0 ); w.WriteVarUInt32( 0 );
        }
        w.WriteSizedBytes( "run data", 8 );
        ASSERT_TRUE( ReadChanged( ReadLockstepRunInfo, b, w.GetOffset(), 10 * rounds, random ) >= 0 );
        DRN::CDRNWireReader reader( b.GetConstBufferPtr(), w.GetOffset() );
        ASSERT_TRUE( runInfo.Read( reader ) );
    }
    DRN::CDRNLockstepTurn turn;
    turn.AddCommand( 1, "command", 7 );
    turn.AddCommand( 2, "c", 1 );
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteVarUInt32( 0 ); w.WriteVarUInt32( 1 );
        w.WriteUInt8( 1 ); w.WriteVarUInt32( 2 ); w.WriteUInt8( 1 ); w.WriteVarUInt32( 2 ); w.WriteVarUInt32( 0 ); w.WriteVarUInt32( 0 );
        w.WriteVarUInt32( 2 );
        w.WriteVarUInt32( 1 ); w.WriteSizedBytes( "command", 7 );
        w.WriteVarUInt32( 2 ); w.WriteSizedBytes( "c", 1 );
        ASSERT_TRUE( ReadChanged( ReadLockstepTurn, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 9 ); w.WriteVarUInt32( 2 );
        w.WriteVarUInt32( 1 ); w.WriteUInt64( 5 );
        w.WriteVarUInt32( 2 ); w.WriteUInt64( 6 );
        ASSERT_TRUE( ReadChanged( ReadLockstepDesync, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 2 ); w.WriteSizedBytes( "command", 7 ); w.WriteSizedBytes( "c", 1 );
        ASSERT_TRUE( ReadChanged( ReadLockstepCommands, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNLockstepLog log;
        log.Begin( runInfo, 100000 );
        CORE::CDynamicBuffer saved;
        log.SaveToBuffer( saved );
        ASSERT_TRUE( 0 == ReadChanged( ReadLockstepLog, saved, saved.GetDataSize(), rounds, random ) );
    }

    {
        DRN::CDRNWireWriter w( b );
        DRN::CDRNNamespaceInfo info;
        info.version = 1;
        info.maxStatPaths = 100;
        info.maxPageEntries = 1000;
        DRN::CDRNNamespaceCodec::WriteHelloBody( w, info );
        ASSERT_TRUE( ReadChanged( ReadNamespaceHello, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        DRN::CDRNNamespaceShareInfo share;
        share.name = "files";
        w.WriteVarUInt32( 2 );
        DRN::CDRNNamespaceCodec::WriteShare( w, share );
        DRN::CDRNNamespaceCodec::WriteShare( w, share );
        ASSERT_TRUE( ReadChanged( ReadNamespaceShares, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 2 );
        DRN::CDRNNamespaceCodec::WriteStatItem( w, MakeEntry( "a" ) );
        DRN::CDRNNamespaceCodec::WriteStatItem( w, MakeEntry( "b" ) );
        ASSERT_TRUE( ReadChanged( ReadNamespaceStat, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNWireWriter w( b );
        DRN::CDRNNamespaceCodec::WriteListHeader( w, "dir-1", "next", 2 );
        DRN::CDRNNamespaceCodec::WriteListEntry( w, MakeEntry( "a" ) );
        DRN::CDRNNamespaceCodec::WriteListEntry( w, MakeEntry( "b" ) );
        ASSERT_TRUE( ReadChanged( ReadNamespaceList, b, w.GetOffset(), 20 * rounds, random ) >= 0 );
    }

    {
        DRN::CDRNPublishedTableSchema schema;
        CORE::CDataTableColumnDef def;
        def.name = "id";
        def.type = CORE::DATATABLE_TYPE_INT64;
        def.nullable = false;
        schema.columns.push_back( DRN::CDRNPublishedColumn( "id", def ) );
        def.name = "text";
        def.type = CORE::DATATABLE_TYPE_UTF8;
        def.nullable = true;
        schema.columns.push_back( DRN::CDRNPublishedColumn( "text", def ) );
        CORE::CVariantStream stream;
        schema.Encode( stream );
        ASSERT_TRUE( ReadChanged( ReadTableSchema, stream.GetBuffer(), stream.GetBuffer().GetDataSize(), 5 * rounds, random ) >= 0 );
    }
    {
        DRN::CDRNPublishedTableMeta meta;
        meta.pageRevision = 3;
        meta.rowCount = 2;
        meta.scalars.Set( "total", CORE::CVariant( "12" ) );
        CORE::CVariantStream stream;
        meta.Encode( stream );
        ASSERT_TRUE( ReadChanged( ReadTableMeta, stream.GetBuffer(), stream.GetBuffer().GetDataSize(), 10 * rounds, random ) >= 0 );
    }
    {
        CORE::CString token = DRN::CDRNTokenAuthenticator::IssueToken( "key", "session", "user", "role", 5000000000ull );
        CORE::CDynamicBuffer binary( token.ByteSize(), true );
        UInt32 used = 0;
        ASSERT_TRUE( CORE::Base64Decode( token, binary.GetBufferPtr(), token.ByteSize(), used ) );
        // no changed one is taken: the token carries a MAC
        ASSERT_TRUE( 0 == ReadChanged( ReadToken, binary, used, rounds, random ) );
    }
}

/*-------------------------------------------------------------------------*/

static void
RunReplayTest( UInt32 rounds, UInt32 seed )
{
    TSamples samples;
    REQUIRE_TRUE( RecordSamples( samples ) );

    // every message there is, each at the end that gets it
    class CExpected
    {
        public:
        bool toHost;
        UInt8 msgClass;
        UInt32 opcode;
    };
    static const CExpected expected[] =
    {
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_ITEM_ANNOUNCE }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_ITEM_ANNOUNCE },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SUBSCRIBE }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SUBSCRIBE },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_UNSUBSCRIBE },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SNAPSHOT_BEGIN }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SNAPSHOT_BEGIN },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SNAPSHOT_END }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SNAPSHOT_END },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_KEY_DEFINE }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_KEY_DEFINE },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_DELTA }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_DELTA },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_ACK }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_ACK },
        { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_PROPOSE }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_PROPOSE_RESULT },
        { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_VOTE_START }, { true, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_VOTE_CAST }, { false, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_VOTE_END },
        { true, DRN::DRN_MSGCLASS_STREAM, DRN::DRN_STREAM_ENTRIES }, { false, DRN::DRN_MSGCLASS_STREAM, DRN::DRN_STREAM_ENTRIES },
        { true, DRN::DRN_MSGCLASS_STREAM, DRN::DRN_STREAM_CREDIT }, { false, DRN::DRN_MSGCLASS_STREAM, DRN::DRN_STREAM_CREDIT },
        { true, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_OFFER }, { false, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_OFFER },
        { true, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_ACCEPT }, { false, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_ACCEPT },
        { true, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CHUNK }, { false, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CHUNK },
        { true, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_DONE }, { false, DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_DONE },
        { true, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE }, { false, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE },
        { true, DRN::DRN_MSGCLASS_RPC, 0 }, { false, DRN::DRN_MSGCLASS_RPC, 0 },
        { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_OPEN }, { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_READ },
        { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_CLOSE },
        { false, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_INFO }, { false, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_DATA },
        { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_HELLO }, { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_SHARES },
        { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_STAT }, { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_LIST },
        { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_OPEN_ARCHIVE }, { true, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_CLOSE_ARCHIVE },
        { false, DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_ANSWER }
    };
    for ( UInt32 i=0; i<sizeof( expected )/sizeof( expected[ 0 ] ); ++i )
    {
        bool found = CountSamples( samples, expected[ i ].toHost, expected[ i ].msgClass, expected[ i ].opcode ) > 0;
        if ( !found )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: no message of class " << (UInt32) expected[ i ].msgClass << " opcode " << expected[ i ].opcode << ( expected[ i ].toHost ? " to" : " from" ) << " the host was recorded" );
        ASSERT_TRUE( found );
    }

    CSeededRandom random( seed );
    CReplay replay;
    REQUIRE_TRUE( replay.NewWorld() );
    UInt64 heapBefore = GetHeapBytes();
    for ( size_t i=0; i<samples.size(); ++i )
    {
        bool ok = replay.SendChanged( samples[ i ], rounds, random ) && replay.linksDefined && replay.world->DoOthersWork( 5000 );
        if ( !ok )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: after messages of class " << (UInt32) samples[ i ].msgClass << " opcode " << samples[ i ].opcode << ( samples[ i ].toHost ? " to" : " from" ) << " the host" );
        REQUIRE_TRUE( ok );
    }
    REQUIRE_TRUE( replay.NewWorld() );
    UInt64 heapAfter = GetHeapBytes();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: " << (UInt32) samples.size() << " messages, " << replay.sent << " changed ones sent, " << replay.leftOut << " left out, " <<
               replay.worlds << " sessions, at most " << replay.mostAllocations << " allocations per message, heap growth per message kind at most " << replay.mostHeapGrowth <<
               " bytes, in all " << ( heapAfter > heapBefore ? heapAfter - heapBefore : 0 ) << " bytes" );
    ASSERT_TRUE( replay.sent > 5000 );
    ASSERT_TRUE( replay.mostHeapGrowth < MaxHeapGrowthPerKind );
    ASSERT_TRUE( heapAfter < heapBefore + MaxHeapGrowth );
    ASSERT_TRUE( replay.mostAllocations < MaxAllocationsPerMessage );
}

/*-------------------------------------------------------------------------*/

static void
RunRelayTest( UInt32 rounds, UInt32 seed )
{
    DRN::CDRNNodeSettings settings = OpenNodeSettings();
    DRN::CDRNNodeSettings relaySettings = settings;
    relaySettings.m_relayEnabled = true;
    DRN::CDRNNode relay;
    DRN::CDRNNode bound;
    DRN::CDRNNode spoiled;
    REQUIRE_TRUE( relay.SetSettings( relaySettings ) && bound.SetSettings( settings ) && spoiled.SetSettings( settings ) );
    DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "changing-mem", NextTestPort() );
    REQUIRE_TRUE( relay.Listen( endpoint ) );
    g_changer.Reset( seed );
    REQUIRE_TRUE( bound.BindAtRelay( endpoint, "realm" ) );
    CRelayBound isBound( bound, endpoint, "realm" );
    REQUIRE_TRUE( PumpUntil( isBound, 5000 ) );

    // the messages of a member to the relay, on a link of its own
    TSamples samples;
    CORE::CDynamicBuffer b;
    {
        DRN::CDRNWireWriter w( b );
        w.WriteString( "realm" ); w.WriteVarUInt32( 5 ); w.WriteString( "a token" );
        AddSample( samples, true, DRN::DRN_MSGCLASS_RELAY, DRN::DRN_RELAY_BIND, b, w.GetOffset() );
    }
    {
        DRN::CDRNWireWriter w( b );
        w.WriteVarUInt32( 1 );
        DRN::CDRNPacketHeader header;
        header.sequence = 1;
        DRN::CDRNPacketCodec::WriteHeader( w, header );
        DRN::CDRNPacketCodec::WriteMessage( w, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_HELLO, 0, 0, "\x02\x05\x00\x01" "a", 5 );
        AddSample( samples, true, DRN::DRN_MSGCLASS_RELAY, DRN::DRN_RELAY_FORWARD, b, w.GetOffset() );
        samples.back().lane = DRN::DRN_LANE_UNRELIABLE;
    }
    AddSample( samples, true, DRN::DRN_MSGCLASS_RELAY, DRN::DRN_RELAY_UNBIND, b, 0 );

    CSeededRandom random( seed );
    UInt32 sent = 0;
    CLinkRecorder recorder;
    recorder.WatchNode( spoiled );
    TBytes changed;
    for ( size_t s=0; s<samples.size(); ++s )
        for ( UInt32 change=0; change<rounds*GetChangeCount( (UInt32) samples[ s ].payload.size() ); ++change )
        {
            if ( recorder.links.empty() || !recorder.links.back()->IsOperational() )
            {
                UInt32 before = recorder.operationalCount;
                DRN::CDRNConnectorPtr connector = spoiled.Connect( DRN::CDRNEndpointList( endpoint ) );
                REQUIRE_TRUE( PumpUntil( recorder.operationalCount, before + 1, 5000 ) );
            }
            UInt32 size = (UInt32) samples[ s ].payload.size();
            Change( 0 == size ? GUCEF_NULL : &samples[ s ].payload[ 0 ], size, change % GetChangeCount( size ), random, changed );
            recorder.links.back()->Send( samples[ s ].lane, DRN::DRN_MSGCLASS_RELAY, samples[ s ].opcode, changed.empty() ? GUCEF_NULL : &changed[ 0 ], (UInt32) changed.size() );
            if ( 0 == ++sent % 16 )
                PumpFor( 1 );
        }
    PumpFor( 20 );
    ASSERT_TRUE( isBound.IsMet() );

    // links through the relay while what passes between the relay and the connecting node is changed
    UInt32 linked = 0;
    for ( UInt32 i=0; i<6*rounds; ++i )
    {
        DRN::CDRNNode connecting;
        REQUIRE_TRUE( connecting.SetSettings( settings ) );
        CLinkRecorder connectingRecorder;
        connectingRecorder.WatchNode( connecting );
        g_changer.spoiledConnection = g_changer.connections + 1;
        g_changer.messagesPerMille = 0 == i ? 0 : 250;
        connecting.Connect( bound.GetRelayEndpoints() );
        PumpFor( 0 == i ? 300 : 120 );
        for ( size_t n=0; n<connectingRecorder.links.size(); ++n )
            if ( DRN::CDRNEndpoint::ChannelTypeRelay == connectingRecorder.links[ n ]->GetRemoteEndpoint().GetChannelType() )
                ++linked;
        ASSERT_TRUE( 0 != i || 1 == linked );
        g_changer.messagesPerMille = 0;
        connectingRecorder.links.clear();
        connecting.Stop();
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: " << sent << " changed messages to the relay, " << g_changer.changedCount << " changed on the way, " << linked << " links came about" );
    ASSERT_TRUE( g_changer.changedCount > 0 );

    // the member that was bound still can be reached
    DRN::CDRNNode last;
    REQUIRE_TRUE( last.SetSettings( settings ) );
    CLinkRecorder lastRecorder;
    lastRecorder.WatchNode( last );
    last.Connect( bound.GetRelayEndpoints() );
    ASSERT_TRUE( PumpUntil( lastRecorder.operationalCount, 2, 5000 ) );
    recorder.links.clear();
    lastRecorder.links.clear();
    last.Stop();
    spoiled.Stop();
    bound.Stop();
    relay.Stop();
    g_changer.Reset( 1 );
}

/*-------------------------------------------------------------------------*/

static void
RunLockstepTest( UInt32 runs, UInt32 seed )
{
    UInt32 changed = 0;
    UInt32 ended = 0;
    for ( UInt32 run=0; run<runs; ++run )
    {
        g_changer.Reset( seed + run );
        CTestDRNLockstepGroup group;
        group.channelType = "changing-mem";
        group.nodeSettings.m_securityPolicy = OpenNodeSettings().m_securityPolicy;
        group.settings.SetDropAfterMs( 300 );
        group.settings.SetEndsOnDesync( false );      // a changed state hash is a state that differs
        g_changer.spoiledConnection = 1;
        REQUIRE_TRUE( group.Open( 3 ) );
        // the first runs with a change now and then get far, the others see many
        g_changer.messagesPerMille = 0 == run % 2 ? 20 : 200;
        group.peers[ 0 ]->lockstep->Start( group.runData );
        group.PumpFor( 250 );
        changed += g_changer.changedCount;
        g_changer.messagesPerMille = 0;
        if ( !group.peers[ 1 ]->IsRunning() )
            ++ended;
        group.peers[ 1 ]->frozen = true;

        // the host and the other member go on without the one whose messages were changed
        REQUIRE_TRUE( group.peers[ 0 ]->IsRunning() && group.peers[ 2 ]->IsRunning() );
        UInt32 turn = group.peers[ 0 ]->lockstep->GetTurn();
        ASSERT_TRUE( group.PumpUntilTurn( turn + 30, 8000 ) );
        ASSERT_TRUE( group.peers[ 0 ]->IsRunning() && group.peers[ 2 ]->IsRunning() );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: " << runs << " lockstep runs with " << changed << " changed messages, " << ended << " of the members were out at the end" );
    ASSERT_TRUE( changed > 0 );
    g_changer.Reset( 1 );
}

/*-------------------------------------------------------------------------*/

static void
RunTrafficTest( UInt32 durationMs, UInt32 seed )
{
    for ( UInt32 kind=0; kind<2; ++kind )
    {
        UInt32 changed = 0;
        UInt32 worlds = 0;
        UInt64 heapGrowth = 0;
        ASSERT_TRUE( RunChangedTraffic( durationMs, 0 == kind ? 60 : 0, 0 == kind ? 0 : 60, seed + kind, changed, worlds, heapGrowth ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: " << changed << ( 0 == kind ? " messages" : " packets" ) << " changed on the way in " << worlds << " sessions, heap growth at most " << heapGrowth << " bytes" );
        ASSERT_TRUE( changed > 50 );
        ASSERT_TRUE( heapGrowth < MaxHeapGrowth );
    }
}

/*-------------------------------------------------------------------------*/

static void
RunHandshakeTest( UInt32 rounds, UInt32 seed )
{
    UInt32 attempts = 0;
    UInt32 succeeded = 0;
    bool othersWorked = false;
    ASSERT_TRUE( RunChangedHandshakes( rounds, seed, attempts, succeeded, othersWorked ) );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Malformed: " << attempts << " handshakes with a change, " << succeeded << " of them made a link" );
    ASSERT_TRUE( othersWorked );
    ASSERT_TRUE( attempts > 500 && succeeded < attempts );
}

/*-------------------------------------------------------------------------*/

static void
RunFragmentTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Malformed: A fragment lies inside its message, also when offset and size do not fit 32 bits together" )
    try
    {
        // an exact fit in two parts, in both orders
        CFragmentFeeder feeder;
        feeder.Feed( 1, 0, 2, 100, 0, 60 );
        ASSERT_TRUE( 1 == feeder.receiver.GetOpenFragmentGroups() && 100 == feeder.receiver.GetOpenFragmentBytes() && 0 == feeder.sink.count );
        feeder.Feed( 1, 1, 2, 100, 60, 40 );
        ASSERT_TRUE( 0 == feeder.receiver.GetOpenFragmentGroups() && 0 == feeder.receiver.GetOpenFragmentBytes() );
        ASSERT_TRUE( 1 == feeder.sink.count && IsPattern( feeder.sink.last, 100 ) );
        feeder.Feed( 2, 1, 2, 100, 60, 40 );
        feeder.Feed( 2, 0, 2, 100, 0, 60 );
        ASSERT_TRUE( 2 == feeder.sink.count && IsPattern( feeder.sink.last, 100 ) );
        feeder.Feed( 3, 0, 1, 100, 0, 100 );
        ASSERT_TRUE( 3 == feeder.sink.count && IsPattern( feeder.sink.last, 100 ) );

        // { index, count, total size, offset, bytes } of fragments that go one byte or far beyond their message
        static const UInt32 outside[][ 5 ] =
        {
            { 1, 2, 100, 60, 41 }, { 1, 2, 100, 61, 40 }, { 0, 1, 100, 0, 101 }, { 1, 2, 100, 100, 1 }, { 1, 2, 100, 101, 0 },
            { 0, 1, 0, 0, 1 }, { 0, 1, 16 * 1024 * 1024 + 1, 0, 100 },
            { 1, 2, 16, 0xFFFFFFF0, 32 }, { 1, 2, 100, 0xFFFFFFFF, 1 }, { 1, 2, 100, 0xFFFFFFFF, 101 }, { 1, 2, 100, 0xFFFFFF9C, 200 }, { 0, 2, 100, 0xFFFFFFF0, 32 }
        };
        for ( UInt32 i=0; i<sizeof( outside )/sizeof( outside[ 0 ] ); ++i )
        {
            feeder.Reset();
            feeder.Feed( 1, outside[ i ][ 0 ], outside[ i ][ 1 ], outside[ i ][ 2 ], outside[ i ][ 3 ], outside[ i ][ 4 ] );
            ASSERT_TRUE( feeder.IsUntouched() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: A message has no more fragments than bytes, what is kept for them counts as held and is given back" )
    try
    {
        CFragmentFeeder feeder;
        feeder.Feed( 1, 0, 101, 100, 0, 1 );
        REQUIRE_TRUE( feeder.IsUntouched() );       // the next ones stand for gigabytes
        feeder.Feed( 2, 0, 0xFFFFFFFF, 100, 0, 1 );
        feeder.Feed( 3, 0, 0x7FFFFFFF, 16 * 1024 * 1024, 0, 1 );
        feeder.Feed( 4, 0, 2, 0, 0, 0 );
        feeder.Feed( 5, 0, 0, 100, 0, 1 );
        ASSERT_TRUE( feeder.IsUntouched() );
        for ( UInt32 i=0; i<100; ++i )
            feeder.Feed( 6, i, 100, 100, i, 1 );
        ASSERT_TRUE( 1 == feeder.sink.count && IsPattern( feeder.sink.last, 100 ) );

        // 1600 parts of a byte: 1600 for the message and a mark for each part beyond 101
        const UInt32 held = 1600 + 1600 - 101;
        CFragmentFeeder fits( held );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == fits.Feed( 1, 0, 1600, 1600, 0, 1 ) );
        ASSERT_TRUE( 1 == fits.receiver.GetOpenFragmentGroups() && held == fits.receiver.GetOpenFragmentBytes() );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_LIMIT_EXCEEDED == fits.Feed( 2, 0, 1, 1, 0, 1 ) );
        ASSERT_TRUE( DRN::CDRNLinkReliability::LIMIT_FRAGMENT_BYTES == fits.receiver.GetLimitViolation() );
        for ( UInt32 i=1; i<1600; ++i )
            fits.Feed( 1, i, 1600, 1600, i, 1 );
        ASSERT_TRUE( 1 == fits.sink.count && IsPattern( fits.sink.last, 1600 ) );
        ASSERT_TRUE( 0 == fits.receiver.GetOpenFragmentGroups() && 0 == fits.receiver.GetOpenFragmentBytes() );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == fits.Feed( 3, 0, 1600, 1600, 0, 1 ) );
        fits.Reset();
        ASSERT_TRUE( fits.IsUntouched() );
        CFragmentFeeder tooLarge( held - 1 );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_LIMIT_EXCEEDED == tooLarge.Feed( 1, 0, 1600, 1600, 0, 1 ) );
        ASSERT_TRUE( tooLarge.IsUntouched() );

        // parts of the size a sender makes cost nothing extra: two messages of 16 MiB fit 32 MiB
        const UInt32 most = 16 * 1024 * 1024;
        CFragmentFeeder large( 2 * most );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == large.Feed( 1, 0, ( most + 16 ) / 17, most, 0, 17 ) );
        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == large.Feed( 2, 0, ( most + 999 ) / 1000, most, 0, 1000 ) );
        ASSERT_TRUE( 2 == large.receiver.GetOpenFragmentGroups() && 2 * most == large.receiver.GetOpenFragmentBytes() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: A message is delivered only when its fragments cover all of it" )
    try
    {
        // { index, count, offset, bytes } of two or three fragments of a message of 100 bytes with a gap or an overlap
        static const UInt32 uncovered[][ 3 ][ 4 ] =
        {
            { { 0, 2, 0, 40 }, { 1, 2, 60, 40 }, { 0, 0, 0, 0 } },          // a gap in the middle
            { { 1, 2, 60, 40 }, { 0, 2, 0, 40 }, { 0, 0, 0, 0 } },
            { { 0, 2, 0, 60 }, { 1, 2, 40, 60 }, { 0, 0, 0, 0 } },          // an overlap
            { { 0, 2, 0, 50 }, { 1, 2, 0, 50 }, { 0, 0, 0, 0 } },           // the same half twice
            { { 0, 2, 0, 50 }, { 1, 2, 50, 49 }, { 0, 0, 0, 0 } },          // a byte short at the end
            { { 0, 2, 1, 49 }, { 1, 2, 50, 50 }, { 0, 0, 0, 0 } },          // and at the start
            { { 0, 2, 0, 0 }, { 1, 2, 0, 0 }, { 0, 0, 0, 0 } },             // nothing at all
            { { 0, 3, 0, 40 }, { 1, 3, 20, 40 }, { 2, 3, 80, 20 } },        // the sizes add up to 100, bytes 60 to 79 are missing
            { { 0, 3, 0, 40 }, { 1, 3, 40, 40 }, { 2, 3, 81, 19 } },
            { { 2, 3, 80, 20 }, { 1, 3, 20, 20 }, { 0, 3, 0, 60 } }
        };
        for ( UInt32 i=0; i<sizeof( uncovered )/sizeof( uncovered[ 0 ] ); ++i )
        {
            CFragmentFeeder feeder;
            for ( UInt32 n=0; n<3; ++n )
                if ( 0 != uncovered[ i ][ n ][ 1 ] )
                    feeder.Feed( 1, uncovered[ i ][ n ][ 0 ], uncovered[ i ][ n ][ 1 ], 100, uncovered[ i ][ n ][ 2 ], uncovered[ i ][ n ][ 3 ] );
            ASSERT_TRUE( 0 == feeder.sink.count );
        }
        CFragmentFeeder single;
        single.Feed( 1, 0, 1, 100, 0, 99 );
        single.Feed( 2, 0, 1, 100, 1, 99 );
        ASSERT_TRUE( single.IsUntouched() );

        // a fragment that does not suit the others is left out, the one that does completes the message
        CFragmentFeeder feeder;
        feeder.Feed( 1, 0, 3, 100, 0, 40 );
        feeder.Feed( 1, 1, 3, 100, 30, 30 );
        feeder.Feed( 1, 2, 3, 100, 80, 20 );
        ASSERT_TRUE( 0 == feeder.sink.count && 1 == feeder.receiver.GetOpenFragmentGroups() );
        feeder.Feed( 1, 1, 3, 100, 40, 40 );
        ASSERT_TRUE( 1 == feeder.sink.count && IsPattern( feeder.sink.last, 100 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: What a sender splits is joined, for every datagram size and in every order" )
    try
    {
        static const UInt32 packetSizes[] = { 0, 110, 111, 500, 1200, 1472, 9000 };
        static const UInt32 messageSizes[] = { 465, 466, 1000, 1107, 1108, 2214, 2215, 5000, 9000, 40000 };
        CORE::CDynamicBuffer message;
        message.SetDataSize( 40000 );
        for ( UInt32 i=0; i<40000; ++i )
            message.SetUByte( i, PatternByte( i ) );
        for ( UInt32 p=0; p<sizeof( packetSizes )/sizeof( packetSizes[ 0 ] ); ++p )
            for ( UInt32 m=0; m<sizeof( messageSizes )/sizeof( messageSizes[ 0 ] ); ++m )
                for ( UInt32 order=0; order<3; ++order )
                {
                    UInt32 size = messageSizes[ m ];
                    if ( packetSizes[ p ] > 0 && packetSizes[ p ] < 200 && size > 9000 )
                        continue;   // more parts than the window of the lane
                    DRNTEST::CLinkHalves sender;
                    sender.Reset( false, packetSizes[ p ], 1 );
                    const UInt8* bytes = static_cast< const UInt8* >( message.GetConstBufferPtr() );
                    REQUIRE_TRUE( sender.QueueMessage( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, 1, bytes, 100, bytes + 100, size - 100 ) );
                    GUCEF::vector< TBytes > packets;
                    const UInt8* packet = GUCEF_NULL;
                    UInt32 packetSize = 0;
                    while ( sender.BuildPacket( 1000, false, packet, packetSize ) )
                    {
                        packets.push_back( TBytes() );
                        Assign( packets.back(), packet, packetSize );
                    }
                    CFragmentFeeder feeder( size );
                    CSeededRandom random( 7 + m );
                    for ( size_t i=packets.size(); i>1 && 2 == order; --i )
                        packets[ i-1 ].swap( packets[ random.Below( (UInt32) i ) ] );
                    for ( size_t i=0; i<packets.size(); ++i )
                    {
                        const TBytes& next = packets[ 1 == order ? packets.size() - 1 - i : i ];
                        DRN::CDRNPacketHeader header;
                        UInt32 lostBefore = 0;
                        ASSERT_TRUE( 0 == feeder.sink.count );
                        ASSERT_TRUE( DRN::CDRNLinkReliability::PACKET_ACCEPTED == feeder.receiver.ProcessPacket( &next[ 0 ], (UInt32) next.size(), 5000, 50000, feeder.sink, header, lostBefore ) );
                    }
                    ASSERT_TRUE( 1 == feeder.sink.count && IsPattern( feeder.sink.last, size ) );
                    ASSERT_TRUE( 0 == feeder.receiver.GetOpenFragmentBytes() );
                }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
RunBulkTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Malformed: A chunk lies inside its transfer, a transfer into memory fits a buffer" )
    try
    {
        CBulkByHand bulk;
        REQUIRE_TRUE( bulk.group.Start( 2 ) );

        // { size of the transfer, offset, bytes } of chunks that go one byte or far beyond their transfer
        static const UInt64 most = 0xFFFFFFFF;
        const UInt64 last = ~( (UInt64) 0 );
        const UInt64 outside[][ 3 ] =
        {
            { 100, 100, 1 }, { 100, 99, 2 }, { 100, 0, 101 }, { 100, 101, 0 }, { 100, last, 1 }, { 100, last, 50 }, { 100, last - 7, 16 }, { 100, most + 1, 10 },
            { most, most, 1 }, { most, most - 7, 9 }, { most, most + 1, 8 }
        };
        for ( UInt32 i=0; i<sizeof( outside )/sizeof( outside[ 0 ] ); ++i )
        {
            DRN::CDRNBulkTransfer* transfer = bulk.Offer( outside[ i ][ 0 ] );
            REQUIRE_TRUE( GUCEF_NULL != transfer );
            REQUIRE_TRUE( transfer->Accept() );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING == transfer->GetState() );
            bulk.SendChunk( outside[ i ][ 1 ], (UInt32) outside[ i ][ 2 ] );
            REQUIRE_TRUE( bulk.Settle() );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_FAILED == transfer->GetState() );
            ASSERT_TRUE( "a chunk outside of the transfer" == transfer->GetFailureReason() );
            ASSERT_TRUE( 0 == transfer->GetBytesDone() && 0 == transfer->GetReceivedData().GetDataSize() );
        }

        // one byte more than a buffer can hold is not taken into memory, the offer stands
        DRN::CDRNBulkTransfer* large = bulk.Offer( most + 1 );
        REQUIRE_TRUE( GUCEF_NULL != large );
        ASSERT_FALSE( large->Accept() );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_OFFERED == large->GetState() );
        large->Reject( "too large" );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_FAILED == large->GetState() );
        large = bulk.Offer( last );
        REQUIRE_TRUE( GUCEF_NULL != large );
        ASSERT_FALSE( large->Accept() );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_OFFERED == large->GetState() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: A transfer is complete when every byte is there, bytes that arrive again do not count again" )
    try
    {
        CBulkByHand bulk;
        REQUIRE_TRUE( bulk.group.Start( 2 ) );

        // { offset, bytes, bytes done after it }: in order, again, overlapping, backwards, over a gap
        static const UInt32 chunks[][ 3 ] =
        {
            { 0, 100, 100 }, { 0, 100, 100 }, { 50, 100, 150 }, { 900, 100, 250 }, { 0, 150, 250 }, { 0, 0, 250 }, { 800, 100, 350 }, { 400, 100, 450 },
            { 200, 10, 460 }, { 220, 10, 470 }, { 205, 20, 480 }, { 199, 32, 482 }, { 450, 400, 782 }, { 150, 260, 1000 }, { 0, 999, 1000 }
        };
        const UInt32 count = sizeof( chunks )/sizeof( chunks[ 0 ] );
        DRN::CDRNBulkTransfer* transfer = bulk.Offer( 1001 );
        REQUIRE_TRUE( GUCEF_NULL != transfer && transfer->Accept() );
        for ( UInt32 i=0; i<count; ++i )
        {
            bulk.SendChunk( chunks[ i ][ 0 ], chunks[ i ][ 1 ] );
            REQUIRE_TRUE( bulk.Settle() );
            ASSERT_TRUE( chunks[ i ][ 2 ] == transfer->GetBytesDone() );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING == transfer->GetState() );
        }
        bulk.SendChunk( 1000, 1 );
        REQUIRE_TRUE( bulk.Settle() );
        for ( UInt32 i=0; i<3000 && !transfer->IsFinished(); ++i )
            PumpFor( 1 );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_COMPLETED == transfer->GetState() );
        TBytes received;
        Assign( received, transfer->GetReceivedData().GetConstBufferPtr(), transfer->GetReceivedData().GetDataSize() );
        ASSERT_TRUE( IsPattern( received, 1001 ) );

        // what a gap skips is zero
        #ifdef DRNTEST_MALFORMED_KNOWS_HEAP
        mallopt( M_PERTURB, 0x5A );
        #endif
        transfer = bulk.Offer( 5000 );
        REQUIRE_TRUE( GUCEF_NULL != transfer && transfer->Accept() );
        bulk.SendChunk( 0, 10 );
        bulk.SendChunk( 4000, 10 );
        bool settled = bulk.Settle();
        #ifdef DRNTEST_MALFORMED_KNOWS_HEAP
        mallopt( M_PERTURB, 0 );
        #endif
        REQUIRE_TRUE( settled );
        transfer->Cancel();
        REQUIRE_TRUE( 4010 == transfer->GetReceivedData().GetDataSize() );
        const UInt8* data = static_cast< const UInt8* >( transfer->GetReceivedData().GetConstBufferPtr() );
        UInt32 wrong = 0;
        for ( UInt32 i=0; i<4010; ++i )
            if ( data[ i ] != ( i < 10 || i >= 4000 ? PatternByte( i ) : 0 ) )
                ++wrong;
        ASSERT_TRUE( 0 == wrong );

        // as many separate parts as are kept, and one more
        transfer = bulk.Offer( 100000 );
        REQUIRE_TRUE( GUCEF_NULL != transfer && transfer->Accept() );
        for ( UInt32 i=0; i<DRN::CDRNBulkTransfer::MaxReceivedRanges; ++i )
        {
            bulk.SendChunk( 2 * i, 1 );
            if ( 0 == i % 200 )
                REQUIRE_TRUE( bulk.Settle() );
        }
        REQUIRE_TRUE( bulk.Settle() );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_TRANSFERRING == transfer->GetState() );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::MaxReceivedRanges == transfer->GetBytesDone() );
        bulk.SendChunk( 2 * DRN::CDRNBulkTransfer::MaxReceivedRanges, 1 );
        REQUIRE_TRUE( bulk.Settle() );
        ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_FAILED == transfer->GetState() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** A FORWARD as a relay sends it, with a packet that opens a handshake */
static void
SendForward( DRN::CDRNPeerLinkPtr& link, UInt32 fromPeerId )
{
    CORE::CDynamicBuffer b;
    DRN::CDRNWireWriter w( b );
    w.WriteVarUInt32( fromPeerId );
    DRN::CDRNPacketHeader header;
    header.sequence = 1;
    DRN::CDRNPacketCodec::WriteHeader( w, header );
    DRN::CDRNPacketCodec::WriteMessage( w, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_UNRELIABLE, 0, GUCEF_NULL, 0 );
    link->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_RELAY, DRN::DRN_RELAY_FORWARD, b.GetConstBufferPtr(), w.GetOffset() );
}

/*-------------------------------------------------------------------------*/

static void
RunRelayPeerIdTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Malformed: A relay endpoint names a peer id that a relay can have" )
    try
    {
        DRN::CDRNNode node;
        REQUIRE_TRUE( node.SetSettings( OpenNodeSettings() ) );
        static const char* ids[] = { "65535", "1", "0", "65536", "4294967295", "4294967296", "4294967297", "18446744073709551615", "18446744073709551617", "-1", "" };
        for ( UInt32 i=0; i<sizeof( ids )/sizeof( ids[ 0 ] ); ++i )
        {
            DRN::CDRNRelayClient client( node );
            DRN::CDRNEndpoint endpoint( CORE::CString( "relay://127.0.0.1:" ) + CORE::ToString( (UInt32) NextTestPort() ) + "/realm/" + ids[ i ] + "?via=mem" );
            DRN::CIDRNChannelPtr channel = client.CreateChannel( endpoint );
            REQUIRE_TRUE( !channel.IsNULL() );
            ASSERT_TRUE( ( i < 2 ) == channel->Connect( endpoint ) );
            channel->Close();
        }
        node.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: A peer id in what a relay sends is one that a relay can have, and the channels accepted through a binding are limited" )
    try
    {
        DRN::CDRNNodeSettings settings = OpenNodeSettings();
        settings.m_securityPolicy.m_limits.m_maxPendingHandshakes = 0;
        settings.m_handshakeTimeoutMs = 3000;
        DRN::CDRNNodeSettings relaySettings = settings;
        relaySettings.m_relayEnabled = true;
        DRN::CDRNNode relay;
        REQUIRE_TRUE( relay.SetSettings( relaySettings ) );
        DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "changing-mem", NextTestPort() );
        REQUIRE_TRUE( relay.Listen( endpoint ) );
        CLinkRecorder relayRecorder;
        relayRecorder.WatchNode( relay );

        // the id that the relay hands out
        static const UInt32 ids[] = { DRN::MaxRelayPeerId + 1, 0xFFFFFFFF, DRN::MaxRelayPeerId };
        for ( UInt32 i=0; i<3; ++i )
        {
            DRN::CDRNNode binding;
            REQUIRE_TRUE( binding.SetSettings( settings ) );
            g_changer.Reset( 1 );
            g_changer.bindReplyPeerId = ids[ i ];
            REQUIRE_TRUE( binding.BindAtRelay( endpoint, "realm" ) );
            CRelayBound isBound( binding, endpoint, "realm" );
            ASSERT_TRUE( ( 2 == i ) == PumpUntil( isBound, 2 == i ? 5000 : 300 ) );
            binding.Stop();
        }
        g_changer.Reset( 1 );

        DRN::CDRNNode bound;
        REQUIRE_TRUE( bound.SetSettings( settings ) );
        UInt32 before = relayRecorder.operationalCount;
        REQUIRE_TRUE( bound.BindAtRelay( endpoint, "realm" ) );
        CRelayBound isBound( bound, endpoint, "realm" );
        REQUIRE_TRUE( PumpUntil( isBound, 5000 ) );
        REQUIRE_TRUE( before + 1 == relayRecorder.operationalCount );
        DRN::CDRNPeerLinkPtr link = relayRecorder.links.back();

        // the ids that messages come from
        SendForward( link, DRN::MaxRelayPeerId );
        PumpFor( 20 );
        ASSERT_TRUE( 1 == bound.GetPendingHandshakeCount() );
        SendForward( link, 0 );
        SendForward( link, DRN::MaxRelayPeerId + 1 );
        PumpFor( 20 );
        REQUIRE_TRUE( 1 == bound.GetPendingHandshakeCount() );      // the next ones stand for gigabytes
        SendForward( link, 0x7FFFFFFF );
        SendForward( link, 0xFFFFFFFF );
        PumpFor( 20 );
        ASSERT_TRUE( 1 == bound.GetPendingHandshakeCount() );
        ASSERT_TRUE( isBound.IsMet() );

        // as many as are accepted, and some more
        const UInt32 most = DRN::CDRNRelayBinding::MaxAcceptedChannels;
        for ( UInt32 i=1; i<most+20; ++i )
        {
            SendForward( link, i );
            if ( 0 == i % 32 )
                PumpFor( 1 );
            if ( most - 1 == i )
            {
                PumpFor( 20 );
                ASSERT_TRUE( most == bound.GetPendingHandshakeCount() );
            }
        }
        PumpFor( 20 );
        ASSERT_TRUE( most == bound.GetPendingHandshakeCount() );

        // the channels of handshakes that ended make room for others
        for ( UInt32 i=0; i<20000 && bound.GetPendingHandshakeCount() > 0; i+=10 )
            PumpFor( 10 );
        ASSERT_TRUE( 0 == bound.GetPendingHandshakeCount() );
        ASSERT_TRUE( isBound.IsMet() );
        SendForward( link, most + 100 );
        PumpFor( 20 );
        ASSERT_TRUE( 1 == bound.GetPendingHandshakeCount() );

        link.Unlink();
        relayRecorder.links.clear();
        bound.Stop();
        relay.Stop();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    g_changer.Reset( 1 );
}

/*-------------------------------------------------------------------------*/

void
PerformDRNMalformedInputTests( int argc, char* argv[] )
{GUCEF_TRACE;

    bool named = argc < 2;
    for ( int i=1; i<argc; ++i )
        named = named || 0 == strcmp( argv[ i ], "malformed" );
    if ( !named )
        return;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.MalformedInput" );
    CChangingChannelRegistration registration;

    RunValueTests();
    RunFragmentTests();
    RunBulkTests();
    RunRelayPeerIdTests();

    GUCEF_TESTFW_TESTCASE( "Malformed: Everything that reads bytes of a peer takes them cut at every length, extended and changed at every byte" )
    try { RunReaderTests( 1 ); } catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: Handshakes with a changed message or packet end, the links that are there go on" )
    try { RunHandshakeTest( 1, 11 ); } catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: Every message of a session cut at every length, extended and changed at every byte: the memory stays bounded and the others go on" )
    try { RunReplayTest( 1, 21 ); } catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: Messages and packets changed on the way while everything is in use" )
    try { RunTrafficTest( 1500, 31 ); } catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: Changed messages to and from a relay, the members bound there stay reachable" )
    try { RunRelayTest( 3, 41 ); } catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Malformed: Changed messages of a member of a lockstep run, the others go on without it" )
    try { RunLockstepTest( 6, 51 ); } catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Malformed: The same with other seeds and many more changes" )
    try
    {
        RunReaderTests( 20 );
        for ( UInt32 seed=100; seed<103; ++seed )
        {
            RunHandshakeTest( 2, seed );
            RunReplayTest( 4, seed );
            RunTrafficTest( 10000, seed );
            RunRelayTest( 8, seed );
            RunLockstepTest( 12, seed );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
