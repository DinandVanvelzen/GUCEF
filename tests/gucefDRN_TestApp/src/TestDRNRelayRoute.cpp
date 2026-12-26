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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNTestUtils.h"
#include "TestDRNLossyChannel.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNAllocationCounter.h"
#include "TestDRNRelayRoute.h"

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

static const char* const TestRealm = "match";
static const UInt32 NumberOpcode = 91;

/*-------------------------------------------------------------------------*/

/** A route with the time of its own, stepped by 100 ms */
class CRouteClock
{
    public:

    DRN::CDRNRelayRoute route;
    UInt64 nowMs;
    UInt32 changes;
    bool onlyFailures;

    CRouteClock( void ) : route(), nowMs( 1000 ), changes( 0 ), onlyFailures( false ) {}

    UInt32 Step( void )
    {
        UInt32 pathId = 0;
        if ( route.Update( nowMs, onlyFailures, pathId ) )
            ++changes;
        nowMs += 100;
        return pathId;
    }

    /** Until so much time passed; the choice after it */
    UInt32 Run( UInt32 durationMs )
    {
        UInt32 pathId = route.GetPath();
        for ( UInt32 passed=0; passed<durationMs; passed+=100 )
            pathId = Step();
        return pathId;
    }

    /** In ms, with enough samples */
    void Path( UInt32 pathId, UInt32 ownPing, UInt32 otherPing, bool isUsable = true )
    {
        route.SetPath( pathId, ownPing * 1000, otherPing * 1000, 8, isUsable );
    }
};

/*-------------------------------------------------------------------------*/

/** Numbered messages from one end of a link to the other: what is lost, doubled or out of order shows */
class CNumberedStream : public CORE::CObserver
{
    public:

    UInt32 sent;
    UInt32 received;
    UInt32 wrong;
    UInt64 lastArrival;
    UInt64 longestGap;      /**< in microseconds between two arrivals */

    CNumberedStream( const DRN::CDRNPeerLinkPtr& from, const DRN::CDRNPeerLinkPtr& to )
        : CORE::CObserver(), sent( 0 ), received( 0 ), wrong( 0 ), lastArrival( DRN::CDRNClock::NowInMicroseconds() ), longestGap( 0 ), m_from( from ), m_to( to )
    {
        SubscribeTo( m_to.GetPointerAlways(), DRN::CDRNPeerLink::MessageReceivedEvent );
    }

    virtual ~CNumberedStream() { UnsubscribeAllFromObserver(); SignalUpcomingObserverDestruction(); }

    void LogLinks( void ) const
    {
        const DRN::CDRNPeerLinkPtr* ends[ 2 ] = { &m_from, &m_to };
        for ( UInt32 i=0; i<2; ++i )
        {
            const DRN::CDRNLinkStats& stats = (*ends[ i ])->GetStats();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, ( 0 == i ? "The sending end: " : "The receiving end: " ) << (*ends[ i ])->GetRemoteEndpoint().ToString() << ", not acknowledged " <<
                (*ends[ i ])->GetUnackedCount() << ", packets sent " << stats.m_packetsSent << ", received " << stats.m_packetsReceived << ", acknowledged " << stats.m_packetsAcked <<
                ", lost " << stats.m_packetsLost << ", twice " << stats.m_duplicatePackets << ", too old " << stats.m_tooOldPackets << ", over a limit " << stats.m_rateLimitedPackets <<
                ", beyond the window " << stats.m_windowRefusedPackets << ", messages again " << stats.m_messagesResent );
        }
    }

    bool Send( void )
    {
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( sent + 1 );
        if ( !m_from->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, NumberOpcode, payload.GetConstBufferPtr(), writer.GetOffset() ) )
            return false;
        ++sent;
        return true;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNPeerLink::MessageReceivedEvent != eventid || GUCEF_NULL == eventdata )
            return;
        const DRN::CDRNLinkMessage& message = static_cast< DRN::CDRNLinkMessageEventData* >( eventdata )->GetData();
        if ( DRN::DRN_MSGCLASS_APP != message.m_msgClass || NumberOpcode != message.m_opcode )
            return;
        DRN::CDRNWireReader reader( message.m_payload );
        UInt32 number = 0;
        if ( !reader.ReadVarUInt32( number ) || received + 1 != number )
            ++wrong;
        ++received;
        UInt64 now = DRN::CDRNClock::NowInMicroseconds();
        if ( now - lastArrival > longestGap )
            longestGap = now - lastArrival;
        lastArrival = now;
    }

    private:

    DRN::CDRNPeerLinkPtr m_from;
    DRN::CDRNPeerLinkPtr m_to;
};

/*-------------------------------------------------------------------------*/

/** For relays that all members reach at the same address */
static const UInt32 NoDelays[ 3 ] = { 0, 0, 0 };

/** Relays on loopback, each with a listener per member, so that each member has a delay of its own to each relay */
class CRelayNet
{
    public:

    static const UInt32 MaxRelays = 3;
    static const UInt32 MaxMembers = 3;

    DRN::CDRNNodeSettings memberSettings;
    DRN::CDRNNodeSettings relaySettings;
    DRN::CDRNNode* relays[ MaxRelays ];
    DRN::CDRNNode* members[ MaxMembers ];
    CLinkRecorder* recorders[ MaxMembers ];
    DRN::CDRNEndpoint relayEndpoints[ MaxRelays ][ MaxMembers ];
    UInt16 memberPorts[ MaxMembers ];

    CRelayNet( void )
    {
        memberSettings.m_echoIntervalMs = 25;
        memberSettings.m_pulseIntervalMs = 1;
        memberSettings.m_connectTimeoutMs = 1000;
        memberSettings.m_relayRoute.m_checkIntervalMs = 200;
        relaySettings = memberSettings;
        relaySettings.m_relayEnabled = true;
        for ( UInt32 i=0; i<MaxRelays; ++i )
            relays[ i ] = GUCEF_NULL;
        for ( UInt32 i=0; i<MaxMembers; ++i )
        {
            members[ i ] = GUCEF_NULL;
            recorders[ i ] = GUCEF_NULL;
            memberPorts[ i ] = 0;
        }
    }

    ~CRelayNet()
    {
        CDRNLossyChannel::ClearBlocked();
        for ( UInt32 i=0; i<MaxMembers; ++i )
        {
            GUCEF_DELETE recorders[ i ];
            if ( GUCEF_NULL != members[ i ] )
                members[ i ]->Stop();
            GUCEF_DELETE members[ i ];
        }
        for ( UInt32 i=0; i<MaxRelays; ++i )
            StopRelay( i );
    }

    /** delays: one way in ms from the relay to each member, NoDelays for one listener; a relay that ran before listens where it did */
    bool StartRelay( UInt32 index, const UInt32 ( &delays )[ MaxMembers ] )
    {
        relays[ index ] = GUCEF_NEW DRN::CDRNNode();
        relaySettings.m_nodeId = DRN::CDRNNodeSettings().m_nodeId;
        if ( !relays[ index ]->SetSettings( relaySettings ) )
            return false;
        bool isOneForAll = &delays == &NoDelays;
        for ( UInt32 i=0; i<MaxMembers; ++i )
        {
            if ( isOneForAll && i > 0 )
            {
                relayEndpoints[ index ][ i ] = relayEndpoints[ index ][ 0 ];
                continue;
            }
            UInt16 port = 0 != relayEndpoints[ index ][ i ].GetPort() ? relayEndpoints[ index ][ i ].GetPort() : NextTestPort();
            relayEndpoints[ index ][ i ] = LoopbackEndpoint( "lossy-udp", port );
            CORE::CString params;
            if ( 0 != delays[ i ] )
                params = "?delay=" + CORE::UInt32ToString( delays[ i ] );
            if ( !relays[ index ]->Listen( LoopbackEndpoint( "lossy-udp", port, params ) ) )
                return false;
        }
        return true;
    }

    void StopRelay( UInt32 index )
    {
        if ( GUCEF_NULL != relays[ index ] )
            relays[ index ]->Stop();
        GUCEF_DELETE relays[ index ];
        relays[ index ] = GUCEF_NULL;
    }

    bool StartMember( UInt32 index )
    {
        members[ index ] = GUCEF_NEW DRN::CDRNNode();
        recorders[ index ] = GUCEF_NEW CLinkRecorder();
        memberPorts[ index ] = NextTestPort();
        // the copies of one settings object share the id of the node
        memberSettings.m_nodeId = DRN::CDRNNodeSettings().m_nodeId;
        if ( !members[ index ]->SetSettings( memberSettings ) || !members[ index ]->Listen( LoopbackEndpoint( "lossy-udp", memberPorts[ index ] ) ) )
            return false;
        recorders[ index ]->WatchNode( *members[ index ] );
        return true;
    }

    /** What the member binds at: with the key of the relay the ends know that two addresses are one relay */
    DRN::CDRNEndpoint GetRelayFor( UInt32 relay, UInt32 member )
    {
        DRN::CDRNEndpoint endpoint = relayEndpoints[ relay ][ member ];
        endpoint.GetParams().Set( "key", CORE::CVariant( relays[ relay ]->GetPublicKeyString() ) );
        return endpoint;
    }

    bool IsBound( UInt32 relay, UInt32 member )
    {
        return members[ member ]->IsBoundAtRelay( relayEndpoints[ relay ][ member ], TestRealm );
    }

    bool Bind( UInt32 relay, UInt32 member, bool isWithKey = true, UInt32 peerId = 0 )
    {
        if ( !members[ member ]->BindAtRelay( isWithKey ? GetRelayFor( relay, member ) : relayEndpoints[ relay ][ member ], TestRealm, peerId ) )
            return false;
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( !IsBound( relay, member ) && DRN::CDRNClock::NowInMilliseconds() - start < 15000 )
            PumpFor( 5 );
        return IsBound( relay, member );
    }

    /** The endpoint of a member at a relay, as it advertises it */
    DRN::CDRNEndpoint GetEndpointAt( UInt32 relay, UInt32 member )
    {
        DRN::CDRNEndpointList endpoints = members[ member ]->GetRelayEndpoints();
        for ( UInt32 i=0; i<endpoints.GetCount(); ++i )
            if ( endpoints.Get( i ).GetPort() == relayEndpoints[ relay ][ member ].GetPort() )
                return endpoints.Get( i );
        return DRN::CDRNEndpoint();
    }

    static DRN::CDRNRelayChannel* GetChannel( const DRN::CDRNPeerLinkPtr& link )
    {
        if ( link.IsNULL() || link->GetChannel().IsNULL() || DRN::CDRNEndpoint::ChannelTypeRelay != link->GetChannel()->GetChannelType() )
            return GUCEF_NULL;
        return static_cast< DRN::CDRNRelayChannel* >( link->GetChannel().GetPointerAlways() );
    }

    /** The newest link over a relay a member has with a node */
    DRN::CDRNPeerLinkPtr FindLink( UInt32 member, UInt32 other )
    {
        const DRN::TDRNPeerLinkVector& links = recorders[ member ]->links;
        for ( UInt32 i=(UInt32) links.size(); i>0; --i )
            if ( GUCEF_NULL != GetChannel( links[ i-1 ] ) && !links[ i-1 ]->IsClosed() && links[ i-1 ]->GetRemoteNodeId() == members[ other ]->GetSettings().m_nodeId )
                return links[ i-1 ];
        return DRN::CDRNPeerLinkPtr();
    }

    /** Links two members over one relay, from is the end that makes the link */
    bool Link( UInt32 from, UInt32 to, UInt32 relay, DRN::CDRNPeerLinkPtr& atFrom, DRN::CDRNPeerLinkPtr& atTo )
    {
        DRN::CDRNConnectorPtr connector = members[ from ]->Connect( DRN::CDRNEndpointList( GetEndpointAt( relay, to ) ) );
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( DRN::CDRNClock::NowInMilliseconds() - start < 15000 )
        {
            atFrom = FindLink( from, to );
            atTo = FindLink( to, from );
            if ( !atFrom.IsNULL() && !atTo.IsNULL() && atFrom->IsOperational() && atTo->IsOperational() )
                return true;
            PumpFor( 5 );
        }
        return false;
    }

    /** The relay a member uses for a link, MaxRelays when it is none of these */
    UInt32 GetRelayOf( UInt32 member, const DRN::CDRNPeerLinkPtr& link, UInt32* pingUs = GUCEF_NULL )
    {
        DRN::CDRNEndpoint relay;
        UInt32 ping = 0;
        MT::CScopeMutex lock( members[ member ]->GetLock() );
        if ( !DRN::CDRNRelayClient::GetClientOf( *members[ member ] )->GetRouteOf( *link, relay, ping ) )
            return MaxRelays;
        if ( GUCEF_NULL != pingUs )
            *pingUs = ping;
        for ( UInt32 i=0; i<MaxRelays; ++i )
            if ( relay.GetPort() == relayEndpoints[ i ][ member ].GetPort() )
                return i;
        return MaxRelays;
    }

    /** Waits, numbered messages going both ways, until both ends of a link use a relay */
    bool WaitForRelay( UInt32 from, const DRN::CDRNPeerLinkPtr& atFrom, UInt32 to, const DRN::CDRNPeerLinkPtr& atTo, UInt32 relay, UInt32 timeoutMs, CNumberedStream* there = GUCEF_NULL, CNumberedStream* back = GUCEF_NULL )
    {
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( DRN::CDRNClock::NowInMilliseconds() - start < timeoutMs )
        {
            if ( relay == GetRelayOf( from, atFrom ) && relay == GetRelayOf( to, atTo ) )
                return true;
            Traffic( 10, there, back );
        }
        return false;
    }

    bool WaitForPaths( const DRN::CDRNPeerLinkPtr& a, const DRN::CDRNPeerLinkPtr& b, UInt32 count, UInt32 timeoutMs, CNumberedStream* there = GUCEF_NULL, CNumberedStream* back = GUCEF_NULL )
    {
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( DRN::CDRNClock::NowInMilliseconds() - start < timeoutMs )
        {
            if ( count == GetChannel( a )->GetReadyPathCount() && count == GetChannel( b )->GetReadyPathCount() )
                return true;
            Traffic( 10, there, back );
        }
        return false;
    }

    static void Traffic( UInt32 durationMs, CNumberedStream* there, CNumberedStream* back )
    {
        for ( UInt32 i=0; i<durationMs; i+=5 )
        {
            if ( GUCEF_NULL != there )
                there->Send();
            if ( GUCEF_NULL != back )
                back->Send();
            PumpFor( 5 );
        }
    }

    /** All that was sent has arrived, once and in order */
    static bool HasAllArrived( CNumberedStream& stream )
    {
        PumpUntil( stream.received, stream.sent, 15000 );
        PumpFor( 50 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Messages: " << stream.sent << " sent, " << stream.received << " received, " << stream.wrong << " out of order, longest gap " <<
            stream.longestGap / 1000 << " ms" );
        if ( stream.sent != stream.received )
            stream.LogLinks();
        return stream.sent > 0 && stream.sent == stream.received && 0 == stream.wrong;
    }

    private:

    CRelayNet( const CRelayNet& src );
    CRelayNet& operator=( const CRelayNet& src );
};

const UInt32 CRelayNet::MaxRelays;
const UInt32 CRelayNet::MaxMembers;

/*-------------------------------------------------------------------------*/

/** Counts what a node says of its bindings */
class CBindingEvents : public CORE::CObserver
{
    public:

    UInt32 bound;
    UInt32 lost;

    explicit CBindingEvents( DRN::CDRNNode& node ) : CORE::CObserver(), bound( 0 ), lost( 0 ) { SubscribeTo( &node ); }
    virtual ~CBindingEvents() { UnsubscribeAllFromObserver(); SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* /* eventdata */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNNode::RelayBoundEvent == eventid )
            ++bound;
        else
        if ( DRN::CDRNNode::RelayBindingLostEvent == eventid )
            ++lost;
    }
};

/*-------------------------------------------------------------------------*/

/** A message that takes many packets as large as the way allows, and does not become small when it is compressed */
static bool
SendLarge( DRN::CDRNPeerLinkPtr from, CLinkRecorder& recorder )
{
    CORE::CDynamicBuffer large( (UInt32) 20000 );
    large.SetDataSize( 20000 );
    for ( UInt32 i=0; i<20000; ++i )
        large[ i ] = (UInt8) ( ( i * 2654435761u ) >> 13 );
    UInt32 before = recorder.messageCount;
    return from->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, NumberOpcode + 1, large ) && PumpUntil( recorder.messageCount, before + 1, 10000 );
}

/*-------------------------------------------------------------------------*/

/** What an end tells of a relay */
static DRN::CDRNRelayPathInfo
MakePathInfo( const CORE::CString& relayKey, UInt32 peerId, UInt32 pingUs, bool isUsable, bool isOtherKnown )
{
    DRN::CDRNRelayPathInfo info;
    info.m_relayKey = relayKey;
    info.m_realm = TestRealm;
    info.m_ownPeerId = peerId;
    info.m_pingUs = pingUs;
    info.m_isUsable = isUsable;
    info.m_isOtherKnown = isOtherKnown;
    return info;
}

/*-------------------------------------------------------------------------*/

static bool
Tell( DRN::CDRNRelayChannel& channel, const DRN::TDRNRelayPathInfoVector& infos )
{
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( (UInt32) infos.size() );
    for ( UInt32 i=0; i<infos.size(); ++i )
        infos[ i ].Write( writer );
    DRN::CDRNWireReader reader( payload.GetConstBufferPtr(), writer.GetOffset() );
    return channel.OnPeerMessage( DRN::DRN_LINK_RELAY_PATHS, reader );
}

/*-------------------------------------------------------------------------*/

/** Two ends of a relay channel without a link on them: the test says what the link would, and carries their messages */
class CBareChannels
{
    public:

    DRN::CIDRNChannelPtr a;
    DRN::CIDRNChannelPtr b;
    UInt32 lossPermille;
    UInt32 routesToB;

    CBareChannels( void ) : a(), b(), lossPermille( 0 ), routesToB( 0 ) {}

    static DRN::CIDRNChannelPtr Open( DRN::CDRNNode& node, const DRN::CDRNEndpoint& remote )
    {
        MT::CScopeMutex lock( node.GetLock() );
        DRN::CIDRNChannelPtr channel = node.CreateChannel( remote );
        if ( !channel.IsNULL() && !channel->Connect( remote ) )
            channel.Unlink();
        return channel;
    }

    static DRN::CDRNRelayChannel& Get( const DRN::CIDRNChannelPtr& channel ) { return *static_cast< DRN::CDRNRelayChannel* >( const_cast< DRN::CIDRNChannel* >( channel.GetPointerAlways() ) ); }

    void Step( void )
    {
        PumpFor( 5 );
        UInt64 now = DRN::CDRNClock::NowInMicroseconds();
        a->SetPeerLinkState( true, now, 0 );
        b->SetPeerLinkState( false, now, lossPermille );
        Carry( *a, *b, &routesToB );
        Carry( *b, *a, GUCEF_NULL );
    }

    static void Carry( DRN::CIDRNChannel& from, DRN::CIDRNChannel& to, UInt32* routes )
    {
        UInt32 opcode = 0;
        CORE::CDynamicBuffer payload;
        while ( from.TakePeerMessage( opcode, payload ) )
        {
            DRN::CDRNWireReader reader( payload );
            to.OnPeerMessage( opcode, reader );
            if ( GUCEF_NULL != routes && DRN::DRN_LINK_RELAY_ROUTE == opcode )
                ++*routes;
            payload.SetDataSize( 0 );
        }
    }

    bool RunUntilRelay( UInt16 port, UInt32 timeoutMs )
    {
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( DRN::CDRNClock::NowInMilliseconds() - start < timeoutMs )
        {
            Step();
            if ( a->GetRemoteEndpoint().GetPort() == port && b->GetRemoteEndpoint().GetPort() == port )
                return true;
        }
        return false;
    }

    bool RunUntilPaths( UInt32 count, UInt32 timeoutMs )
    {
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( DRN::CDRNClock::NowInMilliseconds() - start < timeoutMs )
        {
            Step();
            if ( Get( a ).GetReadyPathCount() == count && Get( b ).GetReadyPathCount() == count )
                return true;
        }
        return false;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformRouteLogicTests( void )
{
    GUCEF_TESTFW_TESTCASE( "RelayRoute: the lowest sum of both pings is taken, also when the relay is the nearest to neither end" )
    try
    {
        // own pings and those of B and C as in the design: A-B over 3, A-C over 1
        CRouteClock toB;
        toB.Path( 1, 12, 70 );
        toB.Path( 2, 45, 25 );
        toB.Path( 3, 30, 28 );
        ASSERT_TRUE( toB.route.SetChoice( 1, toB.nowMs ) );
        ASSERT_TRUE( 3 == toB.Step() && 1 == toB.changes );
        ASSERT_TRUE( 58000 == toB.route.GetCumulativePingUs( 3 ) && 0 == toB.route.GetCumulativePingUs( 9 ) );
        CRouteClock toC;
        toC.Path( 3, 30, 55 );
        toC.Path( 2, 45, 60 );
        toC.Path( 1, 12, 20 );
        ASSERT_TRUE( toC.route.SetChoice( 2, toC.nowMs ) );
        ASSERT_TRUE( 1 == toC.Step() );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: the first choice waits for enough samples of every relay and needs no gain" )
    try
    {
        CRouteClock c;
        c.Path( 1, 20, 20 );
        ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
        // one relay alone is no choice
        ASSERT_TRUE( 1 == c.Run( 5000 ) && 0 == c.changes );
        c.route.SetPath( 2, 19500, 20000, 7, true );
        ASSERT_TRUE( 1 == c.Run( 5000 ) );
        c.route.SetPath( 2, 19500, 0, 8, true );
        ASSERT_TRUE( 1 == c.Run( 5000 ) );
        // one that cannot be used holds nothing up
        c.route.SetPath( 3, 0, 0, 0, false );
        c.route.SetPath( 2, 19500, 20000, 8, true );
        ASSERT_TRUE( 2 == c.Step() && 1 == c.changes );
        // from here on half a millisecond is no reason
        c.route.SetPath( 1, 19000, 20000, 8, true );
        ASSERT_TRUE( 2 == c.Run( 100000 ) && 1 == c.changes );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: another relay needs 10 ms and 15 percent, for 10 s" )
    try
    {
        // ping in use, ping of the other relay in us, whether that is enough
        static const UInt32 cases[][ 3 ] = { { 58000, 48001, 0 }, { 58000, 48000, 1 }, { 100000, 85001, 0 }, { 100000, 85000, 1 }, { 20000, 10001, 0 }, { 20000, 10000, 1 } };
        for ( UInt32 i=0; i<sizeof( cases )/sizeof( cases[ 0 ] ); ++i )
        {
            CRouteClock c;
            c.route.SetPath( 1, 1000, cases[ i ][ 0 ] - 1000, 8, true );
            c.route.SetPath( 2, 1000, cases[ i ][ 0 ], 8, true );
            ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
            ASSERT_TRUE( 1 == c.Step() && 0 == c.changes );
            c.route.SetPath( 2, 1000, cases[ i ][ 1 ] - 1000, 8, true );
            // the first look at it is within 2 s, 10 s of looks follow
            UInt64 start = c.nowMs;
            while ( 1 == c.Step() && c.nowMs - start < 60000 ) {}
            ASSERT_TRUE( ( 0 != cases[ i ][ 2 ] ) == ( 2 == c.route.GetPath() ) );
            if ( 0 != cases[ i ][ 2 ] )
                ASSERT_TRUE( c.nowMs - start >= 10000 && c.nowMs - start <= 12200 );
        }
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: pings that cross every few seconds change nothing, and two changes for a better ping are 30 s apart" )
    try
    {
        CRouteClock c;
        c.Path( 1, 20, 20 );
        c.Path( 2, 25, 25 );
        ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
        c.Step();
        for ( UInt32 i=0; i<50; ++i )
        {
            c.Path( 1, 50, 50 );
            c.Run( 8000 );
            c.Path( 1, 20, 20 );
            c.Run( 4000 );
        }
        ASSERT_TRUE( 0 == c.changes && 1 == c.route.GetPath() );

        // whichever is in use gets worse at once
        UInt64 last = 0;
        UInt32 changes = 0;
        for ( UInt32 i=0; i<3000; ++i )
        {
            UInt32 inUse = c.route.GetPath();
            c.Path( inUse, 50, 50 );
            c.Path( 3 - inUse, 20, 20 );
            if ( inUse != c.Step() )
            {
                ASSERT_TRUE( 0 == changes || c.nowMs - last >= 30000 );
                last = c.nowMs;
                ++changes;
            }
        }
        ASSERT_TRUE( changes >= 8 && changes <= 10 );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a relay that fails is left at once and held back for 30 s, twice as long after each further failure" )
    try
    {
        CRouteClock c;
        c.Path( 1, 10, 10 );
        c.Path( 2, 40, 40 );
        c.Path( 3, 50, 50 );
        ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
        ASSERT_TRUE( 1 == c.Step() );
        static const UInt32 holds[] = { 30000, 60000, 120000, 240000, 480000, 600000, 600000 };
        for ( UInt32 i=0; i<sizeof( holds )/sizeof( holds[ 0 ] ); ++i )
        {
            // gone for a while, or there and useless
            if ( 0 == i % 2 )
            {
                c.Path( 1, 10, 10, false );
                ASSERT_TRUE( 2 == c.Step() );
                ASSERT_TRUE( 2 == c.Run( 700000 ) );
                c.Path( 1, 10, 10 );
            }
            else
            {
                c.route.OnPathFailed( 1, c.nowMs );
                ASSERT_TRUE( 2 == c.Step() );
            }
            // the time it works counts, then come the 10 s of any better relay
            ASSERT_FALSE( 0 == i && c.route.HasOtherPath( 3, c.nowMs ) && !c.route.HasOtherPath( 2, c.nowMs ) );
            UInt64 start = c.nowMs;
            while ( 1 != c.Step() && c.nowMs - start < 800000 ) {}
            ASSERT_TRUE( 1 == c.route.GetPath() );
            ASSERT_TRUE( c.nowMs - start >= holds[ i ] && c.nowMs - start <= holds[ i ] + 13000 );
        }
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a relay held back is used when no other is left, and none when none can be used" )
    try
    {
        CRouteClock c;
        c.Path( 1, 10, 10 );
        c.Path( 2, 40, 40 );
        ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
        ASSERT_TRUE( 1 == c.Step() && c.route.HasOtherPath( 1, c.nowMs ) );
        c.route.OnPathFailed( 1, c.nowMs );
        ASSERT_TRUE( 2 == c.Step() );
        ASSERT_FALSE( c.route.HasOtherPath( 2, c.nowMs ) );
        c.Path( 2, 40, 40, false );
        ASSERT_TRUE( 1 == c.Step() );
        c.Path( 1, 10, 10, false );
        ASSERT_TRUE( 0 == c.Step() && 0 == c.Step() );
        c.Path( 2, 40, 40 );
        ASSERT_TRUE( 2 == c.Step() );
        // both fail and are there: the one in use stays
        c.Path( 1, 10, 10 );
        c.route.OnPathFailed( 1, c.nowMs );
        c.route.OnPathFailed( 2, c.nowMs );
        UInt32 changes = c.changes;
        ASSERT_TRUE( 2 == c.Run( 5000 ) && changes == c.changes );
        // a path that is taken out is not used
        c.route.RemovePath( 2 );
        ASSERT_TRUE( 1 == c.Step() );
        c.route.RemovePath( 1 );
        ASSERT_TRUE( 0 == c.Step() );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: during an election only a failure changes the relay" )
    try
    {
        CRouteClock c;
        c.onlyFailures = true;
        c.Path( 1, 100, 100 );
        c.Path( 2, 10, 10 );
        c.Path( 3, 30, 30 );
        ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
        ASSERT_TRUE( 1 == c.Run( 100000 ) );
        c.Path( 1, 100, 100, false );
        ASSERT_TRUE( 2 == c.Step() );
        c.Path( 2, 100, 100 );
        ASSERT_TRUE( 2 == c.Run( 100000 ) );
        c.onlyFailures = false;
        ASSERT_TRUE( 3 == c.Run( 12000 ) );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: the choice of the other end, and equal relays in any order" )
    try
    {
        CRouteClock c;
        c.onlyFailures = true;
        c.Path( 1, 10, 10 );
        c.Path( 2, 10, 10, false );
        ASSERT_TRUE( c.route.SetChoice( 1, c.nowMs ) );
        ASSERT_FALSE( c.route.SetChoice( 2, c.nowMs ) || c.route.SetChoice( 3, c.nowMs ) );
        ASSERT_TRUE( 1 == c.route.GetPath() );
        c.Path( 2, 10, 10 );
        c.route.OnPathFailed( 2, c.nowMs );
        ASSERT_TRUE( c.route.SetChoice( 2, c.nowMs ) );
        ASSERT_TRUE( 2 == c.Run( 1000 ) );

        for ( UInt32 order=0; order<6; ++order )
        {
            static const UInt32 orders[ 6 ][ 3 ] = { { 1, 2, 3 }, { 1, 3, 2 }, { 2, 1, 3 }, { 2, 3, 1 }, { 3, 1, 2 }, { 3, 2, 1 } };
            CRouteClock e;
            for ( UInt32 i=0; i<3; ++i )
                e.Path( orders[ order ][ i ], 20, 20 );
            ASSERT_TRUE( 1 == e.Step() );
            e.Path( 1, 20, 20, false );
            ASSERT_TRUE( 2 == e.Step() );
        }
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformRouteNetworkTests( void )
{
    GUCEF_TESTFW_TESTCASE( "RelayRoute: each pair of members goes over the relay with the lowest ping from end to end, whichever its link was made over" )
    try
    {
        // one way delays in ms from the relays to A, B and C: A-B is best over the third, A-C over the first
        static const UInt32 delays[ 3 ][ CRelayNet::MaxMembers ] = { { 5, 90, 15 }, { 60, 30, 75 }, { 30, 25, 65 } };
        CRelayNet net;
        for ( UInt32 r=0; r<3; ++r )
            REQUIRE_TRUE( net.StartRelay( r, delays[ r ] ) );
        for ( UInt32 m=0; m<3; ++m )
        {
            REQUIRE_TRUE( net.StartMember( m ) );
            for ( UInt32 r=0; r<3; ++r )
                REQUIRE_TRUE( net.Bind( r, m ) );
        }
        DRN::CDRNPeerLinkPtr ab, ba, ac, ca;
        REQUIRE_TRUE( net.Link( 0, 1, 0, ab, ba ) );
        REQUIRE_TRUE( net.Link( 0, 2, 1, ac, ca ) );
        CNumberedStream there( ab, ba );
        CNumberedStream back( ba, ab );
        CRelayNet::Traffic( 200, &there, &back );
        ASSERT_TRUE( net.WaitForRelay( 0, ab, 1, ba, 2, 20000, &there, &back ) );
        ASSERT_TRUE( net.WaitForRelay( 0, ac, 2, ca, 0, 20000 ) );
        ASSERT_TRUE( CRelayNet::GetChannel( ab )->GetRouteNumber() >= 1 && CRelayNet::GetChannel( ba )->GetRouteNumber() >= 1 );
        // the other end is known at addresses of its own, by their keys these are the relays this end is bound at already
        ASSERT_TRUE( 3 == CRelayNet::GetChannel( ab )->GetReadyPathCount() && 3 == CRelayNet::GetChannel( ba )->GetReadyPathCount() );
        UInt32 pingUs = 0;
        net.GetRelayOf( 0, ab, &pingUs );
        ASSERT_TRUE( pingUs >= 50000 );
        ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
        ASSERT_TRUE( ab->IsOperational() && ba->IsOperational() && ab->IsProtected() );
        ASSERT_TRUE( SendLarge( ab, *net.recorders[ 1 ] ) && SendLarge( ba, *net.recorders[ 0 ] ) );
        // the same handshake as at the start: no other link came about
        ASSERT_TRUE( net.FindLink( 0, 1 ) == ab && net.FindLink( 1, 0 ) == ba );

        // to connect: the relay nearest to this end first
        DRN::CDRNEndpointList endpoints;
        DRN::CDRNEndpoint direct = LoopbackEndpoint( "udp", 9 );
        endpoints.Add( net.GetEndpointAt( 1, 1 ) );
        endpoints.Add( net.GetEndpointAt( 2, 1 ) );
        endpoints.Add( direct );
        endpoints.Add( net.GetEndpointAt( 0, 1 ) );
        {
            MT::CScopeMutex lock( net.members[ 0 ]->GetLock() );
            DRN::CDRNRelayClient::GetClientOf( *net.members[ 0 ] )->SortByPing( endpoints );
        }
        REQUIRE_TRUE( 4 == endpoints.GetCount() );
        ASSERT_TRUE( endpoints.Get( 0 ).ToString() == direct.ToString() );
        ASSERT_TRUE( endpoints.Get( 1 ).GetPort() == net.relayEndpoints[ 0 ][ 1 ].GetPort() );
        ASSERT_TRUE( endpoints.Get( 2 ).GetPort() == net.relayEndpoints[ 2 ][ 1 ].GetPort() );
        ASSERT_TRUE( endpoints.Get( 3 ).GetPort() == net.relayEndpoints[ 1 ][ 1 ].GetPort() );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a relay that ends takes no link with it, and is bound at again when it is back with other ids" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
        // the ids at the first relay are taken in the one order now and maybe in the other one later
        REQUIRE_TRUE( net.StartMember( 0 ) && net.StartMember( 1 ) );
        REQUIRE_TRUE( net.Bind( 0, 0, false ) && net.Bind( 0, 1, false ) && net.Bind( 1, 0, false ) && net.Bind( 1, 1, false ) );
        DRN::CDRNPeerLinkPtr ab, ba;
        REQUIRE_TRUE( net.Link( 0, 1, 0, ab, ba ) );
        CNumberedStream there( ab, ba );
        CNumberedStream back( ba, ab );
        REQUIRE_TRUE( net.WaitForPaths( ab, ba, 2, 10000, &there, &back ) );
        for ( UInt32 round=0; round<3; ++round )
        {
            UInt32 relay = net.GetRelayOf( 0, ab );
            REQUIRE_TRUE( relay < 2 );
            net.StopRelay( relay );
            ASSERT_TRUE( net.WaitForRelay( 0, ab, 1, ba, 1 - relay, 10000, &there, &back ) );
            CRelayNet::Traffic( 1200, &there, &back );
            ASSERT_TRUE( 1 == CRelayNet::GetChannel( ab )->GetReadyPathCount() && !net.IsBound( relay, 0 ) );
            REQUIRE_TRUE( net.StartRelay( relay, NoDelays ) );
            ASSERT_TRUE( net.WaitForPaths( ab, ba, 2, 40000, &there, &back ) );
            ASSERT_TRUE( net.IsBound( relay, 0 ) && net.IsBound( relay, 1 ) );
            REQUIRE_TRUE( ab->IsOperational() && ba->IsOperational() );
        }
        ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
        ASSERT_TRUE( net.FindLink( 0, 1 ) == ab && net.FindLink( 1, 0 ) == ba );
        ASSERT_TRUE( 0 == net.members[ 0 ]->GetPendingHandshakeCount() && 0 == net.members[ 1 ]->GetPendingHandshakeCount() );
        // well before the leader would be suspected
        ASSERT_TRUE( IsSanitizerBuild() || ( there.longestGap < 3000000 && back.longestGap < 3000000 ) );

        // without any relay the link has no way
        net.StopRelay( 0 );
        net.StopRelay( 1 );
        for ( UInt32 i=0; i<3000 && !( ab->IsClosed() && ba->IsClosed() ); ++i )
            PumpFor( 5 );
        ASSERT_TRUE( ab->IsClosed() && ba->IsClosed() );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    // the half of the way at the end that made the link or at the other one, in both directions or in one
    static const char* const cutNames[] = { "both directions", "what it sends", "what it gets" };
    for ( UInt32 variant=0; variant<6; ++variant )
    {
        const UInt32 member = variant / 3;
        const UInt32 cut = variant % 3;
        CORE::CString name = CORE::CString( "RelayRoute: the way between the relay and the end that " ) + ( 0 == member ? "made" : "accepted" ) + " the link is cut for " + cutNames[ cut ] +
                             ", the link goes on over the other relay";
        GUCEF_TESTFW_LONG_TESTCASE( name.C_String() )
        try
        {
            CRelayNet net;
            REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
            REQUIRE_TRUE( net.StartMember( 0 ) && net.StartMember( 1 ) );
            for ( UInt32 r=0; r<2; ++r )
                REQUIRE_TRUE( net.Bind( r, 0 ) && net.Bind( r, 1 ) );
            DRN::CDRNPeerLinkPtr ab, ba;
            REQUIRE_TRUE( net.Link( 0, 1, 0, ab, ba ) );
            CNumberedStream there( ab, ba );
            CNumberedStream back( ba, ab );
            REQUIRE_TRUE( net.WaitForPaths( ab, ba, 2, 10000, &there, &back ) );
            CRelayNet::Traffic( 500, &there, &back );
            UInt32 relay = net.GetRelayOf( 0, ab );
            REQUIRE_TRUE( relay < 2 );
            const UInt16 relayPort = net.relayEndpoints[ relay ][ member ].GetPort();
            if ( 2 != cut )
                CDRNLossyChannel::SetBlocked( net.memberPorts[ member ], relayPort, true );
            if ( 1 != cut )
                CDRNLossyChannel::SetBlocked( relayPort, net.memberPorts[ member ], true );
            ASSERT_TRUE( net.WaitForRelay( 0, ab, 1, ba, 1 - relay, 8000, &there, &back ) );
            CRelayNet::Traffic( 500, &there, &back );
            ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
            ASSERT_TRUE( IsSanitizerBuild() || ( there.longestGap < 3000000 && back.longestGap < 3000000 ) );
            ASSERT_TRUE( ab->IsOperational() && ba->IsOperational() );

            // it works again: not at once in use again
            CDRNLossyChannel::ClearBlocked();
            CRelayNet::Traffic( 3000, &there, &back );
            ASSERT_TRUE( 1 - relay == net.GetRelayOf( 0, ab ) && 1 - relay == net.GetRelayOf( 1, ba ) );
            ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
        }
        catch ( ... ) { ERRORHERE; }
        GUCEF_TESTFW_TESTCASE_END
    }

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a relay one end cannot reach is not used, and gets used once that end is bound there" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
        REQUIRE_TRUE( net.StartMember( 0 ) && net.StartMember( 1 ) );
        REQUIRE_TRUE( net.Bind( 0, 0 ) && net.Bind( 1, 0 ) && net.Bind( 0, 1 ) );
        DRN::CDRNPeerLinkPtr ab, ba;
        REQUIRE_TRUE( net.Link( 0, 1, 0, ab, ba ) );
        CNumberedStream there( ab, ba );
        CRelayNet::Traffic( 1500, &there, GUCEF_NULL );
        ASSERT_TRUE( 1 == CRelayNet::GetChannel( ab )->GetReadyPathCount() && 1 == CRelayNet::GetChannel( ba )->GetReadyPathCount() );
        ASSERT_TRUE( 0 == net.GetRelayOf( 0, ab ) && 0 == net.GetRelayOf( 1, ba ) );
        ASSERT_TRUE( 0 == CRelayNet::GetChannel( ab )->GetRouteNumber() );
        REQUIRE_TRUE( net.Bind( 1, 1 ) );
        ASSERT_TRUE( net.WaitForPaths( ab, ba, 2, 10000, &there ) );
        net.StopRelay( 0 );
        ASSERT_TRUE( net.WaitForRelay( 0, ab, 1, ba, 1, 10000, &there ) );
        ASSERT_TRUE( CRelayNet::HasAllArrived( there ) );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: with a member of an older version the link stays at its relay and ends with that" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
        REQUIRE_TRUE( net.StartMember( 0 ) );
        net.memberSettings.m_protocolMinor = 5;
        REQUIRE_TRUE( net.StartMember( 1 ) );
        for ( UInt32 r=0; r<2; ++r )
            REQUIRE_TRUE( net.Bind( r, 0 ) && net.Bind( r, 1 ) );
        DRN::CDRNPeerLinkPtr ab, ba;
        REQUIRE_TRUE( net.Link( 0, 1, 0, ab, ba ) );
        CNumberedStream there( ab, ba );
        CNumberedStream back( ba, ab );
        CRelayNet::Traffic( 1500, &there, &back );
        ASSERT_TRUE( 1 == CRelayNet::GetChannel( ab )->GetReadyPathCount() && 1 == CRelayNet::GetChannel( ba )->GetReadyPathCount() );
        ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
        net.StopRelay( 0 );
        for ( UInt32 i=0; i<3000 && !( ab->IsClosed() && ba->IsClosed() ); ++i )
            PumpFor( 5 );
        ASSERT_TRUE( ab->IsClosed() && ba->IsClosed() );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "RelayRoute: a relay that loses packets for 10 s is left, seen by the end that does not choose" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
        REQUIRE_TRUE( net.StartMember( 0 ) && net.StartMember( 1 ) );
        for ( UInt32 r=0; r<2; ++r )
            REQUIRE_TRUE( net.Bind( r, 0, false ) && net.Bind( r, 1, false ) );
        CBareChannels ends;
        ends.a = CBareChannels::Open( *net.members[ 0 ], net.GetEndpointAt( 0, 1 ) );
        ends.b = CBareChannels::Open( *net.members[ 1 ], net.GetEndpointAt( 0, 0 ) );
        REQUIRE_TRUE( !ends.a.IsNULL() && !ends.b.IsNULL() );
        // both ends of these have the address of the first member there
        REQUIRE_TRUE( ends.RunUntilPaths( 2, 10000 ) );
        for ( UInt32 i=0; i<100; ++i )
            ends.Step();
        UInt32 relay = net.relayEndpoints[ 1 ][ 0 ].GetPort() == ends.a->GetRemoteEndpoint().GetPort() ? 1 : 0;
        UInt32 routes = ends.routesToB;
        UInt32 numberB = ends.b->GetRouteNumber();

        // as much as is accepted, for longer than that
        ends.lossPermille = 50;
        UInt64 start = DRN::CDRNClock::NowInMilliseconds();
        while ( DRN::CDRNClock::NowInMilliseconds() - start < 10500 )
            ends.Step();
        ASSERT_TRUE( numberB == ends.b->GetRouteNumber() );
        ends.lossPermille = 51;
        start = DRN::CDRNClock::NowInMilliseconds();
        while ( numberB == ends.b->GetRouteNumber() && DRN::CDRNClock::NowInMilliseconds() - start < 15000 )
            ends.Step();
        ASSERT_TRUE( DRN::CDRNClock::NowInMilliseconds() - start >= 9900 );
        ends.lossPermille = 0;
        ASSERT_TRUE( numberB != ends.b->GetRouteNumber() );
        for ( UInt32 i=0; i<100; ++i )
            ends.Step();
        ASSERT_TRUE( routes + 1 == ends.routesToB );
        ASSERT_TRUE( ends.a->GetRemoteEndpoint().GetPort() == net.relayEndpoints[ 1 - relay ][ 1 ].GetPort() ||
                     ends.a->GetRemoteEndpoint().GetPort() == net.relayEndpoints[ 1 - relay ][ 0 ].GetPort() );
        ASSERT_TRUE( 2 == CBareChannels::Get( ends.a ).GetReadyPathCount() );
        ends.a->Close();
        ends.b->Close();
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a member that claims the id of another one at a relay keeps nobody from linking or changing to it" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
        for ( UInt32 m=0; m<3; ++m )
        {
            REQUIRE_TRUE( net.StartMember( m ) );
            REQUIRE_TRUE( net.Bind( 0, m, true, 10 + m ) && net.Bind( 1, m, true, 10 + m ) );
        }
        // what the third member says to the first one on their link: that it is the second one at both relays
        CORE::CString keys[ 2 ] = { net.relays[ 0 ]->GetPublicKeyString(), net.relays[ 1 ]->GetPublicKeyString() };
        DRN::CIDRNChannelPtr liar = CBareChannels::Open( *net.members[ 0 ], net.GetEndpointAt( 0, 2 ) );
        REQUIRE_TRUE( !liar.IsNULL() );
        PumpFor( 50 );
        liar->SetPeerLinkState( false, DRN::CDRNClock::NowInMicroseconds(), 0 );
        DRN::TDRNRelayPathInfoVector lies;
        lies.push_back( MakePathInfo( keys[ 0 ], 12, 1000, true, true ) );
        lies.push_back( MakePathInfo( keys[ 1 ], 11, 1000, true, true ) );
        ASSERT_TRUE( Tell( CBareChannels::Get( liar ), lies ) );
        ASSERT_TRUE( 2 == CBareChannels::Get( liar ).GetReadyPathCount() );

        // a new link over the relay in question comes about all the same
        DRN::CDRNPeerLinkPtr ba, ab;
        REQUIRE_TRUE( net.Link( 1, 0, 1, ba, ab ) );
        ba->Close();
        for ( UInt32 i=0; i<2000 && !( ab->IsClosed() && ba->IsClosed() ); ++i )
            PumpFor( 5 );
        REQUIRE_TRUE( ab->IsClosed() && ba->IsClosed() );

        // and one over the other relay changes to it
        REQUIRE_TRUE( net.Link( 0, 1, 0, ab, ba ) );
        CNumberedStream there( ab, ba );
        CNumberedStream back( ba, ab );
        REQUIRE_TRUE( net.WaitForPaths( ab, ba, 2, 10000, &there, &back ) );
        net.StopRelay( 0 );
        ASSERT_TRUE( net.WaitForRelay( 0, ab, 1, ba, 1, 10000, &there, &back ) );
        ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
        liar->Close();
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a member that hides its address offers no relay it was not told to bind at, and is not found there" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) && net.StartRelay( 2, NoDelays ) );
        REQUIRE_TRUE( net.StartMember( 0 ) && net.StartMember( 1 ) );
        // the relay with number 1 is one the second member named, the first is bound there from an earlier link
        REQUIRE_TRUE( net.Bind( 0, 0 ) && net.Bind( 2, 0 ) && net.Bind( 0, 1 ) && net.Bind( 1, 1 ) && net.Bind( 2, 1 ) );
        DRN::CDRNPeerLinkPtr there, back;
        REQUIRE_TRUE( net.Link( 0, 1, 1, there, back ) );
        DRN::CDRNEndpoint atNamedRelay = back->GetRemoteEndpoint();
        there->Close();
        for ( UInt32 i=0; i<2000 && !( there->IsClosed() && back->IsClosed() ); ++i )
            PumpFor( 5 );
        REQUIRE_TRUE( there->IsClosed() && back->IsClosed() );

        DRN::CDRNSessionSettings settings;
        settings.m_sessionName = "hidden";
        settings.m_relayOnly = true;
        DRN::CDRNSession* session = net.members[ 0 ]->CreateSession();
        REQUIRE_TRUE( session->Host( settings ) );
        REQUIRE_TRUE( net.Link( 1, 0, 0, back, there ) );
        // the links go over all relays it was told of
        ASSERT_TRUE( net.WaitForPaths( back, there, 2, 5000 ) );
        CRelayNet::Traffic( 500, GUCEF_NULL, GUCEF_NULL );
        ASSERT_TRUE( 2 == CRelayNet::GetChannel( back )->GetReadyPathCount() && 2 == CRelayNet::GetChannel( there )->GetReadyPathCount() );

        for ( UInt32 pass=0; pass<2; ++pass )
        {
            DRN::CDRNConnectorPtr connector = net.members[ 1 ]->Connect( DRN::CDRNEndpointList( atNamedRelay ) );
            UInt64 start = DRN::CDRNClock::NowInMilliseconds();
            while ( !connector->IsDone() && DRN::CDRNClock::NowInMilliseconds() - start < 5000 )
                PumpFor( 5 );
            ASSERT_TRUE( connector->IsDone() && connector->HasSucceeded() == ( 1 == pass ) );
            // and is there again when it does not hide. What is left of the attempt before would open a link that nobody ends
            PumpFor( 200 );
            session->Leave();
        }
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: messages that are cut off, name impossible ids or come from the end that does not choose change nothing" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) && net.StartRelay( 1, NoDelays ) );
        REQUIRE_TRUE( net.StartMember( 0 ) );
        REQUIRE_TRUE( net.Bind( 0, 0 ) && net.Bind( 1, 0 ) );
        CORE::CString keys[ 2 ] = { net.relays[ 0 ]->GetPublicKeyString(), net.relays[ 1 ]->GetPublicKeyString() };
        DRN::CDRNEndpoint remote( "relay://" + DRN::CDRNEndpoint::MakeHostAndPort( LoopbackHost(), net.relayEndpoints[ 0 ][ 0 ].GetPort() ) + "/" + TestRealm + "/7?via=lossy-udp" );
        DRN::CIDRNChannelPtr channel = CBareChannels::Open( *net.members[ 0 ], remote );
        REQUIRE_TRUE( !channel.IsNULL() );
        DRN::CDRNRelayChannel& relayed = CBareChannels::Get( channel );
        channel->SetPeerLinkState( true, DRN::CDRNClock::NowInMicroseconds(), 0 );

        DRN::TDRNRelayPathInfoVector infos;
        infos.push_back( MakePathInfo( keys[ 0 ], 7, 1000, true, true ) );
        infos.push_back( MakePathInfo( keys[ 1 ], DRN::MaxRelayPeerId + 1, 1000, true, true ) );
        ASSERT_FALSE( Tell( relayed, infos ) );
        ASSERT_TRUE( 1 == relayed.GetReadyPathCount() );
        infos[ 1 ].m_ownPeerId = 0xFFFFFFFF;
        ASSERT_FALSE( Tell( relayed, infos ) );
        infos[ 1 ].m_ownPeerId = 8;
        infos[ 1 ].m_realm = "another";
        ASSERT_TRUE( Tell( relayed, infos ) && 1 == relayed.GetReadyPathCount() );
        infos[ 1 ].m_realm = TestRealm;
        CORE::CDynamicBuffer payload;
        DRN::CDRNWireWriter writer( payload );
        writer.WriteVarUInt32( 2 );
        infos[ 0 ].Write( writer );
        infos[ 1 ].Write( writer );
        for ( UInt32 size=0; size<writer.GetOffset(); ++size )
        {
            DRN::CDRNWireReader reader( payload.GetConstBufferPtr(), size );
            ASSERT_FALSE( channel->OnPeerMessage( DRN::DRN_LINK_RELAY_PATHS, reader ) );
        }
        ASSERT_TRUE( 1 == relayed.GetReadyPathCount() );
        while ( infos.size() < 65 )
            infos.push_back( MakePathInfo( keys[ 1 ], 8, 1000, true, true ) );
        ASSERT_FALSE( Tell( relayed, infos ) );
        infos.resize( 2 );
        // no reason to go there by itself
        infos[ 1 ].m_pingUs = 1000000;
        ASSERT_TRUE( Tell( relayed, infos ) && 2 == relayed.GetReadyPathCount() );

        // this end made the link: it is not told which relay to use
        CORE::CDynamicBuffer route;
        DRN::CDRNWireWriter routeWriter( route );
        routeWriter.WriteVarUInt32( 100 );
        routeWriter.WriteString( keys[ 1 ] );
        routeWriter.WriteString( CORE::CString::Empty );
        routeWriter.WriteString( TestRealm );
        DRN::CDRNWireReader routeReader( route.GetConstBufferPtr(), routeWriter.GetOffset() );
        ASSERT_FALSE( channel->OnPeerMessage( DRN::DRN_LINK_RELAY_ROUTE, routeReader ) );
        for ( UInt32 i=0; i<20; ++i )
        {
            channel->SetPeerLinkState( true, DRN::CDRNClock::NowInMicroseconds(), 0 );
            PumpFor( 5 );
        }
        ASSERT_TRUE( 7 == relayed.GetRemotePeerId() );
        channel->Close();
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformBindingTests( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "RelayRoute: a binding is made as soon as the relay is there, tells once that it is lost, and is asked for again at once" )
    try
    {
        CRelayNet net;
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) );
        net.StopRelay( 0 );
        REQUIRE_TRUE( net.StartMember( 0 ) );
        CBindingEvents events( *net.members[ 0 ] );
        REQUIRE_TRUE( net.members[ 0 ]->BindAtRelay( net.relayEndpoints[ 0 ][ 0 ], TestRealm, 5 ) );
        PumpFor( 6000 );
        ASSERT_TRUE( 1 == events.lost && 0 == events.bound );
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) );
        for ( UInt32 i=0; i<4000 && !net.IsBound( 0, 0 ); ++i )
            PumpFor( 5 );
        ASSERT_TRUE( net.IsBound( 0, 0 ) && 1 == events.bound );
        ASSERT_TRUE( net.GetEndpointAt( 0, 0 ).GetPath() == CORE::CString( "/" ) + TestRealm + "/5" );
        net.StopRelay( 0 );
        for ( UInt32 i=0; i<4000 && net.IsBound( 0, 0 ); ++i )
            PumpFor( 5 );
        ASSERT_FALSE( net.IsBound( 0, 0 ) );
        ASSERT_TRUE( 2 == events.lost && 0 == net.members[ 0 ]->GetRelayEndpoints().GetCount() );
        PumpFor( 4000 );
        ASSERT_TRUE( 2 == events.lost );

        // a relay that wants a token: the binding waits long by now, asked for with the right one it comes at once
        net.relaySettings.m_relayToken = "open sesame";
        REQUIRE_TRUE( net.StartRelay( 0, NoDelays ) );
        PumpFor( 200 );
        CORE::CString token = net.relaySettings.m_relayToken;
        REQUIRE_TRUE( net.members[ 0 ]->BindAtRelay( net.relayEndpoints[ 0 ][ 0 ], TestRealm, 6, &token ) );
        for ( UInt32 i=0; i<200 && !net.IsBound( 0, 0 ); ++i )
            PumpFor( 5 );
        ASSERT_TRUE( net.IsBound( 0, 0 ) );
        ASSERT_TRUE( net.GetEndpointAt( 0, 0 ).GetPath() == CORE::CString( "/" ) + TestRealm + "/6" );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: a node binds at so many relays in a realm as its settings say" )
    try
    {
        CRelayNet net;
        net.memberSettings.m_relayRoute.m_maxRelays = 2;
        for ( UInt32 r=0; r<3; ++r )
            REQUIRE_TRUE( net.StartRelay( r, NoDelays ) );
        REQUIRE_TRUE( net.StartMember( 0 ) );
        ASSERT_TRUE( net.Bind( 0, 0 ) && net.Bind( 1, 0 ) );
        ASSERT_FALSE( net.members[ 0 ]->BindAtRelay( net.relayEndpoints[ 2 ][ 0 ], TestRealm ) );
        // the same again, and another realm
        ASSERT_TRUE( net.members[ 0 ]->BindAtRelay( net.relayEndpoints[ 1 ][ 0 ], TestRealm ) );
        ASSERT_TRUE( net.members[ 0 ]->BindAtRelay( net.relayEndpoints[ 2 ][ 0 ], "another" ) );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RelayRoute: members bind over the links they have, both ways, and link through a member that cannot read what it passes on" )
    try
    {
        // a hub that relays, and members of its session
        CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "over links" );
        group.sessionSettings.m_leaderElection.m_enabled = false;
        group.nodeSettings.m_relayEnabled = true;
        for ( UInt32 i=0; i<3; ++i )
            REQUIRE_TRUE( group.Prepare() );
        REQUIRE_TRUE( group.Host() );
        for ( UInt32 i=1; i<3; ++i )
        {
            REQUIRE_TRUE( group[ i ].Join( group[ 0 ].GetNode().GetListenEndpoints(), group.sessionSettings ) );
            for ( UInt32 n=0; n<4000 && !( group[ i ].IsActive() && group[ 0 ].GetMemberCount() == i + 1 ); ++n )
                PumpFor( 2 );
            REQUIRE_TRUE( group[ i ].IsActive() );
        }
        DRN::CDRNRelayClient* clients[ 3 ];
        for ( UInt32 i=0; i<3; ++i )
            clients[ i ] = DRN::CDRNRelayClient::GetClientOf( group[ i ].GetNode() );
        const UInt32 hubId = group[ 0 ].GetLocalPeerId();
        DRN::CDRNPeerLinkPtr toHub[ 3 ];
        for ( UInt32 i=1; i<3; ++i )
        {
            toHub[ i ] = group[ i ].GetLinkToMember( hubId );
            REQUIRE_TRUE( !toHub[ i ].IsNULL() );
            ASSERT_TRUE( clients[ i ]->BindOverLink( toHub[ i ], TestRealm ) );
            // asked for twice is one
            ASSERT_TRUE( clients[ i ]->BindOverLink( toHub[ i ], TestRealm ) );
            ASSERT_FALSE( clients[ i ]->BindOverLink( toHub[ i ], "another" ) );
        }
        // the hub at the first member at the same time, over the same link
        DRN::CDRNPeerLinkPtr fromHub = group[ 0 ].GetLinkToMember( group[ 1 ].GetLocalPeerId() );
        REQUIRE_TRUE( !fromHub.IsNULL() );
        ASSERT_TRUE( clients[ 0 ]->BindOverLink( fromHub, "back" ) );
        PumpFor( 300 );
        ASSERT_TRUE( clients[ 1 ]->IsBoundOverLink( *toHub[ 1 ], TestRealm ) && clients[ 2 ]->IsBoundOverLink( *toHub[ 2 ], TestRealm ) );
        ASSERT_TRUE( clients[ 0 ]->IsBoundOverLink( *fromHub, "back" ) );
        ASSERT_TRUE( 2 == group[ 0 ].GetNode().GetRelayService()->GetBindingCount() && 1 == group[ 1 ].GetNode().GetRelayService()->GetBindingCount() );
        // these are for nobody else
        ASSERT_TRUE( 0 == group[ 1 ].GetNode().GetRelayEndpoints().GetCount() );

        // by its id in the session, which is what it is bound as
        CLinkRecorder recorders[ 2 ];
        recorders[ 0 ].WatchNode( group[ 1 ].GetNode() );
        recorders[ 1 ].WatchNode( group[ 2 ].GetNode() );
        DRN::CDRNEndpoint endpoint;
        REQUIRE_TRUE( clients[ 1 ]->GetEndpointOverLink( *toHub[ 1 ], group[ 2 ].GetLocalPeerId(), endpoint ) );
        DRN::CDRNConnectorPtr connector = group[ 1 ].GetNode().Connect( DRN::CDRNEndpointList( endpoint ) );
        REQUIRE_TRUE( PumpUntil( recorders[ 0 ].operationalCount, 1, 10000 ) && PumpUntil( recorders[ 1 ].operationalCount, 1, 10000 ) );
        DRN::CDRNPeerLinkPtr ab = recorders[ 0 ].links.back();
        DRN::CDRNPeerLinkPtr ba = recorders[ 1 ].links.back();
        ASSERT_TRUE( ab->IsProtected() && ab->GetRemoteNodeId() == group[ 2 ].GetNode().GetSettings().m_nodeId );
        CNumberedStream there( ab, ba );
        CNumberedStream back( ba, ab );
        CRelayNet::Traffic( 500, &there, &back );
        ASSERT_TRUE( CRelayNet::HasAllArrived( there ) && CRelayNet::HasAllArrived( back ) );
        ASSERT_TRUE( SendLarge( ab, recorders[ 1 ] ) && SendLarge( ba, recorders[ 0 ] ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Over the member: " << group[ 0 ].GetNode().GetRelayService()->GetForwardedBytes() << " bytes forwarded, " <<
            group[ 0 ].GetNode().GetRelayService()->GetDroppedBytes() << " dropped, " << ab->GetUnackedCount() << " not acknowledged, " << ab->GetSendBacklogBytes() << " waiting" );
        ASSERT_TRUE( group[ 0 ].GetNode().GetRelayService()->GetForwardedBytes() > 40000 );

        // given up: what went over it ends, the links of the session stay
        clients[ 1 ]->UnbindOverLink( *toHub[ 1 ] );
        for ( UInt32 i=0; i<3000 && !ab->IsClosed(); ++i )
            PumpFor( 5 );
        ASSERT_TRUE( ab->IsClosed() );
        PumpFor( 100 );
        ASSERT_TRUE( 1 == group[ 0 ].GetNode().GetRelayService()->GetBindingCount() );
        ASSERT_TRUE( toHub[ 1 ]->IsOperational() && group[ 1 ].IsActive() && clients[ 0 ]->IsBoundOverLink( *fromHub, "back" ) );
        // a link that belongs to no session is no way for that
        ASSERT_FALSE( clients[ 1 ]->BindOverLink( ba, TestRealm ) );
        ASSERT_TRUE( clients[ 1 ]->BindOverLink( toHub[ 1 ], TestRealm ) );
        PumpFor( 200 );
        ASSERT_TRUE( clients[ 1 ]->IsBoundOverLink( *toHub[ 1 ], TestRealm ) );
        connector.Unlink();
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNRelayRouteTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.RelayRoute" );

    PerformRouteLogicTests();
    PerformRouteNetworkTests();
    PerformBindingTests();
}
