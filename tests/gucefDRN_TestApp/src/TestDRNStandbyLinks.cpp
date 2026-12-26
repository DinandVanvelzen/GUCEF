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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNLeadershipGroup.h"
#include "TestDRNSessionTestAccess.h"
#include "TestDRNTestUtils.h"

#include "TestDRNStandbyLinks.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char JoinLabel[] = "DRN mesh join";
static const char JoinedLabel[] = "DRN mesh joined";
static const DRN::TDRNTopology Topologies[] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Counts the application messages of a session by the member they are said to be from */
class CMessagesOfMember : public CORE::CObserver
{
    public:

    explicit CMessagesOfMember( UInt32 fromPeerId ) : CORE::CObserver(), count( 0 ), m_fromPeerId( fromPeerId ) {}
    virtual ~CMessagesOfMember() { SignalUpcomingObserverDestruction(); }

    UInt32 count;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::AppMessageEvent == eventId && GUCEF_NULL != eventData &&
             m_fromPeerId == static_cast< DRN::CDRNAppMessageEventData* >( eventData )->GetData().m_fromPeer )
            ++count;
    }

    private:

    UInt32 m_fromPeerId;
};

/*-------------------------------------------------------------------------*/

/** An application that leaves the session as soon as a link of its node closes */
class CLeavesOnClosedLink : public CORE::CObserver
{
    public:

    explicit CLeavesOnClosedLink( DRN::CDRNSession& session ) : CORE::CObserver(), count( 0 ), m_session( &session )
    {
        SubscribeTo( &session.GetNode(), DRN::CDRNNode::LinkClosedEvent );
    }
    virtual ~CLeavesOnClosedLink() { SignalUpcomingObserverDestruction(); }

    UInt32 count;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventId, CORE::CICloneable* /* eventData */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNNode::LinkClosedEvent == eventId && 1 == ++count )
            m_session->Leave();
    }

    private:

    DRN::CDRNSession* m_session;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNRawMember::CTestDRNRawMember( void )
    : node()
    , recorder()
    , endpoints()
    , hostLink()
    , peerId( 0 )
    , result( 0 )
    , answerProof()
{GUCEF_TRACE;

    recorder.WatchNode( node );
}

/*-------------------------------------------------------------------------*/

CTestDRNRawMember::~CTestDRNRawMember()
{GUCEF_TRACE;

    hostLink.Unlink();
    recorder.links.clear();
    recorder.UnsubscribeAllFromObserver();
    node.Stop();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::Listen( const CORE::CString& channelType )
{GUCEF_TRACE;

    DRN::CDRNEndpoint endpoint = LoopbackEndpoint( channelType, NextTestPort() );
    if ( !node.Listen( endpoint ) )
        return false;
    endpoints.Add( endpoint );
    return true;
}

/*-------------------------------------------------------------------------*/

DRN::CDRNPeerLinkPtr
CTestDRNRawMember::Connect( const DRN::CDRNEndpointList& remote )
{GUCEF_TRACE;

    DRN::CDRNConnectorPtr connector = node.Connect( remote );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
    while ( !connector->IsDone() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    return connector->HasSucceeded() ? connector->GetLink() : DRN::CDRNPeerLinkPtr();
}

/*-------------------------------------------------------------------------*/

void
CTestDRNRawMember::SendJoin( DRN::CDRNPeerLink& link, const CORE::CString& sessionName, UInt32 claimedPeerId, UInt32 flags,
                             const CORE::CString& nodeId, const CORE::CDynamicBuffer& proof )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteString( sessionName );
    writer.WriteVarUInt32( claimedPeerId );
    writer.WriteVarUInt32( flags );
    writer.WriteString( nodeId );
    writer.WriteString( endpoints.ToString() );
    if ( proof.GetDataSize() > 0 )
        writer.WriteSizedBytes( proof.GetConstBufferPtr(), proof.GetDataSize() );
    link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOIN, payload.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::WaitForAnswer( size_t from )
{GUCEF_TRACE;

    answerProof.SetDataSize( 0 );
    const CRecordedMessage* message = WaitForMessage( DRN::DRN_SESSION_JOINED, from );
    if ( GUCEF_NULL == message )
        return false;
    DRN::CDRNWireReader reader( message->payload );
    CORE::CString reason;
    UInt32 flags = 0;
    UInt8 topology = 0;
    UInt32 sequencer = 0;
    UInt64 epoch = 0;
    if ( !reader.ReadVarUInt32( result ) || !reader.ReadString( reason ) )
        return false;
    if ( DRN::DRN_JOIN_OK != result )
        return true;
    UInt32 answerPeerId = 0;
    if ( !reader.ReadVarUInt32( answerPeerId ) || !reader.ReadVarUInt32( flags ) || !reader.ReadUInt8( topology ) ||
         !reader.ReadVarUInt32( sequencer ) || !reader.ReadVarUInt64( epoch ) )
        return false;
    if ( 0 == ( flags & DRN::DRN_JOIN_FLAG_MESH ) )
        peerId = answerPeerId;
    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0;
    if ( reader.GetRemaining() > 0 && reader.ReadSizedBytes( data, size ) )
        answerProof.CopyFrom( 0, size, data );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::JoinSession( const DRN::CDRNEndpointList& host, const CORE::CString& sessionName, const CORE::CString& nodeId )
{GUCEF_TRACE;

    hostLink = Connect( host );
    if ( hostLink.IsNULL() )
        return false;
    size_t from = recorder.messages.size();
    SendJoin( *hostLink.GetPointerAlways(), sessionName, 0, DRN::DRN_JOIN_FLAG_MESH_PROOF | DRN::DRN_JOIN_FLAG_LEADER_ELECTION, nodeId, CORE::CDynamicBuffer() );
    return WaitForAnswer( from ) && DRN::DRN_JOIN_OK == result;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::JoinMember( DRN::CDRNPeerLink& link, const CORE::CString& sessionName, const CORE::CDynamicBuffer& proof )
{GUCEF_TRACE;

    size_t from = recorder.messages.size();
    SendJoin( link, sessionName, peerId, DRN::DRN_JOIN_FLAG_MESH, "raw", proof );
    return WaitForAnswer( from );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNRawMember::SendMeshJoined( DRN::CDRNPeerLink& link, const CORE::CDynamicBuffer& proof )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( DRN::DRN_JOIN_OK );
    writer.WriteString( CORE::CString::Empty );
    writer.WriteVarUInt32( peerId );
    writer.WriteVarUInt32( DRN::DRN_JOIN_FLAG_MESH );
    writer.WriteUInt8( 0 );
    writer.WriteVarUInt32( 1 );
    writer.WriteVarUInt64( 0 );
    if ( proof.GetDataSize() > 0 )
        writer.WriteSizedBytes( proof.GetConstBufferPtr(), proof.GetDataSize() );
    link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOINED, payload.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

const CRecordedMessage*
CTestDRNRawMember::FindMessage( UInt32 opcode, size_t from ) const
{GUCEF_TRACE;

    for ( size_t i=recorder.messages.size(); i>from; --i )
    {
        const CRecordedMessage& message = recorder.messages[ i - 1 ];
        if ( DRN::DRN_MSGCLASS_SESSION == message.msgClass && opcode == message.opcode )
            return &message;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CRecordedMessage*
CTestDRNRawMember::WaitForMessage( UInt32 opcode, size_t from, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    const CRecordedMessage* message = FindMessage( opcode, from );
    while ( GUCEF_NULL == message && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpFor( 1 );
        message = FindMessage( opcode, from );
    }
    return message;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::GetConnectTo( UInt32 aboutPeerId, CORE::CString& remoteEndpoints, CORE::CDynamicBuffer& ticket ) const
{GUCEF_TRACE;

    for ( size_t i=recorder.messages.size(); i>0; --i )
    {
        const CRecordedMessage& message = recorder.messages[ i - 1 ];
        if ( DRN::DRN_MSGCLASS_SESSION != message.msgClass || DRN::DRN_SESSION_CONNECT_TO != message.opcode )
            continue;
        DRN::CDRNWireReader reader( message.payload );
        UInt32 about = 0;
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0;
        if ( !reader.ReadVarUInt32( about ) || about != aboutPeerId || !reader.ReadString( remoteEndpoints ) || !reader.ReadSizedBytes( data, size ) )
            continue;
        ticket.SetDataSize( 0 );
        ticket.CopyFrom( 0, size, data );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::GetMemberAdded( UInt32 aboutPeerId, CORE::CString& remoteEndpoints, CORE::CDynamicBuffer& ticket ) const
{GUCEF_TRACE;

    for ( size_t i=recorder.messages.size(); i>0; --i )
    {
        const CRecordedMessage& message = recorder.messages[ i - 1 ];
        if ( DRN::DRN_MSGCLASS_SESSION != message.msgClass || DRN::DRN_SESSION_MEMBER_ADDED != message.opcode )
            continue;
        DRN::CDRNWireReader reader( message.payload );
        UInt32 about = 0;
        CORE::CString nodeId;
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0;
        if ( !reader.ReadVarUInt32( about ) || about != aboutPeerId || !reader.ReadString( nodeId ) || !reader.ReadString( remoteEndpoints ) )
            continue;
        ticket.SetDataSize( 0 );
        if ( reader.GetRemaining() > 0 && reader.ReadSizedBytes( data, size ) )
            ticket.CopyFrom( 0, size, data );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNRawMember::HasHeard( const CORE::CString& text ) const
{GUCEF_TRACE;

    UInt32 textSize = text.ByteSize() - 1;
    for ( size_t i=0; i<recorder.messages.size(); ++i )
    {
        const CORE::CDynamicBuffer& payload = recorder.messages[ i ].payload;
        const char* bytes = static_cast< const char* >( payload.GetConstBufferPtr() );
        for ( UInt32 n=0; n + textSize <= payload.GetDataSize(); ++n )
            if ( 0 == memcmp( bytes + n, text.C_String(), textSize ) )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
CTestDRNRawMember::MakeProof( const DRN::CDRNPeerLink& link, const CORE::CDynamicBuffer& ticket, const char* label )
{GUCEF_TRACE;

    UInt8 proof[ DRN::DRN_MESH_TICKET_SIZE ];
    CORE::CDynamicBuffer result;
    if ( DRN::CDRNCrypto::Hkdf( link.GetTranscriptHash(), DRN::DRN_HANDSHAKE_HASH_SIZE, ticket.GetConstBufferPtr(), ticket.GetDataSize(),
                                label, (UInt32) strlen( label ), proof, DRN::DRN_MESH_TICKET_SIZE ) )
        result.CopyFrom( 0, DRN::DRN_MESH_TICKET_SIZE, proof );
    return result;
}

/*-------------------------------------------------------------------------*/

static DRN::CDRNPeerLinkPtr
GetLink( DRN::CDRNSession& session, UInt32 peerId )
{GUCEF_TRACE;

    DRN::CDRNPeerLinkPtr link = DRN::CDRNSessionTestAccess::GetStandbyLink( session, peerId );
    return link.IsNULL() ? session.GetLinkToMember( peerId ) : link;
}

/*-------------------------------------------------------------------------*/

static bool
IsLinked( DRN::CDRNSession& session, UInt32 peerId )
{GUCEF_TRACE;

    return DRN::CDRNSessionTestAccess::IsLinked( session, peerId );
}

/*-------------------------------------------------------------------------*/

static bool
WaitForLink( DRN::CDRNSession& session, UInt32 peerId, bool isLinked, UInt32 timeoutInMs = 8000 )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( IsLinked( session, peerId ) != isLinked && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    return IsLinked( session, peerId ) == isLinked;
}

/*-------------------------------------------------------------------------*/

/** Joins without waiting for the links with the other members */
static bool
JoinOnly( CTestDRNLeadershipGroup& group, UInt32 index, UInt32 atIndex = 0 )
{GUCEF_TRACE;

    if ( !group[ index ].Join( group[ atIndex ].GetNode().GetListenEndpoints(), group.sessionSettings ) )
        return false;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
    while ( DRN::CDRNSession::SESSIONSTATE_JOINING == group[ index ].GetState() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    return DRN::CDRNSession::SESSIONSTATE_MEMBER == group[ index ].GetState();
}

/*-------------------------------------------------------------------------*/

static bool
ConnectTo( CTestDRNLeadershipGroup& group, UInt32 fromIndex, UInt32 toIndex )
{GUCEF_TRACE;

    MT::CScopeMutex lock( group[ fromIndex ].GetNode().GetLock() );
    return DRN::CDRNSessionTestAccess::GetMeshLinks( group[ fromIndex ] ).ConnectTo( group[ toIndex ].GetLocalPeerId(), group[ toIndex ].GetNode().GetListenEndpoints() );
}

/*-------------------------------------------------------------------------*/

/** Closes the link between two members, both know it afterwards */
static bool
CutLink( DRN::CDRNSession& session, DRN::CDRNSession& other )
{GUCEF_TRACE;

    DRN::CDRNPeerLinkPtr link = GetLink( session, other.GetLocalPeerId() );
    DRN::CDRNPeerLinkPtr otherLink = GetLink( other, session.GetLocalPeerId() );
    if ( link.IsNULL() || otherLink.IsNULL() )
        return false;
    link->Close();
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
    while ( !otherLink->IsClosed() && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    return otherLink->IsClosed();
}

/*-------------------------------------------------------------------------*/

static void
TestProofOfTheJoin( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "proof-join" );
    REQUIRE_TRUE( group.Start( 2 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.JoinSession( group[ 0 ].GetNode().GetListenEndpoints(), "proof-join" ) );
    ASSERT_TRUE( DRN::DRN_MESH_TICKET_SIZE == raw.answerProof.GetDataSize() );
    CORE::CDynamicBuffer hostTicket = raw.answerProof;
    REQUIRE_TRUE( GUCEF_NULL != raw.WaitForMessage( DRN::DRN_SESSION_CONNECT_TO ) );
    CORE::CString endpoints;
    CORE::CDynamicBuffer ticket;
    REQUIRE_TRUE( raw.GetConnectTo( 2, endpoints, ticket ) );
    ASSERT_TRUE( DRN::DRN_MESH_TICKET_SIZE == ticket.GetDataSize() );

    DRN::CDRNPeerLinkPtr link = raw.Connect( group[ 1 ].GetNode().GetListenEndpoints() );
    REQUIRE_TRUE( !link.IsNULL() );
    CORE::CDynamicBuffer ofAnotherLink = CTestDRNRawMember::MakeProof( *raw.hostLink.GetPointerAlways(), ticket, JoinLabel );
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "proof-join", CORE::CDynamicBuffer() ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "proof-join", CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), ticket, JoinedLabel ) ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "proof-join", CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), hostTicket, JoinLabel ) ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "proof-join", ofAnotherLink ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_FALSE( IsLinked( group[ 1 ], raw.peerId ) );
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "proof-join", CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), ticket, JoinLabel ) ) && DRN::DRN_JOIN_OK == raw.result );
    ASSERT_TRUE( IsLinked( group[ 1 ], raw.peerId ) );
    ASSERT_TRUE( raw.answerProof == CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), ticket, JoinedLabel ) );

    // the host is proven to, and proves itself, with the ticket the JOINED brought
    DRN::CDRNPeerLinkPtr second = raw.Connect( group[ 0 ].GetNode().GetListenEndpoints() );
    REQUIRE_TRUE( !second.IsNULL() );
    ASSERT_TRUE( raw.JoinMember( *second.GetPointerAlways(), "proof-join", CTestDRNRawMember::MakeProof( *second.GetPointerAlways(), ticket, JoinLabel ) ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_TRUE( raw.JoinMember( *second.GetPointerAlways(), "proof-join", CTestDRNRawMember::MakeProof( *second.GetPointerAlways(), hostTicket, JoinLabel ) ) && DRN::DRN_JOIN_OK == raw.result );
    ASSERT_TRUE( raw.answerProof == CTestDRNRawMember::MakeProof( *second.GetPointerAlways(), hostTicket, JoinedLabel ) );
    ASSERT_TRUE( 3 == group[ 0 ].GetMemberCount() );

    // the place of a member nobody has announced
    UInt32 peerId = raw.peerId;
    raw.peerId = 9;
    DRN::CDRNPeerLinkPtr third = raw.Connect( group[ 0 ].GetNode().GetListenEndpoints() );
    REQUIRE_TRUE( !third.IsNULL() );
    ASSERT_TRUE( raw.JoinMember( *third.GetPointerAlways(), "proof-join", CTestDRNRawMember::MakeProof( *third.GetPointerAlways(), hostTicket, JoinLabel ) ) && DRN::DRN_JOIN_OK != raw.result );
    raw.peerId = peerId;
}

/*-------------------------------------------------------------------------*/

/** The one that is connected to is played by the test. protocolMinor: of its node */
static void
TestProofOfTheAnswer( DRN::TDRNTopology topology, bool isElectionOn, UInt32 protocolMinor )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "proof-answer" );
    group.sessionSettings.m_leaderElection.m_enabled = isElectionOn;
    group.sessionSettings.m_directLinkRetryMs = 50;
    group.sessionSettings.m_directLinkRetryMaxMs = 100;
    REQUIRE_TRUE( group.Start( 1 ) );

    CTestDRNRawMember raw;
    DRN::CDRNNodeSettings rawSettings = group.nodeSettings;
    rawSettings.m_protocolMinor = protocolMinor;
    REQUIRE_TRUE( raw.node.SetSettings( rawSettings ) && raw.Listen() );
    REQUIRE_TRUE( raw.JoinSession( group[ 0 ].GetNode().GetListenEndpoints(), "proof-answer" ) );
    REQUIRE_TRUE( 2 == raw.peerId && group.Prepare() );
    size_t from = raw.recorder.messages.size();
    REQUIRE_TRUE( JoinOnly( group, 1 ) );
    CORE::CString endpoints;
    CORE::CDynamicBuffer ticket;
    REQUIRE_TRUE( GUCEF_NULL != raw.WaitForMessage( DRN::DRN_SESSION_MEMBER_ADDED, from ) && raw.GetMemberAdded( 3, endpoints, ticket ) );
    REQUIRE_TRUE( DRN::DRN_MESH_TICKET_SIZE == ticket.GetDataSize() );
    bool isProofNeeded = isElectionOn || protocolMinor >= DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;

    // no proof, the one of the JOIN sent back, one with the label of the JOIN made here, then the right one
    for ( UInt32 attempt=0; attempt<4; ++attempt )
    {
        const CRecordedMessage* join = raw.WaitForMessage( DRN::DRN_SESSION_JOIN, from );
        REQUIRE_TRUE( GUCEF_NULL != join );
        from = raw.recorder.messages.size();
        CORE::CDynamicBuffer joinProof;
        {
            DRN::CDRNWireReader reader( join->payload );
            CORE::CString text;
            UInt32 number = 0;
            const UInt8* data = GUCEF_NULL;
            UInt32 size = 0;
            REQUIRE_TRUE( reader.ReadString( text ) && reader.ReadVarUInt32( number ) && 3 == number && reader.ReadVarUInt32( number ) &&
                          reader.ReadString( text ) && reader.ReadString( text ) && reader.ReadSizedBytes( data, size ) );
            joinProof.CopyFrom( 0, size, data );
        }
        DRN::CDRNPeerLinkPtr link = raw.recorder.links.back();
        ASSERT_TRUE( joinProof == CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), ticket, JoinLabel ) );
        CORE::CDynamicBuffer proof;
        if ( 1 == attempt )
            proof = joinProof;
        else
        if ( 2 == attempt )
            proof = CTestDRNRawMember::MakeProof( *raw.hostLink.GetPointerAlways(), ticket, JoinedLabel );
        else
        if ( 3 == attempt )
            proof = CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), ticket, JoinedLabel );
        raw.SendMeshJoined( *link.GetPointerAlways(), proof );
        if ( !isProofNeeded || 3 == attempt )
        {
            ASSERT_TRUE( WaitForLink( group[ 1 ], 2, true ) );
            break;
        }
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
        while ( !link->IsClosed() && DRN::CDRNClock::NowInMilliseconds() < end )
        {
            ASSERT_FALSE( IsLinked( group[ 1 ], 2 ) );
            PumpFor( 1 );
        }
        ASSERT_TRUE( link->IsClosed() );
        ASSERT_FALSE( IsLinked( group[ 1 ], 2 ) );
    }
}

/*-------------------------------------------------------------------------*/

static void
TestEitherMakesTheLink( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "either" );
    group.sessionSettings.m_directLinkRetryMs = 0;        // nothing by itself
    REQUIRE_TRUE( group.Start( 3 ) );
    const UInt32 pairs[][ 2 ] = { { 1, 0 }, { 0, 1 }, { 1, 2 }, { 2, 1 }, { 0, 2 } };
    for ( UInt32 i=0; i<sizeof( pairs ) / sizeof( pairs[ 0 ] ); ++i )
    {
        DRN::CDRNSession& from = group[ pairs[ i ][ 0 ] ];
        DRN::CDRNSession& to = group[ pairs[ i ][ 1 ] ];
        ASSERT_FALSE( ConnectTo( group, pairs[ i ][ 0 ], pairs[ i ][ 1 ] ) );
        REQUIRE_TRUE( CutLink( from, to ) );
        ASSERT_TRUE( from.IsActive() && to.IsActive() );
        ASSERT_FALSE( IsLinked( from, to.GetLocalPeerId() ) || IsLinked( to, from.GetLocalPeerId() ) );
        ASSERT_TRUE( ConnectTo( group, pairs[ i ][ 0 ], pairs[ i ][ 1 ] ) );
        ASSERT_FALSE( ConnectTo( group, pairs[ i ][ 0 ], pairs[ i ][ 1 ] ) );
        ASSERT_TRUE( group.WaitUntilLinked( 3 ) );
        ASSERT_TRUE( GetLink( from, to.GetLocalPeerId() )->IsInitiator() );
        ASSERT_TRUE( 3 == group[ 0 ].GetMemberCount() );
    }
    ASSERT_TRUE( group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

static void
TestBothMakeTheLink( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "both" );
    group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( group.Start( 3 ) );
    for ( UInt32 round=0; round<12; ++round )
    {
        UInt32 a = 0 == round % 3 ? 0 : 1;
        UInt32 b = 1 == round % 3 ? 2 : 1 - a;
        if ( a == b || ( 1 == a && 0 == b ) )
        {
            a = 0;
            b = 2;
        }
        REQUIRE_TRUE( CutLink( group[ a ], group[ b ] ) );
        ASSERT_TRUE( ConnectTo( group, a, b ) );
        PumpFor( round % 4 );
        ConnectTo( group, b, a );
        REQUIRE_TRUE( group.WaitUntilLinked( 3 ) );
        PumpFor( 60 );
        DRN::CDRNPeerLinkPtr link = GetLink( group[ a ], group[ b ].GetLocalPeerId() );
        DRN::CDRNPeerLinkPtr otherLink = GetLink( group[ b ], group[ a ].GetLocalPeerId() );
        REQUIRE_TRUE( !link.IsNULL() && !otherLink.IsNULL() );
        // two ends of one link, and it stays
        ASSERT_TRUE( link->IsInitiator() != otherLink->IsInitiator() );
        ASSERT_TRUE( 0 == memcmp( link->GetTranscriptHash(), otherLink->GetTranscriptHash(), DRN::DRN_HANDSHAKE_HASH_SIZE ) );
        ASSERT_TRUE( link->IsOperational() && otherLink->IsOperational() );
    }
    ASSERT_TRUE( group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

static void
TestIntroducedOnReturn( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "return" );
    group.sessionSettings.m_directLinkRetryMs = 50;
    group.sessionSettings.m_directLinkRetryMaxMs = 200;
    REQUIRE_TRUE( group.Start( 3 ) );

    // member 2 loses the host, and meanwhile somebody joins
    REQUIRE_TRUE( CutLink( group[ 0 ], group[ 1 ] ) );
    REQUIRE_TRUE( group.Prepare() && JoinOnly( group, 3 ) );
    ASSERT_TRUE( WaitForLink( group[ 3 ], 3, true ) );
    ASSERT_FALSE( group[ 1 ].HasMember( 4 ) );
    ASSERT_TRUE( ConnectTo( group, 1, 0 ) );
    ASSERT_TRUE( group.WaitUntilLinked( 4 ) );
    ASSERT_TRUE( group[ 1 ].HasMember( 4 ) );
    ASSERT_TRUE( group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

static void
TestEchoesOfStandbyLinks( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "echoes" );
    REQUIRE_TRUE( group.Start( 3 ) );
    PumpFor( 500 );
    DRN::CDRNPeerLinkPtr standby = DRN::CDRNSessionTestAccess::GetStandbyLink( group[ 1 ], 3 );
    DRN::CDRNPeerLinkPtr data = group[ 1 ].GetLinkToMember( 1 );
    REQUIRE_TRUE( !standby.IsNULL() && !data.IsNULL() );
    UInt64 standbyBefore = standby->GetStats().m_packetsSent;
    UInt64 dataBefore = data->GetStats().m_packetsSent;
    PumpFor( 2000 );
    UInt64 standbyCount = standby->GetStats().m_packetsSent - standbyBefore;
    UInt64 dataCount = data->GetStats().m_packetsSent - dataBefore;
    ASSERT_TRUE( standbyCount >= 1 && dataCount > standbyCount * 2 );

    // the link carries the data under another leader, and is kept alive like one
    REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
    ASSERT_TRUE( DRN::CDRNSessionTestAccess::GetStandbyLink( group[ 1 ], 3 ).IsNULL() && standby == group[ 1 ].GetLinkToMember( 3 ) );
    PumpFor( 500 );
    standbyBefore = standby->GetStats().m_packetsSent;
    PumpFor( 1000 );
    ASSERT_TRUE( standby->GetStats().m_packetsSent - standbyBefore >= 5 );
}

/*-------------------------------------------------------------------------*/

static void
TestLargeSession( void )
{GUCEF_TRACE;

    const UInt32 count = 7;
    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "large" );
    group.sessionSettings.m_leaderElection.m_maxStandbyMembers = 3;
    group.sessionSettings.m_directLinkRetryMs = 50;
    for ( UInt32 i=0; i<count; ++i )
        REQUIRE_TRUE( group.Prepare() && ( 0 == i ? group.Host() : JoinOnly( group, i ) ) );
    PumpFor( 1500 );
    for ( UInt32 i=0; i<count; ++i )
    {
        ASSERT_TRUE( count == group[ i ].GetMemberCount() );
        for ( UInt32 n=0; n<count; ++n )
            if ( n != i )
                ASSERT_TRUE( IsLinked( group[ i ], n + 1 ) == ( i < 3 || n < 3 ) );
    }

    // one of those that are linked with everybody goes: another takes the place
    group[ 1 ].Leave();
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 8000;
    UInt32 fullyLinked = 0;
    while ( fullyLinked < 3 && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        PumpFor( 10 );
        fullyLinked = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            UInt32 links = 0;
            for ( UInt32 n=0; n<count && 1 != i; ++n )
                links += n != i && IsLinked( group[ i ], n + 1 ) ? 1 : 0;
            fullyLinked += count - 2 == links ? 1 : 0;
        }
    }
    ASSERT_TRUE( 3 == fullyLinked );
}

/*-------------------------------------------------------------------------*/

static void
TestSettingsThatCannotBe( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "cannot" );
    group.nodeSettings.m_securityPolicy.m_requireEncryption = false;
    REQUIRE_TRUE( group.Prepare() );
    ASSERT_FALSE( group[ 0 ].Host( group.sessionSettings ) );
    group.sessionSettings.m_leaderElection.m_enabled = false;
    ASSERT_TRUE( group[ 0 ].Host( group.sessionSettings ) );
    group.sessionSettings.m_leaderElection.m_enabled = true;

    // an HMAC key at every member lets each of them make tokens
    group.nodeSettings.m_securityPolicy.m_requireEncryption = true;
    group.nodeSettings.m_auth.authenticatorType = "token";
    group.nodeSettings.m_auth.authenticatorConfig.SetAttribute( "key", "shared by all" );
    REQUIRE_TRUE( group.Prepare() );
    group.sessionSettings.m_sessionName = "cannot-2";
    ASSERT_FALSE( group[ 1 ].Host( group.sessionSettings ) );
    group.sessionSettings.m_leaderElection.m_allowSharedSecretTokens = true;
    ASSERT_TRUE( group[ 1 ].Host( group.sessionSettings ) );
}

/*-------------------------------------------------------------------------*/

static void
TestJoinUnderNewLeader( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "new-leader" );
    group.sessionSettings.m_directLinkRetryMs = 50;
    group.sessionSettings.m_directLinkRetryMaxMs = 200;
    REQUIRE_TRUE( group.Start( 3 ) );
    REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
    REQUIRE_TRUE( group.Prepare() );
    ASSERT_TRUE( group.Join( 3, 1 ) );
    ASSERT_TRUE( group.IsDataFlowing() );

    // the new leader gives every pair another ticket, and the links are made with those
    PumpFor( 3500 );
    REQUIRE_TRUE( CutLink( group[ 0 ], group[ 2 ] ) );
    ASSERT_TRUE( group.WaitUntilLinked( 4 ) );
    REQUIRE_TRUE( CutLink( group[ 3 ], group[ 1 ] ) );
    ASSERT_TRUE( ConnectTo( group, 3, 1 ) );
    ASSERT_TRUE( group.WaitUntilLinked( 4 ) );
    ASSERT_TRUE( group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

static void
SendApp( DRN::CDRNPeerLink& link, UInt32 fromPeerId, UInt32 toPeerId, UInt8 lane )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( fromPeerId );
    writer.WriteVarUInt32( toPeerId );
    writer.WriteUInt8( 0 );
    writer.WriteUInt8( 'x' );
    link.Send( lane, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, payload.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

static void
SendLeave( DRN::CDRNPeerLink& link, UInt32 peerId )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( peerId );
    writer.WriteVarUInt32( DRN::DRN_LEAVE_LEFT );
    link.Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_LEAVE, payload.GetConstBufferPtr(), writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

/** A node at an endpoint of a member gets the JOIN, and speaks as the member without a proof that it is */
static void
TestUnprovenIsNotHeard( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "unproven" );
    group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( group.Start( 3 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) && raw.Listen() );

    // 0: the host connects to member 2; 1: member 2 connects to the host, whose word counts for everybody; 2: member 2 to member 3
    const UInt32 pairs[][ 2 ] = { { 0, 1 }, { 1, 0 }, { 1, 2 } };
    for ( UInt32 i=0; i<3; ++i )
    {
        DRN::CDRNSession& from = group[ pairs[ i ][ 0 ] ];
        DRN::CDRNSession& to = group[ pairs[ i ][ 1 ] ];
        UInt32 claimed = to.GetLocalPeerId();
        REQUIRE_TRUE( CutLink( from, to ) );
        size_t before = raw.recorder.messages.size();
        {
            MT::CScopeMutex lock( from.GetNode().GetLock() );
            REQUIRE_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( from ).ConnectTo( claimed, raw.endpoints ) );
        }
        REQUIRE_TRUE( GUCEF_NULL != raw.WaitForMessage( DRN::DRN_SESSION_JOIN, before ) );
        DRN::CDRNPeerLinkPtr link = raw.recorder.links.back();

        UInt32 other = 1 == i ? 3 : claimed;
        CMessagesOfMember heard( other );
        heard.SubscribeTo( &from );
        for ( UInt8 lane=0; lane<DRN::DRN_LANE_COUNT; ++lane )
            SendApp( *link.GetPointerAlways(), other, from.GetLocalPeerId(), lane );
        SendLeave( *link.GetPointerAlways(), claimed );
        PumpFor( 200 );
        ASSERT_TRUE( 0 == heard.count );
        ASSERT_TRUE( from.IsActive() && from.HasMember( claimed ) );
        ASSERT_FALSE( IsLinked( from, claimed ) );
        raw.SendMeshJoined( *link.GetPointerAlways(), CORE::CDynamicBuffer() );
        PumpFor( 100 );
        ASSERT_TRUE( 0 == heard.count );
        ASSERT_FALSE( IsLinked( from, claimed ) );
        ASSERT_TRUE( ConnectTo( group, pairs[ i ][ 0 ], pairs[ i ][ 1 ] ) );
        REQUIRE_TRUE( group.WaitUntilLinked( 3 ) );
    }
    ASSERT_TRUE( group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** The lanes have no order among each other: what a member sends reliably can overtake its proof, and is not lost */
static void
TestHeardOnceProven( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "overtake" );
    REQUIRE_TRUE( group.Start( 1 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) && raw.Listen() );
    REQUIRE_TRUE( raw.JoinSession( group[ 0 ].GetNode().GetListenEndpoints(), "overtake" ) );
    REQUIRE_TRUE( group.Prepare() );
    size_t before = raw.recorder.messages.size();
    CMessagesOfMember heard( raw.peerId );
    heard.SubscribeTo( &group[ 1 ] );
    REQUIRE_TRUE( JoinOnly( group, 1 ) );
    REQUIRE_TRUE( GUCEF_NULL != raw.WaitForMessage( DRN::DRN_SESSION_JOIN, before ) );
    CORE::CString endpoints;
    CORE::CDynamicBuffer ticket;
    REQUIRE_TRUE( raw.GetMemberAdded( group[ 1 ].GetLocalPeerId(), endpoints, ticket ) );
    DRN::CDRNPeerLinkPtr link = raw.recorder.links.back();
    SendApp( *link.GetPointerAlways(), raw.peerId, group[ 1 ].GetLocalPeerId(), DRN::DRN_LANE_RELIABLE_UNORDERED );
    SendApp( *link.GetPointerAlways(), raw.peerId, group[ 1 ].GetLocalPeerId(), DRN::DRN_LANE_RELIABLE_ORDERED );
    PumpFor( 100 );
    ASSERT_TRUE( 0 == heard.count );
    raw.SendMeshJoined( *link.GetPointerAlways(), CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), ticket, JoinedLabel ) );
    ASSERT_TRUE( WaitForLink( group[ 1 ], raw.peerId, true ) );
    ASSERT_TRUE( PumpUntil( heard.count, 2 ) );
    PumpFor( 50 );
    ASSERT_TRUE( 2 == heard.count );
}

/*-------------------------------------------------------------------------*/

/** What waits for the proof is limited: more than that ends the attempt */
static void
TestUnprovenIsNotKeptWithoutEnd( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "flood" );
    group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( group.Start( 2 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) && raw.Listen() );
    REQUIRE_TRUE( CutLink( group[ 1 ], group[ 0 ] ) );
    {
        MT::CScopeMutex lock( group[ 1 ].GetNode().GetLock() );
        REQUIRE_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).ConnectTo( 1, raw.endpoints ) );
    }
    REQUIRE_TRUE( GUCEF_NULL != raw.WaitForMessage( DRN::DRN_SESSION_JOIN ) );
    DRN::CDRNPeerLinkPtr link = raw.recorder.links.back();
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 4000;
    while ( !link->IsClosed() && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        for ( UInt32 i=0; i<100; ++i )
            SendApp( *link.GetPointerAlways(), 1, 2, DRN::DRN_LANE_RELIABLE_ORDERED );
        PumpFor( 1 );
    }
    ASSERT_TRUE( link->IsClosed() );
    ASSERT_TRUE( ConnectTo( group, 1, 0 ) );
    ASSERT_TRUE( group.WaitUntilLinked( 2 ) );
}

/*-------------------------------------------------------------------------*/

/** Who has the ticket of an earlier term, as the host of then has, does not take the place of a member that is linked */
static void
TestTicketOfAnEarlierTerm( DRN::TDRNTopology topology, bool isOfNewLeader )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "earlier" );
    REQUIRE_TRUE( group.Start( 3 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( group[ 0 ].GetNode().GetListenEndpoints(), "earlier" ) );
    REQUIRE_TRUE( 4 == raw.peerId );
    PumpFor( 200 );
    CORE::CString endpoints;
    CORE::CDynamicBuffer tickets[ 4 ];
    DRN::CDRNPeerLinkPtr links[ 4 ];
    for ( UInt32 i=1; i<3; ++i )
    {
        REQUIRE_TRUE( raw.GetConnectTo( i + 1, endpoints, tickets[ i ] ) );
        links[ i ] = raw.Connect( group[ i ].GetNode().GetListenEndpoints() );
        REQUIRE_TRUE( !links[ i ].IsNULL() );
        REQUIRE_TRUE( raw.JoinMember( *links[ i ].GetPointerAlways(), "earlier", CTestDRNRawMember::MakeProof( *links[ i ].GetPointerAlways(), tickets[ i ], JoinLabel ) ) && DRN::DRN_JOIN_OK == raw.result );
    }

    // the one with index 1 leads, and gives other tickets
    REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
    UInt32 target = isOfNewLeader ? 1 : 2;
    CORE::CDynamicBuffer newTicket;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 6000;
    while ( ( !raw.GetMemberAdded( target + 1, endpoints, newTicket ) || 0 == newTicket.GetDataSize() || newTicket == tickets[ target ] ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 10 );
    ASSERT_TRUE( DRN::DRN_MESH_TICKET_SIZE == newTicket.GetDataSize() && newTicket != tickets[ target ] );
    PumpFor( 100 );

    DRN::CDRNSession& session = group[ target ];
    DRN::CDRNPeerLinkPtr thief = raw.Connect( session.GetNode().GetListenEndpoints() );
    REQUIRE_TRUE( !thief.IsNULL() );
    CORE::CDynamicBuffer oldProof = CTestDRNRawMember::MakeProof( *thief.GetPointerAlways(), tickets[ target ], JoinLabel );
    ASSERT_TRUE( raw.JoinMember( *thief.GetPointerAlways(), "earlier", oldProof ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_TRUE( links[ target ]->IsOperational() && IsLinked( session, raw.peerId ) );

    // a member that is away can have missed the new one
    links[ target ]->Close();
    REQUIRE_TRUE( WaitForLink( session, raw.peerId, false ) );
    ASSERT_TRUE( raw.JoinMember( *thief.GetPointerAlways(), "earlier", oldProof ) && DRN::DRN_JOIN_OK == raw.result );

    // until it showed that it has it
    DRN::CDRNPeerLinkPtr link = raw.Connect( session.GetNode().GetListenEndpoints() );
    REQUIRE_TRUE( !link.IsNULL() );
    ASSERT_TRUE( raw.JoinMember( *link.GetPointerAlways(), "earlier", CTestDRNRawMember::MakeProof( *link.GetPointerAlways(), newTicket, JoinLabel ) ) && DRN::DRN_JOIN_OK == raw.result );
    link->Close();
    REQUIRE_TRUE( WaitForLink( session, raw.peerId, false ) );
    thief = raw.Connect( session.GetNode().GetListenEndpoints() );
    REQUIRE_TRUE( !thief.IsNULL() );
    ASSERT_TRUE( raw.JoinMember( *thief.GetPointerAlways(), "earlier", CTestDRNRawMember::MakeProof( *thief.GetPointerAlways(), tickets[ target ], JoinLabel ) ) && DRN::DRN_JOIN_DENIED == raw.result );
    ASSERT_FALSE( IsLinked( session, raw.peerId ) );
}

/*-------------------------------------------------------------------------*/

/** What is kept of a member that is gone, to know it by when it is back: the hash of the ticket, the same at both ends */
static void
TestTicketHash( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "hash" );
    REQUIRE_TRUE( group.Start( 2 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) );
    REQUIRE_TRUE( raw.JoinSession( group[ 0 ].GetNode().GetListenEndpoints(), "hash" ) );
    PumpFor( 200 );
    CORE::CString endpoints;
    CORE::CDynamicBuffer ticket;
    REQUIRE_TRUE( raw.GetConnectTo( 2, endpoints, ticket ) && DRN::DRN_MESH_TICKET_SIZE == ticket.GetDataSize() );

    UInt8 expected[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( ticket.GetConstBufferPtr(), ticket.GetDataSize(), expected );
    UInt8 digest[ CORE::CSha256::DigestSize ];
    memset( digest, 0, sizeof( digest ) );
    ASSERT_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).GetTicketHash( raw.peerId, digest ) );
    ASSERT_TRUE( 0 == memcmp( expected, digest, sizeof( digest ) ) );

    UInt8 digestAtHost[ CORE::CSha256::DigestSize ];
    ASSERT_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 0 ] ).GetTicketHash( 2, digestAtHost ) );
    ASSERT_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).GetTicketHash( 1, digest ) );
    ASSERT_TRUE( 0 == memcmp( digestAtHost, digest, sizeof( digest ) ) && 0 != memcmp( expected, digest, sizeof( digest ) ) );

    // no ticket with itself, or with nobody
    ASSERT_FALSE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).GetTicketHash( 2, digest ) );
    ASSERT_FALSE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).GetTicketHash( 77, digest ) );
    ASSERT_TRUE( 0 == memcmp( digestAtHost, digest, sizeof( digest ) ) );
}

/*-------------------------------------------------------------------------*/

/** Only who makes a link authenticates itself at the other end: that other end does not join over it */
static void
TestJoinOverALinkFromHere( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "reverse" );
    REQUIRE_TRUE( group.Start( 1 ) );
    CTestDRNRawMember raw;
    REQUIRE_TRUE( raw.node.SetSettings( group.nodeSettings ) && raw.Listen() );
    DRN::CDRNConnectorPtr connector = group[ 0 ].GetNode().Connect( raw.endpoints );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 5000;
    while ( ( !connector->IsDone() || raw.recorder.links.empty() ) && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    REQUIRE_TRUE( connector->HasSucceeded() && !raw.recorder.links.empty() );
    DRN::CDRNPeerLinkPtr link = raw.recorder.links.back();
    raw.SendJoin( *link.GetPointerAlways(), "reverse", 0, DRN::DRN_JOIN_FLAG_MESH_PROOF | DRN::DRN_JOIN_FLAG_LEADER_ELECTION, "raw", CORE::CDynamicBuffer() );
    REQUIRE_TRUE( GUCEF_NULL != raw.WaitForMessage( DRN::DRN_SESSION_JOINED ) );
    ASSERT_TRUE( 1 == group[ 0 ].GetMemberCount() );
}

/*-------------------------------------------------------------------------*/

/** The application leaves while an attempt of its own is given up for the link the member made */
static void
TestLeaveWhileAnswering( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "leave-answer" );
    group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( group.Start( 3 ) );
    REQUIRE_TRUE( CutLink( group[ 1 ], group[ 2 ] ) );
    PumpFor( 50 );
    // a relay that does not answer keeps the attempt waiting for its channel
    DRN::CDRNEndpointList nowhere;
    nowhere.FromString( "relay://127.0.0.1:" + CORE::UInt32ToString( NextTestPort() ) + "/nowhere/7?via=udp" );
    {
        MT::CScopeMutex lock( group[ 1 ].GetNode().GetLock() );
        REQUIRE_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).ConnectTo( 3, nowhere ) );
    }
    CLeavesOnClosedLink application( group[ 1 ] );
    REQUIRE_TRUE( ConnectTo( group, 2, 1 ) );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 1500;
    while ( 0 == application.count && DRN::CDRNClock::NowInMilliseconds() < end )
        PumpFor( 1 );
    ASSERT_TRUE( application.count > 0 );
    PumpFor( 200 );
    ASSERT_FALSE( group[ 1 ].IsActive() );
    ASSERT_TRUE( 0 == group[ 1 ].GetMemberCount() );
    ASSERT_FALSE( IsLinked( group[ 1 ], 3 ) || IsLinked( group[ 2 ], 2 ) );
}

/*-------------------------------------------------------------------------*/

/** The same when the endpoint of the member cannot be connected to at all, which is known at once */
static void
TestLeaveWhileConnecting( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "leave-connect" );
    group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( group.Start( 3 ) );
    REQUIRE_TRUE( CutLink( group[ 1 ], group[ 2 ] ) );
    PumpFor( 50 );
    DRN::CDRNEndpointList wrong;
    wrong.FromString( "relay://127.0.0.1:0/nowhere/7?via=udp" );
    CLeavesOnClosedLink application( group[ 1 ] );
    {
        MT::CScopeMutex lock( group[ 1 ].GetNode().GetLock() );
        DRN::CDRNSessionTestAccess::GetMeshLinks( group[ 1 ] ).ConnectTo( 3, wrong );
    }
    ASSERT_TRUE( application.count > 0 );
    PumpFor( 200 );
    ASSERT_FALSE( group[ 1 ].IsActive() );
    ASSERT_TRUE( 0 == group[ 1 ].GetMemberCount() );
}

/*-------------------------------------------------------------------------*/

/** What a member or a host says of others is limited when it is taken over and passed on */
static void
TestLongTexts( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "long" );
    REQUIRE_TRUE( group.Start( 3 ) );
    CORE::CString longText;
    longText.Append( "raw", 3 );
    while ( longText.Length() < 300000 )
        longText += longText;
    CORE::CString direct = group[ 2 ].GetNode().GetListenEndpoints().ToString();
    CORE::CString longEndpoints = direct;
    while ( longEndpoints.Length() < 100000 )
        longEndpoints = longEndpoints + ";" + longEndpoints;

    // a member that joins
    {
        CTestDRNRawMember raw;
        raw.endpoints.FromString( longEndpoints );
        REQUIRE_TRUE( raw.JoinSession( group[ 0 ].GetNode().GetListenEndpoints(), "long", longText ) );
        PumpFor( 300 );
        ASSERT_TRUE( 4 == raw.peerId );
        for ( UInt32 i=0; i<3; ++i )
        {
            ASSERT_TRUE( group[ i ].HasMember( 4 ) );
            DRN::TDRNSessionMemberInfoVector members;
            group[ i ].GetMembers( members );
            for ( UInt32 n=0; n<members.size(); ++n )
            {
                ASSERT_TRUE( members[ n ].m_nodeId.Length() <= DRN::CDRNMeshLinks::MaxNodeIdSize );
                ASSERT_TRUE( members[ n ].m_endpoints.ToString().Length() <= DRN::CDRNMeshLinks::MaxEndpointsSize );
            }
        }
    }

    // the host, of a member that joins and of whom to link with
    DRN::CDRNPeerLinkPtr link = group[ 0 ].GetLinkToMember( 2 );
    REQUIRE_TRUE( !link.IsNULL() );
    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter added( payload );
    added.WriteVarUInt32( 9 );
    added.WriteString( longText );
    added.WriteString( longEndpoints );
    link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_ADDED, payload.GetConstBufferPtr(), added.GetOffset() );
    // and again, of a member that is known by then
    link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_ADDED, payload.GetConstBufferPtr(), added.GetOffset() );
    CORE::CDynamicBuffer connectPayload;
    DRN::CDRNWireWriter connectTo( connectPayload );
    connectTo.WriteVarUInt32( 9 );
    connectTo.WriteString( longEndpoints );
    connectTo.WriteSizedBytes( longText.C_String(), DRN::DRN_MESH_TICKET_SIZE );
    link->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_CONNECT_TO, connectPayload.GetConstBufferPtr(), connectTo.GetOffset() );
    PumpFor( 300 );
    ASSERT_TRUE( group[ 1 ].HasMember( 9 ) );
    DRN::TDRNSessionMemberInfoVector members;
    group[ 1 ].GetMembers( members );
    for ( UInt32 n=0; n<members.size(); ++n )
    {
        ASSERT_TRUE( members[ n ].m_nodeId.Length() <= DRN::CDRNMeshLinks::MaxNodeIdSize );
        ASSERT_TRUE( members[ n ].m_endpoints.ToString().Length() <= DRN::CDRNMeshLinks::MaxEndpointsSize );
    }
}

/*-------------------------------------------------------------------------*/

/** An endpoint of another node names the size of the datagrams to it */
static void
TestDatagramSizeOfAnEndpoint( void )
{GUCEF_TRACE;

    const char* const sizes[] = { "0", "1", "300", "70000", "4294967295" };
    for ( UInt32 i=0; i<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++i )
    {
        CLinkedPair pair;
        DRN::CDRNNodeSettings settings;
        settings.m_pulseIntervalMs = 1;
        UInt16 port = NextTestPort();
        CORE::CString params = CORE::CString( "?maxPacketSize=" ) + sizes[ i ];
        REQUIRE_TRUE( pair.Setup( settings, settings, LoopbackEndpoint( "udp", port, params ), LoopbackEndpoint( "udp", port, params ) ) );
        DRN::CDRNPeerLinkPtr links[] = { pair.linkA, pair.linkB };
        CLinkRecorder* const recorders[] = { &pair.recorderB, &pair.recorderA };
        for ( UInt32 n=0; n<2; ++n )
        {
            UInt32 size = links[ n ]->GetChannel()->GetCapabilities().m_maxPacketSize;
            ASSERT_TRUE( size >= DRN::CDRNUdpChannel::MinDatagramSize && size <= DRN::CDRNUdpChannel::MaxDatagramSize );
            // more than one datagram of any size
            CORE::CDynamicBuffer data;
            data.SetDataSize( 200000 );
            memset( data.GetBufferPtr(), 'x', 200000 );
            UInt32 before = recorders[ n ]->messageCount;
            ASSERT_TRUE( links[ n ]->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, 1, data ) );
            ASSERT_TRUE( PumpUntil( recorders[ n ]->messageCount, before + 1, 10000 ) );
        }
    }
    ASSERT_TRUE( 1400 == DRN::CDRNUdpChannel::GetDatagramSize( LoopbackEndpoint( "udp", 1000, "?maxPacketSize=1400" ) ) );
    ASSERT_TRUE( DRN::DRN_DEFAULT_DATAGRAM_SIZE == DRN::CDRNUdpChannel::GetDatagramSize( LoopbackEndpoint( "udp", 1000 ) ) );
}

/*-------------------------------------------------------------------------*/

void
PerformDRNStandbyLinksTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.StandbyLinks" );
    REQUIRE_TRUE( EnsureCryptoCodecPluginLoaded() );

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Who makes a link with a member or the host proves itself, and is proven to" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestProofOfTheJoin( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Who answers a member proves itself, or the link is not made" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestProofOfTheAnswer( Topologies[ i ], true, DRN::DRN_PROTOCOL_VERSION_MINOR );
        TestProofOfTheAnswer( DRN::DRN_TOPOLOGY_PEER_TO_PEER, false, DRN::DRN_PROTOCOL_VERSION_MINOR );
        TestProofOfTheAnswer( DRN::DRN_TOPOLOGY_PEER_TO_PEER, false, DRN::DRN_PROTOCOL_MINOR_LOCKSTEP );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Either member of a pair makes the link, the host too" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestEitherMakesTheLink( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Both members of a pair make a link at once and have one" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestBothMakeTheLink( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: A member that was away is introduced to who joined meanwhile" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestIntroducedOnReturn( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "StandbyLinks: Links that stand by are kept alive with few messages" )
    try
    {
        TestEchoesOfStandbyLinks();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "StandbyLinks: In a large session some are linked with everybody, and are replaced" )
    try
    {
        TestLargeSession();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: An election needs encryption, and tokens that not every member can make" )
    try
    {
        TestSettingsThatCannotBe();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "StandbyLinks: Who joins under another leader is linked, and the links are made with new tickets" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestJoinUnderNewLeader( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Who does not prove to be the member is not heard as one" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestUnprovenIsNotHeard( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: What overtakes the proof of a member is heard after it" )
    try
    {
        TestHeardOnceProven();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: What waits for a proof is limited" )
    try
    {
        TestUnprovenIsNotKeptWithoutEnd();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "StandbyLinks: A ticket of an earlier term does not replace a link" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            TestTicketOfAnEarlierTerm( Topologies[ i ], false );
            TestTicketOfAnEarlierTerm( Topologies[ i ], true );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: The hash of a ticket is the same at both ends" )
    try
    {
        TestTicketHash();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Nobody joins over a link that was made to it" )
    try
    {
        TestJoinOverALinkFromHere();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: The application leaves while a member is answered" )
    try
    {
        TestLeaveWhileAnswering();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: The application leaves while a member is connected to" )
    try
    {
        TestLeaveWhileConnecting();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: Long node ids and endpoints of others are left out" )
    try
    {
        TestLongTexts();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "StandbyLinks: The datagram size an endpoint names stays within the limits" )
    try
    {
        TestDatagramSizeOfAnEndpoint();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
