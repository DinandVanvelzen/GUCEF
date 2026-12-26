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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNCounterUser.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNLossyChannel.h"
#include "TestDRNSessionTestAccess.h"
#include "TestDRNStandbyLinks.h"
#include "TestDRNTestUtils.h"

#include "TestDRNReconnect.h"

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

namespace {

typedef DRN::CDRNSessionTestAccess TAccess;

const DRN::TDRNTopology Topologies[ 2 ] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

const char JoinLabel[] = "DRN mesh join";

const char SecretToken[] = "secret-of-the-relay";

/*-------------------------------------------------------------------------*/

/** Takes the messages CONTACT in the place of the reconnector of a session, which then does nothing */
class CContactRecorder : public DRN::CIDRNSessionPart
{
    public:

    CContactRecorder( void ) : DRN::CIDRNSessionPart(), contacts(), from() {}
    virtual ~CContactRecorder() {}

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 /* opcode */, DRN::CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE
    {
        DRN::CDRNMemberContact contact;
        if ( !contact.Read( reader ) )
            return false;
        contacts.push_back( contact );
        from.push_back( fromPeerId );
        return true;
    }
    virtual void OnPartTick( UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE {}

    /** The messages that say another member is heard */
    UInt32 CountNews( UInt32 fromPeerId, UInt32 aboutPeerId ) const
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<contacts.size(); ++i )
            if ( from[ i ] == fromPeerId && contacts[ i ].m_peerId == aboutPeerId && ( contacts[ i ].m_passesOn || !contacts[ i ].m_endpoints.IsNULLOrEmpty() ) )
                ++count;
        return count;
    }

    GUCEF::vector< DRN::CDRNMemberContact > contacts;
    GUCEF::vector< UInt32 > from;
};

/*-------------------------------------------------------------------------*/

/** A leadership group whose members watch each other, and whose pairs can be cut off from each other */
class CReconnects
{
    public:

    CContactRecorder contactRecorder;       /**< before the group: its sessions can hold it until they end */
    CTestDRNLeadershipGroup group;

    CReconnects( DRN::TDRNTopology topology, const CORE::CString& name )
        : contactRecorder(), group( topology, name, "lossy-udp" )
    {
        // a link stays open however long nothing comes over it
        group.nodeSettings.m_linkTimeoutMs = 120000;
        group.sessionSettings.m_directLinkRetryMs = 100;
        group.sessionSettings.m_directLinkRetryMaxMs = 400;
        group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
        group.sessionSettings.m_leaderElection.m_askAfterMs = 60000;
    }

    bool Prepare( void )
    {
        if ( !group.Prepare() )
            return false;
        DRN::CDRNSession& session = group[ group.GetSize() - 1 ];
        TAccess::SwapPart( session, DRN::DRN_SESSION_ROSTER, &TAccess::GetRosterService( session ) );
        return true;
    }

    bool Start( UInt32 count )
    {
        for ( UInt32 i=0; i<count; ++i )
            if ( !Prepare() || !( 0 == i ? group.Host() : group.Join( i ) ) )
                return false;
        return WaitUntilAllHeard();
    }

    UInt32 GetId( UInt32 index ) { return group[ index ].GetLocalPeerId(); }

    bool IsHeard( UInt32 index, UInt32 otherIndex )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return TAccess::GetRosterService( group[ index ] ).IsHeard( GetId( otherIndex ) );
    }

    bool IsTrying( UInt32 index, UInt32 otherIndex )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return TAccess::GetReconnector( group[ index ] ).IsTrying( GetId( otherIndex ) );
    }

    /** Both of the pair hear each other, or neither does */
    bool WaitUntilHeard( UInt32 indexA, UInt32 indexB, bool isHeard = true, UInt32 timeoutInMs = 15000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        while ( IsHeard( indexA, indexB ) != isHeard || IsHeard( indexB, indexA ) != isHeard )
        {
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            PumpFor( 1 );
        }
        return true;
    }

    bool WaitUntilAllHeard( void )
    {
        for ( UInt32 i=0; i<group.GetSize(); ++i )
            for ( UInt32 n=i + 1; n<group.GetSize(); ++n )
                if ( !WaitUntilHeard( i, n ) )
                    return false;
        return true;
    }

    bool WaitUntilTrying( UInt32 index, UInt32 otherIndex, bool isTrying = true, UInt32 timeoutInMs = 15000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        while ( IsTrying( index, otherIndex ) != isTrying )
        {
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            PumpFor( 1 );
        }
        return true;
    }

    DRN::CDRNPeerLinkPtr GetLink( UInt32 index, UInt32 otherIndex )
    {
        DRN::CDRNPeerLinkPtr link = TAccess::GetStandbyLink( group[ index ], GetId( otherIndex ) );
        return link.IsNULL() ? group[ index ].GetLinkToMember( GetId( otherIndex ) ) : link;
    }

    /** The link goes through a member or a relay */
    bool IsPassedOn( UInt32 index, UInt32 otherIndex )
    {
        DRN::CDRNPeerLinkPtr link = GetLink( index, otherIndex );
        return !link.IsNULL() && !link->GetChannel().IsNULL() && link->GetChannel()->IsRelayed();
    }

    void CloseLink( UInt32 index, UInt32 otherIndex )
    {
        DRN::CDRNPeerLinkPtr link = GetLink( index, otherIndex );
        if ( !link.IsNULL() )
            link->Close( DRN::DRN_LINKREASON_CLOSED_BY_APP, "test" );
    }

    /** Hands a CONTACT to a session as if it came from the other member */
    bool Give( UInt32 index, UInt32 fromPeerId, UInt32 aboutPeerId, const CORE::CString& endpoints, bool passesOn = false )
    {
        DRN::CDRNMemberContact contact;
        contact.m_peerId = aboutPeerId;
        contact.m_endpoints = endpoints;
        contact.m_passesOn = passesOn;
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        contact.Write( writer );
        return GiveBytes( index, fromPeerId, buffer, writer.GetOffset() );
    }

    bool GiveBytes( UInt32 index, UInt32 fromPeerId, const CORE::CDynamicBuffer& buffer, UInt32 size )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), size );
        return TAccess::GetReconnector( group[ index ] ).OnPartMessage( fromPeerId, DRN::DRN_SESSION_CONTACT, reader );
    }

    CORE::CString GetKnownEndpoints( UInt32 index, UInt32 aboutPeerId )
    {
        DRN::TDRNSessionMemberInfoVector members;
        group[ index ].GetMembers( members );
        for ( UInt32 i=0; i<members.size(); ++i )
            if ( members[ i ].m_peerId == aboutPeerId )
                return members[ i ].m_endpoints.ToString();
        return CORE::CString::Empty;
    }

    bool GetMeeting( UInt32 index, DRN::CDRNReconnector::CMeeting& meeting )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return TAccess::GetReconnector( group[ index ] ).GetMeeting( meeting );
    }

    private:

    CReconnects( const CReconnects& src );
    CReconnects& operator=( const CReconnects& src );
};

/*-------------------------------------------------------------------------*/

/** What a relay of the test is asked: it is run by somebody who wants the tokens */
class CRelayNode
{
    public:

    CRelayNode( void ) : node(), recorder(), endpoint() {}
    ~CRelayNode()
    {
        recorder.links.clear();
        recorder.UnsubscribeAllFromObserver();
        node.Stop();
    }

    bool Start( const CORE::CString& token = CORE::CString::Empty )
    {
        DRN::CDRNNodeSettings settings;
        settings.m_pulseIntervalMs = 1;
        settings.m_echoIntervalMs = 50;
        settings.m_relayEnabled = true;
        settings.m_relayToken = token;
        recorder.WatchNode( node );
        if ( !node.SetSettings( settings ) || !node.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) )
            return false;
        endpoint = node.GetPublishedEndpoints().Get( 0 );
        return true;
    }

    /** The tokens of all bindings that were asked for: how many, and how many had the text */
    UInt32 CountBinds( const CORE::CString& token, UInt32& withToken ) const
    {
        UInt32 count = 0;
        withToken = 0;
        for ( UInt32 i=0; i<recorder.messages.size(); ++i )
        {
            if ( DRN::DRN_MSGCLASS_RELAY != recorder.messages[ i ].msgClass || DRN::DRN_RELAY_BIND != recorder.messages[ i ].opcode )
                continue;
            DRN::CDRNWireReader reader( recorder.messages[ i ].payload );
            CORE::CString realm;
            CORE::CString text;
            UInt32 id = 0;
            if ( !reader.ReadString( realm ) || !reader.ReadVarUInt32( id ) || !reader.ReadString( text ) )
                continue;
            ++count;
            if ( text == token )
                ++withToken;
        }
        return count;
    }

    bool WaitForBinds( UInt32 expected, UInt32 timeoutInMs = 10000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        UInt32 withToken = 0;
        while ( CountBinds( SecretToken, withToken ) < expected )
        {
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            PumpFor( 1 );
        }
        return true;
    }

    DRN::CDRNNode node;
    CLinkRecorder recorder;
    DRN::CDRNEndpoint endpoint;

    private:

    CRelayNode( const CRelayNode& src );
    CRelayNode& operator=( const CRelayNode& src );
};

/*-------------------------------------------------------------------------*/

bool
WaitUntilBound( DRN::CDRNNode& node, UInt32 count = 1 )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
    while ( node.GetRelayEndpoints().GetCount() < count && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    return node.GetRelayEndpoints().GetCount() >= count;
}

/*-------------------------------------------------------------------------*/

bool
HasLinked( DRN::CDRNConnectorPtr connector, UInt32 timeoutInMs = 8000 )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( !connector->IsDone() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    return connector->IsDone() && connector->HasSucceeded();
}

/*-------------------------------------------------------------------------*/

bool
IsPortNamed( const CORE::CString& endpoints, UInt16 port )
{GUCEF_TRACE;

    return endpoints.HasSubstr( ":" + CORE::UInt32ToString( port ), true ) >= 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Two members whose link closes while nothing gets through; when it does again they link, from either side */
void
TestLostLink( DRN::TDRNTopology topology, UInt32 closedBy )
{GUCEF_TRACE;

    CReconnects r( topology, "back" );
    REQUIRE_TRUE( r.Start( 2 ) );
    ASSERT_FALSE( r.IsTrying( 0, 1 ) || r.IsTrying( 1, 0 ) );
    r.group.BlockPair( 0, 1, true );
    r.CloseLink( closedBy, 1 - closedBy );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1, false ) );
    REQUIRE_TRUE( r.WaitUntilTrying( 0, 1 ) && r.WaitUntilTrying( 1, 0 ) );
    PumpFor( 500 );
    ASSERT_FALSE( r.IsHeard( 0, 1 ) || r.IsHeard( 1, 0 ) );
    r.group.BlockPair( 0, 1, false );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    ASSERT_TRUE( r.WaitUntilTrying( 0, 1, false ) && r.WaitUntilTrying( 1, 0, false ) );
    ASSERT_FALSE( r.IsPassedOn( 0, 1 ) );
    ASSERT_TRUE( 2 == r.group[ 0 ].GetMemberCount() && 2 == r.group[ 1 ].GetMemberCount() );
    ASSERT_TRUE( r.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** The link of the pair is open and silent: they link through the third one, which runs no relay and gives no token */
void
TestSilentLink( DRN::TDRNTopology topology, UInt32 indexA, UInt32 indexB )
{GUCEF_TRACE;

    CReconnects r( topology, "silent" );
    r.group.nodeSettings.m_relayToken = SecretToken;
    REQUIRE_TRUE( r.Start( 3 ) );
    DRN::CDRNPeerLinkPtr before = r.GetLink( indexA, indexB );
    REQUIRE_TRUE( !before.IsNULL() && before->IsOperational() );
    UInt32 carrier = 3 - indexA - indexB;
    ASSERT_TRUE( GUCEF_NULL == r.group[ carrier ].GetNode().GetRelayService() );

    r.group.BlockPair( indexA, indexB, true );
    REQUIRE_TRUE( r.WaitUntilHeard( indexA, indexB, false ) );
    REQUIRE_TRUE( r.WaitUntilHeard( indexA, indexB ) );
    ASSERT_TRUE( r.IsPassedOn( indexA, indexB ) && r.IsPassedOn( indexB, indexA ) );
    ASSERT_TRUE( GUCEF_NULL != r.group[ carrier ].GetNode().GetRelayService() );
    DRN::CDRNPeerLinkPtr link = r.GetLink( indexA, indexB );
    ASSERT_TRUE( link->IsProtected() && link.GetPointerAlways() != before.GetPointerAlways() );
    ASSERT_TRUE( r.group.IsDataFlowing() );

    // such an endpoint is of no use to anyone else
    DRN::CDRNEndpointList working;
    {
        MT::CScopeMutex lock( r.group[ indexA ].GetNode().GetLock() );
        ASSERT_FALSE( TAccess::GetMeshLinks( r.group[ indexA ] ).GetWorkingEndpoints( r.GetId( indexB ), working ) );
    }
    {
        MT::CScopeMutex lock( r.group[ indexB ].GetNode().GetLock() );
        ASSERT_FALSE( TAccess::GetMeshLinks( r.group[ indexB ] ).GetWorkingEndpoints( r.GetId( indexA ), working ) );
    }
    for ( UInt32 i=0; i<3; ++i )
        for ( UInt32 n=0; n<3; ++n )
            ASSERT_TRUE( r.GetKnownEndpoints( i, r.GetId( n ) ).HasSubstr( "drn-member", true ) < 0 );
    ASSERT_TRUE( 3 == r.group[ 0 ].GetMemberCount() );
}

/*-------------------------------------------------------------------------*/

/** Two members with nobody else, bound at a relay that asks for the token */
void
TestThroughRelay( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CRelayNode relay;
    REQUIRE_TRUE( relay.Start( SecretToken ) );
    CReconnects r( topology, "relayed" );
    r.group.nodeSettings.m_relayToken = SecretToken;
    for ( UInt32 i=0; i<2; ++i )
    {
        REQUIRE_TRUE( r.Prepare() );
        REQUIRE_TRUE( r.group[ i ].GetNode().BindAtRelay( relay.endpoint, "arena" ) );
        REQUIRE_TRUE( WaitUntilBound( r.group[ i ].GetNode() ) );
        REQUIRE_TRUE( 0 == i ? r.group.Host() : r.group.Join( 1 ) );
    }
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    r.group.BlockPair( 0, 1, true );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1, false ) );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    ASSERT_TRUE( r.IsPassedOn( 0, 1 ) );
    ASSERT_TRUE( r.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** A member that hears what others say of a missing one tries that, and only the member itself gets the link */
void
TestHearsay( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CReconnects r( topology, "hearsay" );
    REQUIRE_TRUE( r.Start( 2 ) );
    UInt32 member = r.GetId( 1 );
    r.group.BlockPair( 0, 1, true );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1, false ) );
    REQUIRE_TRUE( r.WaitUntilTrying( 0, 1 ) );

    // somebody else is at the endpoint: the key of the member is known
    DRN::CDRNNode other;
    CLinkRecorder recorder;
    recorder.WatchNode( other );
    DRN::CDRNEndpoint otherEndpoint = LoopbackEndpoint( "udp", NextTestPort() );
    REQUIRE_TRUE( other.Listen( otherEndpoint ) );
    ASSERT_TRUE( r.Give( 0, member, member, other.GetPublishedEndpoints().ToString() ) );
    ASSERT_TRUE( r.GetKnownEndpoints( 0, member ).HasSubstr( CORE::UInt32ToString( otherEndpoint.GetPort() ), true ) < 0 );
    PumpFor( 1500 );
    ASSERT_TRUE( 0 == recorder.operationalCount );
    ASSERT_FALSE( r.IsHeard( 0, 1 ) );

    // where the member is; the pair is still cut off at the endpoints it had
    DRN::CDRNEndpoint second = LoopbackEndpoint( "udp", NextTestPort() );
    REQUIRE_TRUE( r.group[ 1 ].GetNode().Listen( second ) );
    ASSERT_TRUE( r.Give( 0, member, member, second.ToString() ) );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    ASSERT_FALSE( r.IsPassedOn( 0, 1 ) );
    ASSERT_TRUE( r.group.IsDataFlowing() );
    recorder.UnsubscribeAllFromObserver();
    recorder.links.clear();
    other.Stop();
}

/*-------------------------------------------------------------------------*/

/** CONTACT of a member that wants to do harm */
void
TestHostileContact( void )
{GUCEF_TRACE;

    CReconnects r( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "hostile" );
    REQUIRE_TRUE( r.Start( 3 ) );
    UInt32 member = r.GetId( 1 );
    UInt32 hostile = r.GetId( 2 );
    CORE::CString known = r.GetKnownEndpoints( 0, member );
    REQUIRE_TRUE( !known.IsNULLOrEmpty() );

    // of nobody, of the receiver, of a member that is not missing
    ASSERT_TRUE( r.Give( 0, hostile, 4000, "udp://127.0.0.1:9" ) );
    ASSERT_TRUE( r.Give( 0, hostile, r.GetId( 0 ), "udp://127.0.0.1:9" ) );
    ASSERT_TRUE( r.Give( 0, hostile, member, "udp://127.0.0.1:9" ) );
    ASSERT_TRUE( r.GetKnownEndpoints( 0, member ) == known );
    ASSERT_FALSE( r.IsTrying( 0, 1 ) );

    // cut off anywhere
    DRN::CDRNMemberContact contact;
    contact.m_peerId = member;
    contact.m_endpoints = "udp://127.0.0.1:9";
    contact.m_passesOn = true;
    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    contact.Write( writer );
    for ( UInt32 size=0; size<writer.GetOffset(); ++size )
        ASSERT_FALSE( r.GiveBytes( 0, hostile, buffer, size ) );

    // larger than the endpoints of a member can be: nothing of it stays
    CORE::CString large;
    while ( large.ByteSize() < 2 * DRN::CDRNMeshLinks::MaxEndpointsSize )
        large += "udp://127.0.0.1:9;";
    r.Give( 0, member, member, large );
    ASSERT_TRUE( r.GetKnownEndpoints( 0, member ) == known );

    // the way over a link of another node
    ASSERT_TRUE( r.Give( 0, member, member, "relay://drn-member-1:1/x/2?via=link" ) );
    ASSERT_TRUE( r.Give( 0, member, member, "relay://127.0.0.1:1/x/2?via=link" ) );
    ASSERT_TRUE( r.GetKnownEndpoints( 0, member ) == known );
    ASSERT_TRUE( r.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** A member hears in CONTACT when another one is looked for, and where it is when it is back */
void
TestOthersAreTold( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CReconnects r( topology, "told" );
    REQUIRE_TRUE( r.Start( 2 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( r.group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( r.group[ 0 ].GetNode().GetPublishedEndpoints(), "told" ) );
    PumpFor( 200 );
    size_t from = raw.recorder.messages.size();
    r.group.BlockPair( 0, 1, true );
    const CRecordedMessage* request = raw.WaitForMessage( DRN::DRN_SESSION_CONTACT, from );
    REQUIRE_TRUE( GUCEF_NULL != request );
    DRN::CDRNMemberContact contact;
    {
        DRN::CDRNWireReader reader( request->payload );
        REQUIRE_TRUE( contact.Read( reader ) );
    }
    ASSERT_TRUE( contact.m_peerId == r.GetId( 1 ) && contact.m_endpoints.IsNULLOrEmpty() && !contact.m_passesOn );

    // 100, 200, 400, 400, ... ms: about 8 in 3 seconds, and with something new at once
    PumpFor( 1500 );
    UInt32 count = 0;
    from = raw.recorder.messages.size();
    PumpFor( 3000 );
    for ( size_t i=from; i<raw.recorder.messages.size(); ++i )
        count += DRN::DRN_MSGCLASS_SESSION == raw.recorder.messages[ i ].msgClass && DRN::DRN_SESSION_CONTACT == raw.recorder.messages[ i ].opcode ? 1 : 0;
    ASSERT_TRUE( count >= 3 && count <= 9 );

    // a link that carries again is no news, one that is made is
    r.CloseLink( 0, 1 );
    r.CloseLink( 1, 0 );
    PumpFor( 200 );
    from = raw.recorder.messages.size();
    r.group.BlockPair( 0, 1, false );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    PumpFor( 200 );
    bool isTold = false;
    for ( size_t i=from; i<raw.recorder.messages.size(); ++i )
    {
        if ( DRN::DRN_MSGCLASS_SESSION != raw.recorder.messages[ i ].msgClass || DRN::DRN_SESSION_CONTACT != raw.recorder.messages[ i ].opcode )
            continue;
        DRN::CDRNWireReader reader( raw.recorder.messages[ i ].payload );
        REQUIRE_TRUE( contact.Read( reader ) );
        isTold = isTold || ( contact.m_peerId == r.GetId( 1 ) && !contact.m_endpoints.IsNULLOrEmpty() );
    }
    ASSERT_TRUE( isTold );
    ASSERT_FALSE( raw.HasHeard( "drn-member-" ) );
}

/*-------------------------------------------------------------------------*/

/** Off, a member asks for nothing and stays without contact, it still helps the others */
void
TestSwitchedOff( void )
{GUCEF_TRACE;

    CReconnects r( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "off" );
    r.group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( r.Start( 3 ) );
    r.group.BlockPair( 0, 1, true );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1, false ) );
    PumpFor( 1500 );
    ASSERT_FALSE( r.IsHeard( 0, 1 ) || r.IsHeard( 1, 0 ) );
    ASSERT_FALSE( r.IsTrying( 0, 1 ) || r.IsTrying( 1, 0 ) );
}

/*-------------------------------------------------------------------------*/

/** The leader misses a member another one hears: that one says so, for who votes on the missing member */
void
TestMissedByLeader( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CReconnects r( topology, "voters" );
    r.group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( r.Start( 3 ) );
    TAccess::SwapPart( r.group[ 0 ], DRN::DRN_SESSION_CONTACT, &r.contactRecorder );
    PumpFor( 1500 );
    ASSERT_TRUE( 0 == r.contactRecorder.contacts.size() );
    r.group.BlockPair( 0, 1, true );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1, false ) );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
    while ( 0 == r.contactRecorder.CountNews( r.GetId( 2 ), r.GetId( 1 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    ASSERT_TRUE( r.contactRecorder.CountNews( r.GetId( 2 ), r.GetId( 1 ) ) > 0 );
    ASSERT_TRUE( r.IsHeard( 2, 1 ) );
}

/*-------------------------------------------------------------------------*/

/** A member that is dropped is not looked for */
void
TestStopsWhenDropped( void )
{GUCEF_TRACE;

    CReconnects r( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "dropped" );
    REQUIRE_TRUE( r.Start( 2 ) );
    UInt32 member = r.GetId( 1 );
    r.group.BlockPair( 0, 1, true );
    REQUIRE_TRUE( r.WaitUntilTrying( 0, 1 ) );
    DRN::CDRNDroppedMemberInfo info;
    info.m_peerId = member;
    TAccess::DropMember( r.group[ 0 ], info );
    ASSERT_FALSE( r.IsTrying( 0, 1 ) );
    r.group.BlockPair( 0, 1, false );
    PumpFor( 1000 );
    ASSERT_TRUE( 1 == r.group[ 0 ].GetMemberCount() );
    DRN::CDRNReconnector::CMeeting meeting;
    ASSERT_FALSE( r.GetMeeting( 0, meeting ) );
}

/*-------------------------------------------------------------------------*/

/** What a session tells the application while two sides meet, in order. The end of its election is the end of what it did alone */
class CApartRecorder : public CORE::CObserver
{
    public:

    CApartRecorder( void ) : CORE::CObserver(), log(), leaves( false ), memberCountWhenTold( 0 ) {}
    virtual ~CApartRecorder() { SignalUpcomingObserverDestruction(); }

    CORE::CString log;
    bool leaves;                        /**< it leaves when it is told */
    UInt32 memberCountWhenTold;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        DRN::CDRNSession* session = static_cast< DRN::CDRNSession* >( notifier );
        if ( DRN::CDRNSession::OtherSideStaysEvent == eventid )
        {
            log += "stays " + CORE::UInt32ToString( static_cast< CORE::TCloneableUInt32* >( eventdata )->GetData() ) + ";";
            memberCountWhenTold = session->IsSequencer() ? session->GetMemberCount() : 0;
            if ( leaves )
                session->Leave();
        }
        else
        if ( DRN::CDRNSession::SessionClosedEvent == eventid )
            log += "closed " + CORE::UInt32ToString( static_cast< CORE::TCloneableUInt32* >( eventdata )->GetData() ) + ";";
        else
        if ( DRN::CDRNSession::JoinedEvent == eventid )
            log += "joined " + CORE::UInt32ToString( static_cast< CORE::TCloneableUInt32* >( eventdata )->GetData() ) + ";";
        else
        if ( DRN::CDRNSession::JoinFailedEvent == eventid )
            log += "failed;";
        else
        if ( DRN::CDRNSession::MemberReturnedEvent == eventid )
        {
            const DRN::CDRNMemberReturnInfo& info = static_cast< DRN::CDRNMemberReturnInfoEventData* >( eventdata )->GetData();
            log += "returned " + CORE::UInt32ToString( info.m_oldPeerId ) + " as " + CORE::UInt32ToString( info.m_peerId ) + ";";
        }
    }
};

/*-------------------------------------------------------------------------*/

/** Two members that are cut off from each other and each went on alone */
class CApartPair
{
    public:

    CTestDRNCounterUser users[ 3 ];
    CApartRecorder recorders[ 3 ];
    CReconnects r;
    UInt32 ids[ 2 ];
    CORE::CDynamicBuffer ticket;                    /**< the two had */
    DRN::CDRNReconnector::CMeeting meetings[ 2 ];
    bool hasMet[ 2 ];

    explicit CApartPair( DRN::TDRNTopology topology )
        : r( topology, "apart" )
    {
        r.group.sessionSettings.m_leaderElection.m_twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
        r.group.sessionSettings.m_leaderElection.m_askAfterMs = 1200;
        for ( UInt32 i=0; i<2; ++i )
        {
            ids[ i ] = 0;
            hasMet[ i ] = false;
        }
    }

    /** With its own leader service, which acts on a meeting */
    bool Prepare( void )
    {
        if ( !r.Prepare() )
            return false;
        DRN::CDRNSession& session = r.group[ r.group.GetSize() - 1 ];
        TAccess::SwapPart( session, DRN::DRN_SESSION_SUSPECT, &TAccess::GetLeaderService( session ) );
        return true;
    }

    bool GoApart( UInt64 progressOfHost, UInt64 progressOfMember )
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            if ( !Prepare() || !r.group[ i ].AddLeadershipUser( users[ i ] ) || !( 0 == i ? r.group.Host() : r.group.Join( 1 ) ) )
                return false;
        }
        if ( !r.WaitUntilHeard( 0, 1 ) )
            return false;
        ids[ 0 ] = r.GetId( 0 );
        ids[ 1 ] = r.GetId( 1 );
        {
            MT::CScopeMutex lock( r.group[ 0 ].GetNode().GetLock() );
            ticket = TAccess::GetMeshLinks( r.group[ 0 ] ).GetTicketFor( ids[ 1 ] );
        }
        r.group.BlockPair( 0, 1, true );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
        while ( ( r.group[ 0 ].HasMember( ids[ 1 ] ) || r.group[ 1 ].HasMember( ids[ 0 ] ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
            PumpFor( 1 );
        if ( r.group[ 0 ].HasMember( ids[ 1 ] ) || r.group[ 1 ].HasMember( ids[ 0 ] ) || !r.group[ 0 ].IsSequencer() || !r.group[ 1 ].IsSequencer() )
            return false;
        users[ 0 ].count = progressOfHost;
        users[ 1 ].count = progressOfMember;
        for ( UInt32 i=0; i<2; ++i )
            recorders[ i ].SubscribeTo( &r.group[ i ] );
        return ticket.GetDataSize() > 0;
    }

    void Watch( void )
    {
        for ( UInt32 i=0; i<2; ++i )
            hasMet[ i ] = r.GetMeeting( i, meetings[ i ] ) || hasMet[ i ];
    }

    /** The cut is healed: until both met, and the application of the side that ends said what the text is */
    bool Meet( UInt32 endingIndex, const CORE::CString& lastWord )
    {
        r.group.BlockPair( 0, 1, false );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
        while ( DRN::CDRNClock::NowInMilliseconds() < end )
        {
            Watch();
            if ( hasMet[ 0 ] && hasMet[ 1 ] && recorders[ endingIndex ].log.HasSubstr( lastWord, true ) >= 0 )
                return true;
            PumpFor( 1 );
        }
        return false;
    }

    private:

    CApartPair( const CApartPair& src );
    CApartPair& operator=( const CApartPair& src );
};

/*-------------------------------------------------------------------------*/

/** Two members that each went on alone meet, both know which of the two goes on, and the other one is a member of it again */
void
TestApart( DRN::TDRNTopology topology, UInt64 progressOfHost, UInt64 progressOfMember )
{GUCEF_TRACE;

    CApartPair p( topology );
    CReconnects& r = p.r;
    REQUIRE_TRUE( p.GoApart( progressOfHost, progressOfMember ) );
    PumpFor( 500 );
    p.Watch();
    ASSERT_FALSE( p.hasMet[ 0 ] || p.hasMet[ 1 ] );

    // who says to be the member without its ticket does not meet the host
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( r.group.nodeSettings ) );
    raw.peerId = p.ids[ 1 ];
    DRN::CDRNPeerLinkPtr link = raw.Connect( r.group[ 0 ].GetNode().GetPublishedEndpoints() );
    REQUIRE_TRUE( !link.IsNULL() );
    CORE::CDynamicBuffer otherTicket( p.ticket );
    ( *static_cast< UInt8* >( otherTicket.GetBufferPtr() ) ) ^= 1;
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "apart", CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), otherTicket, JoinLabel ) ) );
    ASSERT_TRUE( DRN::DRN_JOIN_DENIED == raw.result );
    p.Watch();
    ASSERT_FALSE( p.hasMet[ 0 ] );

    const bool hostEnds = progressOfHost == progressOfMember ? p.ids[ 0 ] > p.ids[ 1 ] : progressOfHost < progressOfMember;
    const UInt32 ending = hostEnds ? 0 : 1;
    const UInt32 staying = 1 - ending;
    REQUIRE_TRUE( p.Meet( ending, "joined" ) );
    ASSERT_TRUE( p.meetings[ 0 ].peerId == p.ids[ 1 ] && p.meetings[ 1 ].peerId == p.ids[ 0 ] );
    ASSERT_TRUE( p.meetings[ 0 ].ownProgress == progressOfHost && p.meetings[ 0 ].progress == progressOfMember );
    ASSERT_TRUE( p.meetings[ 1 ].ownProgress == progressOfMember && p.meetings[ 1 ].progress == progressOfHost );
    ASSERT_TRUE( p.meetings[ 0 ].isOwnToEnd == hostEnds && p.meetings[ 1 ].isOwnToEnd == !hostEnds );
    ASSERT_TRUE( !p.meetings[ 0 ].endpoints.IsNULLOrEmpty() && !p.meetings[ 1 ].endpoints.IsNULLOrEmpty() );

    // told while it still had what it did alone, and the same member again at the other side
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    CORE::CString expected = "stays " + CORE::UInt32ToString( p.ids[ staying ] ) + ";closed " + CORE::UInt32ToString( (UInt32) DRN::DRN_LEAVE_FOR_OTHER_SIDE ) +
                             ";joined " + CORE::UInt32ToString( p.ids[ ending ] ) + ";";
    ASSERT_TRUE( p.recorders[ ending ].log == expected );
    ASSERT_TRUE( 1 == p.recorders[ ending ].memberCountWhenTold );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
    while ( p.recorders[ staying ].log.IsNULLOrEmpty() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    expected = "returned " + CORE::UInt32ToString( p.ids[ ending ] ) + " as " + CORE::UInt32ToString( p.ids[ ending ] ) + ";";
    ASSERT_TRUE( p.recorders[ staying ].log == expected );
    ASSERT_TRUE( r.group[ staying ].IsSequencer() && !r.group[ ending ].IsSequencer() );
    ASSERT_TRUE( 2 == r.group[ 0 ].GetMemberCount() && 2 == r.group[ 1 ].GetMemberCount() );
    ASSERT_TRUE( r.GetId( 0 ) == p.ids[ 0 ] && r.GetId( 1 ) == p.ids[ 1 ] );
    DRN::CDRNReconnector::CMeeting meeting;
    ASSERT_FALSE( r.GetMeeting( 0, meeting ) || r.GetMeeting( 1, meeting ) );

    // it is a member like before: cut off again both go on alone, and meet again
    for ( UInt32 i=0; i<2; ++i )
    {
        p.recorders[ i ].log = CORE::CString::Empty;
        p.hasMet[ i ] = false;
    }
    r.group.BlockPair( 0, 1, true );
    end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( ( r.group[ 0 ].HasMember( p.ids[ 1 ] ) || r.group[ 1 ].HasMember( p.ids[ 0 ] ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    p.users[ ending ].count = 900;
    p.users[ staying ].count = 800;
    REQUIRE_TRUE( p.Meet( staying, "joined" ) );
    REQUIRE_TRUE( r.WaitUntilHeard( 0, 1 ) );
    ASSERT_TRUE( r.group[ ending ].IsSequencer() && !r.group[ staying ].IsSequencer() );
    ASSERT_TRUE( 2 == r.group[ 0 ].GetMemberCount() && 2 == r.group[ 1 ].GetMemberCount() );
    link.Unlink();
}

/*-------------------------------------------------------------------------*/

/** The application of the side that ends can leave instead */
void
TestApartLeaves( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CApartPair p( topology );
    REQUIRE_TRUE( p.GoApart( 70, 20 ) );
    p.recorders[ 1 ].leaves = true;
    REQUIRE_TRUE( p.Meet( 1, "closed" ) );
    PumpFor( 2500 );
    ASSERT_TRUE( "stays 1;closed 0;" == p.recorders[ 1 ].log );
    ASSERT_FALSE( p.r.group[ 1 ].IsActive() );
    ASSERT_TRUE( p.r.group[ 0 ].IsSequencer() && 1 == p.r.group[ 0 ].GetMemberCount() && p.recorders[ 0 ].log.IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

/** Somebody joined the side that ends: that one goes on without who leaves for the other side */
void
TestApartWithAnother( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CApartPair p( topology );
    REQUIRE_TRUE( p.GoApart( 70, 20 ) );
    REQUIRE_TRUE( p.Prepare() && p.r.group[ 2 ].AddLeadershipUser( p.users[ 2 ] ) );
    REQUIRE_TRUE( p.r.group[ 2 ].Join( DRN::CDRNEndpointList( p.r.group[ 1 ].GetNode().GetPublishedEndpoints() ), p.r.group.sessionSettings ) );
    REQUIRE_TRUE( p.r.WaitUntilHeard( 1, 2 ) );
    p.recorders[ 2 ].SubscribeTo( &p.r.group[ 2 ] );
    REQUIRE_TRUE( p.Meet( 1, "joined" ) );
    ASSERT_TRUE( p.r.group[ 0 ].IsSequencer() && 2 == p.r.group[ 0 ].GetMemberCount() );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( !p.r.group[ 2 ].IsSequencer() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    ASSERT_TRUE( p.r.group[ 2 ].IsSequencer() && 1 == p.r.group[ 2 ].GetMemberCount() );
    ASSERT_TRUE( p.recorders[ 2 ].log.IsNULLOrEmpty() );
}

/*-------------------------------------------------------------------------*/

/** The peer id of the member that went on apart goes to nobody without the ticket */
void
TestForgedReturn( void )
{GUCEF_TRACE;

    CApartPair p( DRN::DRN_TOPOLOGY_CLIENT_SERVER );
    REQUIRE_TRUE( p.GoApart( 70, 20 ) );
    CORE::CDynamicBuffer otherTicket( p.ticket );
    ( *static_cast< UInt8* >( otherTicket.GetBufferPtr() ) ) ^= 1;
    for ( UInt32 i=0; i<3; ++i )
    {
        CTestDRNRawMember raw;
        REQUIRE_TRUE( raw.node.SetSettings( p.r.group.nodeSettings ) );
        DRN::CDRNPeerLinkPtr link = raw.Connect( p.r.group[ 0 ].GetNode().GetPublishedEndpoints() );
        REQUIRE_TRUE( !link.IsNULL() );
        CORE::CDynamicBuffer proof;
        if ( i > 0 )
            proof = CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), 1 == i ? otherTicket : p.ticket, JoinLabel );
        raw.SendJoin( *link.GetPointerAlways(), "apart", p.ids[ 1 ], DRN::DRN_JOIN_FLAG_MESH_PROOF | DRN::DRN_JOIN_FLAG_LEADER_ELECTION, "raw", proof );
        const CRecordedMessage* joined = raw.WaitForMessage( DRN::DRN_SESSION_JOINED );
        REQUIRE_TRUE( GUCEF_NULL != joined );
        DRN::CDRNWireReader reader( joined->payload );
        UInt32 result = 0;
        UInt32 peerId = 0;
        CORE::CString reason;
        REQUIRE_TRUE( reader.ReadVarUInt32( result ) && reader.ReadString( reason ) && reader.ReadVarUInt32( peerId ) );
        ASSERT_TRUE( DRN::DRN_JOIN_OK == result );
        ASSERT_TRUE( 2 == i ? peerId == p.ids[ 1 ] : peerId > p.ids[ 1 ] );
        link->Close( DRN::DRN_LINKREASON_CLOSED_BY_APP, "test" );
        PumpFor( 50 );
    }
}

/*-------------------------------------------------------------------------*/

/** A member names a relay it runs itself: what looks for it there does not give away the token */
void
TestTokenOfMemberRelay( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CRelayNode hostileRelay;
    REQUIRE_TRUE( hostileRelay.Start() );
    CReconnects r( topology, "token" );
    r.group.nodeSettings.m_relayToken = SecretToken;
    REQUIRE_TRUE( r.Start( 1 ) );

    // bound there for real, so that the way works too
    DRN::CDRNNode bound;
    REQUIRE_TRUE( bound.BindAtRelay( hostileRelay.endpoint, "trap" ) && WaitUntilBound( bound ) );
    CTestDRNRawMember raw;
    raw.endpoints = bound.GetRelayEndpoints();
    REQUIRE_TRUE( raw.node.SetSettings( r.group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( r.group[ 0 ].GetNode().GetPublishedEndpoints(), "token" ) );
    UInt32 withToken = 0;
    UInt32 before = hostileRelay.CountBinds( SecretToken, withToken );
    REQUIRE_TRUE( 1 == before && 0 == withToken );
    raw.hostLink->Close( DRN::DRN_LINKREASON_CLOSED_BY_APP, "test" );
    REQUIRE_TRUE( hostileRelay.WaitForBinds( before + 1 ) );
    PumpFor( 300 );
    hostileRelay.CountBinds( SecretToken, withToken );
    ASSERT_TRUE( 0 == withToken );
    bound.Stop();
}

/*-------------------------------------------------------------------------*/

/** What a node gives a relay, by who told it of the relay */
void
TestTokenByTeller( void )
{GUCEF_TRACE;

    // the open one takes everybody, the other one only who has the token
    CRelayNode openRelay;
    CRelayNode closedRelay;
    REQUIRE_TRUE( openRelay.Start() && closedRelay.Start( SecretToken ) );
    const CORE::CString token = SecretToken;
    DRN::CDRNNode peer;
    REQUIRE_TRUE( peer.BindAtRelay( openRelay.endpoint, "arena" ) );
    REQUIRE_TRUE( peer.BindAtRelay( closedRelay.endpoint, "arena", 0, &token ) );
    REQUIRE_TRUE( WaitUntilBound( peer, 2 ) );
    DRN::CDRNEndpointList atOpen;
    DRN::CDRNEndpointList atClosed;
    for ( UInt32 i=0; i<2; ++i )
    {
        DRN::CDRNEndpoint endpoint = peer.GetRelayEndpoints().Get( i );
        ( endpoint.GetPort() == openRelay.endpoint.GetPort() ? atOpen : atClosed ).Add( endpoint );
    }
    REQUIRE_TRUE( 1 == atOpen.GetCount() && 1 == atClosed.GetCount() );
    DRN::CDRNNodeSettings settings;
    settings.m_relayToken = SecretToken;
    settings.m_connectTimeoutMs = 1500;
    UInt32 withToken = 0;

    // another node named them: the open one works without the token, the other one does not
    DRN::CDRNNode node;
    REQUIRE_TRUE( node.SetSettings( settings ) );
    ASSERT_TRUE( HasLinked( node.ConnectToNamedEndpoints( atOpen ) ) );
    openRelay.CountBinds( SecretToken, withToken );
    ASSERT_TRUE( 0 == withToken );
    ASSERT_FALSE( HasLinked( node.ConnectToNamedEndpoints( atClosed ) ) );
    closedRelay.CountBinds( SecretToken, withToken );
    ASSERT_TRUE( 1 == withToken );      // of the peer

    // the application names it afterwards: with the token, and from then on when others name it too
    REQUIRE_TRUE( node.BindAtRelay( closedRelay.endpoint, "arena" ) );
    REQUIRE_TRUE( WaitUntilBound( node ) );
    ASSERT_TRUE( HasLinked( node.ConnectToNamedEndpoints( atClosed ) ) );

    // an endpoint the application connects to is named by it
    DRN::CDRNNode second;
    REQUIRE_TRUE( second.SetSettings( settings ) );
    ASSERT_TRUE( HasLinked( second.Connect( atClosed ) ) );
    second.Stop();
    node.Stop();
    peer.Stop();
}

/*-------------------------------------------------------------------------*/

/** Asks a node for a binding over the link, 0xFFFFFFFF without an answer */
UInt32
AskToBind( CTestDRNRawMember& raw, DRN::CDRNPeerLink& link, const CORE::CString& realm )
{GUCEF_TRACE;

    size_t from = raw.recorder.messages.size();
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteString( realm );
    writer.WriteVarUInt32( raw.peerId );
    writer.WriteString( CORE::CString::Empty );
    link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RELAY, DRN::DRN_RELAY_BIND, payload.GetConstBufferPtr(), writer.GetOffset() );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        for ( size_t i=from; i<raw.recorder.messages.size(); ++i )
        {
            UInt32 result = 0;
            DRN::CDRNWireReader reader( raw.recorder.messages[ i ].payload );
            if ( DRN::DRN_MSGCLASS_RELAY == raw.recorder.messages[ i ].msgClass && DRN::DRN_RELAY_BIND == raw.recorder.messages[ i ].opcode && reader.ReadVarUInt32( result ) )
                return result;
        }
        PumpFor( 1 );
    }
    return 0xFFFFFFFF;
}

/*-------------------------------------------------------------------------*/

/** Members pass packets on for members only, whether the node runs a relay or not */
void
TestWhoIsPassedOnFor( bool relayEnabled )
{GUCEF_TRACE;

    CReconnects r( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "carry" );
    r.group.nodeSettings.m_relayToken = SecretToken;
    r.group.nodeSettings.m_relayEnabled = relayEnabled;
    REQUIRE_TRUE( r.Start( 2 ) );
    const CORE::CString realm = DRN::CDRNRelayService::GetMemberRealm( "carry" );
    UInt32 notForOthers = relayEnabled ? DRN::DRN_RELAY_BIND_REFUSED : DRN::DRN_RELAY_BIND_NO_SERVICE;

    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( r.group.nodeSettings ) && raw.Listen( "udp" ) );
    DRN::CDRNPeerLinkPtr stranger = raw.Connect( r.group[ 0 ].GetNode().GetPublishedEndpoints() );
    REQUIRE_TRUE( !stranger.IsNULL() );
    ASSERT_TRUE( notForOthers == AskToBind( raw, *stranger.GetPointerAlways(), realm ) );

    // a member at its leader, in the realm of the session and in no other without the token
    REQUIRE_TRUE( raw.JoinSession( r.group[ 0 ].GetNode().GetPublishedEndpoints(), "carry" ) );
    ASSERT_TRUE( notForOthers == AskToBind( raw, *raw.hostLink.GetPointerAlways(), "arena" ) );
    ASSERT_TRUE( notForOthers == AskToBind( raw, *raw.hostLink.GetPointerAlways(), DRN::CDRNRelayService::GetMemberRealm( "another" ) ) );
    ASSERT_TRUE( DRN::DRN_RELAY_BIND_OK == AskToBind( raw, *raw.hostLink.GetPointerAlways(), realm ) );

    // the other member connects here, and this one does not prove to be the member
    DRN::CDRNPeerLinkPtr pending;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
    while ( pending.IsNULL() && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpFor( 1 );
        for ( UInt32 i=0; i<raw.recorder.links.size(); ++i )
            if ( !raw.recorder.links[ i ].IsNULL() && !raw.recorder.links[ i ]->IsInitiator() && raw.recorder.links[ i ]->IsOperational() )
                pending = raw.recorder.links[ i ];
    }
    REQUIRE_TRUE( !pending.IsNULL() );
    ASSERT_TRUE( DRN::DRN_RELAY_BIND_OK != AskToBind( raw, *pending.GetPointerAlways(), realm ) );
}

/*-------------------------------------------------------------------------*/

/** What reconnecting asks of the connector: a refusal ends one way and not all, and ways can come later */
void
TestConnectorTriesAllWays( void )
{GUCEF_TRACE;

    // of another policy: it refuses
    DRN::CDRNNode refusing;
    DRN::CDRNNode good;
    DRN::CDRNNodeSettings settings;
    settings.m_securityPolicy.m_limits.m_maxGridKeys = 200000;
    REQUIRE_TRUE( refusing.SetSettings( settings ) );
    REQUIRE_TRUE( refusing.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
    REQUIRE_TRUE( good.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
    DRN::CDRNNode node;
    DRN::CDRNNodeSettings nodeSettings;
    nodeSettings.m_connectAttemptDelayMs = 2000;
    nodeSettings.m_connectTimeoutMs = 4000;
    REQUIRE_TRUE( node.SetSettings( nodeSettings ) );
    DRN::CDRNEndpointList both;
    both.Add( refusing.GetPublishedEndpoints().Get( 0 ) );
    both.Add( good.GetPublishedEndpoints().Get( 0 ) );
    ASSERT_FALSE( HasLinked( node.ConnectToNamedEndpoints( both ) ) );
    ASSERT_TRUE( HasLinked( node.ConnectToNamedEndpoints( both, true ) ) );

    // nobody is at the first one
    DRN::CDRNEndpointList nobody( LoopbackEndpoint( "udp", NextTestPort() ) );
    DRN::CDRNConnectorPtr connector = node.ConnectToNamedEndpoints( nobody, true );
    ASSERT_FALSE( connector->AddEndpoints( nobody ) );
    ASSERT_TRUE( connector->AddEndpoints( good.GetPublishedEndpoints() ) );
    ASSERT_TRUE( HasLinked( connector ) );
    ASSERT_FALSE( connector->AddEndpoints( refusing.GetPublishedEndpoints() ) );
    node.Stop();
    good.Stop();
    refusing.Stop();
}

/*-------------------------------------------------------------------------*/

/** Two nodes at one relay connect to each other at the same moment */
void
TestBothConnectThroughRelay( void )
{GUCEF_TRACE;

    CRelayNode relay;
    REQUIRE_TRUE( relay.Start() );
    DRN::CDRNNode nodes[ 2 ];
    DRN::CDRNConnectorPtr connectors[ 2 ];
    for ( UInt32 i=0; i<2; ++i )
        REQUIRE_TRUE( nodes[ i ].BindAtRelay( relay.endpoint, "arena" ) && WaitUntilBound( nodes[ i ] ) );
    for ( UInt32 i=0; i<2; ++i )
        connectors[ i ] = nodes[ i ].Connect( nodes[ 1 - i ].GetRelayEndpoints() );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
    while ( !connectors[ 0 ]->HasSucceeded() && !connectors[ 1 ]->HasSucceeded() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    ASSERT_TRUE( connectors[ 0 ]->HasSucceeded() || connectors[ 1 ]->HasSucceeded() );
    for ( UInt32 i=0; i<2; ++i )
    {
        connectors[ i ].Unlink();
        nodes[ i ].Stop();
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the node has a link over a relay whose handshake is not done */
bool
IsLinkUnderWay( const DRN::CDRNNode& node )
{GUCEF_TRACE;

    DRN::TDRNPeerLinkVector links;
    node.GetLinks( links );
    for ( UInt32 i=0; i<links.size(); ++i )
        if ( !links[ i ].IsNULL() && !links[ i ]->IsClosed() && !links[ i ]->IsOperational() && DRN::CDRNEndpoint::ChannelTypeRelay == links[ i ]->GetRemoteEndpoint().GetChannelType() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** A node at a relay connects to the other one while the handshake that one began is under way */
void
TestConnectsBackDuringHandshake( UInt32 first )
{GUCEF_TRACE;

    CRelayNode relay;
    REQUIRE_TRUE( relay.Start() );
    DRN::CDRNNode nodes[ 2 ];
    DRN::CDRNConnectorPtr connectors[ 2 ];
    for ( UInt32 i=0; i<2; ++i )
        REQUIRE_TRUE( nodes[ i ].BindAtRelay( relay.endpoint, "arena" ) && WaitUntilBound( nodes[ i ] ) );
    UInt32 second = 1 - first;
    connectors[ first ] = nodes[ first ].Connect( nodes[ second ].GetRelayEndpoints() );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
    while ( !IsLinkUnderWay( nodes[ second ] ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    REQUIRE_TRUE( IsLinkUnderWay( nodes[ second ] ) && !connectors[ first ]->IsDone() );
    connectors[ second ] = nodes[ second ].Connect( nodes[ first ].GetRelayEndpoints() );

    // well before the handshake that is given up would end by its timeout
    end = DRN::CDRNClock::NowInMilliseconds() + 3000;
    while ( !connectors[ 0 ]->HasSucceeded() && !connectors[ 1 ]->HasSucceeded() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    ASSERT_TRUE( connectors[ 0 ]->HasSucceeded() || connectors[ 1 ]->HasSucceeded() );
    for ( UInt32 i=0; i<2; ++i )
    {
        connectors[ i ].Unlink();
        nodes[ i ].Stop();
    }
}

/*-------------------------------------------------------------------------*/

/** The answer to a binding is not answered, or two nodes go on with it without end */
void
TestBindReplyIsNotAnswered( void )
{GUCEF_TRACE;

    DRN::CDRNNode node;
    REQUIRE_TRUE( node.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
    CTestDRNRawMember raw;
    DRN::CDRNPeerLinkPtr link = raw.Connect( node.GetPublishedEndpoints() );
    REQUIRE_TRUE( !link.IsNULL() );
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( DRN::DRN_RELAY_BIND_NO_SERVICE );
    writer.WriteVarUInt32( 0 );
    writer.WriteString( CORE::CString::Empty );
    link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RELAY, DRN::DRN_RELAY_BIND, payload.GetConstBufferPtr(), writer.GetOffset() );
    PumpFor( 500 );
    UInt32 answers = 0;
    for ( size_t i=0; i<raw.recorder.messages.size(); ++i )
        answers += DRN::DRN_MSGCLASS_RELAY == raw.recorder.messages[ i ].msgClass ? 1 : 0;
    ASSERT_TRUE( 0 == answers );
    ASSERT_TRUE( DRN::DRN_RELAY_BIND_NO_SERVICE == AskToBind( raw, *link.GetPointerAlways(), "arena" ) );
    link.Unlink();
    node.Stop();
}

} /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNReconnectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Reconnect: A link that closed is made again, from either side" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            for ( UInt32 closedBy=0; closedBy<2; ++closedBy )
                TestLostLink( Topologies[ t ], closedBy );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: Two members with a silent link go through the leader" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestSilentLink( Topologies[ t ], 1, 2 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: A member with a silent link to the leader goes through another member" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestSilentLink( Topologies[ t ], 0, 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: Through a relay that asks for the token" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestThroughRelay( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: What others say of where a member is" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestHearsay( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: CONTACT of a hostile member" )
    try
    {
        TestHostileContact();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: The others are asked and told, at growing intervals" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestOthersAreTold( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: Switched off nothing is tried" )
    try
    {
        TestSwitchedOff();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: Who hears a member the leader misses tells the others" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestMissedByLeader( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: A dropped member is not looked for" )
    try
    {
        TestStopsWhenDropped();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: Two sides that went on apart meet, the one with more progress stays" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
        {
            TestApart( Topologies[ t ], 70, 20 );
            TestApart( Topologies[ t ], 20, 70 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: Two sides with the same progress, the lower peer id stays" )
    try
    {
        TestApart( DRN::DRN_TOPOLOGY_CLIENT_SERVER, 50, 50 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: The application of the side that ends can leave instead" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestApartLeaves( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Reconnect: Who joined the side that ends goes on there" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestApartWithAnother( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: The peer id of a member that went on apart goes only to who has its ticket" )
    try
    {
        TestForgedReturn();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: The relay of a member does not get the relay token" )
    try
    {
        for ( UInt32 t=0; t<2; ++t )
            TestTokenOfMemberRelay( Topologies[ t ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: The relay token goes to the relays the application named" )
    try
    {
        TestTokenByTeller();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: Members pass on for proven members only" )
    try
    {
        TestWhoIsPassedOnFor( false );
        TestWhoIsPassedOnFor( true );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: The connector tries all ways" )
    try
    {
        TestConnectorTriesAllWays();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: Two nodes that connect to each other through a relay at once" )
    try
    {
        TestBothConnectThroughRelay();
        TestConnectsBackDuringHandshake( 0 );
        TestConnectsBackDuringHandshake( 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reconnect: The answer to a binding is not answered" )
    try
    {
        TestBindReplyIsNotAnswered();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
