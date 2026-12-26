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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNLossyChannel.h"
#include "TestDRNSessionTestAccess.h"
#include "TestDRNStandbyLinks.h"
#include "TestDRNTestUtils.h"

#include "TestDRNRelayOnly.h"

using namespace GUCEF;
using namespace DRNTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ASSERT_TRUE(t)   GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t)  GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )
#define ERRORHERE        GUCEF_TESTFW_ERRORHERE

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Plays the channel of a platform that has relays of its own: "platform", over the one in memory */
class CPlatformChannel : public CDRNLossyChannel
{
    public:

    static bool relayed;                                    /**< what the platform says of its links */
    static GUCEF::vector< DRN::CDRNEndpoint > connects;     /**< every endpoint a channel was told to connect to */

    CPlatformChannel( void ) : CDRNLossyChannel( "mem" ) {}
    explicit CPlatformChannel( const DRN::CIDRNChannelPtr& inner ) : CDRNLossyChannel( inner, CDRNLossySettings(), "mem" ) {}

    virtual bool Connect( const DRN::CDRNEndpoint& remote ) GUCEF_VIRTUAL_OVERRIDE
    {
        connects.push_back( remote );
        return CDRNLossyChannel::Connect( remote );
    }

    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "platform"; }
    virtual bool IsRelayed( void ) const GUCEF_VIRTUAL_OVERRIDE { return relayed; }
};

bool CPlatformChannel::relayed = true;
GUCEF::vector< DRN::CDRNEndpoint > CPlatformChannel::connects;

/*-------------------------------------------------------------------------*/

class CPlatformChannelListener : public CDRNLossyChannelListener
{
    public:

    CPlatformChannelListener( void ) : CDRNLossyChannelListener( "mem" ) {}

    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "platform"; }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CIDRNChannelListener::ChannelAcceptedEvent != eventid || GUCEF_NULL == eventdata )
            return;
        DRN::CIDRNChannelPtr channel( GUCEF_NEW CPlatformChannel( static_cast< DRN::CDRNChannelEventData* >( eventdata )->GetData() ) );
        DRN::CDRNChannelEventData channelData( channel );
        NotifyObservers( ChannelAcceptedEvent, &channelData );
    }
};

/*-------------------------------------------------------------------------*/

// a channel is destroyed by the factory it is from, so they outlive every node
static CORE::CTFactory< DRN::CIDRNChannel, CPlatformChannel, MT::CMutex > g_platformChannelFactory;
static CORE::CTFactory< DRN::CIDRNChannelListener, CPlatformChannelListener, MT::CMutex > g_platformListenerFactory;

/*-------------------------------------------------------------------------*/

/** The platform is there, and set to relay every link or not, as long as this object is */
class CPlatformScope
{
    public:

    explicit CPlatformScope( bool isAlwaysRelayed )
    {
        DRN::CDRNGlobal::Instance()->GetChannelFactory().RegisterConcreteFactory( "platform", &g_platformChannelFactory );
        DRN::CDRNGlobal::Instance()->GetChannelListenerFactory().RegisterConcreteFactory( "platform", &g_platformListenerFactory );
        CPlatformChannel::relayed = true;
        CPlatformChannel::connects.clear();
        DRN::CDRNNode::SetPlatformRelay( "platform", isAlwaysRelayed );
    }

    ~CPlatformScope()
    {
        DRN::CDRNNode::SetPlatformRelay( "platform", false );
        CPlatformChannel::connects.clear();
        DRN::CDRNGlobal::Instance()->GetChannelFactory().UnregisterConcreteFactory( "platform" );
        DRN::CDRNGlobal::Instance()->GetChannelListenerFactory().UnregisterConcreteFactory( "platform" );
    }

    private:

    CPlatformScope( const CPlatformScope& src );
    CPlatformScope& operator=( const CPlatformScope& src );
};

/*-------------------------------------------------------------------------*/

/** Nodes with a session each and relays they are bound at. Every node listens on udp, so there is an address to hide */
class CRelayGroup
{
    public:

    /** @param relayMinor the minor of the protocol that the relays speak */
    explicit CRelayGroup( DRN::TDRNTopology topology, UInt32 relayCount = 1, UInt8 relayMinor = DRN::DRN_PROTOCOL_VERSION_MINOR )
        : nodeSettings(), sessionSettings(), relays(), relayEndpoints(), nodes(), sessions(), direct(), platform()
    {
        nodeSettings.m_pulseIntervalMs = 1;
        nodeSettings.m_echoIntervalMs = 50;
        nodeSettings.m_linkTimeoutMs = 3000;
        sessionSettings.m_sessionName = "hide";
        sessionSettings.m_topology = topology;
        sessionSettings.m_leaderElection.m_enabled = true;
        sessionSettings.m_directLinkRetryMs = 50;
        sessionSettings.m_directLinkRetryMaxMs = 200;
        DRN::CDRNNodeSettings relaySettings = nodeSettings;
        relaySettings.m_relayEnabled = true;
        relaySettings.m_protocolMinor = relayMinor;
        for ( UInt32 i=0; i<relayCount; ++i )
        {
            DRN::CDRNNode* relay = GUCEF_NEW DRN::CDRNNode();
            relay->SetSettings( relaySettings );
            relays.push_back( relay );
            relay->Listen( LoopbackEndpoint( "udp", NextTestPort() ) );
            relayEndpoints.push_back( relay->GetPublishedEndpoints().Get( 0 ) );
        }
    }

    ~CRelayGroup()
    {
        for ( UInt32 i=0; i<nodes.size(); ++i )
        {
            nodes[ i ]->Stop();
            GUCEF_DELETE nodes[ i ];
        }
        for ( UInt32 i=0; i<relays.size(); ++i )
        {
            relays[ i ]->Stop();
            GUCEF_DELETE relays[ i ];
        }
    }

    /** A node that listens through the platform too, and is bound at no relay */
    bool AddPlatformNode( void )
    {
        platform.push_back( LoopbackEndpoint( "platform", NextTestPort() ) );
        return AddNode( false ) && nodes.back()->Listen( platform.back() );
    }

    /** How many endpoints a session knows of the member */
    UInt32 GetKnownEndpointCount( UInt32 index, UInt32 ofIndex )
    {
        DRN::TDRNSessionMemberInfoVector members;
        sessions[ index ]->GetMembers( members );
        for ( UInt32 n=0; n<members.size(); ++n )
            if ( members[ n ].m_peerId == sessions[ ofIndex ]->GetLocalPeerId() )
                return members[ n ].m_endpoints.GetCount();
        return 0;
    }

    /** Returns when the node is bound at every relay */
    bool AddNode( bool isBound = true )
    {
        DRN::CDRNNode* node = GUCEF_NEW DRN::CDRNNode();
        nodes.push_back( node );
        DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "udp", NextTestPort() );
        direct.push_back( endpoint );
        sessions.push_back( node->CreateSession() );
        return node->SetSettings( nodeSettings ) && node->Listen( endpoint ) && ( !isBound || Bind( *node ) );
    }

    bool Bind( DRN::CDRNNode& node )
    {
        for ( UInt32 i=0; i<relayEndpoints.size(); ++i )
            if ( !node.BindAtRelay( relayEndpoints[ i ], "hide" ) )
                return false;
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
        while ( node.GetRelayEndpoints().GetCount() < relayEndpoints.size() && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
        return node.GetRelayEndpoints().GetCount() == relayEndpoints.size();
    }

    bool Host( bool relayOnly )
    {
        DRN::CDRNSessionSettings settings = sessionSettings;
        settings.m_relayOnly = relayOnly;
        return sessions[ 0 ]->Host( settings );
    }

    bool Join( UInt32 index, bool relayOnly )
    {
        DRN::CDRNSessionSettings settings = sessionSettings;
        settings.m_relayOnly = relayOnly;
        // of a host that hides its address there is nothing else to give out
        DRN::CDRNEndpointList hidden = platform.empty() ? nodes[ 0 ]->GetRelayEndpoints() : DRN::CDRNEndpointList( platform[ 0 ] );
        if ( !sessions[ index ]->Join( sessions[ 0 ]->GetSettings().m_relayOnly ? hidden : nodes[ 0 ]->GetPublishedEndpoints(), settings ) )
            return false;
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
        while ( DRN::CDRNSession::SESSIONSTATE_JOINING == sessions[ index ]->GetState() && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
        return sessions[ index ]->IsActive();
    }

    bool IsLinked( UInt32 index, UInt32 otherIndex )
    {
        return DRN::CDRNSessionTestAccess::IsLinked( *sessions[ index ], sessions[ otherIndex ]->GetLocalPeerId() );
    }

    bool WaitUntilLinked( UInt32 timeoutInMs = 10000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        for (;;)
        {
            bool areLinked = true;
            for ( UInt32 i=0; i<sessions.size(); ++i )
                for ( UInt32 n=0; n<sessions.size(); ++n )
                    areLinked = areLinked && ( n == i || !sessions[ i ]->IsActive() || !sessions[ n ]->IsActive() || IsLinked( i, n ) );
            if ( areLinked )
                return true;
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            PumpFor( 1 );
        }
    }

    /** host:port of the listener of a node, as it would be in a text */
    CORE::CString GetAddressText( UInt32 index ) const
    {
        return direct[ index ].GetHost() + ":" + CORE::UInt32ToString( direct[ index ].GetPort() );
    }

    /** No session here knows an endpoint of the member that is not at a relay */
    bool IsAddressHidden( UInt32 index )
    {
        CORE::CString address = GetAddressText( index );
        for ( UInt32 i=0; i<sessions.size(); ++i )
        {
            DRN::TDRNSessionMemberInfoVector members;
            sessions[ i ]->GetMembers( members );
            for ( UInt32 n=0; n<members.size(); ++n )
            {
                if ( members[ n ].m_endpoints.ToString().HasSubstr( address, true ) >= 0 )
                    return false;
                for ( UInt32 e=0; members[ n ].m_peerId == sessions[ index ]->GetLocalPeerId() && e<members[ n ].m_endpoints.GetCount(); ++e )
                    if ( members[ n ].m_endpoints.Get( e ).GetChannelType() != DRN::CDRNEndpoint::ChannelTypeRelay && members[ n ].m_endpoints.Get( e ).GetChannelType() != "platform" )
                        return false;
            }
        }
        return true;
    }

    /** Every link of the node goes through a relay, or to one */
    bool HasOnlyRelayedLinks( UInt32 index )
    {
        DRN::TDRNPeerLinkVector links;
        nodes[ index ]->GetLinks( links );
        for ( UInt32 i=0; i<links.size(); ++i )
        {
            if ( links[ i ]->IsClosed() || links[ i ]->GetChannel().IsNULL() || links[ i ]->GetChannel()->IsRelayed() )
                continue;
            bool isToRelay = false;
            for ( UInt32 r=0; r<relayEndpoints.size(); ++r )
                isToRelay = isToRelay || ( links[ i ]->IsInitiator() && links[ i ]->GetRemoteEndpoint().GetAddress() == relayEndpoints[ r ].GetAddress() );
            if ( !isToRelay )
                return false;
        }
        return true;
    }

    DRN::CDRNNodeSettings nodeSettings;
    DRN::CDRNSessionSettings sessionSettings;
    GUCEF::vector< DRN::CDRNNode* > relays;
    GUCEF::vector< DRN::CDRNEndpoint > relayEndpoints;
    GUCEF::vector< DRN::CDRNNode* > nodes;
    GUCEF::vector< DRN::CDRNSession* > sessions;
    GUCEF::vector< DRN::CDRNEndpoint > direct;
    GUCEF::vector< DRN::CDRNEndpoint > platform;

    private:

    CRelayGroup( const CRelayGroup& src );
    CRelayGroup& operator=( const CRelayGroup& src );
};

/*-------------------------------------------------------------------------*/

/** Counts the application messages of a session */
class CMessageCounter : public CORE::CObserver
{
    public:

    UInt32 count;

    CMessageCounter( void ) : CORE::CObserver(), count( 0 ) {}
    virtual ~CMessageCounter() { SignalUpcomingObserverDestruction(); }

    void Listen( DRN::CDRNSession& session ) { SubscribeTo( &session, DRN::CDRNSession::AppMessageEvent ); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::AppMessageEvent == eventid )
            ++count;
    }
};

/*-------------------------------------------------------------------------*/

/** Counts what arrives at a port of loopback: a gateway or a STUN server nobody should ask */
class CPacketCounter : public CORE::CObserver
{
    public:

    UInt32 count;

    explicit CPacketCounter( UInt16 port ) : CORE::CObserver(), count( 0 ), m_port( port ), m_socket( false ) { SubscribeTo( &m_socket ); }
    virtual ~CPacketCounter() { UnsubscribeAllFromObserver(); m_socket.Close(); }

    bool Start( void ) { return m_socket.Open( COMCORE::CIPv4Address( "127.0.0.1", m_port ) ); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventId, CORE::CICloneable* /* eventData */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( COMCORE::CUDPSocket::UDPPacketsRecievedEvent == eventId )
            ++count;
    }

    private:

    UInt16 m_port;
    COMCORE::CUDPSocket m_socket;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const DRN::TDRNTopology Topologies[] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

/*-------------------------------------------------------------------------*/

/** Three members, the one at hiddenIndex links through relays only; then a fourth that reads every message it gets */
static void
TestAddressStaysHidden( DRN::TDRNTopology topology, UInt32 hiddenIndex, UInt32 relayCount, bool isElectionOn )
{GUCEF_TRACE;

    CRelayGroup group( topology, relayCount );
    group.sessionSettings.m_leaderElection.m_enabled = isElectionOn;
    for ( UInt32 i=0; i<3; ++i )
        REQUIRE_TRUE( group.AddNode() );
    REQUIRE_TRUE( group.Host( 0 == hiddenIndex ) );
    for ( UInt32 i=1; i<3; ++i )
        REQUIRE_TRUE( group.Join( i, i == hiddenIndex ) );
    bool isLinkedWithAll = isElectionOn || DRN::DRN_TOPOLOGY_PEER_TO_PEER == topology;
    ASSERT_TRUE( !isLinkedWithAll || group.WaitUntilLinked() );
    ASSERT_TRUE( group.IsAddressHidden( hiddenIndex ) );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( hiddenIndex ) );
    UInt32 other = 0 == hiddenIndex ? 1 : 0;
    ASSERT_FALSE( group.IsAddressHidden( other ) );
    // bound at every relay it was given, and the others are told of each
    for ( UInt32 i=0; i<3; ++i )
        ASSERT_TRUE( relayCount == group.GetKnownEndpointCount( i, hiddenIndex ) );
    // the leader knows; the others are told with the roster
    if ( isElectionOn )
        ASSERT_TRUE( group.sessions[ 0 ]->IsMemberRelayOnly( group.sessions[ hiddenIndex ]->GetLocalPeerId() ) );
    ASSERT_FALSE( group.sessions[ other ]->IsMemberRelayOnly( group.sessions[ other ]->GetLocalPeerId() ) );

    // nothing in any message, as text of any kind
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( 0 == hiddenIndex ? group.nodes[ 0 ]->GetRelayEndpoints() : group.nodes[ 0 ]->GetPublishedEndpoints(), "hide" ) );
    PumpFor( 1500 );
    ASSERT_FALSE( raw.HasHeard( group.GetAddressText( hiddenIndex ) ) );
    ASSERT_TRUE( raw.HasHeard( group.GetAddressText( other ) ) );
    ASSERT_TRUE( raw.HasHeard( "relay://" ) );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( hiddenIndex ) );
}

/*-------------------------------------------------------------------------*/

/** Who finds the node at its address does not learn which node it is: the CHALLENGE has its id and public key in the clear */
static void
TestNotFoundAtItsAddress( UInt32 hiddenIndex )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    REQUIRE_TRUE( group.AddNode() && group.AddNode() );
    REQUIRE_TRUE( group.Host( 0 == hiddenIndex ) && group.Join( 1, 1 == hiddenIndex ) );

    for ( UInt32 index=0; index<2; ++index )
    {
        CTestDRNRawMember raw;
        REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
        DRN::CDRNConnectorPtr connector = raw.node.Connect( DRN::CDRNEndpointList( group.direct[ index ] ) );
        DRN::TDRNPeerLinkVector links;
        raw.node.GetLinks( links );
        REQUIRE_TRUE( 1 == links.size() );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
        while ( !connector->IsDone() && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
        ASSERT_TRUE( connector->HasSucceeded() == ( index != hiddenIndex ) );
        ASSERT_TRUE( links[ 0 ]->GetRemoteNodeId().IsNULLOrEmpty() == ( index == hiddenIndex ) );
        ASSERT_TRUE( 0 == raw.recorder.refusedCount );
    }
    ASSERT_TRUE( 2 == group.sessions[ hiddenIndex ]->GetMemberCount() );

    // it can be found again once it does not hide
    group.sessions[ hiddenIndex ]->Leave();
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    ASSERT_FALSE( raw.Connect( DRN::CDRNEndpointList( group.direct[ hiddenIndex ] ) ).IsNULL() );
}

/*-------------------------------------------------------------------------*/

/** A link of a platform that turns out not to be relayed: a JOIN over it is answered as by a node without the session */
static void
TestNotFoundOverADirectLink( void )
{GUCEF_TRACE;

    CPlatformScope scope( true );
    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 0 );
    REQUIRE_TRUE( group.AddPlatformNode() && group.Host( true ) );
    CPlatformChannel::relayed = false;
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    DRN::CDRNPeerLinkPtr link = raw.Connect( DRN::CDRNEndpointList( group.platform[ 0 ] ) );
    REQUIRE_TRUE( !link.IsNULL() );
    CORE::CDynamicBuffer answers[ 3 ];
    const char* const names[] = { "hide", "hide", "none" };
    for ( UInt32 i=0; i<3; ++i )
    {
        size_t from = raw.recorder.messages.size();
        raw.SendJoin( *link.GetPointerAlways(), names[ i ], 0 == i ? 0 : 3, 0 == i ? 0 : DRN::DRN_JOIN_FLAG_MESH, "raw", CORE::CDynamicBuffer() );
        const CRecordedMessage* answer = raw.WaitForMessage( DRN::DRN_SESSION_JOINED, from );
        REQUIRE_TRUE( GUCEF_NULL != answer );
        answers[ i ] = answer->payload;
    }
    // but for the name of the session the same bytes
    ASSERT_TRUE( answers[ 0 ] == answers[ 1 ] );
    DRN::CDRNWireReader there( answers[ 0 ] );
    DRN::CDRNWireReader notThere( answers[ 2 ] );
    UInt32 result = 0;
    UInt32 otherResult = 0;
    CORE::CString reason;
    CORE::CString otherReason;
    ASSERT_TRUE( there.ReadVarUInt32( result ) && notThere.ReadVarUInt32( otherResult ) && there.ReadString( reason ) && notThere.ReadString( otherReason ) );
    ASSERT_TRUE( DRN::DRN_JOIN_NO_SUCH_SESSION == result && result == otherResult );
    ASSERT_TRUE( "no session \"hide\" here" == reason && "no session \"none\" here" == otherReason );
    ASSERT_TRUE( 1 == group.sessions[ 0 ]->GetMemberCount() );
}

/*-------------------------------------------------------------------------*/

/** A host passes on relay endpoints only of a member that hides, whatever it was told since of where the member is */
static void
TestMemberListOfTheHost( void )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( group.AddNode() && group.AddNode() );
    REQUIRE_TRUE( group.Host( false ) && group.Join( 1, true ) );
    group.sessions[ 0 ]->GetLinkToMember( 2 )->Close();
    PumpFor( 300 );
    DRN::CDRNEndpointList told( group.direct[ 1 ] );
    told.Add( group.nodes[ 1 ]->GetRelayEndpoints().Get( 0 ) );
    {
        MT::CScopeMutex lock( group.nodes[ 0 ]->GetLock() );
        REQUIRE_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( *group.sessions[ 0 ] ).ConnectTo( 2, told ) );
    }
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( group.nodes[ 0 ]->GetPublishedEndpoints(), "hide" ) );
    PumpFor( 1500 );
    ASSERT_TRUE( raw.HasHeard( "relay://" ) );
    ASSERT_FALSE( raw.HasHeard( group.GetAddressText( 1 ) ) );
}

/*-------------------------------------------------------------------------*/

/** A member names a machine of its own as the relay, to learn who connects to it */
static void
TestRelayOfAnotherMember( bool isPolicyForAll )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    group.nodeSettings.m_securityPolicy.m_relayOnly = isPolicyForAll;
    group.sessionSettings.m_securityPolicy.m_relayOnly = isPolicyForAll;
    REQUIRE_TRUE( group.AddNode() && group.Host( false ) );

    UInt16 trapPort = NextTestPort();
    CPacketCounter trap( trapPort );
    REQUIRE_TRUE( trap.Start() );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    CORE::CString key = group.relayEndpoints[ 0 ].GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
    REQUIRE_TRUE( !key.IsNULLOrEmpty() );
    CORE::CString address = "127.0.0.1:" + CORE::UInt32ToString( trapPort );
    raw.endpoints.FromString( "relay://" + address + "/hide/7?via=udp;relay://" + address + "/hide/8?via=udp&relayKey=" + key + ";udp://" + address );
    REQUIRE_TRUE( raw.JoinSession( group.nodes[ 0 ]->GetRelayEndpoints(), "hide" ) );

    REQUIRE_TRUE( group.AddNode( true ) && group.Join( 1, !isPolicyForAll ) );
    PumpFor( 1000 );
    ASSERT_TRUE( 0 == trap.count );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( 1 ) );
    ASSERT_TRUE( 3 == group.sessions[ 1 ]->GetMemberCount() );

    // a host whose relay is another one is not joined through that
    CRelayGroup elsewhere( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    REQUIRE_TRUE( elsewhere.AddNode() && elsewhere.Host( false ) );
    DRN::CDRNSessionSettings settings = group.sessionSettings;
    settings.m_relayOnly = true;
    REQUIRE_TRUE( group.AddNode() );
    if ( group.sessions[ 2 ]->Join( elsewhere.nodes[ 0 ]->GetPublishedEndpoints(), settings ) )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 3000;
        while ( DRN::CDRNSession::SESSIONSTATE_JOINING == group.sessions[ 2 ]->GetState() && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
    }
    ASSERT_FALSE( group.sessions[ 2 ]->IsActive() );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( 2 ) );
    ASSERT_TRUE( 1 == elsewhere.sessions[ 0 ]->GetMemberCount() );
}

/*-------------------------------------------------------------------------*/

static void
TestWhenItIsRefused( void )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER );
    REQUIRE_TRUE( group.AddNode() );
    group.sessionSettings.m_allowRelayOnlyMembers = false;
    REQUIRE_TRUE( group.Host( false ) );

    // no relay to go through: said at once, not ignored
    REQUIRE_TRUE( group.AddNode( false ) );
    CORE::CString whyNot;
    DRN::CDRNSessionSettings settings = group.sessionSettings;
    settings.m_relayOnly = true;
    ASSERT_FALSE( DRN::CDRNSessionTestAccess::GetMeshLinks( *group.sessions[ 1 ] ).CanHonourSettings( settings, whyNot ) );
    ASSERT_FALSE( whyNot.IsNULLOrEmpty() );
    ASSERT_FALSE( group.sessions[ 1 ]->Join( group.nodes[ 0 ]->GetPublishedEndpoints(), settings ) );
    settings.m_sessionName = "own";
    ASSERT_FALSE( group.sessions[ 1 ]->Host( settings ) );

    // the relay is this node itself: whoever goes there knows its address
    DRN::CDRNNodeSettings relaySettings = group.nodeSettings;
    relaySettings.m_relayEnabled = true;
    DRN::CDRNNode own;
    REQUIRE_TRUE( own.SetSettings( relaySettings ) && own.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
    REQUIRE_TRUE( own.BindAtRelay( own.GetPublishedEndpoints().Get( 0 ), "own" ) );
    ASSERT_FALSE( own.HasOwnRelay() );
    ASSERT_FALSE( own.CreateSession()->Host( settings ) );
    own.Stop();

    // the session takes none, and takes the same one when it does not hide
    REQUIRE_TRUE( group.Bind( *group.nodes[ 1 ] ) );
    ASSERT_FALSE( group.Join( 1, true ) );
    ASSERT_TRUE( 1 == group.sessions[ 0 ]->GetMemberCount() );
    ASSERT_TRUE( group.Join( 1, false ) );
}

/*-------------------------------------------------------------------------*/

static void
TestOlderHost( void )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    group.sessionSettings.m_leaderElection.m_enabled = false;
    group.nodeSettings.m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LOCKSTEP;
    REQUIRE_TRUE( group.AddNode() );
    group.nodeSettings.m_protocolMinor = DRN::DRN_PROTOCOL_VERSION_MINOR;
    REQUIRE_TRUE( group.AddNode() && group.AddNode() );
    REQUIRE_TRUE( group.Host( false ) && group.Join( 1, true ) && group.Join( 2, false ) );
    ASSERT_TRUE( group.WaitUntilLinked() );
    ASSERT_TRUE( group.IsAddressHidden( 1 ) && group.HasOnlyRelayedLinks( 1 ) );
}

/*-------------------------------------------------------------------------*/

/** The relay, the host and two members, each with or without the features of a link: the links over the relay are made and carry messages */
static void
TestMinorsAtARelay( void )
{GUCEF_TRACE;

    static const UInt8 Without = DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
    static const UInt8 With = DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES;
    static const UInt8 Minors[][ 4 ] = { { With, Without, With, With }, { With, With, Without, With }, { With, With, With, With }, { Without, With, With, Without }, { Without, Without, With, With } };
    for ( UInt32 i=0; i<5; ++i )
    {
        CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 1, Minors[ i ][ 0 ] );
        for ( UInt32 n=0; n<3; ++n )
        {
            group.nodeSettings.m_protocolMinor = Minors[ i ][ n + 1 ];
            REQUIRE_TRUE( group.AddNode() );
        }
        REQUIRE_TRUE( group.Host( true ) && group.Join( 1, true ) && group.Join( 2, true ) );
        ASSERT_TRUE( group.WaitUntilLinked() );
        CMessageCounter counters[ 3 ];
        for ( UInt32 n=0; n<3; ++n )
        {
            ASSERT_TRUE( group.HasOnlyRelayedLinks( n ) );
            counters[ n ].Listen( *group.sessions[ n ] );
        }
        CORE::CDynamicBuffer data( 700, true );
        data.SetDataSize( 700 );
        memset( data.GetBufferPtr(), 7, 700 );
        for ( UInt32 n=0; n<300; ++n )
            for ( UInt32 from=0; from<3; ++from )
                ASSERT_TRUE( group.sessions[ from ]->SendAppMessage( 0, 0 == n % 2 ? DRN::DRN_LANE_RELIABLE_ORDERED : DRN::DRN_LANE_RELIABLE_UNORDERED, data ) );
        for ( UInt32 n=0; n<3; ++n )
            ASSERT_TRUE( PumpUntil( counters[ n ].count, 600, 20000 ) );
    }
}

/*-------------------------------------------------------------------------*/

/** A member that did not bind yet when it joined */
static void
TestBoundAfterTheJoin( void )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER );
    REQUIRE_TRUE( group.AddNode( false ) && group.Host( false ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( DRN::CDRNEndpointList( group.direct[ 0 ] ), "hide" ) );
    PumpFor( 1200 );
    ASSERT_FALSE( raw.HasHeard( "relay://" ) );
    REQUIRE_TRUE( group.Bind( *group.nodes[ 0 ] ) );
    const CRecordedMessage* message = raw.WaitForMessage( DRN::DRN_SESSION_CONTACT );
    REQUIRE_TRUE( GUCEF_NULL != message );
    DRN::CDRNWireReader reader( message->payload );
    DRN::CDRNMemberContact contact;
    ASSERT_TRUE( contact.Read( reader ) && 1 == contact.m_peerId );
    ASSERT_TRUE( contact.m_endpoints.HasSubstr( "relay://", true ) >= 0 );
    DRN::TDRNSessionMemberInfoVector members;
    group.sessions[ 0 ]->GetMembers( members );
    ASSERT_TRUE( members[ 0 ].m_endpoints.ToString() == contact.m_endpoints );
}

/*-------------------------------------------------------------------------*/

static void
TestEndRelayOnly( void )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER );
    REQUIRE_TRUE( group.AddNode() && group.AddNode() && group.AddNode() );
    REQUIRE_TRUE( group.Host( false ) && group.Join( 1, true ) && group.Join( 2, false ) );
    REQUIRE_TRUE( group.WaitUntilLinked() );
    ASSERT_FALSE( group.sessions[ 1 ]->EndRelayOnly() );
    ASSERT_FALSE( group.sessions[ 0 ]->EndRelayOnly() );

    // the only relay goes: the others are linked directly, the hidden one has nobody
    group.relays[ 0 ]->Stop();
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 15000;
    while ( ( group.IsLinked( 1, 0 ) || group.IsLinked( 1, 2 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    REQUIRE_TRUE( !group.IsLinked( 1, 0 ) && !group.IsLinked( 1, 2 ) );
    REQUIRE_TRUE( group.sessions[ 1 ]->IsActive() && group.sessions[ 0 ]->IsActive() );
    PumpFor( 1000 );
    // never by itself
    ASSERT_FALSE( group.IsLinked( 1, 0 ) || group.IsLinked( 1, 2 ) );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( 1 ) && group.IsAddressHidden( 1 ) );
    ASSERT_TRUE( group.IsLinked( 0, 2 ) );

    ASSERT_TRUE( group.sessions[ 1 ]->EndRelayOnly() );
    ASSERT_FALSE( group.sessions[ 1 ]->EndRelayOnly() );
    ASSERT_FALSE( group.sessions[ 1 ]->GetSettings().m_relayOnly );
    ASSERT_TRUE( group.WaitUntilLinked() );
    ASSERT_TRUE( 3 == group.sessions[ 0 ]->GetMemberCount() && 3 == group.sessions[ 1 ]->GetMemberCount() );
    ASSERT_FALSE( group.HasOnlyRelayedLinks( 1 ) );
}

/*-------------------------------------------------------------------------*/

/** Members that reach each other through a platform with relays of its own, and are bound at no relay */
static void
TestPlatform( DRN::TDRNTopology topology, UInt32 hiddenIndex )
{GUCEF_TRACE;

    CPlatformScope scope( true );
    CRelayGroup group( topology, 0 );
    for ( UInt32 i=0; i<3; ++i )
        REQUIRE_TRUE( group.AddPlatformNode() );
    REQUIRE_TRUE( group.Host( 0 == hiddenIndex ) );
    for ( UInt32 i=1; i<3; ++i )
        REQUIRE_TRUE( group.Join( i, i == hiddenIndex ) );
    ASSERT_TRUE( group.WaitUntilLinked() );
    ASSERT_TRUE( group.IsAddressHidden( hiddenIndex ) );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( hiddenIndex ) );
    for ( UInt32 i=0; i<3; ++i )
        ASSERT_TRUE( 1 == group.GetKnownEndpointCount( i, hiddenIndex ) );
    UInt32 other = 0 == hiddenIndex ? 1 : 0;
    ASSERT_FALSE( group.IsAddressHidden( other ) );
    ASSERT_TRUE( group.sessions[ 0 ]->IsMemberRelayOnly( group.sessions[ hiddenIndex ]->GetLocalPeerId() ) );
}

/*-------------------------------------------------------------------------*/

/** The endpoints of others can have parameters that turn off the relays of the platform */
static void
TestParametersForThePlatform( void )
{GUCEF_TRACE;

    CPlatformScope scope( true );
    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 0 );
    REQUIRE_TRUE( group.AddPlatformNode() && group.AddPlatformNode() && group.Host( false ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) && raw.Listen( "platform" ) );
    raw.endpoints.FromString( raw.endpoints.Get( 0 ).ToString() + "?relay=none" );
    REQUIRE_TRUE( raw.JoinSession( DRN::CDRNEndpointList( group.direct[ 0 ] ), "hide" ) );

    CPlatformChannel::connects.clear();
    DRN::CDRNSessionSettings settings = group.sessionSettings;
    settings.m_relayOnly = true;
    DRN::CDRNEndpointList host;
    host.FromString( group.platform[ 0 ].ToString() + "?relay=none&key=" + group.nodes[ 0 ]->GetPublicKeyString() );
    REQUIRE_TRUE( group.sessions[ 1 ]->Join( host, settings ) );
    PumpFor( 1500 );
    ASSERT_TRUE( group.sessions[ 1 ]->IsActive() );
    bool isRawTried = false;
    REQUIRE_TRUE( !CPlatformChannel::connects.empty() );
    for ( UInt32 i=0; i<CPlatformChannel::connects.size(); ++i )
    {
        ASSERT_FALSE( CPlatformChannel::connects[ i ].GetParams().HasKey( "relay" ) );
        isRawTried = isRawTried || CPlatformChannel::connects[ i ].GetAddress() == raw.endpoints.Get( 0 ).GetAddress();
    }
    ASSERT_TRUE( CPlatformChannel::connects[ 0 ].GetParams().HasKey( "key" ) );
    ASSERT_TRUE( isRawTried );
    ASSERT_FALSE( raw.HasHeard( group.GetAddressText( 1 ) ) );
    ASSERT_TRUE( raw.HasHeard( "platform://" ) );
}

/*-------------------------------------------------------------------------*/

/** A platform that is not told to relay every link shows the address */
static void
TestPlatformWithoutRelays( void )
{GUCEF_TRACE;

    const char* const addressTypes[] = { "udp", "tcp", "websocket", "relay", "UDP", "" };
    for ( UInt32 i=0; i<6; ++i )
    {
        ASSERT_FALSE( DRN::CDRNNode::SetPlatformRelay( addressTypes[ i ], true ) );
        ASSERT_FALSE( DRN::CDRNNode::IsAlwaysRelayed( addressTypes[ i ] ) || DRN::CDRNNode::IsPlatformRelay( addressTypes[ i ] ) );
    }
    ASSERT_FALSE( DRN::CDRNNode::IsAlwaysRelayed( "unknown" ) || DRN::CDRNNode::IsPlatformRelay( "unknown" ) );

    CPlatformScope scope( false );
    ASSERT_TRUE( DRN::CDRNNode::IsPlatformRelay( "platform" ) );
    ASSERT_FALSE( DRN::CDRNNode::IsAlwaysRelayed( "platform" ) || DRN::CDRNNode::HasAlwaysRelayedPlatform() );
    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 0 );
    REQUIRE_TRUE( group.AddPlatformNode() && group.AddPlatformNode() );
    ASSERT_FALSE( group.Host( true ) );
    REQUIRE_TRUE( group.Host( false ) );
    ASSERT_FALSE( group.Join( 1, true ) );
    ASSERT_TRUE( CPlatformChannel::connects.empty() );
    group.sessions[ 0 ]->Leave();

    // a link the platform made directly all the same is refused by who hides
    ASSERT_TRUE( DRN::CDRNNode::SetPlatformRelay( "Platform", true ) );
    REQUIRE_TRUE( group.Host( true ) );
    CPlatformChannel::relayed = false;
    ASSERT_FALSE( group.Join( 1, false ) );
    ASSERT_TRUE( 1 == group.sessions[ 0 ]->GetMemberCount() );
    CPlatformChannel::relayed = true;
    ASSERT_TRUE( group.Join( 1, false ) );

    // said again during the session that it does not relay: no new link
    DRN::CDRNNode::SetPlatformRelay( "platform", false );
    size_t before = CPlatformChannel::connects.size();
    DRN::CDRNConnectorPtr connector = group.nodes[ 0 ]->Connect( DRN::CDRNEndpointList( group.platform[ 1 ] ) );
    PumpFor( 200 );
    ASSERT_FALSE( connector->HasSucceeded() );
    ASSERT_TRUE( before == CPlatformChannel::connects.size() );
}

/*-------------------------------------------------------------------------*/

static void
TestReachability( void )
{GUCEF_TRACE;

    CRelayGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 2 );
    REQUIRE_TRUE( group.AddNode( false ) );
    DRN::CDRNNode& node = *group.nodes[ 0 ];
    UInt16 gatewayPort = NextTestPort();
    UInt16 stunPort = NextTestPort();
    CPacketCounter gateway( gatewayPort );
    CPacketCounter stunServer( stunPort );
    REQUIRE_TRUE( gateway.Start() && stunServer.Start() );

    DRN::CDRNReachabilitySettings settings;
    CORE::CDataNode mapperConfig;
    mapperConfig.SetAttribute( "gateway", "127.0.0.1:" + CORE::UInt32ToString( gatewayPort ) );
    mapperConfig.SetAttribute( "usePcp", false );
    settings.AddPortMapper( "natpmp", mapperConfig );
    settings.m_stunServers.push_back( "127.0.0.1:" + CORE::UInt32ToString( stunPort ) );
    settings.m_relays.Add( group.relayEndpoints[ 0 ] );
    settings.m_relays.Add( group.relayEndpoints[ 1 ] );
    settings.m_relayRealm = "hide";
    settings.relayOnly = true;
    CORE::CDataNode settingsNode;
    ASSERT_TRUE( settings.SaveConfig( settingsNode ) );
    DRN::CDRNReachabilitySettings loaded;
    ASSERT_FALSE( loaded.relayOnly );
    ASSERT_TRUE( loaded.LoadConfig( settingsNode ) && loaded.relayOnly );

    {
        DRN::CDRNReachabilityManager manager( node );
        ASSERT_TRUE( manager.Start( loaded ) );
        // not the listener either while no relay is bound
        ASSERT_TRUE( node.GetPublishedEndpoints().IsEmpty() && manager.GetEndpoints().IsEmpty() );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
        while ( !manager.IsComplete() && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
        ASSERT_TRUE( manager.IsComplete() );
        PumpFor( 300 );
        ASSERT_TRUE( 0 == gateway.count && 0 == stunServer.count );
        // at every relay
        REQUIRE_TRUE( 2 == manager.GetEndpoints().GetCount() );
        for ( UInt32 i=0; i<2; ++i )
        {
            ASSERT_TRUE( DRN::CDRNEndpoint::ChannelTypeRelay == manager.GetEndpoints().Get( i ).GetChannelType() );
            ASSERT_TRUE( node.IsBoundAtRelay( group.relayEndpoints[ i ], "hide" ) );
        }
        ASSERT_TRUE( 2 == node.GetPublishedEndpoints().GetCount() );
        // and through a platform that relays every link, as nothing but its user
        CPlatformScope platform( true );
        DRN::CDRNEndpoint listening = LoopbackEndpoint( "platform", NextTestPort(), "?relay=allow" );
        REQUIRE_TRUE( node.Listen( listening ) );
        ASSERT_TRUE( 3 == manager.GetEndpoints().GetCount() );
        ASSERT_TRUE( manager.GetEndpoints().ToString().HasSubstr( listening.GetAddress(), true ) >= 0 );
        ASSERT_TRUE( manager.GetEndpoints().ToString().HasSubstr( "relay=allow", true ) < 0 );
        DRN::CDRNNode::SetPlatformRelay( "platform", false );
        ASSERT_TRUE( 2 == manager.GetEndpoints().GetCount() );
    }
    ASSERT_TRUE( node.GetPublishedEndpoints().ToString().HasSubstr( group.GetAddressText( 0 ), true ) < 0 );

    // without the setting both are asked, and the listener is in the list
    loaded.relayOnly = false;
    DRN::CDRNReachabilityManager manager( node );
    ASSERT_TRUE( manager.Start( loaded ) );
    ASSERT_TRUE( PumpUntil( gateway.count, 1 ) && PumpUntil( stunServer.count, 1 ) );
    ASSERT_TRUE( node.GetPublishedEndpoints().ToString().HasSubstr( group.GetAddressText( 0 ), true ) >= 0 );
}

/*-------------------------------------------------------------------------*/

/** The relay a hidden member and another one link through stops, and the other one has no token for the one that is left:
 *  they go on through the third member, and the address stays hidden */
static void
TestReconnectThroughMember( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CRelayGroup group( topology, 2 );
    group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
    group.sessionSettings.m_leaderElection.m_askAfterMs = 60000;
    DRN::CDRNNodeSettings closed = group.relays[ 1 ]->GetSettings();
    closed.m_relayToken = "for-two";
    REQUIRE_TRUE( group.relays[ 1 ]->SetSettings( closed ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        group.nodeSettings.m_relayToken = 0 == i ? "" : "for-two";
        REQUIRE_TRUE( group.AddNode( false ) );
        UInt32 bindings = 0;
        for ( UInt32 n=0; n<2; ++n )
        {
            // the host at the open one, the hidden member at both, the third one at the one that asks for the token
            if ( ( 0 == i && 1 == n ) || ( 2 == i && 0 == n ) )
                continue;
            REQUIRE_TRUE( group.nodes[ i ]->BindAtRelay( group.relayEndpoints[ n ], "hide" ) );
            ++bindings;
        }
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
        while ( group.nodes[ i ]->GetRelayEndpoints().GetCount() < bindings && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
        REQUIRE_TRUE( group.nodes[ i ]->GetRelayEndpoints().GetCount() == bindings );
    }
    REQUIRE_TRUE( group.Host( false ) && group.Join( 1, true ) && group.Join( 2, false ) );
    REQUIRE_TRUE( group.WaitUntilLinked() );
    ASSERT_TRUE( GUCEF_NULL == group.nodes[ 2 ]->GetRelayService() );

    group.relays[ 0 ]->Stop();
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 15000;
    while ( group.IsLinked( 0, 1 ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    ASSERT_FALSE( group.IsLinked( 0, 1 ) );
    ASSERT_TRUE( group.WaitUntilLinked( 20000 ) );
    ASSERT_TRUE( GUCEF_NULL != group.nodes[ 2 ]->GetRelayService() );
    PumpFor( 1000 );
    ASSERT_TRUE( group.IsLinked( 0, 1 ) && group.IsLinked( 1, 0 ) );
    ASSERT_TRUE( 3 == group.sessions[ 0 ]->GetMemberCount() );
    ASSERT_TRUE( group.HasOnlyRelayedLinks( 1 ) );
    ASSERT_TRUE( group.IsAddressHidden( 1 ) );
}

/*-------------------------------------------------------------------------*/

void
PerformDRNRelayOnlyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.RelayOnly" );
    REQUIRE_TRUE( EnsureCryptoCodecPluginLoaded() );

    GUCEF_TESTFW_TESTCASE( "RelayOnly: No endpoint, list or message has the address of a member that hides it" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestAddressStaysHidden( Topologies[ i ], 1, 1, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: The host hides its address too" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestAddressStaysHidden( Topologies[ i ], 0, 1, true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: With two relays, and without an election" )
    try
    {
        TestAddressStaysHidden( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 1, 2, true );
        TestAddressStaysHidden( DRN::DRN_TOPOLOGY_PEER_TO_PEER, 1, 1, false );
        TestAddressStaysHidden( DRN::DRN_TOPOLOGY_CLIENT_SERVER, 1, 1, false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: Who finds the node at its address does not learn which node it is" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestNotFoundAtItsAddress( i );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: A JOIN over a link that is not relayed gets the answer of a node without the session" )
    try
    {
        TestNotFoundOverADirectLink();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: The list of the host has no address of a member that hides it" )
    try
    {
        TestMemberListOfTheHost();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: A relay another member names is not used" )
    try
    {
        TestRelayOfAnotherMember( false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: Nor when the policy has everybody link through relays" )
    try
    {
        TestRelayOfAnotherMember( true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: Refused without a relay, and by a session that does not take it" )
    try
    {
        TestWhenItIsRefused();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: Links over a relay carry messages whether the relay and the ends have the features of a link or not" )
    try
    {
        TestMinorsAtARelay();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: The address stays hidden with an older host" )
    try
    {
        TestOlderHost();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: Others are told of a relay bound after the join" )
    try
    {
        TestBoundAfterTheJoin();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: It ends only by a call, and only without contact with anybody" )
    try
    {
        TestEndRelayOnly();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: Through a platform with relays of its own" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            for ( UInt32 hiddenIndex=0; hiddenIndex<2; ++hiddenIndex )
                TestPlatform( Topologies[ i ], hiddenIndex );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayOnly: No endpoint of others turns off the relays of the platform" )
    try
    {
        TestParametersForThePlatform();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: Refused through a platform that is not set to relay every link" )
    try
    {
        TestPlatformWithoutRelays();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: Reconnects through another member, its address stays hidden" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestReconnectThroughMember( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayOnly: The reachability manager asks no gateway and no STUN server" )
    try
    {
        TestReachability();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
