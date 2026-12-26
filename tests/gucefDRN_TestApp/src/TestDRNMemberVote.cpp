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
#include "TestDRNLeadershipGroup.h"
#include "TestDRNMemberVote.h"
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
typedef DRN::CDRNMemberVoteChoice TChoice;

const DRN::TDRNTopology Topologies[ 2 ] = { DRN::DRN_TOPOLOGY_CLIENT_SERVER, DRN::DRN_TOPOLOGY_PEER_TO_PEER };

const UInt32 LocalVoteIdFlag = 0x80000000;

/*-------------------------------------------------------------------------*/

/** What a session tells the application of the votes of its members */
class CVoteRecorder : public CORE::CObserver
{
    public:

    CVoteRecorder( void )
        : CORE::CObserver(), questions( 0 ), progressed( 0 ), ended( 0 ), changes( 0 ), failed( 0 ), closed( 0 ), dropped( 0 )
        , question(), progress(), result(), change()
    {}
    virtual ~CVoteRecorder() { SignalUpcomingObserverDestruction(); }

    UInt32 questions;
    UInt32 progressed;
    UInt32 ended;
    UInt32 changes;
    UInt32 failed;
    UInt32 closed;
    UInt32 dropped;
    DRN::CDRNMemberVoteInfo question;       /**< the last one */
    DRN::CDRNMemberVoteResult progress;
    DRN::CDRNMemberVoteResult result;       /**< of the last end */
    DRN::CDRNLeaderChangeInfo change;

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::MemberVoteEvent == eventid )
        {
            question = static_cast< DRN::CDRNMemberVoteInfoEventData* >( eventdata )->GetData();
            ++questions;
        }
        else
        if ( DRN::CDRNSession::MemberVoteProgressEvent == eventid )
        {
            progress = static_cast< DRN::CDRNMemberVoteResultEventData* >( eventdata )->GetData();
            ++progressed;
        }
        else
        if ( DRN::CDRNSession::MemberVoteEndedEvent == eventid )
        {
            result = static_cast< DRN::CDRNMemberVoteResultEventData* >( eventdata )->GetData();
            ++ended;
        }
        else
        if ( DRN::CDRNSession::LeaderChangedEvent == eventid )
        {
            change = static_cast< DRN::CDRNLeaderChangeInfoEventData* >( eventdata )->GetData();
            ++changes;
        }
        else
        if ( DRN::CDRNSession::LeaderElectionFailedEvent == eventid )
            ++failed;
        else
        if ( DRN::CDRNSession::SessionClosedEvent == eventid )
            ++closed;
        else
        if ( DRN::CDRNSession::MemberDroppedEvent == eventid )
            ++dropped;
    }
};

/*-------------------------------------------------------------------------*/

/** Takes the messages of a part of the session and does nothing: a member that hears nothing of the votes */
class CDeafPart : public DRN::CIDRNSessionPart
{
    public:
    CDeafPart( void ) : DRN::CIDRNSessionPart() {}
    virtual ~CDeafPart() {}
    virtual bool OnPartMessage( UInt32 /* fromPeerId */, UInt32 /* opcode */, DRN::CDRNWireReader& /* reader */ ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void OnPartTick( UInt64 /* nodeNow */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE {}
};

/*-------------------------------------------------------------------------*/

/** A leadership group with its roster services, and what each member hears of the votes */
class CVotes
{
    public:

    static const UInt32 MaxMembers = 8;

    CVoteRecorder recorders[ MaxMembers ];
    CDeafPart deafPart;                     /**< before the group: its sessions can hold it until they end */
    CTestDRNLeadershipGroup group;

    CVotes( DRN::TDRNTopology topology, const CORE::CString& name, const CORE::CString& channelType = "mem" )
        : deafPart(), group( topology, name, channelType )
    {
        group.nodeSettings.m_linkTimeoutMs = 120000;
        group.sessionSettings.m_leaderElection.m_suspectAfterMs = 700;
        group.sessionSettings.m_leaderElection.m_askAfterMs = 1200;
        group.sessionSettings.m_leaderElection.m_askAgainMs = 60000;
    }

    bool Prepare( void )
    {
        if ( !group.Prepare() )
            return false;
        DRN::CDRNSession& session = group[ group.GetSize() - 1 ];
        TAccess::SwapPart( session, DRN::DRN_SESSION_ROSTER, &TAccess::GetRosterService( session ) );
        recorders[ group.GetSize() - 1 ].SubscribeTo( &session );
        return true;
    }

    bool Start( UInt32 count )
    {
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( !Prepare() || !( 0 == i ? group.Host() : group.Join( i ) ) )
                return false;
        }
        return WaitUntilSettled( count );
    }

    /** A member ends without a word: its links close and its node is gone, nobody can link with it again */
    bool TakeAway( UInt32 index )
    {
        if ( !group.TakeAway( index ) )
            return false;
        group[ index ].GetNode().Stop();
        return true;
    }

    DRN::CDRNLeaderRoster GetRoster( UInt32 index )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        return TAccess::GetRosterService( group[ index ] ).GetRoster();
    }

    UInt32 GetMissingCount( UInt32 index )
    {
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        DRN::TDRNMissingMemberInfoVector missing;
        TAccess::GetRosterService( group[ index ] ).GetMissing( missing );
        return (UInt32) missing.size();
    }

    bool WaitUntilMissing( UInt32 index, UInt32 count, UInt32 timeoutInMs = 15000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        while ( GetMissingCount( index ) != count )
        {
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            DRNTEST::PumpFor( 1 );
        }
        return true;
    }

    /** All that are here and active have so many members, by the version of one roster */
    bool IsSettled( UInt32 memberCount )
    {
        UInt32 version = 0;
        for ( UInt32 i=0; i<group.GetSize(); ++i )
        {
            if ( group.IsAway( i ) || !group[ i ].IsActive() )
                continue;
            DRN::CDRNLeaderRoster roster = GetRoster( i );
            // a member goes from the session a moment after the roster without it takes effect
            if ( roster.m_members.size() != memberCount || group[ i ].GetMemberCount() != memberCount || ( 0 != version && roster.m_version != version ) )
                return false;
            version = roster.m_version;
        }
        return true;
    }

    bool WaitUntilSettled( UInt32 memberCount, UInt32 timeoutInMs = 15000 )
    {
        UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
        while ( !IsSettled( memberCount ) )
        {
            if ( DRN::CDRNClock::NowInMilliseconds() >= end )
                return false;
            DRNTEST::PumpFor( 1 );
        }
        return true;
    }

    bool WaitForQuestions( UInt32 index, UInt32 count ) { return DRNTEST::PumpUntil( recorders[ index ].questions, count, 15000 ); }
    bool WaitForEnded( UInt32 index, UInt32 count )     { return DRNTEST::PumpUntil( recorders[ index ].ended, count, 15000 ); }
    bool WaitForClosed( UInt32 index )                  { return DRNTEST::PumpUntil( recorders[ index ].closed, 1, 15000 ); }

    /** The answer of a member to the question it was asked last */
    bool Cast( UInt32 index, const CORE::CString& choiceName )
    {
        return group[ index ].CastMemberVote( recorders[ index ].question.m_voteId, choiceName );
    }

    bool IsClosedByVote( UInt32 index, const CORE::CString& choiceName )
    {
        return !group[ index ].IsActive() && DRN::DRN_LEAVE_BY_VOTE == group[ index ].GetCloseReason() && choiceName == group[ index ].GetCloseText();
    }

    DRN::CDRNMemberVoteService& GetService( UInt32 index )
    {
        return *static_cast< DRN::CDRNMemberVoteService* >( TAccess::SwapPart( group[ index ], DRN::DRN_SESSION_MEMBER_VOTE, GUCEF_NULL ) );
    }

    /** The vote service of a member gets nothing until Hear() */
    DRN::CIDRNSessionPart* Deafen( UInt32 index )
    {
        return TAccess::SwapPart( group[ index ], DRN::DRN_SESSION_MEMBER_VOTE, &deafPart );
    }

    void Hear( UInt32 index, DRN::CIDRNSessionPart* service )
    {
        TAccess::SwapPart( group[ index ], DRN::DRN_SESSION_MEMBER_VOTE, service );
    }

    /** Hands bytes to the vote service of a member as if they came from the other one */
    bool Give( UInt32 index, UInt32 fromPeerId, UInt32 opcode, const CORE::CDynamicBuffer& buffer, UInt32 size )
    {
        DRN::CDRNMemberVoteService& service = GetService( index );
        MT::CScopeMutex lock( group[ index ].GetNode().GetLock() );
        DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), size );
        return service.OnPartMessage( fromPeerId, opcode, reader );
    }

    bool GiveQuestion( UInt32 index, UInt32 fromPeerId, const DRN::CDRNMemberVoteInfo& question )
    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        writer.WriteUInt8( 0 );
        question.Write( writer );
        return Give( index, fromPeerId, DRN::DRN_SESSION_MEMBER_VOTE, buffer, writer.GetOffset() );
    }

    bool GiveResult( UInt32 index, UInt32 fromPeerId, const DRN::CDRNMemberVoteResult& result )
    {
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        writer.WriteUInt8( 1 );
        result.Write( writer );
        return Give( index, fromPeerId, DRN::DRN_SESSION_MEMBER_VOTE, buffer, writer.GetOffset() );
    }

    bool GiveCast( UInt32 index, UInt32 fromPeerId, UInt32 voteId, UInt32 peerId, UInt32 choice )
    {
        DRN::CDRNMemberVoteCast cast;
        cast.m_voteId = voteId;
        cast.m_peerId = peerId;
        cast.m_choice = choice;
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        cast.Write( writer );
        return Give( index, fromPeerId, DRN::DRN_SESSION_MEMBER_VOTE_CAST, buffer, writer.GetOffset() );
    }
};

/*-------------------------------------------------------------------------*/

DRN::TDRNMemberVoteChoiceVector
Choices( const CORE::CString& nothing, const CORE::CString& drop, const CORE::CString& end )
{GUCEF_TRACE;

    DRN::TDRNMemberVoteChoiceVector choices;
    if ( !nothing.IsNULLOrEmpty() )
        choices.push_back( TChoice( nothing, TChoice::EFFECT_NONE ) );
    if ( !drop.IsNULLOrEmpty() )
        choices.push_back( TChoice( drop, TChoice::EFFECT_DROP_MISSING ) );
    if ( !end.IsNULLOrEmpty() )
        choices.push_back( TChoice( end, TChoice::EFFECT_END_SESSION ) );
    return choices;
}

/*-------------------------------------------------------------------------*/

/** The names of the choices of a question, "wait|drop|end" */
CORE::CString
Names( const DRN::CDRNMemberVoteInfo& question )
{GUCEF_TRACE;

    CORE::CString names;
    for ( UInt32 i=0; i<question.m_choices.size(); ++i )
        names += ( 0 == i ? "" : "|" ) + question.m_choices[ i ].m_name;
    return names;
}

/*-------------------------------------------------------------------------*/

DRN::CDRNMemberVoteCast
MakeCast( UInt32 voteId, UInt32 peerId, UInt32 choice )
{GUCEF_TRACE;

    DRN::CDRNMemberVoteCast cast;
    cast.m_voteId = voteId;
    cast.m_peerId = peerId;
    cast.m_choice = choice;
    return cast;
}

/*-------------------------------------------------------------------------*/

/** More than half of all members with a vote decide, for every number of them */
void
TestMajorities( void )
{GUCEF_TRACE;

    DRN::CDRNMemberVoteInfo question;
    question.m_voteId = 7;
    question.m_subject = "size";
    question.m_choices = Choices( "wait", "drop", "end" );
    for ( UInt32 count=2; count<=8; ++count )
    {
        DRN::TDRNPeerIdVector voters;
        for ( UInt32 i=0; i<count; ++i )
            voters.push_back( i + 1 );
        DRN::CDRNMemberVote vote;
        vote.Begin( question, voters );
        UInt32 needed = count / 2 + 1;
        ASSERT_TRUE( needed == vote.GetQuestion().m_votesNeeded );
        for ( UInt32 i=0; i<needed - 1; ++i )
            ASSERT_TRUE( vote.Cast( MakeCast( 7, i + 1, 2 ) ) );
        ASSERT_FALSE( vote.IsDecided() );
        ASSERT_TRUE( vote.Cast( MakeCast( 7, needed, 2 ) ) );
        ASSERT_TRUE( vote.IsDecided() );
        DRN::CDRNMemberVoteResult result;
        vote.GetResult( result );
        ASSERT_TRUE( result.m_isDecided && 7 == result.m_voteId && result.m_subject == "size" );
        ASSERT_TRUE( result.m_choice.m_name == "end" && TChoice::EFFECT_END_SESSION == result.m_choice.m_effect );
        ASSERT_TRUE( needed == result.m_votes.size() && needed == result.m_votesNeeded );

        // half of them each: nothing
        vote.Begin( question, voters );
        ASSERT_FALSE( vote.IsDecided() );
        for ( UInt32 i=0; i<( count / 2 ) * 2; ++i )
            ASSERT_TRUE( vote.Cast( MakeCast( 7, i + 1, i < count / 2 ? 0 : 1 ) ) );
        ASSERT_FALSE( vote.IsDecided() );
        vote.GetResult( result );
        ASSERT_FALSE( result.m_isDecided );
        ASSERT_TRUE( ( count / 2 ) * 2 == result.m_votes.size() );
    }
}

/*-------------------------------------------------------------------------*/

/** What a vote takes and what it refuses */
void
TestCasts( void )
{GUCEF_TRACE;

    DRN::CDRNMemberVoteInfo question;
    question.m_voteId = 9;
    question.m_choices = Choices( "wait", "drop", "end" );
    DRN::TDRNPeerIdVector voters;
    voters.push_back( 1 );
    voters.push_back( 2 );
    voters.push_back( 2 );
    voters.push_back( 3 );
    DRN::CDRNMemberVote vote;
    vote.Begin( question, voters );
    ASSERT_TRUE( 2 == vote.GetQuestion().m_votesNeeded );         // one of them was there twice
    ASSERT_TRUE( vote.IsVoter( 3 ) && !vote.IsVoter( 4 ) );
    ASSERT_FALSE( vote.Cast( MakeCast( 8, 1, 0 ) ) );           // another question
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 4, 0 ) ) );           // no voter
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 1, 3 ) ) );           // no such choice
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 1, 0xFFFFFFFF ) ) );

    UInt32 choice = 99;
    ASSERT_FALSE( vote.GetVoteOf( 1, choice ) );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 1, 0 ) ) );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 1, 0 ) ) );            // again, counted once
    ASSERT_FALSE( vote.IsDecided() );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 1, 1 ) ) );            // a vote for nothing can change
    ASSERT_TRUE( vote.GetVoteOf( 1, choice ) && 1 == choice );
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 1, 0 ) ) );           // one with an effect is final
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 1, 2 ) ) );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 1, 1 ) ) );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 2, 2 ) ) );
    ASSERT_TRUE( vote.GetVoteOf( 2, choice ) && 2 == choice );
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 2, 1 ) ) );
    ASSERT_FALSE( vote.IsDecided() );
    DRN::CDRNMemberVoteResult result;
    vote.GetResult( result );
    ASSERT_TRUE( 2 == result.m_votes.size() && !result.m_isDecided && result.m_choice.m_name.IsNULLOrEmpty() );

    // more votes than half can be asked for, fewer cannot
    question.m_votesNeeded = 3;
    vote.Begin( question, voters );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 1, 2 ) ) && vote.Cast( MakeCast( 9, 2, 2 ) ) );
    ASSERT_FALSE( vote.IsDecided() );
    ASSERT_TRUE( vote.Cast( MakeCast( 9, 3, 2 ) ) );
    ASSERT_TRUE( vote.IsDecided() );

    // without voters nothing is ever decided
    question.m_votesNeeded = 0;
    vote.Begin( question, DRN::TDRNPeerIdVector() );
    ASSERT_FALSE( vote.Cast( MakeCast( 9, 1, 2 ) ) );
    ASSERT_FALSE( vote.IsDecided() );
}

/*-------------------------------------------------------------------------*/

/** A missing member is asked about, and is dropped when more than half of all say so */
void
TestDropByVote( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-drop" );
    REQUIRE_TRUE( v.Start( 4 ) );
    UInt32 lost = v.group[ 3 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 3 ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
        const DRN::CDRNMemberVoteInfo& question = v.recorders[ i ].question;
        ASSERT_TRUE( question.m_subject.IsNULLOrEmpty() );
        REQUIRE_TRUE( 1 == question.m_missing.size() );
        ASSERT_TRUE( question.m_missing[ 0 ].m_peerId == lost && question.m_missing[ 0 ].m_timesMissing == 1 );
        ASSERT_TRUE( Names( question ) == "wait|drop|end" );
        ASSERT_TRUE( 3 == question.m_votesNeeded );
        ASSERT_TRUE( 0 != question.m_voteId && 0 == ( question.m_voteId & LocalVoteIdFlag ) );
        ASSERT_TRUE( question.m_voteId == v.recorders[ 0 ].question.m_voteId );
    }
    ASSERT_TRUE( 3 == v.recorders[ 0 ].question.m_votesPossible );

    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 1, "drop" ) );
    ASSERT_FALSE( v.Cast( 1, "nonsense" ) );
    ASSERT_FALSE( v.group[ 1 ].CastMemberVote( v.recorders[ 1 ].question.m_voteId + 1, "drop" ) );
    DRNTEST::PumpFor( 500 );
    for ( UInt32 i=0; i<3; ++i )
    {
        ASSERT_TRUE( 0 == v.recorders[ i ].ended && v.group[ i ].HasMember( lost ) );
        ASSERT_TRUE( 2 == v.recorders[ i ].progress.m_votes.size() && !v.recorders[ i ].progress.m_isDecided );
    }

    ASSERT_TRUE( v.Cast( 2, "drop" ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForEnded( i, 1 ) );
        const DRN::CDRNMemberVoteResult& result = v.recorders[ i ].result;
        ASSERT_TRUE( result.m_isDecided && result.m_choice.m_name == "drop" && TChoice::EFFECT_DROP_MISSING == result.m_choice.m_effect );
        ASSERT_TRUE( 3 == result.m_votes.size() && 3 == result.m_votesNeeded );
    }
    REQUIRE_TRUE( v.WaitUntilSettled( 3 ) );
    DRNTEST::PumpFor( 1800 );
    for ( UInt32 i=0; i<3; ++i )
    {
        ASSERT_FALSE( v.group[ i ].HasMember( lost ) );
        ASSERT_TRUE( 1 == v.recorders[ i ].dropped && 1 == v.recorders[ i ].ended && 1 == v.recorders[ i ].questions );
        DRN::CDRNLeaderRoster roster = v.GetRoster( i );
        REQUIRE_TRUE( 1 == roster.m_dropped.size() );
        ASSERT_TRUE( DRN::CDRNDroppedMemberInfo::REASON_VOTED == roster.m_dropped[ 0 ].m_reason );
    }
    ASSERT_TRUE( v.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** A vote for nothing can change, one with an effect cannot; a question without a majority comes again */
void
TestAskedAgain( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-again" );
    v.group.sessionSettings.m_leaderElection.m_askAgainMs = 2000;
    REQUIRE_TRUE( v.Start( 3 ) );
    UInt32 lost = v.group[ 2 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 2 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) && v.WaitForQuestions( 1, 1 ) );
    UInt32 first = v.recorders[ 0 ].question.m_voteId;

    ASSERT_TRUE( v.Cast( 0, "wait" ) );
    ASSERT_TRUE( v.Cast( 0, "end" ) );
    ASSERT_FALSE( v.Cast( 0, "wait" ) );
    ASSERT_TRUE( v.Cast( 1, "wait" ) );

    // one against one: it runs out and is asked anew
    REQUIRE_TRUE( v.WaitForQuestions( 0, 2 ) && v.WaitForQuestions( 1, 2 ) );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].ended && 1 == v.recorders[ 1 ].ended );
    ASSERT_FALSE( v.recorders[ 0 ].result.m_isDecided );
    ASSERT_FALSE( v.recorders[ 1 ].result.m_isDecided );
    UInt32 second = v.recorders[ 0 ].question.m_voteId;
    ASSERT_TRUE( second != first && second == v.recorders[ 1 ].question.m_voteId );
    ASSERT_FALSE( v.group[ 0 ].CastMemberVote( first, "drop" ) );

    // wait has the majority: it comes again after askAgainMs, not at once
    ASSERT_TRUE( v.Cast( 0, "wait" ) );
    ASSERT_TRUE( v.Cast( 1, "wait" ) );
    REQUIRE_TRUE( v.WaitForEnded( 0, 2 ) && v.WaitForEnded( 1, 2 ) );
    ASSERT_TRUE( v.recorders[ 0 ].result.m_isDecided && v.recorders[ 0 ].result.m_choice.m_name == "wait" );
    DRNTEST::PumpFor( 1200 );
    ASSERT_TRUE( 2 == v.recorders[ 0 ].questions && 2 == v.recorders[ 1 ].questions );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 3 ) && v.WaitForQuestions( 1, 3 ) );
    ASSERT_TRUE( v.recorders[ 0 ].question.m_voteId != second );
    ASSERT_TRUE( v.group[ 0 ].HasMember( lost ) && v.group[ 0 ].IsActive() && v.group[ 1 ].IsActive() );
}

/*-------------------------------------------------------------------------*/

/** The choices have the names of the application, and the one that ends the session is its reason */
void
TestEndByVote( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-end" );
    v.group.sessionSettings.m_leaderElection.m_missingChoices = Choices( "weiter", "raus", "Schluss f\xc3\xbcr heute" );
    REQUIRE_TRUE( v.Start( 3 ) );
    REQUIRE_TRUE( v.TakeAway( 2 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) && v.WaitForQuestions( 1, 1 ) );
    ASSERT_TRUE( Names( v.recorders[ 1 ].question ) == "weiter|raus|Schluss f\xc3\xbcr heute" );
    ASSERT_TRUE( v.Cast( 0, "Schluss f\xc3\xbcr heute" ) );
    ASSERT_TRUE( v.group[ 0 ].IsActive() );
    ASSERT_TRUE( v.Cast( 1, "Schluss f\xc3\xbcr heute" ) );
    for ( UInt32 i=0; i<2; ++i )
    {
        REQUIRE_TRUE( v.WaitForClosed( i ) );
        ASSERT_TRUE( v.IsClosedByVote( i, "Schluss f\xc3\xbcr heute" ) );
        ASSERT_TRUE( 1 == v.recorders[ i ].ended && v.recorders[ i ].result.m_isDecided );
        ASSERT_FALSE( v.Cast( i, "weiter" ) );
    }
}

/*-------------------------------------------------------------------------*/

/** A member that is heard again ends the question about it; who hears it cannot vote to drop it */
void
TestMemberBack( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-back", "lossy-udp" );
    // a link that stands by counts as silent after some of its echoes: the members are asked after that
    v.group.sessionSettings.m_leaderElection.m_askAfterMs = 4000;
    // else the leader reaches it through member 1
    v.group.sessionSettings.m_directLinkRetryMs = 0;
    REQUIRE_TRUE( v.Start( 3 ) );
    UInt32 quiet = v.group[ 2 ].GetLocalPeerId();
    v.group.BlockPair( 0, 2, true );
    v.group.BlockPair( 1, 2, true );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) && v.WaitForQuestions( 1, 1 ) );
    ASSERT_TRUE( v.Cast( 1, "drop" ) );
    v.group.BlockPair( 0, 2, false );
    v.group.BlockPair( 1, 2, false );
    REQUIRE_TRUE( v.WaitForEnded( 0, 1 ) && v.WaitForEnded( 1, 1 ) );
    ASSERT_FALSE( v.recorders[ 0 ].result.m_isDecided );
    ASSERT_FALSE( v.recorders[ 1 ].result.m_isDecided );
    ASSERT_FALSE( v.Cast( 0, "drop" ) );
    DRNTEST::PumpFor( 2000 );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].questions && 1 == v.recorders[ 1 ].questions );
    ASSERT_TRUE( v.group[ 0 ].HasMember( quiet ) && 0 == v.recorders[ 0 ].dropped );

    // the leader does not hear it, member 1 does
    v.group.BlockPair( 0, 2, true );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 2 ) && v.WaitForQuestions( 1, 2 ) );
    ASSERT_TRUE( Names( v.recorders[ 0 ].question ) == "wait|drop|end" );
    ASSERT_TRUE( Names( v.recorders[ 1 ].question ) == "wait|end" );
    ASSERT_FALSE( v.Cast( 1, "drop" ) );
    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    DRNTEST::PumpFor( 1000 );
    ASSERT_TRUE( v.group[ 0 ].HasMember( quiet ) && v.group[ 1 ].HasMember( quiet ) );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].ended && 1 == v.recorders[ 1 ].ended );
}

/*-------------------------------------------------------------------------*/

/** When one more member goes missing the question is another one: a drop names exactly who it takes */
void
TestSecondMissing( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-second" );
    REQUIRE_TRUE( v.Start( 5 ) );
    UInt32 a = v.group[ 4 ].GetLocalPeerId();
    UInt32 b = v.group[ 3 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 4 ) );
    for ( UInt32 i=0; i<4; ++i )
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
    UInt32 first = v.recorders[ 0 ].question.m_voteId;
    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 1, "drop" ) );
    DRNTEST::PumpFor( 200 );

    REQUIRE_TRUE( v.TakeAway( 3 ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForQuestions( i, 2 ) );
        const DRN::CDRNMemberVoteInfo& question = v.recorders[ i ].question;
        REQUIRE_TRUE( 2 == question.m_missing.size() );
        ASSERT_TRUE( question.m_missing[ 0 ].m_peerId == b && question.m_missing[ 1 ].m_peerId == a );
        ASSERT_TRUE( 3 == question.m_votesNeeded && question.m_voteId != first );
        ASSERT_TRUE( 1 == v.recorders[ i ].ended && !v.recorders[ i ].result.m_isDecided );
        ASSERT_TRUE( v.group[ i ].HasMember( a ) && v.group[ i ].HasMember( b ) );
    }
    ASSERT_FALSE( v.group[ 0 ].CastMemberVote( first, "drop" ) );
    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 1, "drop" ) );
    DRNTEST::PumpFor( 200 );
    ASSERT_TRUE( v.group[ 0 ].HasMember( a ) );     // the votes of the question before do not count
    ASSERT_TRUE( v.Cast( 2, "drop" ) );
    REQUIRE_TRUE( v.WaitUntilSettled( 3 ) );
    for ( UInt32 i=0; i<3; ++i )
        ASSERT_TRUE( !v.group[ i ].HasMember( a ) && !v.group[ i ].HasMember( b ) );
    ASSERT_TRUE( v.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** With half of the members gone no majority is possible: undecidedChoice is carried out, or it waits without end */
void
TestNoMajority( DRN::TDRNTopology topology, bool hasUndecidedChoice )
{GUCEF_TRACE;

    CVotes v( topology, "vote-undecided" );
    v.group.sessionSettings.m_leaderElection.m_askAgainMs = 1500;
    v.group.sessionSettings.m_leaderElection.m_undecidedAfterMs = 3000;
    if ( hasUndecidedChoice )
        v.group.sessionSettings.m_leaderElection.m_undecidedChoice = "end";
    REQUIRE_TRUE( v.Start( 4 ) );
    REQUIRE_TRUE( v.TakeAway( 2 ) );
    REQUIRE_TRUE( v.TakeAway( 3 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) && v.WaitForQuestions( 1, 1 ) );
    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 1, "drop" ) );
    if ( hasUndecidedChoice )
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            REQUIRE_TRUE( v.WaitForClosed( i ) );
            ASSERT_TRUE( v.IsClosedByVote( i, "end" ) );
        }
        return;
    }
    DRNTEST::PumpFor( 5000 );
    for ( UInt32 i=0; i<2; ++i )
    {
        ASSERT_TRUE( v.group[ i ].IsActive() && 4 == v.group[ i ].GetMemberCount() );
        ASSERT_TRUE( 0 == v.recorders[ i ].ended && 0 == v.recorders[ i ].dropped );
    }
}

/*-------------------------------------------------------------------------*/

/** Of two members the one that leads is asked, its own vote suffices, and going on alone is not among the choices */
void
TestTwoAskLeader( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-two-ask" );
    v.group.sessionSettings.m_leaderElection.m_askAgainMs = 1500;
    REQUIRE_TRUE( v.Start( 2 ) );
    UInt32 other = v.group[ 1 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 1 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) );
    ASSERT_TRUE( Names( v.recorders[ 0 ].question ) == "wait|end" );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].question.m_votesNeeded && 1 == v.recorders[ 0 ].question.m_votesPossible );
    ASSERT_FALSE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 0, "wait" ) );
    REQUIRE_TRUE( v.WaitForEnded( 0, 1 ) );
    ASSERT_TRUE( v.recorders[ 0 ].result.m_isDecided && v.recorders[ 0 ].result.m_choice.m_name == "wait" );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 2 ) );
    ASSERT_TRUE( v.group[ 0 ].HasMember( other ) );
    ASSERT_TRUE( v.Cast( 0, "end" ) );
    REQUIRE_TRUE( v.WaitForClosed( 0 ) );
    ASSERT_TRUE( v.IsClosedByVote( 0, "end" ) );
}

/*-------------------------------------------------------------------------*/

/** ... and so is the one that does not lead, which has nobody to ask it */
void
TestTwoAskMember( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-two-member" );
    REQUIRE_TRUE( v.Start( 2 ) );
    UInt32 host = v.group[ 0 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 0 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 1, 1 ) );
    const DRN::CDRNMemberVoteInfo& question = v.recorders[ 1 ].question;
    ASSERT_TRUE( 0 != ( question.m_voteId & LocalVoteIdFlag ) );
    ASSERT_TRUE( Names( question ) == "wait|end" && 1 == question.m_votesNeeded );
    ASSERT_FALSE( v.Cast( 1, "drop" ) );
    ASSERT_TRUE( v.Cast( 1, "wait" ) );
    DRNTEST::PumpFor( 500 );
    ASSERT_TRUE( 0 == v.recorders[ 1 ].ended && 1 == v.recorders[ 1 ].questions );
    ASSERT_TRUE( v.group[ 1 ].HasMember( host ) && !v.group[ 1 ].IsSequencer() );
    ASSERT_TRUE( v.Cast( 1, "end" ) );
    REQUIRE_TRUE( v.WaitForClosed( 1 ) );
    ASSERT_TRUE( v.IsClosedByVote( 1, "end" ) );
}

/*-------------------------------------------------------------------------*/

/** Two that do not hear each other for a while: both are asked, and both questions end when they do */
void
TestTwoBack( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-two-back", "lossy-udp" );
    REQUIRE_TRUE( v.Start( 2 ) );
    v.group.BlockPair( 0, 1, true );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) && v.WaitForQuestions( 1, 1 ) );
    v.group.BlockPair( 0, 1, false );
    REQUIRE_TRUE( v.WaitForEnded( 0, 1 ) && v.WaitForEnded( 1, 1 ) );
    DRNTEST::PumpFor( 2000 );

    // what the leader asked while nothing came through still reaches the member, and ends there too
    ASSERT_TRUE( 1 == v.recorders[ 0 ].questions && 1 == v.recorders[ 0 ].ended );
    ASSERT_TRUE( v.recorders[ 1 ].questions == v.recorders[ 1 ].ended );
    ASSERT_FALSE( v.recorders[ 0 ].result.m_isDecided );
    ASSERT_FALSE( v.recorders[ 1 ].result.m_isDecided );
    ASSERT_FALSE( v.Cast( 0, "end" ) );
    ASSERT_FALSE( v.Cast( 1, "end" ) );
    ASSERT_TRUE( v.group[ 0 ].IsActive() && v.group[ 1 ].IsActive() );
    ASSERT_TRUE( v.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** With continue the leader that is left goes on alone, without a question */
void
TestContinueLeader( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-continue" );
    v.group.sessionSettings.m_leaderElection.m_twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    REQUIRE_TRUE( v.Start( 2 ) );
    UInt32 other = v.group[ 1 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 1 ) );
    REQUIRE_TRUE( v.WaitUntilMissing( 0, 1 ) );
    DRNTEST::PumpFor( 200 );
    ASSERT_TRUE( v.group[ 0 ].HasMember( other ) );                 // not before askAfterMs
    REQUIRE_TRUE( DRNTEST::PumpUntil( v.recorders[ 0 ].dropped, 1, 15000 ) );
    REQUIRE_TRUE( v.WaitUntilSettled( 1 ) );
    ASSERT_FALSE( v.group[ 0 ].HasMember( other ) );
    DRN::CDRNLeaderRoster roster = v.GetRoster( 0 );
    REQUIRE_TRUE( 1 == roster.m_dropped.size() );
    ASSERT_TRUE( DRN::CDRNDroppedMemberInfo::REASON_ALONE == roster.m_dropped[ 0 ].m_reason && 1 == roster.m_term );
    ASSERT_TRUE( 0 == v.recorders[ 0 ].questions && 0 == v.recorders[ 0 ].changes );
    REQUIRE_TRUE( v.Prepare() );
    ASSERT_TRUE( v.group.Join( 2 ) );
    ASSERT_TRUE( v.WaitUntilSettled( 2 ) );
}

/*-------------------------------------------------------------------------*/

/** With continue the member that is left becomes the leader without an election, and its users take over */
void
TestContinueMember( DRN::TDRNTopology topology, UInt32 readyAfterCalls )
{GUCEF_TRACE;

    CTestDRNCounterUser users[ 3 ];
    CVotes v( topology, "vote-takeover" );
    v.group.sessionSettings.m_leaderElection.m_twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    for ( UInt32 i=0; i<2; ++i )
    {
        REQUIRE_TRUE( v.Prepare() );
        REQUIRE_TRUE( v.group[ i ].AddLeadershipUser( users[ i ] ) );
        REQUIRE_TRUE( 0 == i ? v.group.Host() : v.group.Join( i ) );
    }
    REQUIRE_TRUE( v.WaitUntilSettled( 2 ) );
    UInt32 host = v.group[ 0 ].GetLocalPeerId();
    UInt32 self = v.group[ 1 ].GetLocalPeerId();
    users[ 1 ].ClearCalls();
    users[ 1 ].readyAfterCalls = readyAfterCalls;
    REQUIRE_TRUE( v.TakeAway( 0 ) );

    REQUIRE_TRUE( DRNTEST::PumpUntil( v.recorders[ 1 ].dropped, 1, 20000 ) );
    ASSERT_TRUE( 1 == v.recorders[ 1 ].changes && 0 == v.recorders[ 1 ].failed && 0 == v.recorders[ 1 ].questions );
    const DRN::CDRNLeaderChangeInfo& change = v.recorders[ 1 ].change;
    ASSERT_TRUE( 2 == change.m_term && change.m_oldLeaderPeerId == host && change.m_newLeaderPeerId == self );
    ASSERT_TRUE( change.m_isLocalLeader && !change.m_isPlanned );
    ASSERT_TRUE( v.group[ 1 ].IsSequencer() && 2 == v.group[ 1 ].GetTerm() && !v.group[ 1 ].HasMember( host ) );
    ASSERT_TRUE( users[ 1 ].GetCalls() == "OnMemberMissing|OnLeadershipSuspended|WriteContribution|OnLeadershipTaken|IsReadyToLead|WriteResume|OnLeadershipResumed|OnMemberDropped" );
    ASSERT_TRUE( 1 == users[ 1 ].contributionCount && users[ 1 ].lastPeerId == host );
    DRN::CDRNLeaderRoster roster = v.GetRoster( 1 );
    REQUIRE_TRUE( 1 == roster.m_members.size() && 1 == roster.m_dropped.size() );
    ASSERT_TRUE( DRN::CDRNDroppedMemberInfo::REASON_ALONE == roster.m_dropped[ 0 ].m_reason && 2 == roster.m_term );

    // ids the old leader can have given meanwhile are left out
    REQUIRE_TRUE( v.Prepare() );
    REQUIRE_TRUE( v.group[ 2 ].AddLeadershipUser( users[ 2 ] ) );
    REQUIRE_TRUE( v.group.Join( 2, 1 ) );
    ASSERT_TRUE( v.WaitUntilSettled( 2 ) );
    ASSERT_TRUE( v.group[ 2 ].GetLocalPeerId() > self + 1024 );
    ASSERT_TRUE( v.group.IsDataFlowing() );
}

/*-------------------------------------------------------------------------*/

/** A user that does not get ready: after maxRounds it is as after an election without a result */
void
TestContinueNeverReady( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CTestDRNCounterUser users[ 2 ];
    CVotes v( topology, "vote-not-ready" );
    v.group.sessionSettings.m_leaderElection.m_twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    v.group.sessionSettings.m_leaderElection.m_takeOverTimeoutMs = 200;
    v.group.sessionSettings.m_leaderElection.m_maxRounds = 3;
    for ( UInt32 i=0; i<2; ++i )
    {
        REQUIRE_TRUE( v.Prepare() );
        REQUIRE_TRUE( v.group[ i ].AddLeadershipUser( users[ i ] ) );
        REQUIRE_TRUE( 0 == i ? v.group.Host() : v.group.Join( i ) );
    }
    REQUIRE_TRUE( v.WaitUntilSettled( 2 ) );
    UInt32 host = v.group[ 0 ].GetLocalPeerId();
    users[ 1 ].ClearCalls();
    users[ 1 ].readyAfterCalls = 0xFFFFFFFF;
    REQUIRE_TRUE( v.TakeAway( 0 ) );

    REQUIRE_TRUE( DRNTEST::PumpUntil( v.recorders[ 1 ].failed, 1, 20000 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 1, 1 ) );
    ASSERT_TRUE( 3 == users[ 1 ].GetCallCount( "WriteContribution" ) && 1 == users[ 1 ].GetCallCount( "OnLeadershipSuspended" ) );
    ASSERT_TRUE( 0 == users[ 1 ].GetCallCount( "OnLeadershipResumed" ) );
    ASSERT_TRUE( 0 == v.recorders[ 1 ].changes && 0 == v.recorders[ 1 ].dropped && v.group[ 1 ].HasMember( host ) );
    ASSERT_TRUE( Names( v.recorders[ 1 ].question ) == "wait|end" );
    DRNTEST::PumpFor( 1000 );
    ASSERT_TRUE( 1 == v.recorders[ 1 ].failed && 1 == v.recorders[ 1 ].questions );
    ASSERT_TRUE( v.Cast( 1, "end" ) );
    REQUIRE_TRUE( v.WaitForClosed( 1 ) );
    ASSERT_TRUE( v.IsClosedByVote( 1, "end" ) );
}

/*-------------------------------------------------------------------------*/

/** With continue the application can ask before the one that is left goes on alone */
void
TestContinueAsksFirst( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-ask-first" );
    v.group.sessionSettings.m_leaderElection.m_twoMembers = DRN::CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE;
    v.group.sessionSettings.m_leaderElection.m_askAfterMs = 3000;
    REQUIRE_TRUE( v.Start( 2 ) );
    UInt32 other = v.group[ 1 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 1 ) );
    REQUIRE_TRUE( v.WaitUntilMissing( 0, 1 ) );
    REQUIRE_TRUE( v.group[ 0 ].OpenMemberVote( "go on alone?", Choices( "wait", "go", "" ) ) );
    REQUIRE_TRUE( 1 == v.recorders[ 0 ].questions );
    ASSERT_TRUE( v.recorders[ 0 ].question.m_subject == "go on alone?" && Names( v.recorders[ 0 ].question ) == "wait|go" );
    DRNTEST::PumpFor( 3500 );
    ASSERT_TRUE( v.group[ 0 ].HasMember( other ) );
    ASSERT_TRUE( v.Cast( 0, "wait" ) );
    REQUIRE_TRUE( v.WaitForEnded( 0, 1 ) );
    DRNTEST::PumpFor( 500 );
    ASSERT_TRUE( v.group[ 0 ].HasMember( other ) );

    REQUIRE_TRUE( v.group[ 0 ].OpenMemberVote( "now?", Choices( "wait", "go", "" ) ) );
    ASSERT_TRUE( v.Cast( 0, "go" ) );
    REQUIRE_TRUE( v.WaitUntilSettled( 1 ) );
    ASSERT_FALSE( v.group[ 0 ].HasMember( other ) );
    DRN::CDRNLeaderRoster roster = v.GetRoster( 0 );
    REQUIRE_TRUE( 1 == roster.m_dropped.size() );
    ASSERT_TRUE( DRN::CDRNDroppedMemberInfo::REASON_ALONE == roster.m_dropped[ 0 ].m_reason );
}

/*-------------------------------------------------------------------------*/

/** Questions of the application: who can ask, what is refused, and that the answer is all that happens */
void
TestApplicationQuestion( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-app" );
    REQUIRE_TRUE( v.Start( 3 ) );
    DRN::TDRNMemberVoteChoiceVector maps;
    maps.push_back( TChoice( "desert", TChoice::EFFECT_NONE ) );
    maps.push_back( TChoice( "forest", TChoice::EFFECT_NONE ) );

    ASSERT_FALSE( v.group[ 1 ].OpenMemberVote( "map?", maps ) );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "", maps ) );
    CORE::CString longSubject;
    for ( UInt32 i=0; i<30; ++i )
        longSubject += "0123456789";
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( longSubject, maps ) );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "map?", DRN::TDRNMemberVoteChoiceVector() ) );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "map?", Choices( "same", "same", "" ) ) );
    DRN::TDRNMemberVoteChoiceVector tooMany;
    for ( UInt32 i=0; i<DRN::DRN_MAX_VOTE_CHOICES + 1; ++i )
        tooMany.push_back( TChoice( CORE::UInt32ToString( i ), TChoice::EFFECT_NONE ) );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "map?", tooMany ) );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "map?", Choices( "", "drop", "" ) ) );      // nobody is missing
    ASSERT_FALSE( v.group[ 0 ].CastMemberVote( 1, "desert" ) );
    ASSERT_TRUE( 0 == v.recorders[ 0 ].questions );

    REQUIRE_TRUE( v.group[ 0 ].OpenMemberVote( "map?", maps ) );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "another?", maps ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
        ASSERT_TRUE( v.recorders[ i ].question.m_subject == "map?" && Names( v.recorders[ i ].question ) == "desert|forest" );
        ASSERT_TRUE( v.recorders[ i ].question.m_missing.empty() && 2 == v.recorders[ i ].question.m_votesNeeded );
    }
    ASSERT_TRUE( v.Cast( 1, "desert" ) );
    ASSERT_TRUE( v.Cast( 1, "forest" ) );
    ASSERT_TRUE( v.Cast( 2, "forest" ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForEnded( i, 1 ) );
        ASSERT_TRUE( v.recorders[ i ].result.m_isDecided && v.recorders[ i ].result.m_choice.m_name == "forest" );
        ASSERT_TRUE( v.recorders[ i ].result.m_subject == "map?" );
        ASSERT_TRUE( v.group[ i ].IsActive() && 3 == v.group[ i ].GetMemberCount() );
    }
    REQUIRE_TRUE( v.group[ 0 ].OpenMemberVote( "again?", maps ) );
    ASSERT_TRUE( 2 == v.recorders[ 0 ].questions );
}

/*-------------------------------------------------------------------------*/

/** A question from within the answer to one: the application is told of each where it can answer at once */
class CAutoVoter : public CORE::CObserver
{
    public:

    CAutoVoter( DRN::CDRNSession& session, const CORE::CString& choiceName )
        : CORE::CObserver(), m_session( &session ), m_choiceName( choiceName ) { SubscribeTo( &session ); }
    virtual ~CAutoVoter() { SignalUpcomingObserverDestruction(); }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( DRN::CDRNSession::MemberVoteEvent == eventid )
            m_session->CastMemberVote( static_cast< DRN::CDRNMemberVoteInfoEventData* >( eventdata )->GetData().m_voteId, m_choiceName );
    }

    private:

    DRN::CDRNSession* m_session;
    CORE::CString m_choiceName;
};

/*-------------------------------------------------------------------------*/

/** Every member answers, or leaves, from within the event */
void
TestAnswersFromEvents( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-events" );
    REQUIRE_TRUE( v.Start( 3 ) );
    CAutoVoter a( v.group[ 0 ], "yes" );
    CAutoVoter b( v.group[ 1 ], "yes" );
    CAutoVoter c( v.group[ 2 ], "yes" );
    REQUIRE_TRUE( v.group[ 0 ].OpenMemberVote( "stop?", Choices( "no", "", "yes" ) ) );
    for ( UInt32 i=0; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForClosed( i ) );
        ASSERT_TRUE( v.IsClosedByVote( i, "yes" ) );
    }
}

/*-------------------------------------------------------------------------*/

/** Without a leader the members are asked: no drop, and it stays one question until there is an effect */
void
TestElectionFailed( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-leaderless" );
    v.group.sessionSettings.m_leaderElection.m_askAgainMs = 500;
    REQUIRE_TRUE( v.Start( 3 ) );
    REQUIRE_TRUE( v.TakeAway( 0 ) );
    REQUIRE_TRUE( v.WaitUntilMissing( 1, 1 ) && v.WaitUntilMissing( 2, 1 ) );
    DRNTEST::PumpFor( 1500 );
    ASSERT_TRUE( 0 == v.recorders[ 1 ].questions && 0 == v.recorders[ 2 ].questions );      // the election comes first

    for ( UInt32 i=1; i<3; ++i )
    {
        DRN::CDRNMemberVoteService& service = v.GetService( i );
        MT::CScopeMutex lock( v.group[ i ].GetNode().GetLock() );
        service.OnElectionFailed();
    }
    for ( UInt32 i=1; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
        ASSERT_TRUE( Names( v.recorders[ i ].question ) == "wait|end" );
        ASSERT_TRUE( 2 == v.recorders[ i ].question.m_votesNeeded && 0 != ( v.recorders[ i ].question.m_voteId & LocalVoteIdFlag ) );
    }
    ASSERT_TRUE( v.Cast( 1, "wait" ) );
    ASSERT_TRUE( v.Cast( 2, "wait" ) );
    DRNTEST::PumpFor( 1500 );
    ASSERT_TRUE( 0 == v.recorders[ 1 ].ended && 1 == v.recorders[ 1 ].questions && 1 == v.recorders[ 2 ].questions );
    ASSERT_TRUE( v.Cast( 1, "end" ) );
    ASSERT_TRUE( v.Cast( 2, "end" ) );
    for ( UInt32 i=1; i<3; ++i )
    {
        REQUIRE_TRUE( v.WaitForClosed( i ) );
        ASSERT_TRUE( v.IsClosedByVote( i, "end" ) );
    }
}

/*-------------------------------------------------------------------------*/

/** The leader asks the next question only when so many say they hold no result of the last that they could decide */
void
TestConfirmation( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-confirm" );
    v.group.sessionSettings.m_leaderElection.m_askAgainMs = 1500;
    REQUIRE_TRUE( v.Start( 4 ) );
    REQUIRE_TRUE( v.TakeAway( 3 ) );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 1 ) && v.WaitForQuestions( 1, 1 ) && v.WaitForQuestions( 2, 1 ) );
    DRN::CIDRNSessionPart* first = v.Deafen( 1 );
    DRN::CIDRNSessionPart* second = v.Deafen( 2 );
    REQUIRE_TRUE( v.WaitForEnded( 0, 1 ) );
    DRNTEST::PumpFor( 3000 );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].questions );
    ASSERT_FALSE( v.group[ 0 ].OpenMemberVote( "mine?", Choices( "yes", "", "" ) ) );
    v.Hear( 1, first );
    DRNTEST::PumpFor( 3000 );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].questions );     // two of four do not suffice
    v.Hear( 2, second );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 2 ) && v.WaitForQuestions( 1, 2 ) && v.WaitForQuestions( 2, 2 ) );
}

/*-------------------------------------------------------------------------*/

/** Members that leave while the end of a question waits to be confirmed: a majority of those there are is enough */
void
TestConfirmationAfterLeaving( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-confirm-left" );
    v.group.sessionSettings.m_leaderElection.m_askAgainMs = 1500;
    REQUIRE_TRUE( v.Start( 5 ) );
    REQUIRE_TRUE( v.TakeAway( 4 ) );
    for ( UInt32 i=0; i<4; ++i )
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
    ASSERT_TRUE( 3 == v.recorders[ 0 ].question.m_votesNeeded );
    v.Deafen( 1 );
    v.Deafen( 2 );
    DRN::CIDRNSessionPart* third = v.Deafen( 3 );
    REQUIRE_TRUE( v.WaitForEnded( 0, 1 ) );

    // three voters are left, one of them missing: the three that the question took can never confirm it
    v.group[ 1 ].Leave();
    v.group[ 2 ].Leave();
    REQUIRE_TRUE( v.WaitUntilSettled( 3 ) );
    DRNTEST::PumpFor( 2500 );
    ASSERT_TRUE( 1 == v.recorders[ 0 ].questions );
    v.Hear( 3, third );
    REQUIRE_TRUE( v.WaitForQuestions( 0, 2 ) );
    ASSERT_TRUE( 2 == v.recorders[ 0 ].question.m_votesNeeded );
    ASSERT_TRUE( v.Cast( 0, "wait" ) );
}

/*-------------------------------------------------------------------------*/

/** A decision holds under the next leader, which carries out what the last one did not */
void
TestChangeOfLeader( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-new-leader" );
    REQUIRE_TRUE( v.Start( 5 ) );
    UInt32 lost = v.group[ 4 ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 4 ) );
    for ( UInt32 i=0; i<4; ++i )
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
    UInt32 first = v.recorders[ 1 ].question.m_voteId;

    // a question that is open ends with the leader, the next one asks
    REQUIRE_TRUE( v.group.driver.ChangeLeader( v.group[ 1 ] ) );
    for ( UInt32 i=0; i<4; ++i )
    {
        REQUIRE_TRUE( v.WaitForQuestions( i, 2 ) );
        ASSERT_TRUE( v.recorders[ i ].question.m_voteId != first );
        ASSERT_TRUE( 1 == v.recorders[ i ].ended && !v.recorders[ i ].result.m_isDecided );
    }
    ASSERT_TRUE( v.recorders[ 0 ].question.m_voteId == v.recorders[ 1 ].question.m_voteId );
    ASSERT_FALSE( v.group[ 0 ].CastMemberVote( first, "drop" ) );

    // the leader does not come to hear of the votes
    DRN::CIDRNSessionPart* deaf = v.Deafen( 1 );
    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 2, "drop" ) );
    ASSERT_TRUE( v.Cast( 3, "drop" ) );
    REQUIRE_TRUE( v.WaitForEnded( 0, 2 ) && v.WaitForEnded( 2, 2 ) && v.WaitForEnded( 3, 2 ) );
    DRNTEST::PumpFor( 300 );
    ASSERT_TRUE( v.group[ 0 ].HasMember( lost ) );
    REQUIRE_TRUE( v.group.driver.ChangeLeader( v.group[ 2 ] ) );
    REQUIRE_TRUE( v.WaitUntilSettled( 4 ) );
    for ( UInt32 i=0; i<4; ++i )
        ASSERT_FALSE( v.group[ i ].HasMember( lost ) );
    v.Hear( 1, deaf );
}

/*-------------------------------------------------------------------------*/

/** A member that missed the votes ends on the word of the leader, or of so many others that they could decide */
void
TestMissedVotes( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-missed" );
    REQUIRE_TRUE( v.Start( 5 ) );
    UInt32 peers[ 5 ];
    for ( UInt32 i=0; i<5; ++i )
        peers[ i ] = v.group[ i ].GetLocalPeerId();
    REQUIRE_TRUE( v.group[ 0 ].OpenMemberVote( "stop?", Choices( "no", "", "yes" ) ) );
    for ( UInt32 i=0; i<5; ++i )
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );

    DRN::CDRNMemberVoteResult result;
    result.m_voteId = v.recorders[ 0 ].question.m_voteId;
    result.m_subject = "stop?";
    result.m_isDecided = true;
    result.m_choice = TChoice( "yes", TChoice::EFFECT_END_SESSION );
    result.m_votesNeeded = 3;
    for ( UInt32 i=0; i<3; ++i )
        result.m_votes.push_back( MakeCast( result.m_voteId, peers[ i ], 1 ) );

    ASSERT_TRUE( v.GiveResult( 4, peers[ 1 ], result ) );
    ASSERT_TRUE( v.GiveResult( 4, peers[ 1 ], result ) );       // one voice, however often
    ASSERT_TRUE( v.GiveResult( 4, peers[ 2 ], result ) );
    ASSERT_TRUE( v.group[ 4 ].IsActive() && 0 == v.recorders[ 4 ].ended );
    ASSERT_TRUE( v.GiveResult( 4, peers[ 3 ], result ) );
    ASSERT_TRUE( v.IsClosedByVote( 4, "yes" ) );

    ASSERT_TRUE( v.GiveResult( 3, peers[ 0 ], result ) );
    ASSERT_TRUE( v.IsClosedByVote( 3, "yes" ) );
}

/*-------------------------------------------------------------------------*/

/** Nothing that comes from the network ends a session, drops a member or counts twice unless it is what it says */
void
TestHostileInput( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-hostile" );
    REQUIRE_TRUE( v.Start( 4 ) );
    UInt32 peers[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
        peers[ i ] = v.group[ i ].GetLocalPeerId();
    REQUIRE_TRUE( v.TakeAway( 3 ) );
    for ( UInt32 i=0; i<3; ++i )
        REQUIRE_TRUE( v.WaitForQuestions( i, 1 ) );
    UInt32 voteId = v.recorders[ 0 ].question.m_voteId;

    // questions: only the leader's, and only sound ones
    DRN::CDRNMemberVoteInfo question;
    question.m_voteId = voteId + 100;
    question.m_choices = Choices( "wait", "drop", "end" );
    question.m_votesNeeded = 3;
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 2 ], question ) );
    ASSERT_FALSE( v.GiveQuestion( 1, 4000, question ) );
    ASSERT_FALSE( v.GiveQuestion( 0, peers[ 1 ], question ) );
    DRN::CDRNMemberVoteInfo bad( question );
    bad.m_voteId = 0;
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 0 ], bad ) );
    bad = question;
    bad.m_voteId |= LocalVoteIdFlag;
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 0 ], bad ) );
    bad = question;
    bad.m_votesNeeded = 0;
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 0 ], bad ) );
    bad = question;
    bad.m_choices.clear();
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 0 ], bad ) );
    bad.m_choices = Choices( "same", "same", "" );
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 0 ], bad ) );
    bad.m_choices = Choices( "", "", "end" );
    bad.m_choices[ 0 ].m_name = "";
    ASSERT_FALSE( v.GiveQuestion( 1, peers[ 0 ], bad ) );
    ASSERT_TRUE( 1 == v.recorders[ 1 ].questions );

    // votes: in the sender's own name, for a voter, for a choice there is
    ASSERT_FALSE( v.GiveCast( 0, peers[ 2 ], voteId, peers[ 1 ], 2 ) );
    ASSERT_FALSE( v.GiveCast( 0, 4000, voteId, 4000, 2 ) );
    ASSERT_FALSE( v.GiveCast( 0, 0xFFFFFFFF, voteId, 0xFFFFFFFF, 2 ) );
    ASSERT_FALSE( v.GiveCast( 0, peers[ 2 ], 0, peers[ 2 ], 2 ) );
    ASSERT_FALSE( v.GiveCast( 0, peers[ 2 ], voteId, peers[ 2 ], 3 ) );
    ASSERT_FALSE( v.GiveCast( 0, peers[ 2 ], voteId, peers[ 2 ], DRN::DRN_MAX_VOTE_CHOICES ) );
    ASSERT_TRUE( v.GiveCast( 0, peers[ 2 ], voteId + 7, peers[ 2 ], 2 ) );     // kept for a question to come
    ASSERT_TRUE( v.GiveCast( 0, peers[ 2 ], voteId, peers[ 2 ], 0xFFFFFFFF ) );
    ASSERT_TRUE( 0 == v.recorders[ 0 ].progressed );

    // ends: a member cannot end a question, nor the session, by saying so
    DRN::CDRNMemberVoteResult result;
    result.m_voteId = voteId;
    ASSERT_FALSE( v.GiveResult( 1, peers[ 2 ], result ) );
    ASSERT_FALSE( v.GiveResult( 0, peers[ 2 ], result ) );
    result.m_isDecided = true;
    result.m_choice = TChoice( "end", TChoice::EFFECT_END_SESSION );
    result.m_votesNeeded = 1;
    result.m_votes.push_back( MakeCast( voteId, peers[ 2 ], 2 ) );
    ASSERT_FALSE( v.GiveResult( 1, peers[ 2 ], result ) );                      // one vote is no majority
    ASSERT_FALSE( v.GiveResult( 1, peers[ 0 ], result ) );                      // not even from the leader
    result.m_votes.push_back( MakeCast( voteId, peers[ 2 ], 2 ) );
    result.m_votes.push_back( MakeCast( voteId, peers[ 2 ], 2 ) );
    ASSERT_FALSE( v.GiveResult( 1, peers[ 0 ], result ) );                      // one voter three times
    result.m_votes[ 1 ] = MakeCast( voteId, 4000, 2 );
    result.m_votes[ 2 ] = MakeCast( voteId, 4001, 2 );
    ASSERT_FALSE( v.GiveResult( 1, peers[ 0 ], result ) );                      // who have no vote
    result.m_votes[ 1 ] = MakeCast( voteId + 1, peers[ 0 ], 2 );
    result.m_votes[ 2 ] = MakeCast( voteId, peers[ 1 ], 2 );
    ASSERT_FALSE( v.GiveResult( 1, peers[ 0 ], result ) );                      // a vote of another question
    result.m_votes[ 1 ] = MakeCast( voteId, peers[ 0 ], 2 );
    result.m_choice = TChoice( "wait", TChoice::EFFECT_END_SESSION );
    ASSERT_FALSE( v.GiveResult( 1, peers[ 0 ], result ) );                      // not the choice that was voted for
    result.m_choice = TChoice( "", TChoice::EFFECT_END_SESSION );
    ASSERT_FALSE( v.GiveResult( 1, peers[ 0 ], result ) );
    result.m_choice = TChoice( "end", TChoice::EFFECT_END_SESSION );
    ASSERT_TRUE( v.GiveResult( 1, peers[ 2 ], result ) );                       // the word of one, told often
    ASSERT_TRUE( v.GiveResult( 1, peers[ 2 ], result ) );
    ASSERT_TRUE( v.GiveResult( 1, 4000, result ) );                             // the word of nobody
    ASSERT_TRUE( v.group[ 1 ].IsActive() && 0 == v.recorders[ 1 ].ended );

    // cut off anywhere, or of no kind there is
    CORE::CDynamicBuffer buffers[ 3 ];
    UInt32 sizes[ 3 ];
    {
        DRN::CDRNWireWriter writer( buffers[ 0 ] );
        writer.WriteUInt8( 0 );
        question.Write( writer );
        sizes[ 0 ] = writer.GetOffset();
    }
    {
        DRN::CDRNWireWriter writer( buffers[ 1 ] );
        writer.WriteUInt8( 1 );
        result.Write( writer );
        sizes[ 1 ] = writer.GetOffset();
    }
    {
        DRN::CDRNWireWriter writer( buffers[ 2 ] );
        MakeCast( voteId, peers[ 0 ], 2 ).Write( writer );
        sizes[ 2 ] = writer.GetOffset();
    }
    for ( UInt32 size=0; size<sizes[ 0 ]; ++size )
        ASSERT_FALSE( v.Give( 1, peers[ 0 ], DRN::DRN_SESSION_MEMBER_VOTE, buffers[ 0 ], size ) );
    for ( UInt32 size=0; size<sizes[ 1 ]; ++size )
        ASSERT_FALSE( v.Give( 1, peers[ 0 ], DRN::DRN_SESSION_MEMBER_VOTE, buffers[ 1 ], size ) );
    for ( UInt32 size=0; size<sizes[ 2 ]; ++size )
        ASSERT_FALSE( v.Give( 1, peers[ 0 ], DRN::DRN_SESSION_MEMBER_VOTE_CAST, buffers[ 2 ], size ) );
    CORE::CDynamicBuffer junk;
    DRN::CDRNWireWriter junkWriter( junk );
    for ( UInt32 i=0; i<64; ++i )
        junkWriter.WriteUInt8( 0xFF );
    ASSERT_FALSE( v.Give( 1, peers[ 0 ], DRN::DRN_SESSION_MEMBER_VOTE, junk, 64 ) );
    ASSERT_FALSE( v.Give( 1, peers[ 0 ], DRN::DRN_SESSION_MEMBER_VOTE_CAST, junk, 64 ) );
    ASSERT_FALSE( v.Give( 1, peers[ 0 ], DRN::DRN_SESSION_ROSTER, buffers[ 2 ], sizes[ 2 ] ) );

    for ( UInt32 i=0; i<3; ++i )
        ASSERT_TRUE( v.group[ i ].IsActive() && v.group[ i ].HasMember( peers[ 3 ] ) && 0 == v.recorders[ i ].ended );

    // and it all works as before
    ASSERT_TRUE( v.Cast( 0, "drop" ) );
    ASSERT_TRUE( v.Cast( 1, "drop" ) );
    ASSERT_TRUE( v.Cast( 2, "drop" ) );
    REQUIRE_TRUE( v.WaitUntilSettled( 3 ) );
    for ( UInt32 i=0; i<3; ++i )
        ASSERT_FALSE( v.group[ i ].HasMember( peers[ 3 ] ) );
}

/*-------------------------------------------------------------------------*/

/** A member cannot speak in the name of another one, also not of one that is lost, by handing a message over as if it passed it on */
void
TestForgedForward( DRN::TDRNTopology topology, bool isLost )
{GUCEF_TRACE;

    CVotes v( topology, "vote-forged" );
    REQUIRE_TRUE( v.Start( 4 ) );
    UInt32 peers[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
        peers[ i ] = v.group[ i ].GetLocalPeerId();
    if ( isLost )
    {
        REQUIRE_TRUE( v.TakeAway( 0 ) );
        REQUIRE_TRUE( v.WaitUntilMissing( 1, 1 ) );
    }

    DRN::CDRNMemberVoteResult result;
    result.m_voteId = 0x10001;
    result.m_isDecided = true;
    result.m_choice = TChoice( "end", TChoice::EFFECT_END_SESSION );
    result.m_votesNeeded = 3;
    for ( UInt32 i=0; i<3; ++i )
        result.m_votes.push_back( MakeCast( result.m_voteId, peers[ i ], 2 ) );
    CORE::CDynamicBuffer body;
    DRN::CDRNWireWriter bodyWriter( body );
    bodyWriter.WriteUInt8( 1 );
    result.Write( bodyWriter );

    // member 2 says to member 1 that this comes from the leader
    CORE::CDynamicBuffer forwarded;
    DRN::CDRNWireWriter writer( forwarded );
    writer.WriteVarUInt32( peers[ 0 ] );
    writer.WriteVarUInt32( peers[ 1 ] );
    writer.WriteUInt32( 12345 );
    writer.WriteVarUInt32( 1 );
    writer.WriteVarUInt32( DRN::DRN_SESSION_MEMBER_VOTE );
    writer.WriteSizedBytes( body.GetConstBufferPtr(), bodyWriter.GetOffset() );

    // without a proof, and with the one it can make: that of itself
    const UInt32 messageSize = writer.GetOffset();
    for ( UInt32 i=0; i<2; ++i )
    {
        CORE::CDynamicBuffer proof;
        if ( 1 == i )
        {
            MT::CScopeMutex lock( v.group[ 2 ].GetNode().GetLock() );
            TAccess::GetMeshLinks( v.group[ 2 ] ).GetForwardProof( peers[ 1 ], forwarded.GetConstBufferPtr(), messageSize, proof );
            REQUIRE_TRUE( proof.GetDataSize() > 0 );
            writer.WriteSizedBytes( proof.GetConstBufferPtr(), proof.GetDataSize() );
        }
        forwarded.SetDataSize( writer.GetOffset() );
        REQUIRE_TRUE( TAccess::SendPartMessage( v.group[ 2 ], peers[ 1 ], DRN::DRN_SESSION_FORWARDED, forwarded ) );
        DRNTEST::PumpFor( 500 );
        ASSERT_TRUE( v.group[ 1 ].IsActive() && 0 == v.recorders[ 1 ].ended );
    }
}

/*-------------------------------------------------------------------------*/

/** Several leaders gave a pair new tickets that only one of the two got: what others pass on between them is still proven */
void
TestForwardAfterMissedTickets( DRN::TDRNTopology topology )
{GUCEF_TRACE;

    CVotes v( topology, "vote-tickets" );
    REQUIRE_TRUE( v.Start( 4 ) );
    const UInt32 peer1 = v.group[ 1 ].GetLocalPeerId();
    const UInt32 peer2 = v.group[ 2 ].GetLocalPeerId();
    const char message[] = "a message";
    CORE::CDynamicBuffer proof;
    for ( UInt32 i=0; i<5; ++i )
    {
        if ( 0 < i )
        {
            UInt8 ticket[ DRN::DRN_MESH_TICKET_SIZE ];
            memset( ticket, (int) i, sizeof( ticket ) );
            CORE::CDynamicBuffer added;
            DRN::CDRNWireWriter writer( added );
            writer.WriteVarUInt32( peer1 );
            writer.WriteString( v.group[ 1 ].GetNode().GetSettings().m_nodeId );
            writer.WriteString( "" );
            writer.WriteSizedBytes( ticket, sizeof( ticket ) );
            added.SetDataSize( writer.GetOffset() );
            TAccess::HandleSessionMessage( v.group[ 2 ], 0, DRN::DRN_SESSION_MEMBER_ADDED, added );
        }
        {
            MT::CScopeMutex lock( v.group[ 2 ].GetNode().GetLock() );
            TAccess::GetMeshLinks( v.group[ 2 ] ).GetForwardProof( peer1, message, sizeof( message ), proof );
        }
        REQUIRE_TRUE( proof.GetDataSize() > 0 );
        MT::CScopeMutex lock( v.group[ 1 ].GetNode().GetLock() );
        const DRN::CDRNMeshLinks& links = TAccess::GetMeshLinks( v.group[ 1 ] );
        ASSERT_TRUE( links.IsForwardProofOf( peer2, message, sizeof( message ), static_cast< const UInt8* >( proof.GetConstBufferPtr() ), proof.GetDataSize() ) );
        ASSERT_FALSE( links.IsForwardProofOf( peer2, message, sizeof( message ) - 1, static_cast< const UInt8* >( proof.GetConstBufferPtr() ), proof.GetDataSize() ) );
    }
}

/*-------------------------------------------------------------------------*/

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNMemberVoteTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.MemberVote" );

    GUCEF_TESTFW_TESTCASE( "Majorities" )
    try
    {
        TestMajorities();
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Casts" )
    try
    {
        TestCasts();
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DropByVoteClientServer" )
    try
    {
        TestDropByVote( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "DropByVotePeerToPeer" )
    try
    {
        TestDropByVote( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "AskedAgainClientServer" )
    try
    {
        TestAskedAgain( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "AskedAgainPeerToPeer" )
    try
    {
        TestAskedAgain( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EndByVoteClientServer" )
    try
    {
        TestEndByVote( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EndByVotePeerToPeer" )
    try
    {
        TestEndByVote( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "MemberBackClientServer" )
    try
    {
        TestMemberBack( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "MemberBackPeerToPeer" )
    try
    {
        TestMemberBack( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "SecondMissingClientServer" )
    try
    {
        TestSecondMissing( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "SecondMissingPeerToPeer" )
    try
    {
        TestSecondMissing( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TwoAskLeaderClientServer" )
    try
    {
        TestTwoAskLeader( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "TwoAskLeaderPeerToPeer" )
    try
    {
        TestTwoAskLeader( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "TwoAskMemberClientServer" )
    try
    {
        TestTwoAskMember( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TwoAskMemberPeerToPeer" )
    try
    {
        TestTwoAskMember( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "TwoBackClientServer" )
    try
    {
        TestTwoBack( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "TwoBackPeerToPeer" )
    try
    {
        TestTwoBack( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContinueLeaderClientServer" )
    try
    {
        TestContinueLeader( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueLeaderPeerToPeer" )
    try
    {
        TestContinueLeader( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueNeverReadyClientServer" )
    try
    {
        TestContinueNeverReady( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueNeverReadyPeerToPeer" )
    try
    {
        TestContinueNeverReady( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueAsksFirstClientServer" )
    try
    {
        TestContinueAsksFirst( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueAsksFirstPeerToPeer" )
    try
    {
        TestContinueAsksFirst( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ApplicationQuestionClientServer" )
    try
    {
        TestApplicationQuestion( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ApplicationQuestionPeerToPeer" )
    try
    {
        TestApplicationQuestion( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnswersFromEventsClientServer" )
    try
    {
        TestAnswersFromEvents( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnswersFromEventsPeerToPeer" )
    try
    {
        TestAnswersFromEvents( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ElectionFailedClientServer" )
    try
    {
        TestElectionFailed( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ElectionFailedPeerToPeer" )
    try
    {
        TestElectionFailed( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ConfirmationClientServer" )
    try
    {
        TestConfirmation( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ConfirmationPeerToPeer" )
    try
    {
        TestConfirmation( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ConfirmationAfterLeavingClientServer" )
    try
    {
        TestConfirmationAfterLeaving( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ConfirmationAfterLeavingPeerToPeer" )
    try
    {
        TestConfirmationAfterLeaving( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChangeOfLeaderClientServer" )
    try
    {
        TestChangeOfLeader( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChangeOfLeaderPeerToPeer" )
    try
    {
        TestChangeOfLeader( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MissedVotesClientServer" )
    try
    {
        TestMissedVotes( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MissedVotesPeerToPeer" )
    try
    {
        TestMissedVotes( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HostileInputClientServer" )
    try
    {
        TestHostileInput( Topologies[ 0 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HostileInputPeerToPeer" )
    try
    {
        TestHostileInput( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "UndecidedChoiceClientServer" )
    try
    {
        TestNoMajority( Topologies[ 0 ], true );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "WaitWithoutEndClientServer" )
    try
    {
        TestNoMajority( Topologies[ 0 ], false );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueMemberClientServer" )
    try
    {
        TestContinueMember( Topologies[ 0 ], 0 );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueMemberReadyLaterClientServer" )
    try
    {
        TestContinueMember( Topologies[ 0 ], 20 );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "UndecidedChoicePeerToPeer" )
    try
    {
        TestNoMajority( Topologies[ 1 ], true );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "WaitWithoutEndPeerToPeer" )
    try
    {
        TestNoMajority( Topologies[ 1 ], false );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ContinueMemberPeerToPeer" )
    try
    {
        TestContinueMember( Topologies[ 1 ], 0 );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ContinueMemberReadyLaterPeerToPeer" )
    try
    {
        TestContinueMember( Topologies[ 1 ], 20 );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ForgedForwardClientServer" )
    try
    {
        TestForgedForward( Topologies[ 0 ], false );
        TestForgedForward( Topologies[ 0 ], true );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "ForgedForwardPeerToPeer" )
    try
    {
        TestForgedForward( Topologies[ 1 ], false );
        TestForgedForward( Topologies[ 1 ], true );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ForwardAfterMissedTickets" )
    try
    {
        TestForwardAfterMissedTickets( Topologies[ 0 ] );
        TestForwardAfterMissedTickets( Topologies[ 1 ] );
    }
    catch ( ... ) { ERRORHERE; }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
