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

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNCounterUser.h"
#include "TestDRNLeadershipDriverTests.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNMemoryChannel.h"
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

/*-------------------------------------------------------------------------*/

#define ERRORHERE        GUCEF_TESTFW_ERRORHERE
/*-------------------------------------------------------------------------*/
typedef DRN::CDRNSessionTestAccess TAccess;

static const char AllCalls[] = "OnLeadershipSuspended|WriteContribution|OnLeadershipTaken|IsReadyToLead|WriteResume|OnLeadershipResumed";
static const char FollowerCalls[] = "OnLeadershipSuspended|WriteContribution|OnLeadershipResumed";

static const DRN::TDRNTopology Topologies[ 2 ] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };
/*-------------------------------------------------------------------------*/
/** A group whose members each have a counter as a user of the leadership */
class CCounterGroup
{
    public:

    CTestDRNLeadershipGroup group;
    CTestDRNCounterUser users[ 4 ];

    CCounterGroup( DRN::TDRNTopology topology, const CORE::CString& name, const CORE::CString& channelType = "mem" )
        : group( topology, name, channelType )
    {}

    /** @param minors the minor of the protocol that each member speaks, GUCEF_NULL = that of this node */
    bool Start( UInt32 count, const UInt8* minors = GUCEF_NULL )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( GUCEF_NULL != minors )
                group.nodeSettings.m_protocolMinor = minors[ i ];
            if ( !group.Prepare() || !group[ i ].AddLeadershipUser( users[ i ] ) || !( 0 == i ? group.Host() : group.Join( i ) ) )
                return false;
            users[ i ].count = 10 + i;
        }
        return true;
    }
};
/*-------------------------------------------------------------------------*/
/** A part of a session that keeps the messages it gets */
class CRecordingPart : public DRN::CIDRNSessionPart
{
    public:

    CRecordingPart( void ) : DRN::CIDRNSessionPart(), messages() {}

    GUCEF::vector< CORE::CString > messages;

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, DRN::CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString text;
        if ( !reader.ReadString( text ) )
            return false;
        messages.push_back( CORE::UInt32ToString( fromPeerId ) + ":" + CORE::UInt32ToString( opcode ) + ":" + text );
        return true;
    }
    virtual void OnPartTick( UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE {}
};
/*-------------------------------------------------------------------------*/
/** Counts what the session tells the application of its members and of its end */
class CMemberEventRecorder : public CORE::CObserver
{
    public:

    CMemberEventRecorder( void ) : CORE::CObserver(), log(), closed( 0 ), closeText() {}
    virtual ~CMemberEventRecorder() { SignalUpcomingObserverDestruction(); }

    CORE::CString log;
    UInt32 closed;
    CORE::CString closeText;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::MemberMissingEvent == eventid )
            log += "missing " + CORE::UInt32ToString( static_cast< DRN::CDRNMissingMemberInfoEventData* >( eventdata )->GetData().m_peerId ) + ";";
        if ( DRN::CDRNSession::MemberBackEvent == eventid )
            log += "back " + CORE::UInt32ToString( static_cast< DRN::CDRNMemberReturnInfoEventData* >( eventdata )->GetData().m_peerId ) + ";";
        if ( DRN::CDRNSession::MemberReturnedEvent == eventid )
            log += "returned " + CORE::UInt32ToString( static_cast< DRN::CDRNMemberReturnInfoEventData* >( eventdata )->GetData().m_peerId ) + ";";
        if ( DRN::CDRNSession::MemberDroppedEvent == eventid )
            log += "dropped " + CORE::UInt32ToString( static_cast< DRN::CDRNDroppedMemberInfoEventData* >( eventdata )->GetData().m_peerId ) + ";";
        if ( DRN::CDRNSession::MemberLeftEvent == eventid )
            log += "left " + CORE::UInt32ToString( static_cast< DRN::CDRNSessionMemberEventData* >( eventdata )->GetData().m_peerId ) + ";";
        if ( DRN::CDRNSession::SessionClosedEvent == eventid )
        {
            ++closed;
            closeText = static_cast< DRN::CDRNSession* >( notifier )->GetCloseText();
        }
    }
};
/*-------------------------------------------------------------------------*/
class CMessageCondition : public DRNTEST::CTestCondition
{
    public:
    const CRecordingPart& part;
    UInt32 count;
    CMessageCondition( const CRecordingPart& recordingPart, UInt32 messageCount ) : part( recordingPart ), count( messageCount ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return part.messages.size() >= count; }
};
/*-------------------------------------------------------------------------*/
static CORE::CDynamicBuffer
MakeText( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteString( text );
    buffer.SetDataSize( writer.GetOffset() );
    return buffer;
}
/*-------------------------------------------------------------------------*/
/** The host is gone, another member leads: the session, its clock, its data and its users go on */
static void
TestChangeOfLeader( DRN::TDRNTopology topology, const UInt8* minors = GUCEF_NULL, const CORE::CString& channelType = "mem" )
{GUCEF_TRACE;

    CCounterGroup counters( topology, "driver-change", channelType );
    CTestDRNLeadershipGroup& group = counters.group;
    REQUIRE_TRUE( counters.Start( 4, minors ) );
    ASSERT_TRUE( group.IsDataFlowing() );
    for ( UInt32 i=0; i<4; ++i )
    {
        ASSERT_TRUE( ( 0 == i ) == group[ i ].IsSequencer() );
        ASSERT_TRUE( !TAccess::GetStandbyLink( group[ i ], group[ ( i + 1 ) % 4 ].GetLocalPeerId() ).IsNULL() ==
                     ( DRN::DRN_TOPOLOGY_CLIENT_SERVER == topology && i > 0 && i < 3 ) );
    }

    UInt32 hostPeerId = group[ 0 ].GetLocalPeerId();
    REQUIRE_TRUE( group.TakeAway( 0 ) );
    UInt64 timeBefore = group[ 2 ].GetSessionTime();
    ASSERT_TRUE( timeBefore > 0 );
    DRNTEST::PumpFor( 50 );
    ASSERT_TRUE( group[ 2 ].GetSessionTime() >= timeBefore + 50000 );
    for ( UInt32 i=1; i<4; ++i )
    {
        // without its leader the session is there, and the member is missing, not gone
        ASSERT_TRUE( group[ i ].IsActive() );
        ASSERT_TRUE( group[ i ].HasMember( hostPeerId ) );
    }

    REQUIRE_TRUE( group.driver.ChangeLeader( group[ 2 ] ) );
    for ( UInt32 i=1; i<4; ++i )
    {
        ASSERT_TRUE( ( 2 == i ) == group[ i ].IsSequencer() );
        ASSERT_TRUE( group[ i ].GetSequencerPeerId() == group[ 2 ].GetLocalPeerId() );
        ASSERT_TRUE( 2 == group[ i ].GetTerm() );
        ASSERT_TRUE( 13 == counters.users[ i ].count );
        ASSERT_TRUE( counters.users[ i ].GetCalls() == ( 2 == i ? AllCalls : FollowerCalls ) );
        UInt64 time = group[ i ].GetSessionTime();
        UInt64 leaderTime = group[ 2 ].GetSessionTime();
        ASSERT_TRUE( time >= timeBefore && time <= leaderTime + 100000 && leaderTime <= time + 100000 );
    }
    ASSERT_TRUE( 3 == counters.users[ 2 ].contributionCount );
    ASSERT_TRUE( group.IsDataFlowing() );

    // and once more
    REQUIRE_TRUE( group.TakeAway( 2 ) );
    REQUIRE_TRUE( group.driver.ChangeLeader( group[ 3 ] ) );
    ASSERT_TRUE( group[ 3 ].IsSequencer() && 3 == group[ 1 ].GetTerm() );
    ASSERT_TRUE( group.IsDataFlowing() );
}
/*-------------------------------------------------------------------------*/
/** Who joins the new leader gets an id nobody had, and is linked with everybody */
static void
TestJoinAfterChange( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "driver-join" );
    REQUIRE_TRUE( group.Start( 3 ) );
    UInt32 highest = group[ 2 ].GetLocalPeerId();
    REQUIRE_TRUE( group.TakeAway( 0 ) );
    REQUIRE_TRUE( group.driver.ChangeLeader( group[ 1 ] ) );
    REQUIRE_TRUE( group.Prepare() );
    REQUIRE_TRUE( group.Join( 3, 1 ) );
    ASSERT_TRUE( group[ 3 ].GetLocalPeerId() > highest );
    ASSERT_TRUE( group[ 3 ].GetSequencerPeerId() == group[ 1 ].GetLocalPeerId() );
    ASSERT_TRUE( group.IsDataFlowing() );
}
/*-------------------------------------------------------------------------*/
static void
TestSteps( void )
{GUCEF_TRACE;

    CCounterGroup counters( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "driver-steps" );
    CTestDRNLeadershipGroup& group = counters.group;
    REQUIRE_TRUE( counters.Start( 4 ) );
    REQUIRE_TRUE( group.TakeAway( 0 ) );

    // a user that cannot take over lets the round fail; the next one asks again and suspends nobody twice
    counters.users[ 1 ].takes = false;
    ASSERT_FALSE( group.driver.ChangeLeader( group[ 1 ] ) );
    counters.users[ 1 ].takes = true;
    counters.users[ 1 ].readyAfterCalls = 3;
    CTestDRNLeadershipDriver::TSessionVector contributors;
    contributors.push_back( &group[ 2 ] );
    REQUIRE_TRUE( group.driver.Suspend( group[ 1 ], &contributors ) );
    REQUIRE_TRUE( group.driver.Take() );
    ASSERT_TRUE( 2 == counters.users[ 1 ].contributionCount );
    ASSERT_TRUE( TAccess::GetUsers( group[ 3 ] ).IsSuspended() );
    ASSERT_FALSE( group.driver.AreReady() );
    ASSERT_FALSE( group.driver.AreReady() );
    ASSERT_FALSE( group.driver.AreReady() );
    ASSERT_TRUE( group.driver.AreReady() );
    REQUIRE_TRUE( group.driver.Resume() );
    for ( UInt32 i=1; i<4; ++i )
    {
        ASSERT_TRUE( 1 == counters.users[ i ].GetCallCount( "OnLeadershipSuspended" ) );
        ASSERT_TRUE( 1 == counters.users[ i ].GetCallCount( "OnLeadershipResumed" ) );
        ASSERT_FALSE( TAccess::GetUsers( group[ i ] ).IsSuspended() );
        ASSERT_TRUE( 13 == counters.users[ i ].count );
    }
    ASSERT_TRUE( 1 == counters.users[ 3 ].GetCallCount( "WriteContribution" ) );

    // a block above the limit, and a member that cannot go on
    counters.users[ 2 ].paddingBytes = group[ 2 ].GetSettings().m_leaderElection.m_maxContributionBytes + 1;
    ASSERT_FALSE( group.driver.Suspend( group[ 1 ] ) );
    counters.users[ 2 ].paddingBytes = 0;
    counters.users[ 3 ].goesOn = false;
    ASSERT_FALSE( group.driver.ChangeLeader( group[ 1 ] ) );
}
/*-------------------------------------------------------------------------*/
static void
TestUsersOfASession( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "driver-users" );
    CTestDRNCounterUser first( "test.a" );
    CTestDRNCounterUser same( "test.a" );
    CTestDRNCounterUser unnamed( "" );
    CTestDRNCounterUser second( "test.b" );
    REQUIRE_TRUE( group.Prepare() );
    ASSERT_TRUE( group[ 0 ].AddLeadershipUser( second ) );
    ASSERT_TRUE( group[ 0 ].AddLeadershipUser( first ) );
    ASSERT_FALSE( group[ 0 ].AddLeadershipUser( first ) );
    ASSERT_FALSE( group[ 0 ].AddLeadershipUser( same ) );
    ASSERT_FALSE( group[ 0 ].AddLeadershipUser( unnamed ) );
    REQUIRE_TRUE( group.Host() );
    ASSERT_FALSE( group[ 0 ].RemoveLeadershipUser( same ) );
    ASSERT_TRUE( group[ 0 ].RemoveLeadershipUser( second ) );
    ASSERT_FALSE( group[ 0 ].AddLeadershipUser( second ) );
    CORE::CString::StringVector names;
    TAccess::GetUsers( group[ 0 ] ).GetNames( names );
    REQUIRE_TRUE( 3 == names.size() );
    ASSERT_TRUE( names[ 0 ] == "drn.lockstep" && names[ 1 ] == "drn.replicator" && names[ 2 ] == "test.a" );
    ASSERT_TRUE( 1 == group[ 0 ].GetTerm() );
}
/*-------------------------------------------------------------------------*/
static void
TestMembersMissingAndDropped( void )
{GUCEF_TRACE;

    CCounterGroup counters( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "driver-members" );
    CTestDRNLeadershipGroup& group = counters.group;
    REQUIRE_TRUE( counters.Start( 3 ) );
    CMemberEventRecorder recorders[ 2 ];
    recorders[ 0 ].SubscribeTo( &group[ 0 ] );
    recorders[ 1 ].SubscribeTo( &group[ 1 ] );
    UInt32 lostPeerId = group[ 2 ].GetLocalPeerId();
    REQUIRE_TRUE( group.TakeAway( 2 ) );
    ASSERT_TRUE( group[ 0 ].HasMember( lostPeerId ) && group[ 1 ].HasMember( lostPeerId ) );
    group.driver.SetMissing( lostPeerId );
    group.driver.SetBack( lostPeerId, lostPeerId );
    group.driver.SetMissing( lostPeerId );
    group.driver.Drop( lostPeerId );
    group.driver.SetBack( lostPeerId, 9, true );
    CORE::CString id = CORE::UInt32ToString( lostPeerId );
    CORE::CString expected = "missing " + id + ";back " + id + ";missing " + id + ";dropped " + id + ";left " + id + ";returned 9;";
    for ( UInt32 i=0; i<2; ++i )
    {
        ASSERT_TRUE( recorders[ i ].log == expected );
        ASSERT_TRUE( counters.users[ i ].GetCalls() == "OnMemberMissing|OnMemberBack|OnMemberMissing|OnMemberDropped|OnMemberBack" );
        ASSERT_TRUE( 9 == counters.users[ i ].lastPeerId );
        ASSERT_FALSE( group[ i ].HasMember( lostPeerId ) );
        ASSERT_TRUE( group[ i ].IsActive() );
    }
}
/*-------------------------------------------------------------------------*/
static void
TestCloseByVote( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "driver-close" );
    REQUIRE_TRUE( group.Start( 2 ) );
    CMemberEventRecorder recorder;
    recorder.SubscribeTo( &group[ 1 ] );
    TAccess::CloseByVote( group[ 1 ], "end" );
    ASSERT_TRUE( 1 == recorder.closed && recorder.closeText == "end" );
    ASSERT_FALSE( group[ 1 ].IsActive() );
    ASSERT_TRUE( DRN::DRN_LEAVE_BY_VOTE == group[ 1 ].GetCloseReason() );
}
/*-------------------------------------------------------------------------*/
static void
TestWhoMayJoin( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "driver-may-join" );
    REQUIRE_TRUE( group.Start( 1 ) );

    // a node of protocol 2.5 cannot take part in elections
    group.nodeSettings.m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LOCKSTEP;
    REQUIRE_TRUE( group.Prepare() );
    ASSERT_FALSE( group.Join( 1 ) );
    ASSERT_FALSE( group[ 1 ].IsActive() );
    ASSERT_TRUE( 1 == group[ 0 ].GetMemberCount() );

    // the joining member takes from the host whether there is an election
    group.nodeSettings.m_protocolMinor = DRN::DRN_PROTOCOL_VERSION_MINOR;
    group.sessionSettings.m_leaderElection.m_enabled = false;
    REQUIRE_TRUE( group.Prepare() );
    ASSERT_TRUE( group.Join( 2 ) );
    ASSERT_TRUE( group[ 2 ].GetSettings().m_leaderElection.m_enabled );

    // relayOnly is never taken and ignored
    REQUIRE_TRUE( group.Prepare() );
    group.sessionSettings.m_relayOnly = true;
    ASSERT_FALSE( group.Join( 3 ) );
    group.sessionSettings.m_relayOnly = false;
    group.sessionSettings.m_leaderElection.m_enabled = true;
    group.sessionSettings.m_leaderElection.m_voteTimeoutMs = 0;
    ASSERT_FALSE( group[ 3 ].Host( group.sessionSettings ) );
}
/*-------------------------------------------------------------------------*/
static void
TestNoElectionNoChange( void )
{GUCEF_TRACE;

    // without an election the session ends with its host, and the public calls do nothing
    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "driver-without" );
    group.sessionSettings.m_leaderElection.m_enabled = false;
    for ( UInt32 i=0; i<2; ++i )
        REQUIRE_TRUE( group.Prepare() );
    REQUIRE_TRUE( group.Host() );
    REQUIRE_TRUE( group[ 1 ].Join( DRN::CDRNEndpointList( group[ 0 ].GetNode().GetListenEndpoints() ), group.sessionSettings ) );
    group.driver.AddSession( group[ 1 ] );
    REQUIRE_TRUE( group.WaitUntilLinked( 2 ) );
    ASSERT_TRUE( 0 == group[ 1 ].GetTerm() );
    ASSERT_FALSE( group[ 0 ].HandOverLeadership() );
    ASSERT_FALSE( group[ 0 ].OpenMemberVote( "question", DRN::TDRNMemberVoteChoiceVector() ) );
    ASSERT_FALSE( TAccess::SendPartMessage( group[ 0 ], group[ 1 ].GetLocalPeerId(), DRN::DRN_SESSION_FIGURES, MakeText( "x" ) ) );
    ASSERT_TRUE( group.TakeAway( 0 ) );
    ASSERT_FALSE( group[ 1 ].IsActive() );
    ASSERT_TRUE( DRN::DRN_LEAVE_LINK_LOST == group[ 1 ].GetCloseReason() );
}
/*-------------------------------------------------------------------------*/
/** Messages of the parts go over the links there are, standby ones too, and by one hop past a link that is not there */
static void
TestPartMessages( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( topology, "driver-parts" );
    REQUIRE_TRUE( group.Start( 4 ) );
    CRecordingPart part;
    DRN::CIDRNSessionPart* replaced = TAccess::SwapPart( group[ 2 ], DRN::DRN_SESSION_VIEW, &part );
    UInt32 from = group[ 1 ].GetLocalPeerId();
    UInt32 to = group[ 2 ].GetLocalPeerId();
    CORE::CString prefix = CORE::UInt32ToString( from ) + ":" + CORE::UInt32ToString( DRN::DRN_SESSION_VIEW ) + ":";

    ASSERT_TRUE( TAccess::SendPartMessage( group[ 1 ], to, DRN::DRN_SESSION_VIEW, MakeText( "direct" ) ) );
    CMessageCondition one( part, 1 );
    ASSERT_TRUE( DRNTEST::PumpUntil( one ) );

    // the two have no link: two others pass it on, it arrives once, and in order
    DRN::CDRNPeerLinkPtr link = group[ 1 ].GetLinkToMember( to );
    if ( link.IsNULL() )
        link = TAccess::GetStandbyLink( group[ 1 ], to );
    REQUIRE_TRUE( !link.IsNULL() );
    link->Close( DRN::DRN_LINKREASON_CLOSED_BY_APP, "test" );
    for ( UInt32 i=0; i<20; ++i )
        ASSERT_TRUE( TAccess::SendPartMessage( group[ 1 ], to, DRN::DRN_SESSION_VIEW, MakeText( "hop" + CORE::UInt32ToString( i ) ) ) );
    CMessageCondition all( part, 21 );
    ASSERT_TRUE( DRNTEST::PumpUntil( all ) );
    DRNTEST::PumpFor( 100 );
    REQUIRE_TRUE( 21 == part.messages.size() );
    ASSERT_TRUE( part.messages[ 0 ] == prefix + "direct" );
    for ( UInt32 i=0; i<20; ++i )
        ASSERT_TRUE( part.messages[ i+1 ] == prefix + "hop" + CORE::UInt32ToString( i ) );
    TAccess::SwapPart( group[ 2 ], DRN::DRN_SESSION_VIEW, replaced );
}
/*-------------------------------------------------------------------------*/
/** Two channels talk to each other over their link, as those of a relay do; with an older node they are not asked */
static void
TestMessagesOfChannels( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<2; ++i )
    {
        DRN::CDRNNodeSettings settings;
        settings.m_pulseIntervalMs = 1;
        DRN::CDRNNodeSettings other = settings;
        if ( 1 == i )
            other.m_protocolMinor = DRN::DRN_PROTOCOL_MINOR_LOCKSTEP;
        DRN::CDRNEndpoint endpoint = DRNTEST::LoopbackEndpoint( "mem", DRNTEST::NextTestPort() );
        DRNTEST::CLinkedPair pair;
        CDRNMemoryChannel::peerMessages.clear();
        CDRNMemoryChannel::linkStatesOfInitiators = 0;
        CDRNMemoryChannel::linkStatesOfAcceptors = 0;
        REQUIRE_TRUE( pair.Setup( settings, other, endpoint, endpoint ) );
        CDRNMemoryChannel::peerMessagesToSend = 20;
        DRNTEST::PumpFor( 200 );
        UInt32 left = CDRNMemoryChannel::peerMessagesToSend;
        CDRNMemoryChannel::peerMessagesToSend = 0;
        ASSERT_TRUE( CDRNMemoryChannel::linkStatesOfInitiators > 0 && CDRNMemoryChannel::linkStatesOfAcceptors > 0 );
        ASSERT_TRUE( ( 0 == i ? 0u : 20u ) == left );
        ASSERT_TRUE( ( 0 == i ? 20u : 0u ) == CDRNMemoryChannel::peerMessages.size() );
        ASSERT_TRUE( pair.linkA->IsOperational() && pair.linkB->IsOperational() );
    }
}
/*-------------------------------------------------------------------------*/
/** The switch of the test channel: a pair hears nothing of each other, or one of them nothing of the other */
static void
TestBlockedPairs( void )
{GUCEF_TRACE;

    CTestDRNLeadershipGroup group( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "driver-block", "lossy-udp" );
    REQUIRE_TRUE( group.Start( 3 ) );
    UInt32 hostPeerId = group[ 0 ].GetLocalPeerId();
    CRecordingPart atHost;
    CRecordingPart atMember;
    DRN::CIDRNSessionPart* hostPart = TAccess::SwapPart( group[ 0 ], DRN::DRN_SESSION_FIGURES, &atHost );
    DRN::CIDRNSessionPart* memberPart = TAccess::SwapPart( group[ 1 ], DRN::DRN_SESSION_FIGURES, &atMember );

    // one direction only: the host does not hear the member, the member hears the host
    group.Block( 1, 0, true );
    ASSERT_TRUE( TAccess::SendPartMessage( group[ 1 ], hostPeerId, DRN::DRN_SESSION_FIGURES, MakeText( "up" ) ) );
    ASSERT_TRUE( TAccess::SendPartMessage( group[ 0 ], group[ 1 ].GetLocalPeerId(), DRN::DRN_SESSION_FIGURES, MakeText( "down" ) ) );
    CMessageCondition down( atMember, 1 );
    ASSERT_TRUE( DRNTEST::PumpUntil( down ) );
    DRNTEST::PumpFor( 200 );
    ASSERT_TRUE( atHost.messages.empty() );
    ASSERT_TRUE( TAccess::IsLinked( group[ 2 ], hostPeerId ) );

    // open again: what was lost comes after all
    group.Block( 1, 0, false );
    CMessageCondition up( atHost, 1 );
    ASSERT_TRUE( DRNTEST::PumpUntil( up ) );
    TAccess::SwapPart( group[ 0 ], DRN::DRN_SESSION_FIGURES, hostPart );
    TAccess::SwapPart( group[ 1 ], DRN::DRN_SESSION_FIGURES, memberPart );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLeadershipDriverTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeadershipDriver" );

    GUCEF_TESTFW_TESTCASE( "Leadership: The session goes on under a leader the test names, twice, with its clock, data and users" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestChangeOfLeader( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: The leader changes between nodes with and without the features of a link, either way" )
    try
    {
        static const UInt8 Without = DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
        static const UInt8 With = DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES;
        static const UInt8 Minors[][ 4 ] = { { Without, With, With, Without }, { With, With, Without, With }, { With, Without, With, With } };
        for ( UInt32 i=0; i<6; ++i )
            TestChangeOfLeader( Topologies[ i % 2 ], Minors[ i / 2 ], "lossy-udp" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Who joins after a change gets a new id and links with everybody" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestJoinAfterChange( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: The steps of a change, rounds that fail and members that contribute nothing" )
    try
    {
        TestSteps();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: The users of a session have names of their own and are added before it starts" )
    try
    {
        TestUsersOfASession();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Missing, returned and dropped members, for users and application" )
    try
    {
        TestMembersMissingAndDropped();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: A session closed by a vote says so" )
    try
    {
        TestCloseByVote();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Who may join a session with an election" )
    try
    {
        TestWhoMayJoin();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Without an election the session ends with its host" )
    try
    {
        TestNoElectionNoChange();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Messages of the parts get past a missing link by one hop, once and in order" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestPartMessages( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Channels talk to each other over their link" )
    try
    {
        TestMessagesOfChannels();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Leadership: Pairs of the lossy channel are blocked in one direction and opened again" )
    try
    {
        TestBlockedPairs();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
