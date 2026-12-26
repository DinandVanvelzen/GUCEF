/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSERVICE_H
#include "gucefDRN_CDRNLeaderService.h"
#define GUCEF_DRN_CDRNLEADERSERVICE_H
#endif /* GUCEF_DRN_CDRNLEADERSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#include "gucefDRN_CDRNLeadershipUsers.h"
#define GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPUSERS_H ? */

#ifndef GUCEF_DRN_CDRNROSTERSERVICE_H
#include "gucefDRN_CDRNRosterService.h"
#define GUCEF_DRN_CDRNROSTERSERVICE_H
#endif /* GUCEF_DRN_CDRNROSTERSERVICE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#include "gucefDRN_CDRNLeaderChangeInfo.h"
#define GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#endif /* GUCEF_DRN_CDRNLEADERCHANGEINFO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERTAKEOVERACK_H
#include "gucefDRN_CDRNLeaderTakeOverAck.h"
#define GUCEF_DRN_CDRNLEADERTAKEOVERACK_H
#endif /* GUCEF_DRN_CDRNLEADERTAKEOVERACK_H ? */

#include "gucefDRN_CDRNMemberVoteService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The most a tick adds to the time in which this node worked */
static const UInt64 MaxWorkPerTickUs = 250000;

/** A question, a vote and the end of a question go again in case a link lost them */
static const UInt64 ResendUs = 2000000;

/** The first byte of MEMBER_VOTE */
static const UInt8 MessageQuestion = 0;
static const UInt8 MessageResult = 1;

/** The longest subject CDRNMemberVoteInfo::Read() takes */
static const UInt32 MaxSubjectBytes = 256;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNMemberVoteService::CDRNMemberVoteService( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_term( 0 )
    , m_workTime( 0 )
    , m_lastTick( 0 )
    , m_missingFor()
    , m_vote()
    , m_isOpen( false )
    , m_isLocal( false )
    , m_hasOwnVote( false )
    , m_ownChoice( 0 )
    , m_openedAt( 0 )
    , m_resendAt( 0 )
    , m_askedMissing()
    , m_askedVoters()
    , m_reportedMissing()
    , m_reportedVersion( 0 )
    , m_voteCounter( 0 )
    , m_earlyCasts()
    , m_assertions()
    , m_endedVoteId( 0 )
    , m_endedResult()
    , m_closingVoteId( 0 )
    , m_closingResult()
    , m_closingMissing()
    , m_confirmed()
    , m_closingResendAt( 0 )
    , m_nextAskAt( 0 )
    , m_lastAsked()
    , m_isElectionFailed( false )
    , m_noMajorityTime( 0 )
    , m_toDrop()
    , m_isDropGiven( false )
    , m_holdAloneUntil( 0 )
    , m_isTakingOver( false )
    , m_isTaken( false )
    , m_isAloneFailed( false )
    , m_oldLeaderPeerId( 0 )
    , m_takeOverRounds( 0 )
    , m_takeOverDeadline( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMemberVoteService::~CDRNMemberVoteService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnPartReset( void )
{GUCEF_TRACE;

    m_term = 0;
    m_workTime = 0;
    m_lastTick = 0;
    m_missingFor.clear();
    m_isOpen = false;
    m_isLocal = false;
    m_hasOwnVote = false;
    m_ownChoice = 0;
    m_openedAt = 0;
    m_resendAt = 0;
    m_askedMissing.clear();
    m_askedVoters.clear();
    m_reportedMissing.clear();
    m_reportedVersion = 0;
    m_voteCounter = 0;
    m_earlyCasts.clear();
    m_assertions.clear();
    m_endedVoteId = 0;
    m_endedResult = CDRNMemberVoteResult();
    m_closingVoteId = 0;
    m_closingResult = CDRNMemberVoteResult();
    m_closingMissing.clear();
    m_confirmed.clear();
    m_closingResendAt = 0;
    m_nextAskAt = 0;
    m_lastAsked.clear();
    m_isElectionFailed = false;
    m_noMajorityTime = 0;
    m_toDrop.clear();
    m_isDropGiven = false;
    m_holdAloneUntil = 0;
    m_isTakingOver = false;
    m_isTaken = false;
    m_isAloneFailed = false;
    m_oldLeaderPeerId = 0;
    m_takeOverRounds = 0;
    m_takeOverDeadline = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnPartTick( UInt64 nodeNow )
{GUCEF_TRACE;

    UInt64 elapsed = 0;
    if ( 0 != m_lastTick && nodeNow > m_lastTick )
        elapsed = nodeNow - m_lastTick < MaxWorkPerTickUs ? nodeNow - m_lastTick : MaxWorkPerTickUs;
    m_lastTick = nodeNow;
    m_workTime += elapsed;

    if ( 0 == GetRoster().m_version )
        return;
    SyncTerm();
    TrackMissing( elapsed );
    if ( m_isTakingOver )
    {
        ContinueTakeOver();
        return;
    }

    // who is told of a step can leave the session, which ends all of this
    if ( m_isOpen && m_vote.IsDecided() )
        Decide();
    if ( m_session->IsElectionOn() )
        CarryOutDrop();
    if ( m_session->IsElectionOn() )
        CheckUndecided( elapsed );
    if ( m_session->IsElectionOn() )
        CheckTwoMembers();
    if ( !m_session->IsElectionOn() || m_isTakingOver )
        return;
    UpkeepQuestion();
    CheckClosed();
    if ( 0 != m_closingVoteId && m_session->IsSequencer() && m_workTime >= m_closingResendAt )
    {
        m_closingResendAt = m_workTime + ResendUs;
        SendResult( 0, m_closingResult );
    }
    AskWithoutLeader();
    AskAboutMissing();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( 0 == GetRoster().m_version )
        return false;
    SyncTerm();
    if ( DRN_SESSION_MEMBER_VOTE_CAST == opcode )
        return OnCast( fromPeerId, reader );
    if ( DRN_SESSION_MEMBER_VOTE != opcode )
        return false;
    UInt8 kind = 0;
    if ( !reader.ReadUInt8( kind ) )
        return false;
    if ( MessageQuestion == kind )
        return OnQuestion( fromPeerId, reader );
    return MessageResult == kind && OnResult( fromPeerId, reader );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnMemberRemoved( UInt32 peerId, UInt32 /* reason */ )
{GUCEF_TRACE;

    m_missingFor.erase( peerId );
    m_earlyCasts.erase( peerId );
    m_assertions.erase( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnMemberLinkUp( UInt32 peerId )
{GUCEF_TRACE;

    // what a link that closed may have lost
    if ( m_isOpen )
    {
        if ( !m_isLocal && m_session->IsSequencer() )
            SendQuestion( peerId );
        if ( m_hasOwnVote )
            SendCast( peerId, m_vote.GetQuestion().m_voteId, m_ownChoice );
    }
    if ( 0 != m_closingVoteId && m_session->IsSequencer() )
        SendResult( peerId, m_closingResult );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::Contains( const TDRNPeerIdVector& peerIds, UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<peerIds.size(); ++i )
    {
        if ( peerIds[ i ] == peerId )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsOffering( const TDRNMemberVoteChoiceVector& choices, CDRNMemberVoteChoice::TEffect effect )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<choices.size(); ++i )
    {
        if ( choices[ i ].m_effect == effect )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::AreChoicesValid( const TDRNMemberVoteChoiceVector& choices )
{GUCEF_TRACE;

    if ( choices.empty() || choices.size() > DRN_MAX_VOTE_CHOICES )
        return false;
    for ( UInt32 i=0; i<choices.size(); ++i )
    {
        const CDRNMemberVoteChoice& choice = choices[ i ];
        if ( choice.m_name.IsNULLOrEmpty() || choice.m_name.ByteSize() > DRN_MAX_LEADERSHIP_NAME + 1 || choice.m_effect > CDRNMemberVoteChoice::EFFECT_END_SESSION )
            return false;
        for ( UInt32 n=0; n<i; ++n )
        {
            if ( choices[ n ].m_name == choice.m_name )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::WithoutDrop( const TDRNMemberVoteChoiceVector& choices, TDRNMemberVoteChoiceVector& remaining )
{GUCEF_TRACE;

    remaining.clear();
    for ( UInt32 i=0; i<choices.size(); ++i )
    {
        if ( CDRNMemberVoteChoice::EFFECT_DROP_MISSING != choices[ i ].m_effect )
            remaining.push_back( choices[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderRoster&
CDRNMemberVoteService::GetRoster( void ) const
{GUCEF_TRACE;

    return m_session->m_rosterService->GetRoster();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::HasVote( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNLeaderRosterMember* member = GetRoster().FindMember( peerId );
    return GUCEF_NULL != member && member->m_hasVote;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::GetRosterVoters( TDRNPeerIdVector& voters ) const
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    voters.clear();
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        if ( roster.m_members[ i ].m_hasVote )
            voters.push_back( roster.m_members[ i ].m_peerId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::GetMissingPeers( TDRNPeerIdVector& peerIds ) const
{GUCEF_TRACE;

    peerIds.clear();
    for ( TMissingTimeMap::const_iterator i=m_missingFor.begin(); i!=m_missingFor.end(); ++i )
        peerIds.push_back( (*i).first );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::GetLostVoter( const TDRNPeerIdVector& missing, UInt32& peerId ) const
{GUCEF_TRACE;

    TDRNPeerIdVector voters;
    GetRosterVoters( voters );
    if ( 2 != voters.size() || Contains( missing, voters[ 0 ] ) == Contains( missing, voters[ 1 ] ) )
        return false;
    peerId = Contains( missing, voters[ 0 ] ) ? voters[ 0 ] : voters[ 1 ];
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNMemberVoteService::GetVotesNeeded( const TDRNPeerIdVector& missing ) const
{GUCEF_TRACE;

    // of two members the one that is left is never a majority: its own vote suffices
    UInt32 lost = 0;
    return GetLostVoter( missing, lost ) ? 1 : GetRoster().GetVoterMajority();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsReachable( UInt32 peerId ) const
{GUCEF_TRACE;

    if ( m_session->m_rosterService->IsHeard( peerId ) )
        return true;
    // over the leader, which passes messages on, by its word
    if ( m_session->IsSequencer() || !m_session->m_rosterService->IsHeard( m_session->m_sequencerPeerId ) )
        return false;
    // a leader without a quorum changes no roster, but it asks
    const CDRNLeaderRosterMember* member = GetRoster().FindMember( peerId );
    return GUCEF_NULL != member && !member->m_isMissing && !Contains( m_reportedMissing, peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsMajorityPossible( void ) const
{GUCEF_TRACE;

    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    TDRNPeerIdVector voters;
    GetRosterVoters( voters );
    UInt32 reachable = 0;
    for ( UInt32 i=0; i<voters.size(); ++i )
    {
        if ( IsReachable( voters[ i ] ) )
            ++reachable;
    }
    return reachable >= GetVotesNeeded( missing );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsDropPossibleHere( void ) const
{GUCEF_TRACE;

    // nobody is dropped who can be reached
    for ( UInt32 i=0; i<m_askedMissing.size(); ++i )
    {
        if ( m_session->m_rosterService->IsHeard( m_askedMissing[ i ] ) )
            return false;
    }
    return !m_askedMissing.empty();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsBusy( void ) const
{GUCEF_TRACE;

    return m_session->m_leaderService->IsElecting() || m_session->m_leadershipUsers->IsSuspended();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsMissingLongEnough( UInt32 peerId ) const
{GUCEF_TRACE;

    TMissingTimeMap::const_iterator found = m_missingFor.find( peerId );
    return m_missingFor.end() != found && (*found).second >= (UInt64) m_session->m_settings.m_leaderElection.m_askAfterMs * 1000;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::SyncTerm( void )
{GUCEF_TRACE;

    UInt32 term = GetRoster().m_term;
    if ( term == m_term )
        return;
    bool isFirst = 0 == m_term;
    m_term = term;
    if ( isFirst )
        return;

    // another leader: what the one before asked ends, the new one asks anew
    m_isElectionFailed = false;
    m_isAloneFailed = false;
    m_isTakingOver = false;
    m_closingVoteId = 0;
    m_assertions.clear();
    m_nextAskAt = 0;
    m_lastAsked.clear();
    m_isDropGiven = false;
    if ( m_isOpen )
    {
        if ( !m_isLocal && m_session->IsSequencer() )
            CloseUndecided();
        else
            Withdraw();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::TrackMissing( UInt64 elapsed )
{GUCEF_TRACE;

    TDRNMissingMemberInfoVector missing;
    m_session->m_rosterService->GetMissing( missing );
    UInt64 silentBefore = (UInt64) m_session->m_settings.m_leaderElection.m_suspectAfterMs;
    TMissingTimeMap missingFor;
    for ( UInt32 i=0; i<missing.size(); ++i )
    {
        TMissingTimeMap::const_iterator found = m_missingFor.find( missing[ i ].m_peerId );
        if ( m_missingFor.end() != found )
            missingFor[ missing[ i ].m_peerId ] = (*found).second + elapsed;
        else
            // it was silent before it counted as missing. A longer time is that of a node that did not work
            missingFor[ missing[ i ].m_peerId ] = ( missing[ i ].m_missingForMs < silentBefore ? missing[ i ].m_missingForMs : silentBefore ) * 1000;
    }
    m_missingFor.swap( missingFor );

    // the word of the leader holds until a member is heard here or a later roster says that it is there
    const CDRNLeaderRoster& roster = GetRoster();
    for ( UInt32 i=0; i<m_reportedMissing.size(); )
    {
        const CDRNLeaderRosterMember* member = roster.FindMember( m_reportedMissing[ i ] );
        if ( GUCEF_NULL == member || m_session->m_rosterService->IsHeard( m_reportedMissing[ i ] ) ||
             ( roster.m_version > m_reportedVersion && !member->m_isMissing ) )
            m_reportedMissing.erase( m_reportedMissing.begin() + i );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNMemberVoteService::NextVoteId( void )
{GUCEF_TRACE;

    // the term keeps the ids of the leaders apart
    if ( 0 == ( ++m_voteCounter & 0xFFFF ) )
        ++m_voteCounter;
    return ( ( m_term & 0x7FFF ) << 16 ) | ( m_voteCounter & 0xFFFF );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::GetQuestionHere( CDRNMemberVoteInfo& info ) const
{GUCEF_TRACE;

    info = m_vote.GetQuestion();
    if ( !IsDropPossibleHere() )
    {
        TDRNMemberVoteChoiceVector choices;
        WithoutDrop( info.m_choices, choices );
        info.m_choices.swap( choices );
    }
    info.m_votesPossible = 0;
    for ( UInt32 i=0; i<m_askedVoters.size(); ++i )
    {
        if ( m_vote.IsVoter( m_askedVoters[ i ] ) && IsReachable( m_askedVoters[ i ] ) )
            ++info.m_votesPossible;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::StartQuestion( const CDRNMemberVoteInfo& question, bool isLocal )
{GUCEF_TRACE;

    m_askedMissing.clear();
    for ( UInt32 i=0; i<question.m_missing.size(); ++i )
        m_askedMissing.push_back( question.m_missing[ i ].m_peerId );
    GetRosterVoters( m_askedVoters );
    TDRNPeerIdVector voters( m_askedVoters );
    UInt32 lost = 0;
    if ( GetLostVoter( m_askedMissing, lost ) )
    {
        for ( UInt32 i=0; i<voters.size(); ++i )
        {
            if ( voters[ i ] == lost )
            {
                voters.erase( voters.begin() + i );
                break;
            }
        }
    }
    m_vote.Begin( question, voters );
    m_isOpen = true;
    m_isLocal = isLocal;
    m_hasOwnVote = false;
    m_openedAt = m_workTime;
    m_resendAt = m_workTime + ResendUs;

    // votes that came before the question did
    bool hasVotes = false;
    for ( TCastMap::iterator i=m_earlyCasts.begin(); i!=m_earlyCasts.end(); )
    {
        if ( (*i).second.m_voteId != question.m_voteId )
        {
            ++i;
            continue;
        }
        hasVotes = m_vote.Cast( (*i).second ) || hasVotes;
        m_earlyCasts.erase( i++ );
    }

    if ( !isLocal && m_session->IsSequencer() )
        SendQuestion( 0 );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNMemberVoteService: Question " << question.m_voteId << " to the members, " << m_vote.GetQuestion().m_votesNeeded << " votes decide" );
    CDRNMemberVoteInfoEventData eventData;
    GetQuestionHere( eventData.GetData() );
    m_session->Emit( CDRNSession::MemberVoteEvent, &eventData );
    if ( hasVotes && m_isOpen )
        EmitProgress();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::Open( const CORE::CString& subject, const TDRNMemberVoteChoiceVector& choices )
{GUCEF_TRACE;

    if ( 0 == GetRoster().m_version )
        return false;
    SyncTerm();
    if ( !m_session->IsSequencer() || m_isOpen || 0 != m_closingVoteId || m_isTakingOver || IsBusy() ||
         subject.IsNULLOrEmpty() || subject.ByteSize() > MaxSubjectBytes + 1 || !AreChoicesValid( choices ) )
        return false;

    CDRNMemberVoteInfo question;
    m_session->m_rosterService->GetMissing( question.m_missing );
    TDRNPeerIdVector missing;
    for ( UInt32 i=0; i<question.m_missing.size(); ++i )
        missing.push_back( question.m_missing[ i ].m_peerId );
    UInt32 lost = 0;
    if ( missing.empty() || ( GetLostVoter( missing, lost ) && CDRNLeaderElectionSettings::TWOMEMBERS_ASK == GetRoster().m_twoMembers ) )
        WithoutDrop( choices, question.m_choices );
    else
        question.m_choices = choices;
    if ( question.m_choices.empty() )
        return false;
    question.m_voteId = NextVoteId();
    question.m_subject = subject;
    question.m_votesNeeded = GetVotesNeeded( missing );
    StartQuestion( question, false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::AskAboutMissing( void )
{GUCEF_TRACE;

    if ( !m_session->IsSequencer() || m_isOpen || 0 != m_closingVoteId || !m_toDrop.empty() || m_missingFor.empty() || IsBusy() )
        return;

    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    bool isDue = false;
    for ( UInt32 i=0; i<missing.size() && !isDue; ++i )
        isDue = IsMissingLongEnough( missing[ i ] ) && ( m_workTime >= m_nextAskAt || !Contains( m_lastAsked, missing[ i ] ) );
    if ( !isDue )
        return;

    const CDRNLeaderRoster& roster = GetRoster();
    CDRNMemberVoteInfo question;
    UInt32 lost = 0;
    if ( GetLostVoter( missing, lost ) )
    {
        // with continue the one that is left does not ask, it goes on
        if ( CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE == roster.m_twoMembers )
            return;
        WithoutDrop( roster.m_choices, question.m_choices );
    }
    else
        question.m_choices = roster.m_choices;
    if ( !AreChoicesValid( question.m_choices ) )
        return;
    m_session->m_rosterService->GetMissing( question.m_missing );
    question.m_voteId = NextVoteId();
    question.m_votesNeeded = GetVotesNeeded( missing );
    StartQuestion( question, false );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::AskWithoutLeader( void )
{GUCEF_TRACE;

    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    if ( m_isOpen )
        return;
    const CDRNLeaderRoster& roster = GetRoster();
    UInt32 voteId = LocalVoteIdFlag | ( m_term & ~LocalVoteIdFlag );
    if ( !m_isElectionFailed )
    {
        // the other one of two members leads and is not heard: no election can begin, nobody else asks
        UInt32 lost = 0;
        if ( m_session->IsSequencer() || CDRNLeaderElectionSettings::TWOMEMBERS_ASK != roster.m_twoMembers ||
             !GetLostVoter( missing, lost ) || lost != m_session->m_sequencerPeerId || !HasVote( m_session->m_localPeerId ) ||
             !IsMissingLongEnough( lost ) || m_session->m_rosterService->HasQuorum() || m_session->m_leaderService->IsElecting() )
            return;
    }

    CDRNMemberVoteInfo question;
    WithoutDrop( roster.m_choices, question.m_choices );
    if ( !AreChoicesValid( question.m_choices ) )
        return;
    m_session->m_rosterService->GetMissing( question.m_missing );
    question.m_voteId = voteId;
    question.m_votesNeeded = GetVotesNeeded( missing );
    StartQuestion( question, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::OnElectionFailed( void )
{GUCEF_TRACE;

    if ( 0 == GetRoster().m_version )
        return;
    SyncTerm();
    m_isElectionFailed = true;
    if ( m_isOpen && !m_isLocal )
        Withdraw();
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::Cast( UInt32 voteId, const CORE::CString& choiceName )
{GUCEF_TRACE;

    if ( 0 == GetRoster().m_version )
        return false;
    SyncTerm();
    if ( !m_isOpen || voteId != m_vote.GetQuestion().m_voteId )
        return false;

    const TDRNMemberVoteChoiceVector& choices = m_vote.GetQuestion().m_choices;
    CDRNMemberVoteCast cast;
    cast.m_voteId = voteId;
    cast.m_peerId = m_session->m_localPeerId;
    cast.m_choice = 0;
    while ( cast.m_choice < choices.size() && choices[ cast.m_choice ].m_name != choiceName )
        ++cast.m_choice;
    if ( cast.m_choice >= choices.size() || ( CDRNMemberVoteChoice::EFFECT_DROP_MISSING == choices[ cast.m_choice ].m_effect && !IsDropPossibleHere() ) )
        return false;
    UInt32 before = 0;
    bool hadVoted = m_vote.GetVoteOf( cast.m_peerId, before );
    if ( !m_vote.Cast( cast ) )
        return false;
    m_hasOwnVote = true;
    m_ownChoice = cast.m_choice;
    if ( !hadVoted || before != cast.m_choice )
    {
        // the next tick carries out what this decides
        SendCast( 0, voteId, cast.m_choice );
        EmitProgress();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::UpkeepQuestion( void )
{GUCEF_TRACE;

    if ( !m_isOpen )
        return;
    const CDRNMemberVoteInfo& question = m_vote.GetQuestion();
    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    if ( m_isLocal )
    {
        // of two members: the other one is heard again, or there is a leader after all
        if ( !m_isElectionFailed && ( m_session->IsSequencer() || !Contains( missing, m_session->m_sequencerPeerId ) ) )
        {
            Withdraw();
            return;
        }
    }
    else
    if ( m_session->IsSequencer() )
    {
        // a drop names exactly who is missing, and the majority is that of the voters there are
        TDRNPeerIdVector voters;
        GetRosterVoters( voters );
        bool isAboutMissing = question.m_subject.IsNULLOrEmpty() || IsOffering( question.m_choices, CDRNMemberVoteChoice::EFFECT_DROP_MISSING );
        // without a possible majority there is nothing to ask again for
        if ( ( isAboutMissing && missing != m_askedMissing ) || voters != m_askedVoters ||
             ( m_workTime - m_openedAt >= (UInt64) m_session->m_settings.m_leaderElection.m_askAgainMs * 1000 && IsMajorityPossible() ) )
        {
            m_nextAskAt = 0;
            CloseUndecided();
            return;
        }
    }

    if ( m_workTime < m_resendAt )
        return;
    m_resendAt = m_workTime + ResendUs;
    if ( !m_isLocal && m_session->IsSequencer() )
    {
        for ( UInt32 i=0; i<m_askedVoters.size(); ++i )
        {
            UInt32 choice = 0;
            if ( m_askedVoters[ i ] != m_session->m_localPeerId && !m_vote.GetVoteOf( m_askedVoters[ i ], choice ) )
                SendQuestion( m_askedVoters[ i ] );
        }
    }
    if ( m_hasOwnVote )
        SendCast( 0, question.m_voteId, m_ownChoice );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::Decide( void )
{GUCEF_TRACE;

    CDRNMemberVoteResult result;
    m_vote.GetResult( result );
    // without a leader a question stays open until there is an effect
    if ( !result.m_isDecided || ( m_isLocal && CDRNMemberVoteChoice::EFFECT_NONE == result.m_choice.m_effect ) )
        return;
    Conclude( result, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::Conclude( const CDRNMemberVoteResult& result, bool isToBeTold )
{GUCEF_TRACE;

    bool wasOpen = m_isOpen && m_vote.GetQuestion().m_voteId == result.m_voteId;
    bool wasClosing = 0 != m_closingVoteId && m_closingVoteId == result.m_voteId;
    TDRNPeerIdVector missing;
    bool offeredDrop = false;
    if ( wasOpen )
    {
        missing = m_askedMissing;
        offeredDrop = IsOffering( m_vote.GetQuestion().m_choices, CDRNMemberVoteChoice::EFFECT_DROP_MISSING );
        m_isOpen = false;
    }
    else
    if ( wasClosing )
        missing = m_closingMissing;
    if ( wasClosing )
        m_closingVoteId = 0;
    m_endedVoteId = result.m_voteId;
    m_endedResult = result;
    if ( isToBeTold )
        SendResult( 0, result );

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNMemberVoteService: The members decided \"" << result.m_choice.m_name << "\" on question " << result.m_voteId );
    if ( CDRNMemberVoteChoice::EFFECT_DROP_MISSING == result.m_choice.m_effect )
    {
        m_toDrop = missing;
        m_isDropGiven = false;
    }
    else
    if ( CDRNMemberVoteChoice::EFFECT_NONE == result.m_choice.m_effect && ( wasOpen || wasClosing ) )
    {
        m_nextAskAt = m_workTime + (UInt64) m_session->m_settings.m_leaderElection.m_askAgainMs * 1000;
        m_lastAsked = missing;
        if ( offeredDrop )
            m_holdAloneUntil = m_nextAskAt;
    }

    CORE::CString choiceName = result.m_choice.m_name;
    bool isEnd = CDRNMemberVoteChoice::EFFECT_END_SESSION == result.m_choice.m_effect;
    EmitEnded( result );
    if ( isEnd )
        m_session->CloseByVote( choiceName );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::Withdraw( void )
{GUCEF_TRACE;

    CDRNMemberVoteResult result;
    m_vote.GetResult( result );
    result.m_isDecided = false;
    result.m_choice = CDRNMemberVoteChoice();
    m_isOpen = false;
    if ( !m_isLocal )
    {
        m_endedVoteId = result.m_voteId;
        m_endedResult = result;
    }
    if ( IsOffering( m_vote.GetQuestion().m_choices, CDRNMemberVoteChoice::EFFECT_DROP_MISSING ) )
        m_holdAloneUntil = m_workTime + (UInt64) m_session->m_settings.m_leaderElection.m_askAgainMs * 1000;
    EmitEnded( result );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::CloseUndecided( void )
{GUCEF_TRACE;

    m_closingVoteId = m_vote.GetQuestion().m_voteId;
    m_closingMissing = m_askedMissing;
    m_lastAsked = m_askedMissing;
    m_confirmed.clear();
    if ( m_vote.IsVoter( m_session->m_localPeerId ) )
        m_confirmed.push_back( m_session->m_localPeerId );
    m_closingResendAt = m_workTime + ResendUs;
    m_vote.GetResult( m_closingResult );
    m_closingResult.m_isDecided = false;
    m_closingResult.m_choice = CDRNMemberVoteChoice();
    SendResult( 0, m_closingResult );
    Withdraw();
    CheckClosed();
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::CheckClosed( void )
{GUCEF_TRACE;

    if ( 0 == m_closingVoteId )
        return;

    // the roster can have lost voters since: a majority of those there are is enough then
    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    UInt32 needed = GetVotesNeeded( missing );
    if ( m_closingResult.m_votesNeeded < needed )
        needed = m_closingResult.m_votesNeeded;
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_confirmed.size(); ++i )
    {
        if ( HasVote( m_confirmed[ i ] ) )
            ++count;
    }
    if ( count >= needed )
        m_closingVoteId = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::CheckUndecided( UInt64 elapsed )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    if ( roster.m_undecidedChoice.IsNULLOrEmpty() || IsMajorityPossible() )
    {
        m_noMajorityTime = 0;
        return;
    }
    m_noMajorityTime += elapsed;
    if ( m_noMajorityTime < (UInt64) m_session->m_settings.m_leaderElection.m_undecidedAfterMs * 1000 )
        return;

    for ( UInt32 i=0; i<roster.m_choices.size(); ++i )
    {
        if ( roster.m_choices[ i ].m_name != roster.m_undecidedChoice || CDRNMemberVoteChoice::EFFECT_END_SESSION != roster.m_choices[ i ].m_effect )
            continue;
        CDRNMemberVoteResult result;
        result.m_voteId = m_isOpen ? m_vote.GetQuestion().m_voteId : LocalVoteIdFlag | ( m_term & ~LocalVoteIdFlag );
        result.m_isDecided = true;
        result.m_choice = roster.m_choices[ i ];
        result.m_votesNeeded = roster.GetVoterMajority();
        m_noMajorityTime = 0;
        // each side does this by itself
        Conclude( result, false );
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::CarryOutDrop( void )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    for ( UInt32 i=0; i<m_toDrop.size(); )
    {
        if ( GUCEF_NULL == roster.FindMember( m_toDrop[ i ] ) )
            m_toDrop.erase( m_toDrop.begin() + i );
        else
            ++i;
    }
    if ( m_toDrop.empty() )
    {
        m_isDropGiven = false;
        return;
    }
    if ( m_isDropGiven )
        return;     // the roster takes it when its quorum is there

    for ( UInt32 i=0; i<m_toDrop.size(); ++i )
    {
        if ( m_session->m_rosterService->IsHeard( m_toDrop[ i ] ) )
        {
            // the decision names who was missing: nobody is dropped who can be reached
            m_toDrop.clear();
            return;
        }
    }
    if ( !m_session->IsSequencer() || IsBusy() )
        return;

    TDRNPeerIdVector peerIds( m_toDrop );
    UInt32 lost = 0;
    CDRNDroppedMemberInfo::TReason reason = CDRNDroppedMemberInfo::REASON_VOTED;
    if ( GetLostVoter( peerIds, lost ) )
    {
        peerIds.clear();
        peerIds.push_back( lost );
        reason = CDRNDroppedMemberInfo::REASON_ALONE;
    }
    // set first: who is told of a drop can come back here
    m_isDropGiven = true;
    if ( !m_session->m_rosterService->DropMembers( peerIds, reason ) )
        m_isDropGiven = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::CheckTwoMembers( void )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    if ( CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE != roster.m_twoMembers || m_isAloneFailed || !m_toDrop.empty() || IsBusy() )
        return;
    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    UInt32 lost = 0;
    if ( !GetLostVoter( missing, lost ) || !IsMissingLongEnough( lost ) )
        return;
    // the application asks first
    if ( m_workTime < m_holdAloneUntil || ( m_isOpen && IsOffering( m_vote.GetQuestion().m_choices, CDRNMemberVoteChoice::EFFECT_DROP_MISSING ) ) )
        return;

    if ( m_session->IsSequencer() )
    {
        m_toDrop.clear();
        m_toDrop.push_back( lost );
        m_isDropGiven = false;
        CarryOutDrop();
    }
    else
    // with a quorum heard there is an election, and its winner drops the other one
    if ( lost == m_session->m_sequencerPeerId && HasVote( m_session->m_localPeerId ) && !m_session->m_rosterService->HasQuorum() )
        StartTakeOver();
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::StartTakeOver( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNMemberVoteService: Going on alone, without the leader" );
    m_isTakingOver = true;
    m_isTaken = false;
    m_oldLeaderPeerId = m_session->m_sequencerPeerId;
    m_takeOverRounds = 0;
    if ( m_isOpen )
        Withdraw();
    if ( !m_isTakingOver )
        return;
    m_session->m_leadershipUsers->Suspend();
    TakeOverRound();
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::TakeOverRound( void )
{GUCEF_TRACE;

    if ( ++m_takeOverRounds > m_session->m_settings.m_leaderElection.m_maxRounds )
    {
        GiveUpTakeOver();
        return;
    }
    m_isTaken = false;
    m_takeOverDeadline = m_workTime + (UInt64) m_session->m_settings.m_leaderElection.m_takeOverTimeoutMs * 1000;

    // the only contribution there is: that of this member
    TDRNLeaderTakeOverAckVector answers( 1 );
    CDRNLeaderTakeOverAck& own = answers[ 0 ];
    if ( !m_session->m_leadershipUsers->WriteContributions( own.m_blocks ) || !m_isTakingOver )
        return;

    if ( !m_session->IsSequencer() )
    {
        CDRNLeaderRoster roster;
        m_session->m_rosterService->BuildRoster( roster );
        ++roster.m_term;
        roster.m_leaderPeerId = m_session->m_localPeerId;
        // the other one may have taken in members that this one does not know: their ids are not given again
        UInt32 step = ( 0 != roster.m_maxMembers && roster.m_maxMembers < DRN_MAX_ROSTER_MEMBERS ? roster.m_maxMembers : DRN_MAX_ROSTER_MEMBERS ) + 1;
        if ( roster.m_nextPeerId < DRN_MAX_PEER_ID - step )
            roster.m_nextPeerId += step;
        m_term = roster.m_term;
        if ( !m_session->BecomeLeader( roster, m_session->GetSessionTime() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNMemberVoteService: This member cannot take over the leadership" );
            m_isAloneFailed = true;
            m_isTakingOver = false;
            return;
        }
    }

    own.m_term = m_term;
    own.m_highestTerm = m_term;
    own.m_rosterVersion = GetRoster().m_version;
    own.m_peerId = m_session->m_localPeerId;
    own.m_isAccepted = true;
    bool isTaken = m_session->m_leadershipUsers->Take( answers );
    if ( m_isTakingOver )
        m_isTaken = isTaken;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::ContinueTakeOver( void )
{GUCEF_TRACE;

    if ( !m_isTaken || !m_session->m_leadershipUsers->AreReady() )
    {
        if ( m_workTime >= m_takeOverDeadline )
            TakeOverRound();
        return;
    }

    TDRNLeadershipBlockVector blocks;
    if ( !m_session->m_leadershipUsers->WriteResumes( blocks ) )
    {
        GiveUpTakeOver();
        return;
    }
    bool goesOn = m_session->m_leadershipUsers->Resume( blocks );
    if ( !m_isTakingOver )
        return;
    m_isTakingOver = false;
    if ( !goesOn )
    {
        m_session->CloseSession( DRN_LEAVE_SESSION_CLOSED, true );
        return;
    }

    CDRNLeaderChangeInfoEventData eventData;
    CDRNLeaderChangeInfo& info = eventData.GetData();
    info.m_term = m_term;
    info.m_oldLeaderPeerId = m_oldLeaderPeerId;
    info.m_newLeaderPeerId = m_session->m_localPeerId;
    info.m_isLocalLeader = true;
    info.m_isPlanned = false;
    m_session->Emit( CDRNSession::LeaderChangedEvent, &eventData );
    if ( !m_session->IsElectionOn() || GUCEF_NULL == GetRoster().FindMember( m_oldLeaderPeerId ) )
        return;
    TDRNPeerIdVector peerIds;
    peerIds.push_back( m_oldLeaderPeerId );
    m_session->m_rosterService->DropMembers( peerIds, CDRNDroppedMemberInfo::REASON_ALONE );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::GiveUpTakeOver( void )
{GUCEF_TRACE;

    // as after an election without a result: the members are asked
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNMemberVoteService: The leadership could not be taken over" );
    m_isTakingOver = false;
    m_isAloneFailed = true;
    m_isElectionFailed = true;
    CORE::TCloneableUInt32 eventData( m_term );
    m_session->Emit( CDRNSession::LeaderElectionFailedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::OnQuestion( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNMemberVoteInfo question;
    if ( m_session->IsSequencer() || fromPeerId != m_session->m_sequencerPeerId || !question.Read( reader ) )
        return false;
    if ( 0 == question.m_voteId || 0 != ( question.m_voteId & LocalVoteIdFlag ) || 0 == question.m_votesNeeded || !AreChoicesValid( question.m_choices ) )
        return false;
    if ( ( m_isOpen && !m_isLocal && m_vote.GetQuestion().m_voteId == question.m_voteId ) || m_endedVoteId == question.m_voteId )
        return true;    // again
    if ( m_isOpen )
        Withdraw();
    if ( !m_session->IsElectionOn() )
        return true;
    m_toDrop.clear();
    m_isDropGiven = false;
    m_reportedMissing.clear();
    for ( UInt32 i=0; i<question.m_missing.size(); ++i )
        m_reportedMissing.push_back( question.m_missing[ i ].m_peerId );
    m_reportedVersion = GetRoster().m_version;
    StartQuestion( question, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::IsResultSound( const CDRNMemberVoteResult& result, UInt32 votesNeeded ) const
{GUCEF_TRACE;

    TDRNMemberVoteChoiceVector choice( 1, result.m_choice );
    if ( !AreChoicesValid( choice ) )
        return false;

    // a voter once, and as many for one place as decide
    TDRNPeerIdVector counted;
    GUCEF::map< UInt32, UInt32 > counts;
    for ( UInt32 i=0; i<result.m_votes.size(); ++i )
    {
        const CDRNMemberVoteCast& vote = result.m_votes[ i ];
        if ( vote.m_voteId != result.m_voteId || Contains( counted, vote.m_peerId ) )
            return false;
        counted.push_back( vote.m_peerId );
        if ( HasVote( vote.m_peerId ) && vote.m_choice < DRN_MAX_VOTE_CHOICES )
            ++counts[ vote.m_choice ];
    }
    bool isAsked = m_isOpen && m_vote.GetQuestion().m_voteId == result.m_voteId;
    for ( GUCEF::map< UInt32, UInt32 >::const_iterator i=counts.begin(); i!=counts.end(); ++i )
    {
        if ( (*i).second < votesNeeded )
            continue;
        if ( !isAsked )
            return true;
        const TDRNMemberVoteChoiceVector& choices = m_vote.GetQuestion().m_choices;
        if ( (*i).first < choices.size() && choices[ (*i).first ].m_name == result.m_choice.m_name && choices[ (*i).first ].m_effect == result.m_choice.m_effect )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::OnResult( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNMemberVoteResult result;
    if ( !result.Read( reader ) || 0 == result.m_voteId )
        return false;
    bool isFromLeader = !m_session->IsSequencer() && fromPeerId == m_session->m_sequencerPeerId && 0 == ( result.m_voteId & LocalVoteIdFlag );

    if ( !result.m_isDecided )
    {
        // only the leader ends a question, and it asks whether it was decided here after all
        if ( !isFromLeader )
            return false;
        if ( m_isOpen && !m_isLocal && m_vote.GetQuestion().m_voteId == result.m_voteId )
        {
            if ( m_vote.IsDecided() )
                Decide();
            else
                Withdraw();
            if ( !m_session->IsElectionOn() )
                return true;
        }
        if ( m_endedVoteId == result.m_voteId && m_endedResult.m_isDecided )
        {
            SendResult( fromPeerId, m_endedResult );
            return true;
        }
        m_endedVoteId = result.m_voteId;
        m_endedResult = result;
        SendCast( fromPeerId, result.m_voteId, NoResultChoice );
        return true;
    }

    if ( m_endedVoteId == result.m_voteId && m_endedResult.m_isDecided )
        return true;    // counted here or told before
    bool isOpen = m_isOpen && m_vote.GetQuestion().m_voteId == result.m_voteId;
    TDRNPeerIdVector missing;
    GetMissingPeers( missing );
    UInt32 votesNeeded = isOpen ? m_vote.GetQuestion().m_votesNeeded : GetVotesNeeded( missing );
    if ( !IsResultSound( result, votesNeeded ) )
        return false;

    if ( !isFromLeader )
    {
        // the word of one member: it counts with that of so many others that they could have decided it
        if ( !HasVote( fromPeerId ) )
            return true;
        for ( UInt32 i=0; i<result.m_votes.size() && isOpen; ++i )
        {
            UInt32 before = 0;
            if ( result.m_votes[ i ].m_peerId == fromPeerId && !m_vote.GetVoteOf( fromPeerId, before ) && m_vote.Cast( result.m_votes[ i ] ) )
                EmitProgress();
        }
        if ( !m_session->IsElectionOn() )
            return true;
        m_assertions[ fromPeerId ] = result;
        UInt32 count = 0;
        for ( TResultMap::const_iterator i=m_assertions.begin(); i!=m_assertions.end(); ++i )
        {
            const CDRNMemberVoteResult& told = (*i).second;
            if ( told.m_voteId == result.m_voteId && told.m_choice.m_name == result.m_choice.m_name && told.m_choice.m_effect == result.m_choice.m_effect && HasVote( (*i).first ) )
                ++count;
        }
        if ( count < votesNeeded )
            return true;
    }

    // who missed votes hears of the end from those that are left
    Conclude( result, !isFromLeader && CDRNMemberVoteChoice::EFFECT_END_SESSION == result.m_choice.m_effect );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteService::OnCast( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNMemberVoteCast cast;
    if ( !cast.Read( reader ) || 0 == cast.m_voteId || cast.m_peerId != fromPeerId )
        return false;

    if ( NoResultChoice == cast.m_choice )
    {
        if ( m_session->IsSequencer() && 0 != m_closingVoteId && cast.m_voteId == m_closingVoteId && HasVote( fromPeerId ) && !Contains( m_confirmed, fromPeerId ) )
        {
            m_confirmed.push_back( fromPeerId );
            CheckClosed();
        }
        return true;
    }
    if ( cast.m_choice >= DRN_MAX_VOTE_CHOICES )
        return false;

    if ( m_isOpen && m_vote.GetQuestion().m_voteId == cast.m_voteId )
    {
        UInt32 before = 0;
        bool hadVoted = m_vote.GetVoteOf( fromPeerId, before );
        if ( !m_vote.Cast( cast ) )
            return false;
        if ( !hadVoted || before != cast.m_choice )
            EmitProgress();
        return true;
    }
    if ( cast.m_voteId != m_endedVoteId )
        m_earlyCasts[ fromPeerId ] = cast;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::Send( UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    if ( 0 == toPeerId )
        m_session->SendPartMessageToAll( opcode, payload );
    else
        m_session->SendPartMessage( toPeerId, opcode, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::SendQuestion( UInt32 toPeerId )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    writer.WriteUInt8( MessageQuestion );
    m_vote.GetQuestion().Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    Send( toPeerId, DRN_SESSION_MEMBER_VOTE, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::SendResult( UInt32 toPeerId, const CDRNMemberVoteResult& result )
{GUCEF_TRACE;

    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    writer.WriteUInt8( MessageResult );
    result.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    Send( toPeerId, DRN_SESSION_MEMBER_VOTE, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::SendCast( UInt32 toPeerId, UInt32 voteId, UInt32 choice )
{GUCEF_TRACE;

    CDRNMemberVoteCast cast;
    cast.m_voteId = voteId;
    cast.m_peerId = m_session->m_localPeerId;
    cast.m_choice = choice;
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    cast.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    Send( toPeerId, DRN_SESSION_MEMBER_VOTE_CAST, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::EmitProgress( void )
{GUCEF_TRACE;

    CDRNMemberVoteResultEventData eventData;
    m_vote.GetResult( eventData.GetData() );
    m_session->Emit( CDRNSession::MemberVoteProgressEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteService::EmitEnded( const CDRNMemberVoteResult& result )
{GUCEF_TRACE;

    CDRNMemberVoteResultEventData eventData( result );
    m_session->Emit( CDRNSession::MemberVoteEndedEvent, &eventData );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
