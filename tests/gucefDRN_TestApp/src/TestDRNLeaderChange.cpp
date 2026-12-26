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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestDRNCounterUser.h"
#include "TestDRNLeaderChange.h"
#include "TestDRNSessionTestAccess.h"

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

typedef DRN::CDRNSessionTestAccess TAccess;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLeaderRecorder::CTestDRNLeaderRecorder( void )
    : CORE::CObserver()
    , suspected( 0 )
    , started( 0 )
    , changed( 0 )
    , failed( 0 )
    , closed( 0 )
    , joined( 0 )
    , joinFailed( 0 )
    , messages( 0 )
    , questions( 0 )
    , dropped( 0 )
    , lastChange()
    , lastQuestion()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLeaderRecorder::~CTestDRNLeaderRecorder()
{GUCEF_TRACE;

    SignalUpcomingObserverDestruction();
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeaderRecorder::OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata )
{GUCEF_TRACE;

    if ( DRN::CDRNSession::LeaderSuspectedEvent == eventid )
        ++suspected;
    else
    if ( DRN::CDRNSession::LeaderElectionStartedEvent == eventid )
        ++started;
    else
    if ( DRN::CDRNSession::LeaderChangedEvent == eventid )
    {
        lastChange = static_cast< DRN::CDRNLeaderChangeInfoEventData* >( eventdata )->GetData();
        ++changed;
    }
    else
    if ( DRN::CDRNSession::LeaderElectionFailedEvent == eventid )
        ++failed;
    else
    if ( DRN::CDRNSession::SessionClosedEvent == eventid )
        ++closed;
    else
    if ( DRN::CDRNSession::JoinedEvent == eventid )
        ++joined;
    else
    if ( DRN::CDRNSession::JoinFailedEvent == eventid )
        ++joinFailed;
    else
    if ( DRN::CDRNSession::AppMessageEvent == eventid )
        ++messages;
    else
    if ( DRN::CDRNSession::MemberVoteEvent == eventid )
    {
        lastQuestion = static_cast< DRN::CDRNMemberVoteInfoEventData* >( eventdata )->GetData();
        ++questions;
    }
    else
    if ( DRN::CDRNSession::MemberDroppedEvent == eventid )
        ++dropped;
}

/*-------------------------------------------------------------------------*/

CTestDRNElectingGroup::CTestDRNElectingGroup( DRN::TDRNTopology topology, const CORE::CString& name, const CORE::CString& channelType )
    : group( topology, name, channelType )
    , recorders()
    , hadTwoLeaders( false )
    , hadTimeBack( false )
    , m_lastTimes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNElectingGroup::~CTestDRNElectingGroup()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<recorders.size(); ++i )
        GUCEF_DELETE recorders[ i ];
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::Prepare( void )
{GUCEF_TRACE;

    if ( !group.Prepare() )
        return false;
    DRN::CDRNSession& session = group[ group.GetSize() - 1 ];
    TAccess::SwapPart( session, DRN::DRN_SESSION_ROSTER, &TAccess::GetRosterService( session ) );
    TAccess::SwapPart( session, DRN::DRN_SESSION_SUSPECT, &TAccess::GetLeaderService( session ) );
    recorders.push_back( GUCEF_NEW CTestDRNLeaderRecorder() );
    recorders.back()->SubscribeTo( &session );
    m_lastTimes.push_back( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::Host( void )
{GUCEF_TRACE;

    return group.Host();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::Join( UInt32 index, UInt32 atIndex )
{GUCEF_TRACE;

    return group.Join( index, atIndex );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::Start( UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !Prepare() || !( 0 == i ? Host() : Join( i ) ) )
            return false;
    }
    return WaitUntilSettled( count );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::TakeAway( UInt32 index )
{GUCEF_TRACE;

    // the node ends as well: a session that is there links with the others again
    const UInt32 peerId = group[ index ].GetLocalPeerId();
    TAccess::CutLinks( group[ index ] );
    group[ index ].GetNode().Stop();
    if ( !group.TakeAway( index ) )
        return false;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
    for ( UInt32 i=0; i<group.GetSize(); )
    {
        if ( group.IsAway( i ) || !group[ i ].IsActive() || !TAccess::IsLinked( group[ i ], peerId ) )
        {
            ++i;
            continue;
        }
        if ( DRN::CDRNClock::NowInMilliseconds() >= end )
            return false;
        PumpOnce();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

DRN::CDRNLeaderRoster
CTestDRNElectingGroup::GetRoster( UInt32 index )
{GUCEF_TRACE;

    MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
    return TAccess::GetRosterService( group[ index ] ).GetRoster();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::WaitUntilSettled( UInt32 memberCount, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        bool isSettled = true;
        UInt32 version = 0;
        for ( UInt32 i=0; i<group.GetSize() && isSettled; ++i )
        {
            if ( group.IsAway( i ) || !group[ i ].IsActive() )
                continue;
            DRN::CDRNLeaderRoster roster = GetRoster( i );
            isSettled = roster.m_members.size() == memberCount && ( 0 == version || roster.m_version == version );
            version = roster.m_version;
        }
        if ( isSettled )
            return true;
        PumpOnce();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNElectingGroup::PumpOnce( void )
{GUCEF_TRACE;

    group.PumpNodes();
    UInt32 leaders = 0;
    for ( UInt32 i=0; i<group.GetSize(); ++i )
    {
        if ( group.IsAway( i ) || !group[ i ].IsActive() )
        {
            m_lastTimes[ i ] = 0;
            continue;
        }
        if ( IsLeading( i ) )
            ++leaders;
        UInt64 sessionTime = group[ i ].GetSessionTime();
        if ( sessionTime < m_lastTimes[ i ] && !hadTimeBack )
        {
            hadTimeBack = true;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The session time of member " << group[ i ].GetLocalPeerId() << " went back by " << m_lastTimes[ i ] - sessionTime << " us" );
        }
        m_lastTimes[ i ] = sessionTime;
    }
    if ( leaders > 1 && !hadTwoLeaders )
    {
        hadTwoLeaders = true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "There are " << leaders << " leaders at the same time" );
    }
    MT::ThreadDelay( 1 );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNElectingGroup::PumpFor( UInt32 durationInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + durationInMs;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
        PumpOnce();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::IsSuspended( UInt32 index )
{GUCEF_TRACE;

    MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
    return TAccess::GetUsers( group[ index ] ).IsSuspended();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::IsLeading( UInt32 index )
{GUCEF_TRACE;

    return group[ index ].IsActive() && group[ index ].IsSequencer() && !IsSuspended( index );
}

/*-------------------------------------------------------------------------*/

Int32
CTestDRNElectingGroup::GetLeader( UInt32 indices )
{GUCEF_TRACE;

    UInt32 leaderPeerId = 0;
    Int32 leader = -1;
    for ( UInt32 i=0; i<group.GetSize(); ++i )
    {
        if ( 0 == ( indices & ( 1u << i ) ) )
            continue;
        if ( !group[ i ].IsActive() || ( 0 != leaderPeerId && group[ i ].GetSequencerPeerId() != leaderPeerId ) )
            return -1;
        leaderPeerId = group[ i ].GetSequencerPeerId();
        if ( group[ i ].GetLocalPeerId() == leaderPeerId )
            leader = (Int32) i;
    }
    return leader;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::WaitForLeader( UInt32 indices, UInt32 afterTerm, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    for ( ;; )
    {
        bool isLed = GetLeader( indices ) >= 0;
        UInt32 term = 0;
        for ( UInt32 i=0; i<group.GetSize() && isLed; ++i )
        {
            if ( 0 == ( indices & ( 1u << i ) ) )
                continue;
            UInt32 theirs = GetRoster( i ).m_term;
            isLed = theirs > afterTerm && ( 0 == term || theirs == term ) && !IsSuspended( i );
            term = theirs;
        }
        if ( isLed )
            return true;
        if ( DRN::CDRNClock::NowInMilliseconds() >= end )
            break;
        PumpOnce();
    }
    for ( UInt32 i=0; i<group.GetSize(); ++i )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "No leader: member " << group[ i ].GetLocalPeerId() << " has the leader " << group[ i ].GetSequencerPeerId() << " of term " << GetRoster( i ).m_term
            << ( IsSuspended( i ) ? ", suspended" : "" ) << ( group[ i ].IsElecting() ? ", electing" : "" ) << ( group[ i ].IsActive() ? "" : ", not active" ) );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNElectingGroup::Send( UInt32 fromIndex, UInt32 toIndex, UInt32 opcode, const CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    return TAccess::SendPartMessage( group[ fromIndex ], group[ toIndex ].GetLocalPeerId(), opcode, payload );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNElectingGroup::Split( UInt32 indicesA, UInt32 indicesB, bool isBlocked )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<group.GetSize(); ++a )
    {
        for ( UInt32 b=0; b<group.GetSize(); ++b )
        {
            if ( a != b && 0 != ( indicesA & ( 1u << a ) ) && 0 != ( indicesB & ( 1u << b ) ) )
                group.BlockPair( a, b, isBlocked );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const DRN::TDRNTopology Topologies[ 2 ] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

/*-------------------------------------------------------------------------*/

/**
 *  A witness as a server with one vote is: a term gets it for one result, asked again it says the same. A later term gets
 *  it only when nobody renewed the vote for as long as a leader may rest on it
 */
class CWitness : public DRN::CIDRNElectionWitness
{
    public:

    CWitness( UInt32 leaseMs ) : DRN::CIDRNElectionWitness(), isReachable( true ), votes( 0 ), m_leaseMs( leaseMs ), m_term( 0 ), m_digest(), m_askedMs( 0 ) {}
    virtual ~CWitness() {}

    virtual void RequestVote( DRN::CDRNSession& session, UInt32 term, UInt32 /* winnerPeerId */, const UInt8* digest ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( !isReachable )
            return;
        UInt64 now = DRN::CDRNClock::NowInMilliseconds();
        CORE::CString asked;
        for ( UInt32 i=0; i<DRN::DRN_LEADER_DIGEST_SIZE; ++i )
            asked += CORE::UInt32ToString( digest[ i ] ) + ".";
        if ( term > m_term && ( 0 == m_term || now >= m_askedMs + m_leaseMs ) )
        {
            m_term = term;
            m_digest = asked;
            ++votes;
        }
        bool isGiven = term == m_term && asked == m_digest;
        if ( isGiven )
            m_askedMs = now;
        else
        if ( term > m_term )
            return;         // not yet: it is asked again
        session.AnswerWitnessVote( term, digest, isGiven );
    }

    bool isReachable;
    UInt32 votes;

    private:

    UInt32 m_leaseMs;
    UInt32 m_term;
    CORE::CString m_digest;
    UInt64 m_askedMs;
};

/*-------------------------------------------------------------------------*/

/** In the place of the leader service of a member that takes no part and says what the test sends for it */
class CSilentPart : public DRN::CIDRNSessionPart
{
    public:

    CSilentPart( void ) : DRN::CIDRNSessionPart() {}
    virtual ~CSilentPart() {}
    virtual bool OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, DRN::CDRNWireReader& /* reader */ ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void OnPartTick( UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE {}
};

/*-------------------------------------------------------------------------*/

/** Nothing comes over the way for this long and the leader is missing; the links themselves stay */
void
SetForSilence( CTestDRNElectingGroup& g )
{GUCEF_TRACE;

    g.group.nodeSettings.m_linkTimeoutMs = 120000;
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
}

/*-------------------------------------------------------------------------*/

template < class T >
CORE::CDynamicBuffer
MakeMessage( const T& message )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    message.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    return payload;
}

/*-------------------------------------------------------------------------*/

/** What holds at the end of every test */
void
CheckAllTheTime( const CTestDRNElectingGroup& g )
{GUCEF_TRACE;

    ASSERT_FALSE( g.hadTwoLeaders );
    ASSERT_FALSE( g.hadTimeBack );
}

/*-------------------------------------------------------------------------*/

/** Nobody of these members leads, and the leader and the term stay as they are */
bool
StaysAsItIs( CTestDRNElectingGroup& g, UInt32 indices, UInt32 durationInMs )
{GUCEF_TRACE;

    Int32 leader = g.GetLeader( indices );
    UInt32 term = leader < 0 ? 0 : g.GetRoster( (UInt32) leader ).m_term;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + durationInMs;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        g.PumpOnce();
        if ( leader < 0 || g.GetLeader( indices ) != leader || !g.IsLeading( (UInt32) leader ) || g.GetRoster( (UInt32) leader ).m_term != term )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The process of the leader ends. The others elect one of them, all with the same result, and go on; new members come in */
void
TestLeaderIsLost( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-lost" );
    g.group.sessionSettings.m_maxMembers = 9;
    REQUIRE_TRUE( g.Start( 4 ) );
    const UInt32 oldLeader = g.group[ 0 ].GetLocalPeerId();
    const UInt32 lastPeerId = g.group[ 3 ].GetLocalPeerId();
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    REQUIRE_TRUE( g.WaitForLeader( 0xE, 1 ) );
    const UInt32 leader = (UInt32) g.GetLeader( 0xE );
    g.PumpFor( 50 );

    const DRN::CDRNLeaderChangeInfo& change = g.recorders[ leader ]->lastChange;
    UInt32 digestSum = 0;
    for ( UInt32 i=0; i<DRN::DRN_LEADER_DIGEST_SIZE; ++i )
        digestSum += change.m_digest[ i ];
    ASSERT_TRUE( 0 != digestSum && change.m_checks.size() >= 3 );
    for ( UInt32 i=1; i<4; ++i )
    {
        const CTestDRNLeaderRecorder& recorder = *g.recorders[ i ];
        ASSERT_TRUE( 1 == recorder.changed && recorder.started >= 1 && 0 == recorder.failed && 0 == recorder.closed );
        ASSERT_TRUE( recorder.lastChange.m_term == change.m_term && recorder.lastChange.m_oldLeaderPeerId == oldLeader );
        ASSERT_TRUE( recorder.lastChange.m_newLeaderPeerId == g.group[ leader ].GetLocalPeerId() );
        ASSERT_TRUE( recorder.lastChange.m_isLocalLeader == ( i == leader ) && !recorder.lastChange.m_isPlanned );
        ASSERT_TRUE( 0 == memcmp( recorder.lastChange.m_digest, change.m_digest, sizeof( change.m_digest ) ) );
        ASSERT_TRUE( g.group[ i ].GetTerm() == change.m_term && !g.group[ i ].IsElecting() );
        ASSERT_TRUE( DRN::CDRNSession::SESSIONSTATE_CLOSED != g.group[ i ].GetState() );
    }
    ASSERT_TRUE( g.group.IsDataFlowing() );

    // the ids the leader before can have given out are not used
    REQUIRE_TRUE( g.Prepare() );
    REQUIRE_TRUE( g.Join( 4, leader ) );
    ASSERT_TRUE( g.group[ 4 ].GetLocalPeerId() > lastPeerId + 9 );
    ASSERT_TRUE( g.WaitUntilSettled( 5 ) );
    ASSERT_TRUE( g.GetRoster( 4 ).m_term == change.m_term && g.GetRoster( 4 ).m_leaderPeerId == g.group[ leader ].GetLocalPeerId() );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** One leader after the other is lost. Two of five members are no quorum and have none */
void
TestOneAfterTheOther( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-again" );
    REQUIRE_TRUE( g.Start( 5 ) );
    UInt32 here = 0x1F;
    UInt32 leader = 0;
    UInt32 term = 1;
    for ( UInt32 i=0; i<2; ++i )
    {
        REQUIRE_TRUE( g.TakeAway( leader ) );
        here &= ~( 1u << leader );
        REQUIRE_TRUE( g.WaitForLeader( here, term ) );
        leader = (UInt32) g.GetLeader( here );
        ASSERT_TRUE( g.group.IsDataFlowing() );
        term = g.GetRoster( leader ).m_term;
        ASSERT_TRUE( 5 == g.GetRoster( leader ).m_members.size() );
    }

    REQUIRE_TRUE( g.TakeAway( leader ) );
    here &= ~( 1u << leader );
    g.PumpFor( 2500 );
    for ( UInt32 i=0; i<5; ++i )
    {
        if ( 0 != ( here & ( 1u << i ) ) )
            ASSERT_TRUE( g.group[ i ].IsActive() && !g.group[ i ].IsSequencer() && g.GetRoster( i ).m_term == term );
    }
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader is cut off and its links stay: it stops before another one leads, and follows that one when it is back */
void
TestLeaderIsCutOff( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-cut", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( 3 ) );
    g.Split( 0x1, 0x6, true );
    REQUIRE_TRUE( g.WaitForLeader( 0x6, 1 ) );
    ASSERT_TRUE( g.IsSuspended( 0 ) );
    const Int32 leader = g.GetLeader( 0x6 );
    const UInt32 term = g.GetRoster( (UInt32) leader ).m_term;
    g.PumpFor( 1000 );
    ASSERT_TRUE( g.IsSuspended( 0 ) );

    g.Split( 0x1, 0x6, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x7, 1 ) );
    ASSERT_TRUE( g.GetLeader( 0x7 ) == leader && g.GetRoster( 0 ).m_term == term );
    ASSERT_FALSE( g.group[ 0 ].IsSequencer() );
    g.PumpFor( 50 );
    ASSERT_TRUE( 1 == g.recorders[ 0 ]->changed && !g.recorders[ 0 ]->lastChange.m_isLocalLeader );
    ASSERT_TRUE( StaysAsItIs( g, 0x7, 1500 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The network falls apart. At most one part goes on, the one with the leader when it can, and all are together after */
void
TestSplit( DRN::TDRNTopology topology, UInt32 memberCount, UInt32 leaderPart, bool doesLeaderGoOn, bool doOthersGoOn )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-split", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( memberCount ) );
    const UInt32 all = ( 1u << memberCount ) - 1;
    const UInt32 others = all & ~leaderPart;
    g.Split( leaderPart, others, true );
    if ( doOthersGoOn )
        REQUIRE_TRUE( g.WaitForLeader( others, 1 ) );
    else
        g.PumpFor( 3000 );
    ASSERT_TRUE( g.IsLeading( 0 ) == doesLeaderGoOn );
    for ( UInt32 i=0; i<memberCount && !doOthersGoOn; ++i )
        ASSERT_TRUE( 0 == ( others & ( 1u << i ) ) || !g.group[ i ].IsSequencer() );

    g.Split( leaderPart, others, false );
    REQUIRE_TRUE( g.WaitForLeader( all, doOthersGoOn ? 1 : 0 ) );
    if ( doesLeaderGoOn )
        ASSERT_TRUE( 0 == g.GetLeader( all ) );
    ASSERT_TRUE( g.WaitUntilSettled( memberCount ) );
    ASSERT_TRUE( StaysAsItIs( g, all, 1000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The members hear nothing of the leader, which hears all of them: it stops because they tell it */
void
TestLeaderIsNotHeard( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-mute", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( 4 ) );
    for ( UInt32 i=1; i<4; ++i )
        g.group.Block( 0, i, true );
    REQUIRE_TRUE( g.WaitForLeader( 0xE, 1 ) );
    ASSERT_TRUE( g.IsSuspended( 0 ) || !g.group[ 0 ].IsSequencer() );
    g.PumpFor( 500 );
    for ( UInt32 i=1; i<4; ++i )
        g.group.Block( 0, i, false );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    ASSERT_TRUE( 0 != g.GetLeader( 0xF ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  Some members do not hear the leader, which hears the others for longer: it leads on until it knows. With echoes far
 *  apart it finds out much later than the members
 */
void
TestLeaderFindsOutLater( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-later", "lossy-udp" );
    SetForSilence( g );
    // else the members reach the leader through the one that hears it, and it stays the leader
    g.group.sessionSettings.m_directLinkRetryMs = 0;
    g.group.nodeSettings.m_echoIntervalMs = 300;
    REQUIRE_TRUE( g.Start( 5 ) );
    UInt32 term = 1;
    for ( UInt32 round=0; round<4; ++round )
    {
        const UInt32 leader = (UInt32) g.GetLeader( 0x1F );
        const UInt32 one = 1u << ( ( leader + 1 + round ) % 5 );
        const UInt32 others = 0x1F & ~one & ~( 1u << leader );
        g.Split( 1u << leader, others, true );
        REQUIRE_TRUE( g.WaitForLeader( others | one, term ) );
        g.PumpFor( 100 * round );
        g.Split( 1u << leader, others, false );
        REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
        g.PumpFor( 1000 );
        REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
        term = g.GetRoster( (UInt32) g.GetLeader( 0x1F ) ).m_term;
    }
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  The way from the leader ends, and shortly before the others miss it the way to it as well. It hears them for much longer
 *  than they hear it, and nothing of their election
 */
void
TestWaysFailOneAfterTheOther( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-ways", "lossy-udp" );
    SetForSilence( g );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 2000;
    REQUIRE_TRUE( g.Start( 5 ) );
    for ( UInt32 i=1; i<5; ++i )
        g.group.Block( 0, i, true );
    g.PumpFor( 1700 );
    REQUIRE_TRUE( g.IsLeading( 0 ) );
    for ( UInt32 i=1; i<5; ++i )
    {
        ASSERT_TRUE( 0 == g.recorders[ i ]->suspected );
        g.group.Block( i, 0, true );
    }
    REQUIRE_TRUE( g.WaitForLeader( 0x1E, 1 ) );
    ASSERT_FALSE( g.IsLeading( 0 ) );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0x1, 0x1E, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  A fifth member comes in. Three of the five have the version of the roster with it, which the leader does not learn, and
 *  are more than half of that one. For the leader the version of four holds, of which it still has half
 */
void
TestSplitWithRosterUnderWay( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-under-way", "lossy-udp" );
    SetForSilence( g );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 4000;
    REQUIRE_TRUE( g.Start( 4 ) );
    REQUIRE_TRUE( g.Prepare() );
    g.group.Block( 2, 0, true );
    g.group.Block( 3, 0, true );
    REQUIRE_TRUE( g.Join( 4 ) );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 3000;
    bool isThere = false;
    while ( !isThere && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        g.PumpOnce();
        isThere = true;
        for ( UInt32 i=2; i<5; ++i )
        {
            isThere = isThere && 5 == g.GetRoster( i ).m_members.size();
            for ( UInt32 n=2; n<5; ++n )
                isThere = isThere && ( n == i || TAccess::IsLinked( g.group[ i ], g.group[ n ].GetLocalPeerId() ) );
        }
    }
    REQUIRE_TRUE( isThere );
    REQUIRE_TRUE( 4 == g.GetRoster( 0 ).m_members.size() && g.IsLeading( 0 ) );
    g.Split( 0x3, 0x1C, true );
    REQUIRE_TRUE( g.WaitForLeader( 0x1C, 1 ) );
    ASSERT_FALSE( g.IsLeading( 0 ) );
    ASSERT_FALSE( g.IsLeading( 1 ) );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0x3, 0x1C, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader hears all of them, and too many say that they follow another one in a later term: it stops at once */
void
TestMembersFollowAnother( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-follow" );
    REQUIRE_TRUE( g.Start( 5 ) );
    DRN::CDRNLeaderSuspicion follows;
    follows.m_term = g.GetRoster( 0 ).m_term + 1;
    follows.m_rosterVersion = g.GetRoster( 0 ).m_version + 1;
    follows.m_leaderPeerId = g.group[ 1 ].GetLocalPeerId();
    follows.m_state = DRN::CDRNLeaderSuspicion::STATE_HEARD;
    CSilentPart silent[ 3 ];
    DRN::CIDRNSessionPart* parts[ 3 ];
    for ( UInt32 i=1; i<4; ++i )
    {
        // the test speaks for it: asked by the leader it would say that it follows it. Two are not too many
        parts[ i-1 ] = TAccess::SwapPart( g.group[ i ], DRN::DRN_SESSION_SUSPECT, &silent[ i-1 ] );
        g.PumpFor( 100 );
        ASSERT_TRUE( g.IsLeading( 0 ) );
        follows.m_peerId = g.group[ i ].GetLocalPeerId();
        TAccess::HandleSessionMessage( g.group[ 0 ], follows.m_peerId, DRN::DRN_SESSION_SUSPECT, MakeMessage( follows ) );
    }
    g.PumpFor( 100 );
    const bool isLeading = g.IsLeading( 0 );
    for ( UInt32 i=1; i<4; ++i )
        TAccess::SwapPart( g.group[ i ], DRN::DRN_SESSION_SUSPECT, parts[ i-1 ] );
    ASSERT_FALSE( isLeading );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader did nothing for longer than the others wait for it: it leads on only after they agreed to it in a new term */
void
TestLeaderStoodStill( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CSilentPart still;
    CTestDRNElectingGroup g( topology, "change-still" );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
    REQUIRE_TRUE( g.Start( 4 ) );
    DRN::CIDRNSessionPart* leaderPart = TAccess::SwapPart( g.group[ 0 ], DRN::DRN_SESSION_SUSPECT, &still );
    g.PumpFor( 1000 );
    TAccess::SwapPart( g.group[ 0 ], DRN::DRN_SESSION_SUSPECT, leaderPart );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1, 5000 ) );
    ASSERT_TRUE( g.IsLeading( 0 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader hears nobody and all of them hear it: it stops, and is given up when its links end */
void
TestLeaderIsDeaf( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-deaf", "lossy-udp" );
    SetForSilence( g );
    g.group.nodeSettings.m_linkTimeoutMs = 4000;
    REQUIRE_TRUE( g.Start( 4 ) );
    for ( UInt32 i=1; i<4; ++i )
        g.group.Block( i, 0, true );
    REQUIRE_TRUE( g.WaitForLeader( 0xE, 1 ) );
    ASSERT_FALSE( g.IsLeading( 0 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** One member that does not hear the leader changes nothing, and is not in the way of the others */
void
TestOneBadWay( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-one-way", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( 4 ) );
    g.group.BlockPair( 0, 1, true );
    ASSERT_TRUE( StaysAsItIs( g, 0xF, 3000 ) );
    ASSERT_TRUE( g.recorders[ 1 ]->suspected >= 1 );
    for ( UInt32 i=0; i<4; ++i )
        ASSERT_TRUE( 0 == g.recorders[ i ]->started && 0 == g.recorders[ i ]->changed && !g.IsSuspended( i ) );
    g.group.BlockPair( 0, 1, false );
    ASSERT_TRUE( StaysAsItIs( g, 0xF, 1000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader is there and of no use: when a quorum says so another one leads. After that nobody says it again for a while */
void
TestUselessLeader( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-useless" );
    REQUIRE_TRUE( g.Start( 4 ) );
    g.group[ 1 ].SuspectLeader( "stalled" );
    g.group[ 2 ].SuspectLeader( "stalled" );
    ASSERT_TRUE( StaysAsItIs( g, 0xF, 1000 ) );
    g.group[ 3 ].SuspectLeader( "stalled" );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    ASSERT_TRUE( 0 != g.GetLeader( 0xF ) );
    for ( UInt32 i=0; i<4; ++i )
        g.group[ i ].SuspectLeader( "again" );
    ASSERT_TRUE( StaysAsItIs( g, 0xF, 1000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** A leader without enough members goes on in a new term when half of them are back. Nobody joins before that */
void
TestLeaderGoesOnAgain( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-renew", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( 4 ) );
    g.Split( 0xF, 0xF, true );
    g.PumpFor( 2500 );
    for ( UInt32 i=0; i<4; ++i )
        ASSERT_FALSE( g.IsLeading( i ) );
    REQUIRE_TRUE( g.Prepare() );
    ASSERT_FALSE( g.Join( 4, 0 ) );

    // two of four: enough for who leads, not enough for an election
    g.group.BlockPair( 0, 1, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x3, 1 ) );
    ASSERT_TRUE( 0 == g.GetLeader( 0x3 ) );
    g.PumpFor( 50 );
    ASSERT_TRUE( g.recorders[ 0 ]->changed >= 1 && g.recorders[ 0 ]->lastChange.m_oldLeaderPeerId == g.recorders[ 0 ]->lastChange.m_newLeaderPeerId );

    g.Split( 0xF, 0xF, false );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** A leader that leaves hands over first; the session goes on without it, also with one member */
void
TestLeaderLeaves( DRN::TDRNTopology topology, UInt32 memberCount )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-leave" );
    REQUIRE_TRUE( g.Start( memberCount ) );
    const UInt32 others = ( ( 1u << memberCount ) - 1 ) & ~1u;
    const UInt32 oldLeader = g.group[ 0 ].GetLocalPeerId();
    g.group[ 0 ].Leave();
    REQUIRE_TRUE( g.WaitForLeader( others, 1 ) );
    ASSERT_TRUE( g.WaitUntilSettled( memberCount - 1 ) );
    REQUIRE_TRUE( DRNTEST::PumpUntil( g.recorders[ 0 ]->closed, 1 ) );
    ASSERT_FALSE( g.group[ 0 ].IsActive() );
    g.PumpFor( 50 );
    for ( UInt32 i=1; i<memberCount; ++i )
    {
        ASSERT_TRUE( g.recorders[ i ]->lastChange.m_isPlanned && 0 == g.recorders[ i ]->closed );
        ASSERT_FALSE( g.group[ i ].HasMember( oldLeader ) );
    }
    ASSERT_TRUE( g.group.IsDataFlowing() );

    // the last one has nobody to hand over to
    if ( 2 == memberCount )
    {
        g.group[ 1 ].Leave();
        ASSERT_FALSE( g.group[ 1 ].IsActive() );
    }
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leadership is handed over and who had it stays */
void
TestHandOver( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-hand-over" );
    REQUIRE_TRUE( g.Start( 4 ) );
    ASSERT_FALSE( g.group[ 1 ].HandOverLeadership() );
    REQUIRE_TRUE( g.group[ 0 ].HandOverLeadership() );
    ASSERT_FALSE( g.group[ 0 ].HandOverLeadership() );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    ASSERT_TRUE( 0 != g.GetLeader( 0xF ) );
    ASSERT_TRUE( g.WaitUntilSettled( 4 ) );
    g.PumpFor( 50 );
    for ( UInt32 i=0; i<4; ++i )
        ASSERT_TRUE( 1 == g.recorders[ i ]->changed && g.recorders[ i ]->lastChange.m_isPlanned );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** Nobody can lead but the leader: it does not hand over, and when it is lost the election fails and says so */
void
TestNobodyIsEligible( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-nobody" );
    g.group.sessionSettings.m_leaderElection.m_gatherMs = 300;
    g.group.sessionSettings.m_leaderElection.m_voteTimeoutMs = 300;
    g.group.sessionSettings.m_leaderElection.m_maxRounds = 2;
    REQUIRE_TRUE( g.Prepare() && g.Host() );
    g.group.sessionSettings.m_leaderElection.m_eligible = false;
    for ( UInt32 i=1; i<3; ++i )
        REQUIRE_TRUE( g.Prepare() && g.Join( i ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 3 ) );
    ASSERT_FALSE( g.group[ 0 ].HandOverLeadership() );
    ASSERT_TRUE( g.IsLeading( 0 ) );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    ASSERT_TRUE( DRNTEST::PumpUntil( g.recorders[ 1 ]->failed, 1, 20000 ) && DRNTEST::PumpUntil( g.recorders[ 2 ]->failed, 1, 20000 ) );
    g.PumpFor( 500 );
    ASSERT_TRUE( 1 == g.recorders[ 1 ]->failed && 0 == g.recorders[ 1 ]->changed );
    ASSERT_FALSE( g.group[ 1 ].IsElecting() || g.group[ 1 ].IsSequencer() || g.group[ 2 ].IsSequencer() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** One that led before and is back does not ask to go on: it asks who leads first. The term of the leader stays */
void
TestReturnDisturbsNobody( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-return", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( 3 ) );
    UInt32 term = 1;
    for ( UInt32 round=0; round<8; ++round )
    {
        const UInt32 old = 1u << g.GetLeader( 0x7 );
        g.Split( old, 0x7 & ~old, true );
        REQUIRE_TRUE( g.WaitForLeader( 0x7 & ~old, term ) );
        const Int32 leader = g.GetLeader( 0x7 & ~old );
        term = g.GetRoster( (UInt32) leader ).m_term;
        g.PumpFor( 500 + 130 * round );
        g.Split( old, 0x7 & ~old, false );
        REQUIRE_TRUE( g.WaitForLeader( 0x7, term - 1 ) );
        ASSERT_TRUE( leader == g.GetLeader( 0x7 ) && term == g.GetRoster( (UInt32) leader ).m_term );
        g.PumpFor( 200 );
        term = g.GetRoster( (UInt32) g.GetLeader( 0x7 ) ).m_term;
    }
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** Two of five leave at the same moment while a third one is missing: they are no loss for the leader */
void
TestMembersLeaveAtOnce( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-leave-two" );
    REQUIRE_TRUE( g.Start( 5 ) );
    REQUIRE_TRUE( g.TakeAway( 4 ) );
    g.group[ 1 ].Leave();
    g.group[ 2 ].Leave();
    bool isLeading = true;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 1000;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        g.PumpOnce();
        isLeading = isLeading && g.IsLeading( 0 );
    }
    ASSERT_TRUE( isLeading );
    ASSERT_TRUE( g.WaitUntilSettled( 3, 5000 ) );
    ASSERT_TRUE( 1 == g.group[ 0 ].GetTerm() && 0 == g.recorders[ 0 ]->changed );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** ... and when too few are heard to change the roster, and the leader goes on in a new term meanwhile, it does without them later */
void
TestMembersLeaveBeforeNewTerm( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CSilentPart still;
    CTestDRNElectingGroup g( topology, "change-leave-term", "lossy-udp" );
    SetForSilence( g );
    g.group.sessionSettings.m_leaderElection.m_askAfterMs = 1500;
    REQUIRE_TRUE( g.Start( 5 ) );
    REQUIRE_TRUE( g.TakeAway( 4 ) );
    g.group.BlockPair( 0, 3, true );
    g.PumpFor( 1500 );
    g.group[ 1 ].Leave();
    g.group[ 2 ].Leave();
    g.PumpFor( 300 );
    ASSERT_TRUE( g.IsLeading( 0 ) );
    ASSERT_TRUE( g.GetRoster( 0 ).m_members.size() > 3 );
    DRN::CIDRNSessionPart* leaderPart = TAccess::SwapPart( g.group[ 0 ], DRN::DRN_SESSION_SUSPECT, &still );
    g.PumpFor( 1000 );
    TAccess::SwapPart( g.group[ 0 ], DRN::DRN_SESSION_SUSPECT, leaderPart );
    REQUIRE_TRUE( g.WaitForLeader( 0x1, 1, 5000 ) );
    g.group.BlockPair( 0, 3, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x9, 1 ) );
    ASSERT_TRUE( g.WaitUntilSettled( 3 ) );
    ASSERT_TRUE( g.IsLeading( 0 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** After an election without a result the members are asked, without the choice to drop who is missing */
void
TestMembersAreAskedAfterFailure( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-asked" );
    g.group.sessionSettings.m_leaderElection.m_askAfterMs = 1500;
    g.group.sessionSettings.m_leaderElection.m_gatherMs = 300;
    g.group.sessionSettings.m_leaderElection.m_voteTimeoutMs = 300;
    g.group.sessionSettings.m_leaderElection.m_maxRounds = 2;
    REQUIRE_TRUE( g.Prepare() && g.Host() );
    g.group.sessionSettings.m_leaderElection.m_eligible = false;
    for ( UInt32 i=1; i<3; ++i )
        REQUIRE_TRUE( g.Prepare() && g.Join( i ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 3 ) );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    for ( UInt32 i=1; i<3; ++i )
    {
        REQUIRE_TRUE( DRNTEST::PumpUntil( g.recorders[ i ]->questions, 1, 20000 ) );
        ASSERT_TRUE( 1 == g.recorders[ i ]->failed );
        REQUIRE_TRUE( 2 == g.recorders[ i ]->lastQuestion.m_choices.size() );
        ASSERT_TRUE( g.recorders[ i ]->lastQuestion.m_choices[ 0 ].m_name == "wait" && g.recorders[ i ]->lastQuestion.m_choices[ 1 ].m_name == "end" );
    }
    ASSERT_TRUE( g.group[ 1 ].CastMemberVote( g.recorders[ 1 ]->lastQuestion.m_voteId, "end" ) );
    ASSERT_TRUE( g.group[ 2 ].CastMemberVote( g.recorders[ 2 ]->lastQuestion.m_voteId, "end" ) );
    for ( UInt32 i=1; i<3; ++i )
    {
        REQUIRE_TRUE( DRNTEST::PumpUntil( g.recorders[ i ]->closed, 1, 10000 ) );
        ASSERT_TRUE( DRN::DRN_LEAVE_BY_VOTE == g.group[ i ].GetCloseReason() );
    }
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** Of two members one vanishes. The other one goes on alone after askAfterMs, as the new leader when it was not the leader */
void
TestTwoMembersContinue( DRN::TDRNTopology topology, UInt32 lostIndex )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-continue" );
    g.group.sessionSettings.m_leaderElection.m_askAfterMs = 1500;
    g.group.sessionSettings.m_leaderElection.m_twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    REQUIRE_TRUE( g.Start( 2 ) );
    const UInt32 left = 1 - lostIndex;
    REQUIRE_TRUE( g.TakeAway( lostIndex ) );
    g.PumpFor( 500 );
    ASSERT_TRUE( 0 == g.recorders[ left ]->dropped );
    REQUIRE_TRUE( DRNTEST::PumpUntil( g.recorders[ left ]->dropped, 1, 20000 ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 1 ) );
    ASSERT_TRUE( g.IsLeading( left ) && 0 == g.recorders[ left ]->questions && 0 == g.recorders[ left ]->failed );
    ASSERT_TRUE( ( 0 == lostIndex ? 2u : 1u ) == g.group[ left ].GetTerm() );

    // it takes in others, and what it leads goes on
    g.PumpFor( 1500 );
    ASSERT_TRUE( g.IsLeading( left ) && !g.group[ left ].IsElecting() );
    REQUIRE_TRUE( g.Prepare() && g.Join( 2, left ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 2 ) );
    ASSERT_TRUE( g.IsLeading( left ) && g.group[ 2 ].GetSequencerPeerId() == g.group[ left ].GetLocalPeerId() );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** ... or it is asked, also when nobody is left that leads */
void
TestTwoMembersAsk( DRN::TDRNTopology topology, UInt32 lostIndex )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-ask" );
    g.group.sessionSettings.m_leaderElection.m_askAfterMs = 1500;
    REQUIRE_TRUE( g.Start( 2 ) );
    const UInt32 left = 1 - lostIndex;
    REQUIRE_TRUE( g.TakeAway( lostIndex ) );
    REQUIRE_TRUE( DRNTEST::PumpUntil( g.recorders[ left ]->questions, 1, 20000 ) );
    ASSERT_FALSE( g.group[ left ].IsElecting() );
    ASSERT_TRUE( 0 == g.recorders[ left ]->dropped && 0 == g.recorders[ left ]->changed );
    ASSERT_TRUE( ( 0 == left ) == g.IsLeading( left ) );
    ASSERT_TRUE( g.group[ left ].CastMemberVote( g.recorders[ left ]->lastQuestion.m_voteId, "end" ) );
    REQUIRE_TRUE( DRNTEST::PumpUntil( g.recorders[ left ]->closed, 1, 10000 ) );
    ASSERT_TRUE( DRN::DRN_LEAVE_BY_VOTE == g.group[ left ].GetCloseReason() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** What a member sends to another one while there is no leader to pass it on arrives after the change, once */
void
TestMessagesWait( void )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "change-messages" );
    REQUIRE_TRUE( g.Start( 4 ) );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    REQUIRE_TRUE( g.GetLeader( 0xE ) < 0 );
    for ( UInt32 i=1; i<4; ++i )
    {
        for ( UInt32 n=1; n<4; ++n )
            ASSERT_TRUE( n == i || g.group[ i ].SendAppMessage( g.group[ n ].GetLocalPeerId(), DRN::DRN_LANE_RELIABLE_ORDERED, "to one", 6 ) );
        ASSERT_TRUE( g.group[ i ].SendAppMessage( 0, DRN::DRN_LANE_RELIABLE_ORDERED, "to all", 6 ) );
        ASSERT_FALSE( g.group[ i ].SendAppMessage( 0, DRN::DRN_LANE_UNRELIABLE, "too late", 8 ) );
    }
    REQUIRE_TRUE( g.WaitForLeader( 0xE, 1 ) );
    for ( UInt32 i=1; i<4; ++i )
        ASSERT_TRUE( DRNTEST::PumpUntil( g.recorders[ i ]->messages, 4 ) );
    g.PumpFor( 200 );
    for ( UInt32 i=1; i<4; ++i )
        ASSERT_TRUE( 4 == g.recorders[ i ]->messages );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** There is an end to what waits */
void
TestMessagesThatWaitAreLimited( void )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "change-many-messages" );
    REQUIRE_TRUE( g.Start( 2 ) );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    UInt32 taken = 0;
    while ( taken < 5000 && g.group[ 1 ].SendAppMessage( 0, DRN::DRN_LANE_RELIABLE_ORDERED, "waits", 5 ) )
        ++taken;
    ASSERT_TRUE( taken > 0 && taken < 5000 );
}

/*-------------------------------------------------------------------------*/

void
AttachWitness( CTestDRNElectingGroup& g, CWitness& witness )
{GUCEF_TRACE;

    g.group[ g.group.GetSize() - 1 ].SetElectionWitness( &witness );
}

/*-------------------------------------------------------------------------*/

bool
StartWithWitness( CTestDRNElectingGroup& g, CWitness& witness, UInt32 count )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !g.Prepare() )
            return false;
        AttachWitness( g, witness );
        if ( !( 0 == i ? g.Host() : g.Join( i ) ) )
            return false;
    }
    return g.WaitUntilSettled( count );
}

/*-------------------------------------------------------------------------*/

/** Two of four members go on with the vote of the witness, and stop without it */
void
TestWitness( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CWitness witness( 700 );
    CTestDRNElectingGroup g( topology, "change-witness" );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
    REQUIRE_TRUE( StartWithWitness( g, witness, 4 ) );
    ASSERT_TRUE( g.GetRoster( 3 ).m_hasWitness );
    REQUIRE_TRUE( g.TakeAway( 3 ) );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    REQUIRE_TRUE( g.WaitForLeader( 0x6, 1 ) );
    ASSERT_TRUE( witness.votes >= 1 );
    const UInt32 leader = (UInt32) g.GetLeader( 0x6 );
    ASSERT_TRUE( StaysAsItIs( g, 0x6, 2000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );

    // the vote is on loan
    witness.isReachable = false;
    g.PumpFor( 1500 );
    ASSERT_FALSE( g.IsLeading( leader ) );
    witness.isReachable = true;
    REQUIRE_TRUE( g.WaitForLeader( 0x6, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** Two halves that both reach the witness: one of them goes on */
void
TestWitnessOfTwoHalves( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CWitness witness( 700 );
    CTestDRNElectingGroup g( topology, "change-halves", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( StartWithWitness( g, witness, 4 ) );
    g.Split( 0x3, 0xC, true );
    g.PumpFor( 8000 );
    const bool isFirst = g.IsLeading( 0 ) || g.IsLeading( 1 );
    const bool isSecond = g.IsLeading( 2 ) || g.IsLeading( 3 );
    ASSERT_TRUE( isFirst != isSecond );
    g.Split( 0x3, 0xC, false );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The ways between the members come and go at random: never two leaders, and one when all is well again */
void
TestUnrest( DRN::TDRNTopology topology, UInt32 seed )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-unrest", "lossy-udp" );
    SetForSilence( g );
    g.group.sessionSettings.m_leaderElection.m_gatherMs = 300;
    g.group.sessionSettings.m_leaderElection.m_voteTimeoutMs = 300;
    g.group.sessionSettings.m_leaderElection.m_takeOverTimeoutMs = 1500;
    g.group.sessionSettings.m_leaderElection.m_cooldownMs = 1000;
    REQUIRE_TRUE( g.Start( 5 ) );
    UInt32 random = seed;
    for ( UInt32 step=0; step<25; ++step )
    {
        for ( UInt32 a=0; a<5; ++a )
        {
            for ( UInt32 b=0; b<5; ++b )
            {
                random = random * 1103515245u + 12345u;
                if ( a != b )
                    g.group.Block( a, b, ( random >> 16 ) % 100 < 35 );
            }
        }
        random = random * 1103515245u + 12345u;
        g.PumpFor( 200 + ( random >> 16 ) % 1500 );
    }
    g.Split( 0x1F, 0x1F, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 0, 60000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
MakeResume( const DRN::CDRNLeaderRoster& roster, UInt64 sessionTime, const DRN::TDRNLeadershipBlockVector& blocks = DRN::TDRNLeadershipBlockVector() )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( roster.m_term );
    writer.WriteVarUInt32( roster.m_version );
    roster.Write( writer );
    writer.WriteVarUInt64( sessionTime );
    writer.WriteVarUInt32( (UInt32) blocks.size() );
    for ( UInt32 i=0; i<blocks.size(); ++i )
        blocks[ i ].Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    return payload;
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
MakeHandOver( const DRN::CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    DRN::CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( roster.m_term );
    writer.WriteVarUInt32( roster.m_version );
    roster.Write( writer );
    writer.WriteVarUInt32( 0 );
    payload.SetDataSize( writer.GetOffset() );
    return payload;
}

/*-------------------------------------------------------------------------*/

/** How far the session times of two members are apart, in microseconds */
UInt64
GetTimeBetween( CTestDRNElectingGroup& g, UInt32 indexA, UInt32 indexB )
{GUCEF_TRACE;

    const UInt64 a = g.group[ indexA ].GetSessionTime();
    const UInt64 b = g.group[ indexB ].GetSessionTime();
    return a > b ? a - b : b - a;
}

/*-------------------------------------------------------------------------*/

/** The leader says that it goes on in a new term, in a message that was under way for long, and no other member knows it yet */
void
TestLeaderSaysThatItGoesOn( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-word" );
    REQUIRE_TRUE( g.Start( 4 ) );
    g.PumpFor( 3000 );
    DRN::CDRNLeaderRoster roster = g.GetRoster( 0 );
    ++roster.m_term;
    ++roster.m_version;
    ASSERT_TRUE( GetTimeBetween( g, 0, 1 ) < 100000 );
    DRN::TDRNLeadershipBlockVector blocks;
    {
        MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
        REQUIRE_TRUE( TAccess::GetUsers( g.group[ 0 ] ).WriteResumes( blocks ) );
    }
    const UInt64 sessionTime = g.group[ 0 ].GetSessionTime();
    TAccess::HandleSessionMessage( g.group[ 1 ], 0, DRN::DRN_SESSION_RESUME, MakeResume( roster, sessionTime - 2500000, blocks ) );
    ASSERT_TRUE( roster.m_term == g.GetRoster( 1 ).m_term );
    ASSERT_FALSE( g.IsSuspended( 1 ) );
    g.PumpFor( 200 );
    ASSERT_TRUE( GetTimeBetween( g, 0, 1 ) < 100000 );
    ASSERT_FALSE( g.hadTimeBack );
}

/*-------------------------------------------------------------------------*/

/** A member that has no link with the new leader counts the session time with the clock of that one once there is a link */
void
TestTimeOfLaterLink( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-later-link", "lossy-udp" );
    g.group.nodeSettings.m_linkTimeoutMs = 2000;
    g.group.sessionSettings.m_directLinkRetryMs = 200;
    g.group.sessionSettings.m_directLinkRetryMaxMs = 400;
    for ( UInt32 i=0; i<5; ++i )
    {
        g.group.sessionSettings.m_leaderElection.m_eligible = 0 == i || 4 == i;
        REQUIRE_TRUE( g.Prepare() && ( 0 == i ? g.Host() : g.Join( i ) ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 5 ) );
    g.Split( 0x2, 0x1D, true );         // from all, or another member passes packets on
    const UInt32 leaderToBe = g.group[ 4 ].GetLocalPeerId();
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( TAccess::IsLinked( g.group[ 1 ], leaderToBe ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    REQUIRE_TRUE( !TAccess::IsLinked( g.group[ 1 ], leaderToBe ) );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    REQUIRE_TRUE( g.WaitForLeader( 0x1C, 1 ) );
    REQUIRE_TRUE( 4 == g.GetLeader( 0x1C ) );
    REQUIRE_TRUE( TAccess::FollowLeader( g.group[ 1 ], g.GetRoster( 4 ), g.group[ 4 ].GetSessionTime() ) );
    REQUIRE_TRUE( !TAccess::HasSequencerLink( g.group[ 1 ] ) );
    TAccess::ShiftSessionEpoch( g.group[ 1 ], 3600000000u );
    ASSERT_TRUE( GetTimeBetween( g, 1, 4 ) < 500000 );
    g.Split( 0x2, 0x1D, false );
    end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( !TAccess::HasSequencerLink( g.group[ 1 ] ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    REQUIRE_TRUE( TAccess::HasSequencerLink( g.group[ 1 ] ) );
    g.PumpFor( 300 );
    ASSERT_TRUE( GetTimeBetween( g, 1, 4 ) < 500000 );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** A leader that was cut off and hears the others again asks them who leads before it wants a term of its own */
void
TestReturnAsksFirst( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-ask", "lossy-udp" );
    SetForSilence( g );
    REQUIRE_TRUE( g.Start( 3 ) );
    UInt32 term = 1;
    for ( UInt32 round=0; round<4; ++round )
    {
        const UInt32 oldIndex = (UInt32) g.GetLeader( 0x7 );
        const UInt32 others = 0x7 & ~( 1u << oldIndex );
        g.Split( 1u << oldIndex, others, true );
        REQUIRE_TRUE( g.WaitForLeader( others, term ) );
        g.PumpFor( 700 );
        ASSERT_TRUE( g.group[ oldIndex ].IsSequencer() );

        // it hears them first, and they do not hear it
        for ( UInt32 i=0; i<3; ++i )
            if ( i != oldIndex )
                g.group.Block( i, oldIndex, false );
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 200;
        while ( DRN::CDRNClock::NowInMilliseconds() < end )
        {
            g.PumpOnce();
            MT::CScopeMutex lock( g.group[ oldIndex ].GetNode().GetLock() );
            ASSERT_FALSE( TAccess::GetLeaderService( g.group[ oldIndex ] ).IsTakingOver() );
        }
        g.Split( 1u << oldIndex, others, false );
        REQUIRE_TRUE( g.WaitForLeader( 0x7, term ) );
        g.PumpFor( 300 );
        term = g.GetRoster( (UInt32) g.GetLeader( 0x7 ) ).m_term;
    }
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** One member says all it can to become the leader, or that there is none: the others stay with theirs */
void
TestOneMemberLies( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-lies" );
    REQUIRE_TRUE( g.Start( 4 ) );
    const UInt32 liar = g.group[ 3 ].GetLocalPeerId();
    const UInt32 terms[ 4 ] = { 2, 1000, 0x7FFFFFFF, 0xFFFFFFFF };
    for ( UInt32 t=0; t<4; ++t )
    {
        DRN::CDRNLeaderRoster roster = g.GetRoster( 1 );
        roster.m_term = terms[ t ];
        roster.m_version += 5;
        roster.m_leaderPeerId = liar;
        DRN::CDRNLeaderTakeOver takeOver;
        takeOver.m_term = terms[ t ];
        takeOver.m_rosterVersion = g.GetRoster( 1 ).m_version;
        takeOver.m_peerId = liar;
        DRN::CDRNLeaderSuspicion suspicion;
        suspicion.m_term = terms[ t ];
        suspicion.m_rosterVersion = roster.m_version;
        suspicion.m_peerId = liar;
        suspicion.m_leaderPeerId = liar;
        suspicion.m_state = DRN::CDRNLeaderSuspicion::STATE_HEARD;
        for ( UInt32 i=0; i<3; ++i )
        {
            g.Send( 3, i, DRN::DRN_SESSION_SUSPECT, MakeMessage( suspicion ) );
            g.Send( 3, i, DRN::DRN_SESSION_RESUME, MakeResume( roster, 1000 ) );
            takeOver.m_digest[ 0 ] = 0;
            g.Send( 3, i, DRN::DRN_SESSION_TAKEOVER, MakeMessage( takeOver ) );
            takeOver.m_digest[ 0 ] = 1;
            g.Send( 3, i, DRN::DRN_SESSION_TAKEOVER, MakeMessage( takeOver ) );
        }
        REQUIRE_TRUE( StaysAsItIs( g, 0xF, 300 ) );
    }

    // the leader stopped, and here is a roster without who would object
    DRN::CDRNLeaderSuspicion stopped;
    stopped.m_term = 1;
    stopped.m_rosterVersion = g.GetRoster( 1 ).m_version | 0x80000000;
    stopped.m_peerId = liar;
    stopped.m_leaderPeerId = g.group[ 0 ].GetLocalPeerId();
    DRN::CDRNLeaderRoster small = g.GetRoster( 1 );
    ++small.m_version;
    REQUIRE_TRUE( 4 == small.m_members.size() );
    small.m_members.erase( small.m_members.begin() + 2 );
    for ( UInt32 i=0; i<3; ++i )
    {
        g.Send( 3, i, DRN::DRN_SESSION_SUSPECT, MakeMessage( stopped ) );
        g.Send( 3, i, DRN::DRN_SESSION_HAND_OVER, MakeHandOver( small ) );
    }
    ASSERT_TRUE( StaysAsItIs( g, 0xF, 1000 ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        ASSERT_FALSE( g.IsSuspended( i ) );
        ASSERT_TRUE( 0 == g.recorders[ i ]->started && 0 == g.recorders[ i ]->changed && 0 == g.recorders[ i ]->closed );
        ASSERT_TRUE( 4 == g.GetRoster( i ).m_members.size() && 1 == g.GetRoster( i ).m_term );
    }
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** In an election one member calls for ever later terms and sends more than anybody keeps: the others get their leader */
void
TestOneMemberDisturbsTheElection( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CSilentPart silent;
    CTestDRNElectingGroup g( topology, "change-disturbed" );
    REQUIRE_TRUE( g.Start( 5 ) );
    TAccess::SwapPart( g.group[ 4 ], DRN::DRN_SESSION_SUSPECT, &silent );
    REQUIRE_TRUE( g.TakeAway( 0 ) );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 30000;
    UInt32 term = 2;
    CORE::CDynamicBuffer noise;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        DRN::CDRNWireWriter writer( noise );
        writer.WriteVarUInt32( ++term );
        writer.WriteVarUInt32( g.GetRoster( 1 ).m_version );
        for ( UInt32 i=0; i<20000; ++i )
            writer.WriteUInt8( 0xFF );
        noise.SetDataSize( writer.GetOffset() );
        for ( UInt32 i=1; i<4; ++i )
            g.Send( 4, i, DRN::DRN_SESSION_VIEW, noise );
        g.PumpFor( 20 );
        noise.SetDataSize( 0 );
        Int32 leader = g.GetLeader( 0xE );
        if ( leader >= 0 && g.GetRoster( (UInt32) leader ).m_term > 1 && g.IsLeading( (UInt32) leader ) )
            break;
    }
    const Int32 leader = g.GetLeader( 0xE );
    ASSERT_TRUE( leader > 0 && g.IsLeading( (UInt32) leader ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** Times of a change in which every wait is longer than what the test does meanwhile */
void
SetForLongWaits( CTestDRNElectingGroup& g )
{GUCEF_TRACE;

    SetForSilence( g );
    DRN::CDRNLeaderElectionSettings& settings = g.group.sessionSettings.m_leaderElection;
    settings.m_gatherMs = 300;
    settings.m_voteTimeoutMs = 300;
    settings.m_takeOverTimeoutMs = 1000;
    settings.m_cooldownMs = 1000;
    g.group.sessionSettings.m_directLinkRetryMs = 0;
}

/*-------------------------------------------------------------------------*/

/** It promised to follow the member at the other place, which did not say yet that it goes on */
bool
IsBoundTo( CTestDRNElectingGroup& g, UInt32 index, UInt32 leaderIndex )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g.group[ index ].GetNode().GetLock() );
    return TAccess::GetLeaderService( g.group[ index ] ).IsLeaderToBe( g.group[ leaderIndex ].GetLocalPeerId() );
}

/*-------------------------------------------------------------------------*/

/** Until one of these members (a bit each) is elected and all the others of them promised to follow it. Its place, -1 for none */
Int32
WaitForPromises( CTestDRNElectingGroup& g, UInt32 indices, UInt32 timeoutInMs = 15000 )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        g.PumpOnce();
        for ( UInt32 w=0; w<g.group.GetSize(); ++w )
        {
            if ( 0 == ( indices & ( 1u << w ) ) )
                continue;
            bool isIt = true;
            for ( UInt32 i=0; i<g.group.GetSize() && isIt; ++i )
                isIt = i == w || 0 == ( indices & ( 1u << i ) ) || IsBoundTo( g, i, w );
            if ( isIt )
                return (Int32) w;
        }
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
WaitUntilLeading( CTestDRNElectingGroup& g, UInt32 index, UInt32 timeoutInMs = 15000 )
{GUCEF_TRACE;

    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( !g.IsLeading( index ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    return g.IsLeading( index );
}

/*-------------------------------------------------------------------------*/

/** The ways from these members to those (a bit each), in this direction only */
void
BlockWays( CTestDRNElectingGroup& g, UInt32 from, UInt32 to, bool isBlocked )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<g.group.GetSize(); ++a )
    {
        for ( UInt32 b=0; b<g.group.GetSize(); ++b )
        {
            if ( a != b && 0 != ( from & ( 1u << a ) ) && 0 != ( to & ( 1u << b ) ) )
                g.group.Block( a, b, isBlocked );
        }
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The leader hands over. The member elected after it leads and nobody learns it: the others elect again when their time is
 *  over. They know that the first leader stopped, and nothing of the second one
 */
void
TestLeaderOfTermBetween( DRN::TDRNTopology topology, bool isFirstThere )
{GUCEF_TRACE;

    // who is elected takes a moment until it is ready: all have promised by then, also on a slow machine
    CTestDRNCounterUser users[ 5 ];
    CTestDRNElectingGroup g( topology, "change-between", "lossy-udp" );
    SetForLongWaits( g );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 2000;
    for ( UInt32 i=0; i<5; ++i )
    {
        users[ i ].readyAfterCalls = 30;
        REQUIRE_TRUE( g.Prepare() && g.group[ i ].AddLeadershipUser( users[ i ] ) && ( 0 == i ? g.Host() : g.Join( i ) ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 5 ) );
    REQUIRE_TRUE( g.group[ 0 ].HandOverLeadership() );
    const Int32 found = WaitForPromises( g, 0x1E );
    REQUIRE_TRUE( found > 0 );
    const UInt32 second = (UInt32) found;
    const UInt64 promised = DRN::CDRNClock::NowInMilliseconds();
    const UInt32 others = 0x1F & ~( 1u << second );
    BlockWays( g, 1u << second, others, true );
    if ( !isFirstThere )
        g.Split( 0x1, 0x1E, true );
    REQUIRE_TRUE( WaitUntilLeading( g, second, 3000 ) );
    ASSERT_TRUE( DRN::CDRNClock::NowInMilliseconds() < promised + 3500 );
    while ( DRN::CDRNClock::NowInMilliseconds() < promised + 3500 )
        g.PumpOnce();
    BlockWays( g, others, 1u << second, true );
    g.PumpFor( 5000 );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0x1F, 0x1F, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  Of four members three elect a leader and it goes on with one of them. The third did not learn it and meets the leader
 *  before again: those two are half of the members as well
 */
void
TestHalfThatPromisedBefore( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-half", "lossy-udp" );
    SetForLongWaits( g );
    REQUIRE_TRUE( g.Start( 4 ) );
    g.Split( 0x1, 0xE, true );
    const Int32 found = WaitForPromises( g, 0xE );
    REQUIRE_TRUE( found > 0 );
    const UInt32 leader = (UInt32) found;
    const UInt32 a = 1 == leader ? 2 : 1;
    const UInt32 b = 6 - leader - a;
    BlockWays( g, ( 1u << leader ) | ( 1u << b ), 1u << a, true );
    REQUIRE_TRUE( WaitUntilLeading( g, leader ) );
    g.Split( 1u << a, ( 1u << leader ) | ( 1u << b ), true );
    g.Split( 0x1, 1u << a, false );
    g.PumpFor( 8000 );
    ASSERT_TRUE( g.IsLeading( leader ) );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0xF, 0xF, false );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  The new leader hears two members that do not hear it and never learned that it leads. They promise the leader before that
 *  it goes on, which the new one has to learn
 */
void
TestMembersGoBackToLeaderBefore( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-back-to", "lossy-udp" );
    SetForLongWaits( g );
    REQUIRE_TRUE( g.Start( 5 ) );
    g.Split( 0x1, 0x1E, true );
    const Int32 found = WaitForPromises( g, 0x1E );
    REQUIRE_TRUE( found > 0 );
    const UInt32 leader = (UInt32) found;
    const UInt32 c = 4 == leader ? 3 : 4;
    const UInt32 two = 0x1E & ~( 1u << leader ) & ~( 1u << c );
    BlockWays( g, ( 1u << leader ) | ( 1u << c ), two, true );
    REQUIRE_TRUE( WaitUntilLeading( g, leader ) );
    g.Split( 1u << c, 0x1F & ~( 1u << c ), true );
    g.Split( 0x1, two, false );
    g.PumpFor( 8000 );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0x1F, 0x1F, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader of the last term loses a member before the leader before and its follower learn of that term */
void
TestStoppedLeaderTakesOthersAlong( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-take-along", "lossy-udp" );
    REQUIRE_TRUE( g.Start( 5 ) );
    g.Split( 0x3, 0x1C, true );
    REQUIRE_TRUE( g.WaitForLeader( 0x1C, 1 ) );
    UInt32 leader = 2;
    while ( leader < 5 && !g.IsLeading( leader ) )
        ++leader;
    REQUIRE_TRUE( leader < 5 );
    const UInt32 lost = 4 == leader ? 3 : 4;
    g.Split( 1u << lost, 0x1F & ~( 1u << lost ), true );
    const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( g.IsLeading( leader ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpFor( 20 );
    REQUIRE_TRUE( !g.IsLeading( leader ) );
    g.Split( 0x3, 0x1C & ~( 1u << lost ), false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F & ~( 1u << lost ), 1, 30000 ) );
    g.Split( 0x1F, 0x1F, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1, 30000 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  The leader before asks to go on in a later term and gives up. The member that promised it that term has to be able to
 *  follow the leader of the term between, which is no quorum without it
 */
void
TestGivenUpPromiseBindsNobody( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-given-up", "lossy-udp" );
    SetForLongWaits( g );
    for ( UInt32 i=0; i<5; ++i )
    {
        g.group.sessionSettings.m_leaderElection.m_eligible = 0 == i || 2 == i;
        REQUIRE_TRUE( g.Prepare() && ( 0 == i ? g.Host() : g.Join( i ) ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 5 ) );
    g.Split( 0x3, 0x1C, true );
    REQUIRE_TRUE( g.WaitForLeader( 0x1C, 1 ) );
    const UInt32 term = g.GetRoster( 2 ).m_term;
    DRN::CDRNLeaderTakeOver takeOver;
    takeOver.m_term = term + 5;
    takeOver.m_rosterVersion = g.GetRoster( 1 ).m_version;
    takeOver.m_peerId = g.group[ 0 ].GetLocalPeerId();
    REQUIRE_TRUE( g.Send( 0, 1, DRN::DRN_SESSION_TAKEOVER, MakeMessage( takeOver ) ) );
    const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( !IsBoundTo( g, 1, 0 ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    REQUIRE_TRUE( IsBoundTo( g, 1, 0 ) );
    g.Split( 0x18, 0x7, true );
    while ( ( IsBoundTo( g, 1, 0 ) || g.IsLeading( 2 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    REQUIRE_TRUE( !IsBoundTo( g, 1, 0 ) && !g.IsLeading( 2 ) );
    g.Split( 0x3, 0x4, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x7, term, 30000 ) );
    g.Split( 0x1F, 0x1F, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, term, 30000 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** RESUME is lost on the way to a member that hears the leader before, which follows the new one by now */
void
TestResumeIsLost( DRN::TDRNTopology topology, bool hasWordOfOthers )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-resume-lost", "lossy-udp" );
    SetForLongWaits( g );
    REQUIRE_TRUE( g.Start( 4 ) );
    if ( hasWordOfOthers )
    {
        // all said that they follow the leader before
        for ( UInt32 i=0; i<3; ++i )
        {
            DRN::CDRNLeaderSuspicion suspicion;
            suspicion.m_term = 1;
            suspicion.m_rosterVersion = g.GetRoster( i ).m_version;
            suspicion.m_peerId = g.group[ i ].GetLocalPeerId();
            suspicion.m_leaderPeerId = g.group[ 0 ].GetLocalPeerId();
            suspicion.m_state = DRN::CDRNLeaderSuspicion::STATE_HEARD;
            REQUIRE_TRUE( g.Send( i, 3, DRN::DRN_SESSION_SUSPECT, MakeMessage( suspicion ) ) );
        }
        g.PumpFor( 200 );
    }
    CSilentPart silent;
    DRN::CIDRNSessionPart* part = TAccess::SwapPart( g.group[ 3 ], DRN::DRN_SESSION_SUSPECT, &silent );
    const bool isHandedOver = g.group[ 0 ].HandOverLeadership();
    const bool hasLeader = isHandedOver && g.WaitForLeader( 0x7, 1 );
    // the others have nothing to ask any more
    g.PumpFor( 1500 );
    TAccess::SwapPart( g.group[ 3 ], DRN::DRN_SESSION_SUSPECT, part );
    REQUIRE_TRUE( hasLeader );
    ASSERT_TRUE( 1 == g.GetRoster( 3 ).m_term );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader gives up a term and asks for the next one. Who waits for it in the first consents to the second at once */
void
TestLeaderAsksAgain( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-asks-again", "lossy-udp" );
    SetForLongWaits( g );
    REQUIRE_TRUE( g.Start( 4 ) );
    CSilentPart silent;
    DRN::CIDRNSessionPart* part = TAccess::SwapPart( g.group[ 0 ], DRN::DRN_SESSION_SUSPECT, &silent );
    DRN::CDRNLeaderTakeOver takeOver;
    takeOver.m_rosterVersion = g.GetRoster( 1 ).m_version;
    takeOver.m_peerId = g.group[ 0 ].GetLocalPeerId();
    takeOver.m_term = 5;
    g.Send( 0, 1, DRN::DRN_SESSION_TAKEOVER, MakeMessage( takeOver ) );
    g.PumpFor( 1500 );
    const bool isBoundFirst = IsBoundTo( g, 1, 0 );
    takeOver.m_term = 6;
    g.Send( 0, 1, DRN::DRN_SESSION_TAKEOVER, MakeMessage( takeOver ) );
    // the time of the first promise ends 2500 ms after it, that of the second 1500 ms later
    g.PumpFor( 1700 );
    const bool isBoundAgain = IsBoundTo( g, 1, 0 );
    TAccess::SwapPart( g.group[ 0 ], DRN::DRN_SESSION_SUSPECT, part );
    ASSERT_TRUE( isBoundFirst );
    ASSERT_TRUE( isBoundAgain );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 0 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** A version of the roster with a member less gets the consent of a member that follows another one by then */
void
TestConsentAfterPromise( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-consent", "lossy-udp" );
    SetForLongWaits( g );
    for ( UInt32 i=0; i<5; ++i )
    {
        g.group.sessionSettings.m_leaderElection.m_eligible = 0 == i || 2 == i;
        REQUIRE_TRUE( g.Prepare() && ( 0 == i ? g.Host() : g.Join( i ) ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 5 ) );
    g.group.Block( 0, 4, true );
    g.Split( 0x3, 0xC, true );
    g.Split( 0x2, 0x10, true );
    {
        MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
        DRN::TDRNPeerIdVector dropped;
        dropped.push_back( g.group[ 3 ].GetLocalPeerId() );
        REQUIRE_TRUE( TAccess::GetRosterService( g.group[ 0 ] ).DropMembers( dropped, DRN::CDRNDroppedMemberInfo::REASON_VOTED ) );
    }
    REQUIRE_TRUE( 2 == WaitForPromises( g, 0x1C ) );
    DRN::CDRNLeaderRoster late( g.GetRoster( 4 ) );
    const UInt32 version = late.m_version++;
    TAccess::HandleSessionMessage( g.group[ 4 ], g.group[ 0 ].GetLocalPeerId(), DRN::DRN_SESSION_ROSTER, MakeMessage( late ) );
    ASSERT_TRUE( 1 != g.GetRoster( 4 ).m_term || version == g.GetRoster( 4 ).m_version );
    // what the leader before said comes late
    g.group.Block( 0, 4, false );
    g.PumpFor( 1000 );
    g.Split( 0x1, 0x10, true );
    g.PumpFor( 6000 );
    ASSERT_TRUE( g.IsLeading( 2 ) );
    ASSERT_FALSE( g.IsLeading( 0 ) );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0x1F, 0x1F, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The parts of a member that decide who leads stand still for a while */
void
StandStill( CTestDRNElectingGroup& g, UInt32 index, UInt32 durationInMs )
{GUCEF_TRACE;

    CSilentPart silentRoster;
    CSilentPart silentLeader;
    DRN::CIDRNSessionPart* rosterPart = TAccess::SwapPart( g.group[ index ], DRN::DRN_SESSION_ROSTER, &silentRoster );
    DRN::CIDRNSessionPart* leaderPart = TAccess::SwapPart( g.group[ index ], DRN::DRN_SESSION_SUSPECT, &silentLeader );
    g.PumpFor( durationInMs );
    TAccess::SwapPart( g.group[ index ], DRN::DRN_SESSION_ROSTER, rosterPart );
    TAccess::SwapPart( g.group[ index ], DRN::DRN_SESSION_SUSPECT, leaderPart );
}

/*-------------------------------------------------------------------------*/

/** The node of a leader that is cut off stands still again and again, each time for less than suspectAfterMs */
void
TestLeaderStandsStillOften( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-still-often", "lossy-udp" );
    SetForLongWaits( g );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 2000;
    REQUIRE_TRUE( g.Start( 3 ) );
    g.Split( 0x1, 0x6, true );
    for ( UInt32 i=0; i<4; ++i )
    {
        StandStill( g, 0, 1900 );
        g.PumpFor( 20 );
    }
    ASSERT_FALSE( g.IsLeading( 0 ) );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0x1, 0x6, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x7, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  What a node finds when it stood still can have come at any time of that: for the leader it says no more than that the
 *  others were there when it began. Without a way cut a leader goes on after it
 */
void
TestWhatCameWhileStandingStill( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-still-late", "lossy-udp" );
    SetForLongWaits( g );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 2000;
    REQUIRE_TRUE( g.Start( 3 ) );
    g.PumpFor( 500 );
    StandStill( g, 0, 1000 );
    ASSERT_TRUE( StaysAsItIs( g, 0x7, 500 ) );

    StandStill( g, 0, 1500 );
    g.Split( 0x1, 0x6, true );
    g.PumpFor( 1200 );
    ASSERT_FALSE( g.IsLeading( 0 ) );
    REQUIRE_TRUE( g.WaitForLeader( 0x6, 1 ) );
    g.Split( 0x1, 0x6, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x7, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader waits longer than the others for a member that is not heard: all go by the time of the session */
void
TestTimesOfMembersDiffer( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-times", "lossy-udp" );
    SetForLongWaits( g );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 4500;
    REQUIRE_TRUE( g.Prepare() && g.Host() );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
    for ( UInt32 i=1; i<3; ++i )
        REQUIRE_TRUE( g.Prepare() && g.Join( i ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 3 ) );
    g.Split( 0x1, 0x6, true );
    REQUIRE_TRUE( g.WaitForLeader( 0x6, 1 ) );
    g.PumpFor( 3000 );
    ASSERT_FALSE( g.IsLeading( 0 ) );
    g.Split( 0x1, 0x6, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x7, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  The leader hands over, nobody takes it and three of four promise that it goes on. One of these does not learn that it
 *  did: it has to count the leader again, together with one that knows of the hand-over only
 */
void
TestLeaderGoesOnAfterHandOver( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CSilentPart silent;
    CTestDRNElectingGroup g( topology, "change-not-taken", "lossy-udp" );
    SetForLongWaits( g );
    g.group.sessionSettings.m_leaderElection.m_maxRounds = 100;
    for ( UInt32 i=0; i<4; ++i )
    {
        g.group.sessionSettings.m_leaderElection.m_eligible = i < 2;
        REQUIRE_TRUE( g.Prepare() && ( 0 == i ? g.Host() : g.Join( i ) ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 4 ) );
    REQUIRE_TRUE( g.group[ 0 ].HandOverLeadership() );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 3000;
    while ( !( g.IsSuspended( 1 ) && g.IsSuspended( 2 ) && g.IsSuspended( 3 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    DRN::CIDRNSessionPart* part = TAccess::SwapPart( g.group[ 1 ], DRN::DRN_SESSION_SUSPECT, &silent );
    bool isBound = false;
    end = DRN::CDRNClock::NowInMilliseconds() + 20000;
    while ( !isBound && DRN::CDRNClock::NowInMilliseconds() < end )
    {
        g.PumpOnce();
        isBound = IsBoundTo( g, 2, 0 ) && IsBoundTo( g, 3, 0 );
    }
    BlockWays( g, 0xB, 0x4, true );
    const bool isLeading = isBound && WaitUntilLeading( g, 0, 5000 );
    g.Split( 0x9, 0x6, true );
    g.Split( 0x2, 0x4, false );
    TAccess::SwapPart( g.group[ 1 ], DRN::DRN_SESSION_SUSPECT, part );
    REQUIRE_TRUE( isLeading );
    g.PumpFor( 8000 );
    ASSERT_TRUE( g.IsLeading( 0 ) );
    ASSERT_FALSE( g.IsLeading( 1 ) );
    ASSERT_FALSE( g.hadTwoLeaders );
    g.Split( 0xF, 0xF, false );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** The leader of five hands over and stays. Two members and the witness are no quorum: the witness counts with four */
void
TestWitnessAfterHandOver( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CWitness witness( 700 );
    CTestDRNElectingGroup g( topology, "change-witness-hand-over", "lossy-udp" );
    SetForLongWaits( g );
    REQUIRE_TRUE( StartWithWitness( g, witness, 5 ) );
    REQUIRE_TRUE( g.group[ 0 ].HandOverLeadership() );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 3000;
    while ( !( g.IsSuspended( 1 ) && g.IsSuspended( 2 ) && g.IsSuspended( 3 ) && g.IsSuspended( 4 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        g.PumpOnce();
    g.Split( 0x19, 0x6, true );
    g.PumpFor( 8000 );
    ASSERT_TRUE( 0 == g.recorders[ 1 ]->changed && 0 == g.recorders[ 2 ]->changed );
    ASSERT_FALSE( g.IsLeading( 1 ) || g.IsLeading( 2 ) );
    g.Split( 0x19, 0x6, false );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** What a member says of itself for the ranking, by the test */
class CPoints : public DRN::CIDRNLeaderFigureSource
{
    public:

    explicit CPoints( UInt32 p ) : DRN::CIDRNLeaderFigureSource(), points( p ) {}
    virtual ~CPoints() {}
    virtual void GetFigures( TFigureMap& figures ) GUCEF_VIRTUAL_OVERRIDE { figures[ "points" ] = points; }

    UInt32 points;
};

/*-------------------------------------------------------------------------*/

/** The figure of the application alone says who ranks first */
void
RankByPoints( CTestDRNElectingGroup& g )
{GUCEF_TRACE;

    DRN::CDRNLeaderElectionSettings& settings = g.group.sessionSettings.m_leaderElection;
    settings.m_measureIntervalMs = 100;
    settings.m_ranking.m_networkStep = 1001;
    settings.m_ranking.m_figureWeights[ "points" ] = 100;
}

/*-------------------------------------------------------------------------*/

/** A member that lost the leadership a moment ago has it again only when nobody else can have it, not after any round without a result */
void
TestDeposedLeaderIsPassedOver( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CSilentPart silent;
    CPoints first( 1000 );
    CPoints others( 500 );
    CTestDRNElectingGroup g( topology, "change-passed-over" );
    SetForLongWaits( g );
    RankByPoints( g );
    g.group.sessionSettings.m_leaderElection.m_cooldownMs = 60000;
    for ( UInt32 i=0; i<5; ++i )
    {
        REQUIRE_TRUE( g.Prepare() );
        g.group[ i ].SetLeaderFigureSource( 0 == i ? &first : &others );
        REQUIRE_TRUE( 0 == i ? g.Host() : g.Join( i ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 5 ) );
    g.PumpFor( 500 );
    REQUIRE_TRUE( g.group[ 0 ].HandOverLeadership() );
    REQUIRE_TRUE( g.WaitForLeader( 0x1F, 1 ) );
    const UInt32 second = (UInt32) g.GetLeader( 0x1F );
    const UInt32 term = g.GetRoster( second ).m_term;
    ASSERT_TRUE( 0 != second );
    g.PumpFor( 500 );
    REQUIRE_TRUE( g.TakeAway( second ) );

    // the one elected next does not go on
    UInt32 here = 0x1F & ~( 1u << second );
    const Int32 found = WaitForPromises( g, here );
    REQUIRE_TRUE( found > 0 );
    DRN::CIDRNSessionPart* part = TAccess::SwapPart( g.group[ (UInt32) found ], DRN::DRN_SESSION_SUSPECT, &silent );
    const bool isLed = g.WaitForLeader( here & ~( 1u << (UInt32) found ), term );
    const Int32 leader = g.GetLeader( here & ~( 1u << (UInt32) found ) );
    TAccess::SwapPart( g.group[ (UInt32) found ], DRN::DRN_SESSION_SUSPECT, part );
    REQUIRE_TRUE( isLed );
    ASSERT_TRUE( 0 != leader );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/** A healthy leader hands over to a member that ranks first for long enough, and only when it is asked to */
void
TestRebalance( DRN::TDRNTopology topology, bool isWanted )
{GUCEF_TRACE;

    CPoints points[ 3 ] = { CPoints( 500 ), CPoints( 400 ), CPoints( 300 ) };
    CTestDRNElectingGroup g( topology, "change-rebalance" );
    RankByPoints( g );
    g.group.sessionSettings.m_leaderElection.m_rebalance = isWanted;
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( g.Prepare() );
        g.group[ i ].SetLeaderFigureSource( &points[ i ] );
        REQUIRE_TRUE( 0 == i ? g.Host() : g.Join( i ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 3 ) );

    // better for a while is not enough
    points[ 2 ].points = 900;
    ASSERT_TRUE( StaysAsItIs( g, 0x7, 10000 ) );
    points[ 2 ].points = 300;
    ASSERT_TRUE( StaysAsItIs( g, 0x7, 3000 ) );
    points[ 2 ].points = 900;
    ASSERT_TRUE( StaysAsItIs( g, 0x7, 28000 ) );
    if ( !isWanted )
    {
        ASSERT_TRUE( StaysAsItIs( g, 0x7, 8000 ) );
        CheckAllTheTime( g );
        return;
    }
    REQUIRE_TRUE( g.WaitForLeader( 0x7, 1, 15000 ) );
    ASSERT_TRUE( 2 == g.GetLeader( 0x7 ) );
    g.PumpFor( 50 );
    for ( UInt32 i=0; i<3; ++i )
        ASSERT_TRUE( 1 == g.recorders[ i ]->changed && g.recorders[ i ]->lastChange.m_isPlanned && 0 == g.recorders[ i ]->failed );
    ASSERT_TRUE( StaysAsItIs( g, 0x7, 1000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

/**
 *  Ways in one or both directions come and go at random, members stand still, and leaders hand over: never two leaders, and
 *  one when all is well again
 */
void
TestStorm( DRN::TDRNTopology topology, UInt32 memberCount, bool hasWitness, UInt32 seed )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Leader change: storm of " << memberCount << " members" << ( hasWitness ? " and a witness" : "" ) << ", seed " << seed );
    CWitness witness( 700 );
    CTestDRNElectingGroup g( topology, "change-storm", "lossy-udp" );
    SetForLongWaits( g );
    g.group.sessionSettings.m_leaderElection.m_maxRounds = 100;
    REQUIRE_TRUE( hasWitness ? StartWithWitness( g, witness, memberCount ) : g.Start( memberCount ) );
    const UInt32 all = ( 1u << memberCount ) - 1;
    UInt32 random = seed;
    for ( UInt32 step=0; step<30; ++step )
    {
        random = random * 1103515245u + 12345u;
        const UInt32 kind = ( random >> 16 ) % 4;
        random = random * 1103515245u + 12345u;
        const UInt32 part = 1 + ( random >> 16 ) % ( all - 1 );
        if ( 0 == kind )
        {
            g.Split( all, all, false );
            g.Split( part, all & ~part, true );
        }
        else
        if ( 1 == kind )
            BlockWays( g, part, all & ~part, 0 == ( random >> 24 ) % 2 );
        else
        {
            for ( UInt32 a=0; a<memberCount; ++a )
            {
                for ( UInt32 b=0; b<memberCount; ++b )
                {
                    random = random * 1103515245u + 12345u;
                    if ( a != b )
                        g.group.Block( a, b, ( random >> 16 ) % 100 < ( 2 == kind ? 15u : 40u ) );
                }
            }
        }
        random = random * 1103515245u + 12345u;
        if ( 0 == ( random >> 16 ) % 3 )
        {
            for ( UInt32 i=0; i<memberCount; ++i )
            {
                if ( g.IsLeading( i ) )
                {
                    g.group[ i ].HandOverLeadership();
                    break;
                }
            }
        }
        random = random * 1103515245u + 12345u;
        const UInt32 still = ( random >> 16 ) % ( 3 * memberCount );
        random = random * 1103515245u + 12345u;
        if ( still < memberCount )
            StandStill( g, still, ( random >> 16 ) % 650 );
        random = random * 1103515245u + 12345u;
        g.PumpFor( 100 + ( random >> 16 ) % 2000 );
        ASSERT_FALSE( g.hadTwoLeaders );
        if ( g.hadTwoLeaders )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Two leaders in step " << step << " of seed " << seed );
        g.hadTwoLeaders = false;
    }
    g.Split( all, all, false );
    REQUIRE_TRUE( g.WaitForLeader( all, 0, 60000 ) );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    CheckAllTheTime( g );
}

}; /* namespace */

/*-------------------------------------------------------------------------*/

/** A follower with nothing to send stays counted, and a new leader waits longer than one counts whose way is dead */
void
TestTimesOfWays( void )
{GUCEF_TRACE;

    static const UInt32 suspects[] = { 100, 250, 300, 500, 700, 1000, 3000, 10000, 3600000 };
    static const UInt32 echoes[] = { 1, 20, 50, 100, 250, 300, 500, 1000, 2000, 15000 };
    for ( UInt32 s=0; s<sizeof( suspects ) / sizeof( suspects[ 0 ] ); ++s )
    {
        for ( UInt32 e=0; e<sizeof( echoes ) / sizeof( echoes[ 0 ] ); ++e )
        {
            const UInt64 limitMs = DRN::CDRNLeaderElectionSettings::GetFollowerWayLimitMs( suspects[ s ], echoes[ e ] );
            // two echo intervals, 250 ms that a peer waits at most before it acknowledges, and 250 ms for the way
            ASSERT_TRUE( limitMs >= 2 * (UInt64) echoes[ e ] + 500 );
            ASSERT_TRUE( limitMs >= (UInt64) suspects[ s ] + 250 );
            ASSERT_TRUE( DRN::CDRNLeaderElectionSettings::GetNewLeaderWaitMs( suspects[ s ], echoes[ e ] ) >= limitMs + 125 );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Followers that have nothing to send, on a way with a round trip of 300 ms, with nodes that acknowledge late */
void
TestIdleFollowersCount( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNElectingGroup g( topology, "change-idle", "lossy-udp" );
    SetForSilence( g );
    g.group.channelParams = "?delay=150";
    g.group.nodeSettings.m_echoIntervalMs = 400;
    g.group.nodeSettings.m_ackDelayMs = 200;
    REQUIRE_TRUE( g.Start( 4 ) );
    REQUIRE_TRUE( g.WaitForLeader( 0xF, 0 ) );
    UInt64 oldestUs = 0;
    UInt32 notCounted = 0;
    const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 6000;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        g.PumpOnce();
        for ( UInt32 i=1; i<4; ++i )
        {
            UInt64 ageUs = 0;
            if ( !TAccess::IsCounted( g.group[ 0 ], g.group[ i ].GetLocalPeerId(), ageUs ) )
                ++notCounted;
            oldestUs = ageUs > oldestUs ? ageUs : oldestUs;
        }
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Leader change: The newest packet that an idle follower has was at most " << oldestUs / 1000 << " ms old, the limit is " <<
               DRN::CDRNLeaderElectionSettings::GetFollowerWayLimitMs( 700, 400 ) << " ms" );
    ASSERT_TRUE( 0 == notCounted );
    ASSERT_TRUE( g.IsLeading( 0 ) );
    ASSERT_TRUE( 1 == g.GetRoster( 0 ).m_term );
    CheckAllTheTime( g );
}

/*-------------------------------------------------------------------------*/

#define LEADERCHANGE_TESTCASE( name, call )             \
    GUCEF_TESTFW_TESTCASE( name )                       \
    try                                                 \
    {                                                   \
        call;                                           \
    }                                                   \
    catch ( ... )                                       \
    {                                                   \
        ERRORHERE;                                      \
    }                                                   \
    GUCEF_TESTFW_TESTCASE_END

/** The same for a case that only the long run has */
#define LEADERCHANGE_LONG_TESTCASE( name, call )        \
    GUCEF_TESTFW_LONG_TESTCASE( name )                  \
    try                                                 \
    {                                                   \
        call;                                           \
    }                                                   \
    catch ( ... )                                       \
    {                                                   \
        ERRORHERE;                                      \
    }                                                   \
    GUCEF_TESTFW_TESTCASE_END

void
PerformDRNLeaderChangeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.LeaderChange" );

    LEADERCHANGE_TESTCASE( "Leader change: What a leader counts ends before the next one leads, for all times", TestTimesOfWays() )
    for ( UInt32 t=0; t<2; ++t )
    {
        const DRN::TDRNTopology topology = Topologies[ t ];
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Leader change: " << ( DRN::DRN_TOPOLOGY_PEER_TO_PEER == topology ? "PEER_TO_PEER" : "CLIENT_SERVER" ) );

        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader counts followers that have nothing to send", TestIdleFollowersCount( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: The leader is lost, the others elect one of them and go on", TestLeaderIsLost( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: One leader after the other is lost, until there is no quorum", TestOneAfterTheOther( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: A leader that is cut off stops, and follows the new one when it is back", TestLeaderIsCutOff( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Two members apart, the leader goes on", TestSplit( topology, 2, 0x1, true, false ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Two halves, the one with the leader goes on", TestSplit( topology, 4, 0x3, true, false ) )
        LEADERCHANGE_TESTCASE( "Leader change: The smaller part has the leader, the larger one elects another", TestSplit( topology, 5, 0x3, false, true ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The members do not hear the leader, which hears them", TestLeaderIsNotHeard( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader does not hear the members, which hear it", TestLeaderIsDeaf( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader finds out later than the members that it lost them", TestLeaderFindsOutLater( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The way from the leader ends, and then the way to it", TestWaysFailOneAfterTheOther( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The members have a version of the roster that does not hold for the leader yet", TestSplitWithRosterUnderWay( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: A leader whose members follow another one stops", TestMembersFollowAnother( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: A leader whose node stood still asks the others first", TestLeaderStoodStill( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: One member that does not hear the leader changes nothing", TestOneBadWay( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: A leader that is of no use is replaced when a quorum says so", TestUselessLeader( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader goes on in a new term when enough members are back", TestLeaderGoesOnAgain( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: The leader of three leaves", TestLeaderLeaves( topology, 3 ) )
        LEADERCHANGE_TESTCASE( "Leader change: The leader of two leaves", TestLeaderLeaves( topology, 2 ) )
        LEADERCHANGE_TESTCASE( "Leader change: The leader hands over and stays", TestHandOver( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: Nobody else can lead", TestNobodyIsEligible( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Leaders that come back leave the new one alone", TestReturnDisturbsNobody( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: A leader that comes back asks who leads first", TestReturnAsksFirst( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader says that it goes on in a new term", TestLeaderSaysThatItGoesOn( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The session time of a member that links with the new leader later", TestTimeOfLaterLink( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Two members leave at once while another one is missing", TestMembersLeaveAtOnce( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Members leave, and the leader goes on in a new term before the roster is without them", TestMembersLeaveBeforeNewTerm( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: The members are asked when no election has a result", TestMembersAreAskedAfterFailure( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: Of two members the leader is lost, the other one goes on alone", TestTwoMembersContinue( topology, 0 ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Of two members the follower is lost, the leader goes on alone", TestTwoMembersContinue( topology, 1 ) )
        LEADERCHANGE_TESTCASE( "Leader change: Of two members the leader is lost, the other one is asked", TestTwoMembersAsk( topology, 0 ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Of two members the follower is lost, the leader is asked", TestTwoMembersAsk( topology, 1 ) )
        LEADERCHANGE_TESTCASE( "Leader change: Half of the members and the witness go on", TestWitness( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Two halves and one witness", TestWitnessOfTwoHalves( topology ) )
        LEADERCHANGE_TESTCASE( "Leader change: One member that lies does not become the leader", TestOneMemberLies( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: One member that disturbs the election does not prevent it", TestOneMemberDisturbsTheElection( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Ways that come and go give no two leaders", TestUnrest( topology, 11 + t ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader of a term between is over before the next one leads", TestLeaderOfTermBetween( topology, true ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: ... and the leader before that is not there", TestLeaderOfTermBetween( topology, false ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Half of the members does not do for the leader before when one of them promised another one", TestHalfThatPromisedBefore( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The new leader learns that its members promised the one before", TestMembersGoBackToLeaderBefore( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: A leader that stopped takes members of the term before along", TestStoppedLeaderTakesOthersAlong( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: A promise to a leader that gave up does not keep a member from the leader there is", TestGivenUpPromiseBindsNobody( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: A member that missed RESUME and hears the leader before gets it again", TestResumeIsLost( topology, false ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: ... also when the others said that they follow the one before", TestResumeIsLost( topology, true ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Who waits for the leader consents when it asks for a later term", TestLeaderAsksAgain( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Who promised another leader consents to no roster of the one before", TestConsentAfterPromise( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The node of a leader without members stands still again and again", TestLeaderStandsStillOften( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: What came while the node of the leader stood still", TestWhatCameWhileStandingStill( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Members with other times than the leader", TestTimesOfMembersDiffer( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The leader goes on after a hand-over that nobody took", TestLeaderGoesOnAfterHandOver( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: The witness and two of five after a hand-over", TestWitnessAfterHandOver( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Who was the leader a moment ago is passed over while another one can lead", TestDeposedLeaderIsPassedOver( topology ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Hand-overs, bad ways and nodes that stand still, four members", TestStorm( topology, 4, 0 != t, 21 + t ) )
        LEADERCHANGE_LONG_TESTCASE( "Leader change: Hand-overs, bad ways and nodes that stand still, five members", TestStorm( topology, 5, false, 31 + t ) )
    }
    LEADERCHANGE_LONG_TESTCASE( "Leader change: A leader hands over to a better member when it is asked to", TestRebalance( DRN::DRN_TOPOLOGY_CLIENT_SERVER, true ) )
    LEADERCHANGE_LONG_TESTCASE( "Leader change: ... and stays when it is not", TestRebalance( DRN::DRN_TOPOLOGY_PEER_TO_PEER, false ) )
    LEADERCHANGE_TESTCASE( "Leader change: Messages to other members wait for the new leader", TestMessagesWait() )
    LEADERCHANGE_TESTCASE( "Leader change: The messages that wait are limited", TestMessagesThatWaitAreLimited() )
}
