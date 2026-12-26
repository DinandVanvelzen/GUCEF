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

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNCounterUser.h"
#include "TestDRNLeadershipGroup.h"
#include "TestDRNRoster.h"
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

const DRN::TDRNTopology Topologies[ 2 ] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

/*-------------------------------------------------------------------------*/

/** What a session tells the application of its members, in order */
class CRosterEventRecorder : public CORE::CObserver
{
    public:

    CRosterEventRecorder( void ) : CORE::CObserver(), log(), joinFailedText(), timesMissing( 0 ) {}
    virtual ~CRosterEventRecorder() { SignalUpcomingObserverDestruction(); }

    CORE::CString log;
    CORE::CString joinFailedText;
    UInt32 timesMissing;                /**< of the last member that was missing */

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::MemberMissingEvent == eventid )
        {
            const DRN::CDRNMissingMemberInfo& info = static_cast< DRN::CDRNMissingMemberInfoEventData* >( eventdata )->GetData();
            log += "missing " + CORE::UInt32ToString( info.m_peerId ) + ";";
            timesMissing = info.m_timesMissing;
        }
        else
        if ( DRN::CDRNSession::MemberBackEvent == eventid )
            log += "back " + CORE::UInt32ToString( static_cast< DRN::CDRNMemberReturnInfoEventData* >( eventdata )->GetData().m_peerId ) + ";";
        else
        if ( DRN::CDRNSession::MemberReturnedEvent == eventid )
        {
            const DRN::CDRNMemberReturnInfo& info = static_cast< DRN::CDRNMemberReturnInfoEventData* >( eventdata )->GetData();
            log += "returned " + CORE::UInt32ToString( info.m_oldPeerId ) + " as " + CORE::UInt32ToString( info.m_peerId ) + ";";
        }
        else
        if ( DRN::CDRNSession::MemberDroppedEvent == eventid )
            log += "dropped " + CORE::UInt32ToString( static_cast< DRN::CDRNDroppedMemberInfoEventData* >( eventdata )->GetData().m_peerId ) + ";";
        else
        if ( DRN::CDRNSession::MemberJoinedEvent == eventid )
            log += "joined " + CORE::UInt32ToString( static_cast< DRN::CDRNSessionMemberEventData* >( eventdata )->GetData().m_peerId ) + ";";
        else
        if ( DRN::CDRNSession::MemberLeftEvent == eventid )
            log += "left " + CORE::UInt32ToString( static_cast< DRN::CDRNSessionMemberEventData* >( eventdata )->GetData().m_peerId ) + ";";
        else
        if ( DRN::CDRNSession::JoinFailedEvent == eventid )
            joinFailedText = static_cast< CORE::TCloneableString* >( eventdata )->GetData();
    }
};

/*-------------------------------------------------------------------------*/

/** A leadership group and what the tests ask its roster services, under the lock of the node */
class CGroup
{
    public:

    CTestDRNLeadershipGroup group;

    explicit CGroup( DRN::TDRNTopology topology, const CORE::CString& name, const CORE::CString& channelType = "mem" )
        : group( topology, name, channelType )
    {
        // a member that is taken away still runs: it has to stay away
        group.sessionSettings.m_directLinkRetryMs = 0;
    }

    /** A session in whose place of the roster is its own roster service, whatever the group puts there */
    bool Prepare( void )
    {
        if ( !group.Prepare() )
            return false;
        DRN::CDRNSession& session = group[ group.GetSize() - 1 ];
        TAccess::SwapPart( session, DRN::DRN_SESSION_ROSTER, &TAccess::GetRosterService( session ) );
        return true;
    }

    /** @param minors the minor of the protocol that each member speaks, GUCEF_NULL = that of this node */
    bool Start( UInt32 count, const UInt8* minors = GUCEF_NULL )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( GUCEF_NULL != minors )
                group.nodeSettings.m_protocolMinor = minors[ i ];
            if ( !Prepare() || !( 0 == i ? group.Host() : group.Join( i ) ) )
                return false;
        }
        return WaitUntilSettled( count );
    }

    DRN::CDRNLeaderRoster GetRoster( UInt32 index )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return TAccess::GetRosterService( group[ index ] ).GetRoster();
    }

    bool IsHeard( UInt32 index, UInt32 ofIndex )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return TAccess::GetRosterService( group[ index ] ).IsHeard( group[ ofIndex ].GetLocalPeerId() );
    }

    UInt32 GetMissingCount( UInt32 index )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        DRN::TDRNMissingMemberInfoVector missing;
        TAccess::GetRosterService( group[ index ] ).GetMissing( missing );
        return (UInt32) missing.size();
    }

    bool Drop( UInt32 index, UInt32 peerId, DRN::CDRNDroppedMemberInfo::TReason reason = DRN::CDRNDroppedMemberInfo::REASON_VOTED, UInt32 secondPeerId = 0 )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        DRN::TDRNPeerIdVector peerIds;
        peerIds.push_back( peerId );
        if ( 0 != secondPeerId )
            peerIds.push_back( secondPeerId );
        return TAccess::GetRosterService( group[ index ] ).DropMembers( peerIds, reason );
    }

    /** Hands a roster or an acknowledgement to a member as if it came from the other one */
    bool Give( UInt32 index, UInt32 fromPeerId, const DRN::CDRNLeaderRoster& roster )
    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        roster.Write( writer );
        return Give( index, fromPeerId, DRN::DRN_SESSION_ROSTER, buffer, writer.GetOffset() );
    }

    bool GiveAck( UInt32 index, UInt32 fromPeerId, UInt32 term, UInt32 version )
    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        writer.WriteVarUInt32( term );
        writer.WriteVarUInt32( version );
        return Give( index, fromPeerId, DRN::DRN_SESSION_ROSTER_ACK, buffer, writer.GetOffset() );
    }

    bool Give( UInt32 index, UInt32 fromPeerId, UInt32 opcode, const CORE::CDynamicBuffer& buffer, UInt32 size )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), size );
        return TAccess::GetRosterService( group[ index ] ).OnPartMessage( fromPeerId, opcode, reader );
    }

    /** Whether all that are here have the version of their leader, with so many members */
    bool IsSettled( UInt32 memberCount )
    {
        for ( UInt32 i=0; i<group.GetSize(); ++i )
        {
            if ( group.IsAway( i ) || !group[ i ].IsActive() )
                continue;
            DRN::CDRNLeaderRoster roster = GetRoster( i );
            if ( roster.m_members.size() != memberCount )
                return false;
            for ( UInt32 n=0; n<i; ++n )
            {
                if ( !group.IsAway( n ) && group[ n ].IsActive() && GetRoster( n ).m_version != roster.m_version )
                    return false;
            }
        }
        return true;
    }

    bool WaitUntilSettled( UInt32 memberCount, UInt32 timeoutInMs = 15000 );

    /** The leader says that a member is gone after the roster without it */
    bool WaitUntilGone( UInt32 peerId )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 15000;
        for ( UInt32 i=0; i<group.GetSize(); )
        {
            if ( group.IsAway( i ) || !group[ i ].IsActive() || !group[ i ].HasMember( peerId ) )
            {
                ++i;
                continue;
            }
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            DRNTEST::PumpFor( 1 );
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

class CSettledCondition : public DRNTEST::CTestCondition
{
    public:
    CGroup& group;
    UInt32 memberCount;
    CSettledCondition( CGroup& theGroup, UInt32 count ) : group( theGroup ), memberCount( count ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return group.IsSettled( memberCount ); }
};

/*-------------------------------------------------------------------------*/

bool
CGroup::WaitUntilSettled( UInt32 memberCount, UInt32 timeoutInMs )
{GUCEF_TRACE;

    CSettledCondition condition( *this, memberCount );
    return DRNTEST::PumpUntil( condition, timeoutInMs );
}

/*-------------------------------------------------------------------------*/

/** Until the application of a session heard this */
class CLogCondition : public DRNTEST::CTestCondition
{
    public:
    const CRosterEventRecorder& recorder;
    CORE::CString expected;
    CLogCondition( const CRosterEventRecorder& theRecorder, const CORE::CString& log ) : recorder( theRecorder ), expected( log ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return recorder.log == expected; }
};

/*-------------------------------------------------------------------------*/

bool
WaitForLog( const CRosterEventRecorder& recorder, const CORE::CString& expected )
{GUCEF_TRACE;

    CLogCondition condition( recorder, expected );
    if ( DRNTEST::PumpUntil( condition, 15000 ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Expected \"" << expected << "\" but there is \"" << recorder.log << "\"" );
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
Id( UInt32 peerId )
{GUCEF_TRACE;

    return CORE::UInt32ToString( peerId );
}

/*-------------------------------------------------------------------------*/

/** The application heard of both, first that it is dropped. In between it can hear of others */
bool
IsDroppedAndLeft( const CORE::CString& log, UInt32 peerId )
{GUCEF_TRACE;

    Int32 dropped = log.HasSubstr( "dropped " + Id( peerId ) + ";" );
    Int32 left = log.HasSubstr( "left " + Id( peerId ) + ";" );
    return dropped >= 0 && left > dropped;
}

/*-------------------------------------------------------------------------*/

/** Nothing comes over the way for this long and the member is missing; the link itself stays */
void
SetForSilence( CTestDRNLeadershipGroup& group )
{GUCEF_TRACE;

    group.nodeSettings.m_linkTimeoutMs = 120000;
    group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
}

/*-------------------------------------------------------------------------*/

/** Every member gets the roster with all members, and the versions are those of single steps */
void
TestEverybodyHasIt( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CGroup g( topology, "roster-all" );
    g.group.sessionSettings.m_maxMembers = 9;
    REQUIRE_TRUE( g.Start( 4 ) );
    DRN::CDRNLeaderRoster roster = g.GetRoster( 0 );
    ASSERT_TRUE( roster.m_version >= 4 && 1 == roster.m_term );
    ASSERT_TRUE( roster.m_leaderPeerId == g.group[ 0 ].GetLocalPeerId() && 9 == roster.m_maxMembers );
    ASSERT_TRUE( roster.m_nextPeerId > g.group[ 3 ].GetLocalPeerId() );
    ASSERT_TRUE( 3 == roster.GetQuorum() && roster.m_dropped.empty() );
    for ( UInt32 i=0; i<4; ++i )
    {
        DRN::CDRNLeaderRoster theirs = g.GetRoster( i );
        for ( UInt32 n=0; n<4; ++n )
        {
            const DRN::CDRNLeaderRosterMember* member = theirs.FindMember( g.group[ n ].GetLocalPeerId() );
            REQUIRE_TRUE( GUCEF_NULL != member );
            ASSERT_TRUE( member->m_isEligible && member->m_hasVote && !member->m_isMissing );
            ASSERT_TRUE( member->m_nodeId == g.group[ n ].GetNode().GetSettings().m_nodeId );
            ASSERT_TRUE( g.IsHeard( i, n ) );
        }
        MT::CScopeMutex lock( g.group[ i ].GetNode().GetLock() );
        ASSERT_TRUE( 4 == TAccess::GetRosterService( g.group[ i ] ).GetHeardCount() );
        ASSERT_TRUE( TAccess::GetRosterService( g.group[ i ] ).HasQuorum() );
        ASSERT_TRUE( 1 == g.group[ i ].GetTerm() );
    }

    // nothing happens: nothing is given out
    DRNTEST::PumpFor( 300 );
    ASSERT_TRUE( g.GetRoster( 0 ).m_version == roster.m_version && g.GetRoster( 3 ).m_version == roster.m_version );
}

/*-------------------------------------------------------------------------*/

/** Members that leave in good order go out of the roster, also when more than half of them go together */
void
TestLeaving( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CGroup g( topology, "roster-leave" );
    REQUIRE_TRUE( g.Start( 4 ) );
    CRosterEventRecorder recorder;
    recorder.SubscribeTo( &g.group[ 0 ] );
    for ( UInt32 i=1; i<4; ++i )
        g.group[ i ].Leave();
    REQUIRE_TRUE( g.WaitUntilSettled( 1 ) );
    ASSERT_TRUE( recorder.log.HasSubstr( "missing" ) < 0 && recorder.log.HasSubstr( "dropped" ) < 0 );
    ASSERT_TRUE( g.GetRoster( 0 ).m_dropped.empty() && 1 == g.group[ 0 ].GetMemberCount() );
}

/*-------------------------------------------------------------------------*/

/** A member is silent, over links that stay: all hear once that it is missing and once that it is back, and the roster says so */
void
TestMissingAndBack( DRN::TDRNTopology topology, const UInt8* minors = GUCEF_NULL )
{GUCEF_TRACE;

    CGroup g( topology, "roster-missing", "lossy-udp" );
    SetForSilence( g.group );
    REQUIRE_TRUE( g.Start( 3, minors ) );
    CRosterEventRecorder recorders[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        recorders[ i ].SubscribeTo( &g.group[ i ] );
    UInt32 lost = g.group[ 2 ].GetLocalPeerId();
    CORE::CString log;
    for ( UInt32 times=1; times<3; ++times )
    {
        g.group.BlockPair( 0, 2, true );
        g.group.BlockPair( 1, 2, true );
        log += "missing " + Id( lost ) + ";";
        ASSERT_TRUE( WaitForLog( recorders[ 0 ], log ) );
        ASSERT_TRUE( WaitForLog( recorders[ 1 ], log ) );
        ASSERT_TRUE( times == recorders[ 0 ].timesMissing && times == recorders[ 1 ].timesMissing );
        ASSERT_TRUE( 1 == g.GetMissingCount( 0 ) && 1 == g.GetMissingCount( 1 ) );
        ASSERT_TRUE( g.group[ 0 ].HasMember( lost ) && g.group[ 1 ].HasMember( lost ) );
        ASSERT_FALSE( g.IsHeard( 0, 2 ) );
        DRN::CDRNLeaderRoster roster = g.GetRoster( 1 );
        ASSERT_TRUE( GUCEF_NULL != roster.FindMember( lost ) && roster.FindMember( lost )->m_isMissing );

        g.group.BlockPair( 0, 2, false );
        g.group.BlockPair( 1, 2, false );
        log += "back " + Id( lost ) + ";";
        ASSERT_TRUE( WaitForLog( recorders[ 0 ], log ) );
        ASSERT_TRUE( WaitForLog( recorders[ 1 ], log ) );
        ASSERT_TRUE( g.WaitUntilSettled( 3 ) );
        for ( UInt32 i=0; i<3; ++i )
            ASSERT_FALSE( g.GetRoster( i ).FindMember( lost )->m_isMissing );
    }
}

/*-------------------------------------------------------------------------*/

/** Two members that do not hear each other: neither is missing, as the leader hears both */
void
TestOneLinkIsNotAMember( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CGroup g( topology, "roster-one-link", "lossy-udp" );
    SetForSilence( g.group );
    REQUIRE_TRUE( g.Start( 3 ) );
    CRosterEventRecorder recorders[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        recorders[ i ].SubscribeTo( &g.group[ i ] );
    UInt32 version = g.GetRoster( 0 ).m_version;
    g.group.BlockPair( 1, 2, true );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 15000;
    while ( ( g.IsHeard( 1, 2 ) || g.IsHeard( 2, 1 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        DRNTEST::PumpFor( 5 );
    ASSERT_FALSE( g.IsHeard( 1, 2 ) );
    ASSERT_FALSE( g.IsHeard( 2, 1 ) );
    DRNTEST::PumpFor( 100 );
    for ( UInt32 i=0; i<3; ++i )
    {
        ASSERT_TRUE( recorders[ i ].log.IsNULLOrEmpty() );
        ASSERT_TRUE( 0 == g.GetMissingCount( i ) );
    }
    ASSERT_TRUE( g.GetRoster( 0 ).m_version == version );
}

/*-------------------------------------------------------------------------*/

/** Without the leader each member goes by its own links, and the next leader takes the roster over */
void
TestLeaderIsGone( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CGroup g( topology, "roster-leader" );
    REQUIRE_TRUE( g.Start( 4 ) );
    CRosterEventRecorder recorders[ 4 ];
    for ( UInt32 i=1; i<4; ++i )
        recorders[ i ].SubscribeTo( &g.group[ i ] );
    UInt32 host = g.group[ 0 ].GetLocalPeerId();
    REQUIRE_TRUE( g.group.TakeAway( 0 ) );
    for ( UInt32 i=1; i<4; ++i )
    {
        ASSERT_TRUE( WaitForLog( recorders[ i ], "missing " + Id( host ) + ";" ) );
        MT::CScopeMutex lock( g.group[ i ].GetNode().GetLock() );
        ASSERT_TRUE( 3 == TAccess::GetRosterService( g.group[ i ] ).GetHeardCount() );
        ASSERT_TRUE( TAccess::GetRosterService( g.group[ i ] ).HasQuorum() );
    }

    // a member that does not lead changes nothing
    ASSERT_FALSE( g.Drop( 2, host ) );
    REQUIRE_TRUE( g.group.driver.ChangeLeader( g.group[ 2 ] ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 4 ) );
    DRN::CDRNLeaderRoster roster = g.GetRoster( 1 );
    ASSERT_TRUE( 2 == roster.m_term && roster.m_leaderPeerId == g.group[ 2 ].GetLocalPeerId() );
    ASSERT_TRUE( GUCEF_NULL != roster.FindMember( host ) );

    // and it is the new one that drops, with the consent of the others
    REQUIRE_TRUE( g.Drop( 2, host ) );
    for ( UInt32 i=1; i<4; ++i )
        ASSERT_TRUE( WaitForLog( recorders[ i ], "missing " + Id( host ) + ";dropped " + Id( host ) + ";left " + Id( host ) + ";" ) );
    ASSERT_TRUE( g.WaitUntilSettled( 3 ) );
    REQUIRE_TRUE( g.Prepare() );
    ASSERT_TRUE( g.group.Join( 4, 2 ) );
    ASSERT_TRUE( g.WaitUntilSettled( 4 ) );
}

/*-------------------------------------------------------------------------*/

/** All hear of a dropped member before it goes, and the roster keeps a record */
void
TestDrop( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CGroup g( topology, "roster-drop" );
    REQUIRE_TRUE( g.Start( 5 ) );
    CRosterEventRecorder recorders[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        recorders[ i ].SubscribeTo( &g.group[ i ] );
    UInt32 a = g.group[ 3 ].GetLocalPeerId();
    UInt32 b = g.group[ 4 ].GetLocalPeerId();
    ASSERT_FALSE( g.Drop( 1, a ) );                                             // no leader
    ASSERT_FALSE( g.Drop( 0, g.group[ 0 ].GetLocalPeerId() ) );                 // itself
    ASSERT_FALSE( g.Drop( 0, a, DRN::CDRNDroppedMemberInfo::REASON_VOTED, 99 ) );   // one of them is none
    ASSERT_FALSE( g.Drop( 0, a, DRN::CDRNDroppedMemberInfo::REASON_ALONE ) );   // there are more than two
    REQUIRE_TRUE( g.group.TakeAway( 3 ) );
    REQUIRE_TRUE( g.group.TakeAway( 4 ) );
    UInt32 version = g.GetRoster( 0 ).m_version;
    UInt8 ticketHash[ DRN::DRN_LEADER_DIGEST_SIZE ];
    REQUIRE_TRUE( DRN::CDRNSessionTestAccess::GetMeshLinks( g.group[ 0 ] ).GetTicketHash( a, ticketHash ) );
    REQUIRE_TRUE( g.Drop( 0, a, DRN::CDRNDroppedMemberInfo::REASON_VOTED, b ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 3 ) && g.WaitUntilGone( a ) && g.WaitUntilGone( b ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        ASSERT_TRUE( recorders[ i ].log.HasSubstr( "back" ) < 0 );
        ASSERT_TRUE( IsDroppedAndLeft( recorders[ i ].log, a ) );
        ASSERT_TRUE( IsDroppedAndLeft( recorders[ i ].log, b ) );
        ASSERT_FALSE( g.group[ i ].HasMember( a ) || g.group[ i ].HasMember( b ) );
        DRN::CDRNLeaderRoster roster = g.GetRoster( i );
        REQUIRE_TRUE( 2 == roster.m_dropped.size() );
        ASSERT_TRUE( roster.m_dropped[ 0 ].m_peerId == a && roster.m_dropped[ 1 ].m_peerId == b && 1 == roster.m_dropped[ 0 ].m_term );
        ASSERT_TRUE( 0 == memcmp( ticketHash, roster.m_dropped[ 0 ].m_ticketHash, sizeof( ticketHash ) ) );
        ASSERT_TRUE( roster.m_version >= version + 2 && roster.m_nextPeerId > b );
    }
    ASSERT_TRUE( g.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** A leader that hears no quorum changes nothing; what it decided holds when enough are back */
void
TestNoQuorum( void )
{GUCEF_TRACE;

    CGroup g( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "roster-quorum", "lossy-udp" );
    SetForSilence( g.group );
    REQUIRE_TRUE( g.Start( 3 ) );
    CRosterEventRecorder recorder;
    recorder.SubscribeTo( &g.group[ 0 ] );
    for ( UInt32 i=1; i<3; ++i )
        g.group.BlockPair( 0, i, true );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 15000;
    while ( g.GetMissingCount( 0 ) < 2 && DRN::CDRNClock::NowInMilliseconds() < end )
        DRNTEST::PumpFor( 5 );
    REQUIRE_TRUE( 2 == g.GetMissingCount( 0 ) );
    {
        MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
        ASSERT_FALSE( TAccess::GetRosterService( g.group[ 0 ] ).HasQuorum() );
        DRN::CDRNLeaderRoster next;
        TAccess::GetRosterService( g.group[ 0 ] ).BuildRoster( next );
        ASSERT_FALSE( TAccess::GetRosterService( g.group[ 0 ] ).ChangeRoster( next ) );
    }
    UInt32 dropped = g.group[ 2 ].GetLocalPeerId();
    ASSERT_TRUE( g.Drop( 0, dropped ) );
    DRNTEST::PumpFor( 300 );
    ASSERT_TRUE( g.group[ 0 ].HasMember( dropped ) );
    ASSERT_TRUE( recorder.log.HasSubstr( "dropped" ) < 0 );
    ASSERT_TRUE( 3 == g.GetRoster( 0 ).m_members.size() );

    g.group.BlockPair( 0, 1, false );
    end = DRN::CDRNClock::NowInMilliseconds() + 15000;
    while ( g.group[ 0 ].HasMember( dropped ) && DRN::CDRNClock::NowInMilliseconds() < end )
        DRNTEST::PumpFor( 5 );
    ASSERT_FALSE( g.group[ 0 ].HasMember( dropped ) );
    ASSERT_TRUE( 2 == g.GetRoster( 0 ).m_members.size() );
}

/*-------------------------------------------------------------------------*/

/** Of two members one goes on alone: the only change without a quorum */
void
TestTwoMembers( void )
{GUCEF_TRACE;

    CGroup g( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "roster-two" );
    REQUIRE_TRUE( g.Start( 2 ) );
    CRosterEventRecorder recorder;
    recorder.SubscribeTo( &g.group[ 0 ] );
    UInt32 other = g.group[ 1 ].GetLocalPeerId();
    CORE::CString missing = "missing " + Id( other ) + ";";
    REQUIRE_TRUE( g.group.TakeAway( 1 ) );
    REQUIRE_TRUE( WaitForLog( recorder, missing ) );

    // as a vote it does not hold, and does not stand in the way of the other either
    ASSERT_TRUE( g.Drop( 0, other ) );
    DRNTEST::PumpFor( 100 );
    ASSERT_TRUE( g.group[ 0 ].HasMember( other ) );
    ASSERT_TRUE( g.Drop( 0, other, DRN::CDRNDroppedMemberInfo::REASON_ALONE ) );
    ASSERT_TRUE( recorder.log == missing + "dropped " + Id( other ) + ";left " + Id( other ) + ";" );
    DRN::CDRNLeaderRoster roster = g.GetRoster( 0 );
    REQUIRE_TRUE( 1 == roster.m_members.size() && 1 == roster.m_dropped.size() );
    ASSERT_TRUE( DRN::CDRNDroppedMemberInfo::REASON_ALONE == roster.m_dropped[ 0 ].m_reason );
    REQUIRE_TRUE( g.Prepare() );
    ASSERT_TRUE( g.group.Join( 2 ) );
    ASSERT_TRUE( g.WaitUntilSettled( 2 ) );
}

/*-------------------------------------------------------------------------*/

/** Who was dropped and joins again with the same user id is known as the one that was there */
void
TestReturn( DRN::TDRNTopology topology, const UInt8* minors = GUCEF_NULL )
{GUCEF_TRACE;

    REQUIRE_TRUE( DRNTEST::EnsureCryptoCodecPluginLoaded() );
    UInt8 seed[ 32 ];
    UInt8 issuer[ 32 ];
    REQUIRE_TRUE( DRN::CDRNCrypto::GenerateSignatureKeyPair( seed, issuer ) );
    CGroup g( topology, "roster-return" );
    static const char* users[ 5 ] = { "anna", "bram", "carl", "dina", "carl" };
    CRosterEventRecorder recorders[ 2 ];
    for ( UInt32 i=0; i<5; ++i )
    {
        if ( GUCEF_NULL != minors )
            g.group.nodeSettings.m_protocolMinor = minors[ i ];
        g.group.nodeSettings.m_auth.authenticatorType = "token";
        g.group.nodeSettings.m_auth.SetSetting( "issuerPublicKey", CORE::ConvertBytesToLowerHexString( issuer, 32 ) );
        g.group.nodeSettings.m_auth.SetSetting( "token", DRN::CDRNTokenAuthenticator::IssueSignedToken( seed, "roster-return", users[ i ], "player", DRN::CDRNTokenAuthenticator::GetUnixTimeNow() + 600 ) );
        if ( 3 == i )
        {
            UInt32 lost = g.group[ 2 ].GetLocalPeerId();
            ASSERT_TRUE( g.GetRoster( 1 ).FindMember( lost )->m_userId == "carl" );
            REQUIRE_TRUE( g.group.TakeAway( 2 ) );
            REQUIRE_TRUE( g.Drop( 0, lost ) );
            REQUIRE_TRUE( g.WaitUntilSettled( 2 ) && g.WaitUntilGone( lost ) );
            ASSERT_TRUE( g.GetRoster( 1 ).m_dropped[ 0 ].m_userId == "carl" );
            for ( UInt32 n=0; n<2; ++n )
            {
                recorders[ n ].log = "";
                recorders[ n ].SubscribeTo( &g.group[ n ] );
            }
        }
        REQUIRE_TRUE( g.Prepare() );
        REQUIRE_TRUE( 0 == i ? g.group.Host() : g.group.Join( i ) );
        REQUIRE_TRUE( g.WaitUntilSettled( 0 == i ? 1 : ( i < 3 ? i + 1 : i ) ) );
    }

    // another one is no return, the same one is. It is told after the member is there
    UInt32 oldId = g.group[ 2 ].GetLocalPeerId();
    UInt32 other = g.group[ 3 ].GetLocalPeerId();
    UInt32 newId = g.group[ 4 ].GetLocalPeerId();
    for ( UInt32 i=0; i<2; ++i )
    {
        ASSERT_TRUE( WaitForLog( recorders[ i ], "joined " + Id( other ) + ";joined " + Id( newId ) + ";returned " + Id( oldId ) + " as " + Id( newId ) + ";" ) );
        ASSERT_TRUE( g.GetRoster( i ).m_dropped.empty() );
    }
}

/*-------------------------------------------------------------------------*/

/** A member without a user of the leadership that the others have does not take part */
void
TestLackingUser( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNCounterUser users[ 3 ];
    CGroup g( topology, "roster-user" );
    for ( UInt32 i=0; i<2; ++i )
    {
        REQUIRE_TRUE( g.Prepare() );
        REQUIRE_TRUE( g.group[ i ].AddLeadershipUser( users[ i ] ) );
        REQUIRE_TRUE( 0 == i ? g.group.Host() : g.group.Join( i ) );
    }
    REQUIRE_TRUE( g.WaitUntilSettled( 2 ) );
    CRosterEventRecorder recorder;
    CRosterEventRecorder joining;
    recorder.SubscribeTo( &g.group[ 0 ] );
    REQUIRE_TRUE( g.Prepare() );
    joining.SubscribeTo( &g.group[ 2 ] );
    ASSERT_FALSE( g.group.Join( 2 ) );
    ASSERT_FALSE( g.group[ 2 ].IsActive() );
    ASSERT_TRUE( joining.joinFailedText.HasSubstr( "test.counter" ) >= 0 );
    ASSERT_TRUE( g.group.WaitUntilLinked( 2 ) );
    REQUIRE_TRUE( g.WaitUntilSettled( 2 ) );
    ASSERT_TRUE( recorder.log.HasSubstr( "missing" ) < 0 && recorder.log.HasSubstr( "dropped" ) < 0 );
    ASSERT_TRUE( g.group.IsDataFlowing() );
    REQUIRE_TRUE( g.Prepare() );
    REQUIRE_TRUE( g.group[ 3 ].AddLeadershipUser( users[ 2 ] ) );
    ASSERT_TRUE( g.group.Join( 3 ) );
    ASSERT_TRUE( g.WaitUntilSettled( 3 ) );
}

/*-------------------------------------------------------------------------*/

/** A member ends relay-only while a version is under way: the change is refused, and the next version has it */
void
TestEndOfRelayOnly( void )
{GUCEF_TRACE;

    CGroup g( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "roster-relayonly" );
    REQUIRE_TRUE( g.Start( 3 ) );
    DRN::CDRNRosterService& service = TAccess::GetRosterService( g.group[ 0 ] );
    UInt32 peerId = g.group[ 2 ].GetLocalPeerId();
    DRN::CDRNLeaderRoster roster;
    {
        MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
        service.BuildRoster( roster );
        REQUIRE_TRUE( GUCEF_NULL != roster.FindMember( peerId ) );
        roster.FindMember( peerId )->m_isRelayOnly = true;
        REQUIRE_TRUE( service.ChangeRoster( roster ) );
        service.BuildRoster( roster );
        roster.FindMember( peerId )->m_isRelayOnly = false;
        ASSERT_FALSE( service.ChangeRoster( roster ) );
    }
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
    while ( ( g.GetRoster( 0 ).m_version < roster.m_version || !g.IsSettled( 3 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        DRNTEST::PumpFor( 1 );
    for ( UInt32 i=0; i<3; ++i )
    {
        DRN::CDRNLeaderRoster theirs = g.GetRoster( i );
        ASSERT_TRUE( theirs.m_version >= roster.m_version );
        ASSERT_TRUE( GUCEF_NULL != theirs.FindMember( peerId ) && !theirs.FindMember( peerId )->m_isRelayOnly );
    }
}

/*-------------------------------------------------------------------------*/

/** A standby link with an echo a second is not silent in between, however short suspectAfterMs is */
void
TestQuietStandbyLink( void )
{GUCEF_TRACE;

    CGroup g( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "roster-standby" );
    g.group.sessionSettings.m_leaderElection.m_suspectAfterMs = 300;
    REQUIRE_TRUE( g.Start( 3 ) );
    REQUIRE_TRUE( g.group.WaitUntilLinked( 3 ) );
    for ( UInt32 i=1; i<3; ++i )
    {
        DRN::CDRNPeerLinkPtr link = TAccess::GetStandbyLink( g.group[ i ], g.group[ 3 - i ].GetLocalPeerId() );
        REQUIRE_TRUE( !link.IsNULL() );
        MT::CScopeMutex lock( g.group[ i ].GetNode().GetLock() );
        link->SetEchoInterval( 1000 );
        ASSERT_TRUE( 1000 == link->GetEchoInterval() );
    }
    UInt32 silent = 0;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 2500;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        DRNTEST::PumpFor( 5 );
        if ( !g.IsHeard( 1, 2 ) || !g.IsHeard( 2, 1 ) )
            ++silent;
    }
    ASSERT_TRUE( 0 == silent );
}

/*-------------------------------------------------------------------------*/

/** What another part of the leader changes: one member at a time, nothing by anybody else */
void
TestChangeRoster( void )
{GUCEF_TRACE;

    CGroup g( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "roster-change" );
    REQUIRE_TRUE( g.Start( 4 ) );
    DRN::CDRNRosterService& service = TAccess::GetRosterService( g.group[ 0 ] );
    DRN::CDRNLeaderRoster roster;
    {
        MT::CScopeMutex lock( g.group[ 0 ].GetNode().GetLock() );
        service.BuildRoster( roster );
        DRN::CDRNLeaderRoster other( roster );
        other.m_term = 2;
        ASSERT_FALSE( service.ChangeRoster( other ) );
        other = roster;
        other.m_version = service.GetRoster().m_version;
        ASSERT_FALSE( service.ChangeRoster( other ) );
        other = roster;
        other.m_members.pop_back();
        other.m_members.pop_back();
        ASSERT_FALSE( service.ChangeRoster( other ) );
        ASSERT_FALSE( TAccess::GetRosterService( g.group[ 1 ] ).ChangeRoster( roster ) );
        roster.m_hasWitness = true;
        ASSERT_TRUE( service.ChangeRoster( roster ) );
        ++roster.m_version;
        ASSERT_FALSE( service.ChangeRoster( roster ) );     // one is under way
        --roster.m_version;
        ASSERT_FALSE( service.GetRoster().m_hasWitness );     // and does not hold yet
    }
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + 10000;
    while ( ( g.GetRoster( 0 ).m_version < roster.m_version || !g.IsSettled( 4 ) ) && DRN::CDRNClock::NowInMilliseconds() < end )
        DRNTEST::PumpFor( 1 );
    for ( UInt32 i=0; i<4; ++i )
        ASSERT_TRUE( g.GetRoster( i ).m_hasWitness );
}

/*-------------------------------------------------------------------------*/

/** Rosters and acknowledgements that cannot be are not taken */
void
TestFalseMessages( void )
{GUCEF_TRACE;

    CGroup g( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "roster-false" );
    REQUIRE_TRUE( g.Start( 3 ) );
    UInt32 host = g.group[ 0 ].GetLocalPeerId();
    UInt32 other = g.group[ 2 ].GetLocalPeerId();
    DRN::CDRNLeaderRoster good = g.GetRoster( 1 );
    UInt32 version = good.m_version;

    DRN::CDRNLeaderRoster roster( good );
    ++roster.m_version;
    ASSERT_FALSE( g.Give( 1, other, roster ) );             // a member that does not lead
    ASSERT_FALSE( g.Give( 0, other, roster ) );             // to the leader
    roster.m_leaderPeerId = other;
    ASSERT_FALSE( g.Give( 1, host, roster ) );              // names another leader
    roster = good;
    --roster.m_version;
    ASSERT_FALSE( g.Give( 1, host, roster ) );              // an old one
    roster = good;
    ++roster.m_version;
    ++roster.m_term;
    ASSERT_FALSE( g.Give( 1, host, roster ) );              // a term nobody elected
    roster.m_term = good.m_term;
    roster.m_nextPeerId = other;
    ASSERT_FALSE( g.Give( 1, host, roster ) );              // would give an id twice
    roster = good;
    ++roster.m_version;
    roster.m_members.erase( roster.m_members.begin() );
    ASSERT_FALSE( g.Give( 1, host, roster ) );              // without the leader
    ASSERT_TRUE( g.GetRoster( 1 ).m_version == version );
    ASSERT_TRUE( g.Give( 1, host, good ) );                 // the same again is no harm
    CORE::CDynamicBuffer nothing;
    ASSERT_FALSE( g.Give( 1, host, DRN::DRN_SESSION_ROSTER, nothing, 0 ) );
    ASSERT_FALSE( g.Give( 0, other, DRN::DRN_SESSION_ROSTER_ACK, nothing, 0 ) );

    ASSERT_FALSE( g.GiveAck( 0, other, 1, version + 5 ) );  // nobody gave that one
    ASSERT_FALSE( g.GiveAck( 0, other, 2, version ) );
    ASSERT_FALSE( g.GiveAck( 1, other, 1, version ) );      // to one that does not lead
    ASSERT_TRUE( g.GiveAck( 0, other, 1, version ) );
    DRNTEST::PumpFor( 50 );
    ASSERT_TRUE( g.IsSettled( 3 ) && g.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNRosterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Roster" );

    GUCEF_TESTFW_TESTCASE( "Roster: Every member has the roster of the leader, and it changes only with the session" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestEverybodyHasIt( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Members that leave go out of it, also the greater part of them at once" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestLeaving( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: A silent member is missing and comes back, on all members once each" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestMissingAndBack( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: A member that only one other one does not hear is not missing" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestOneLinkIsNotAMember( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Without the leader the members go by their own links, and a new leader takes over" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestLeaderIsGone( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Dropped members: told before they go, on all members, with a record" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestDrop( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: A leader without a quorum changes nothing until enough are back" )
    try
    {
        TestNoQuorum();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Of two members one can go on alone" )
    try
    {
        TestTwoMembers();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Members come back whether they have the features of a link or not, also with another version than before" )
    try
    {
        static const UInt8 Without = DRN::DRN_PROTOCOL_MINOR_LEADER_ELECTION;
        static const UInt8 With = DRN::DRN_PROTOCOL_MINOR_LINK_FEATURES;
        static const UInt8 Silent[][ 3 ] = { { Without, With, With }, { With, With, Without } };
        static const UInt8 Dropped[][ 5 ] = { { Without, With, Without, With, With }, { With, Without, With, Without, Without } };
        for ( UInt32 i=0; i<4; ++i )
        {
            TestMissingAndBack( Topologies[ i % 2 ], Silent[ i / 2 ] );
            TestReturn( Topologies[ i % 2 ], Dropped[ i / 2 ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: A dropped member that joins again is known by its user id" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestReturn( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: A member that lacks a user of the leadership cannot join, and disturbs nobody" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
            TestLackingUser( Topologies[ i ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Changes by other parts of the leader" )
    try
    {
        TestChangeRoster();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: The end of relay-only is not lost while a version is under way" )
    try
    {
        TestEndOfRelayOnly();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: A standby link with few echoes is not a silent member" )
    try
    {
        TestQuietStandbyLink();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Roster: Rosters and acknowledgements that cannot be are refused" )
    try
    {
        TestFalseMessages();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
