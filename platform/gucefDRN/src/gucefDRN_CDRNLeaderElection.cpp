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

#include <algorithm>
#include <string.h>

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNINSTANTRUNOFF_H
#include "gucefDRN_CDRNInstantRunoff.h"
#define GUCEF_DRN_CDRNINSTANTRUNOFF_H
#endif /* GUCEF_DRN_CDRNINSTANTRUNOFF_H ? */

#ifndef GUCEF_DRN_CDRNLEADERRANKING_H
#include "gucefDRN_CDRNLeaderRanking.h"
#define GUCEF_DRN_CDRNLEADERRANKING_H
#endif /* GUCEF_DRN_CDRNLEADERRANKING_H ? */

#include "gucefDRN_CDRNLeaderElection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Members that are asked at the same time for the messages of another one */
static const UInt32 MaxParallelFetches = 8;

/** How often a member is asked for the messages of another one */
static const UInt32 MaxFetchCount = 3;

/** Members that are asked for one aggregate */
static const UInt32 MaxAggregateFetches = 3;

/*-------------------------------------------------------------------------*/

static bool
Contains( const TDRNPeerIdVector& peerIds, UInt32 peerId )
{GUCEF_TRACE;

    return std::find( peerIds.begin(), peerIds.end(), peerId ) != peerIds.end();
}

/*-------------------------------------------------------------------------*/

/** Keeps the list in ascending order and without doubles */
static void
AddPeerId( TDRNPeerIdVector& peerIds, UInt32 peerId )
{GUCEF_TRACE;

    TDRNPeerIdVector::iterator place = std::lower_bound( peerIds.begin(), peerIds.end(), peerId );
    if ( place == peerIds.end() || *place != peerId )
        peerIds.insert( place, peerId );
}

/*-------------------------------------------------------------------------*/

template < class T >
static void
Encode( const T& message, CORE::CDynamicBuffer& encoded )
{GUCEF_TRACE;

    CDRNWireWriter writer( encoded );
    message.Write( writer );
    encoded.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

/** Messages are the same when their encoding is */
template < class T >
static bool
IsSame( const T& a, const T& b )
{GUCEF_TRACE;

    CORE::CDynamicBuffer encodedA;
    CORE::CDynamicBuffer encodedB;
    Encode( a, encodedA );
    Encode( b, encodedB );
    return encodedA.GetDataSize() == encodedB.GetDataSize() &&
           0 == memcmp( encodedA.GetConstBufferPtr(), encodedB.GetConstBufferPtr(), encodedA.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

static bool
IsSameReference( const CDRNLeaderViewReference& a, const CDRNLeaderViewReference& b )
{GUCEF_TRACE;

    return a.m_peerId == b.m_peerId && 0 == memcmp( a.m_digest, b.m_digest, sizeof( a.m_digest ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsOpenedBy( const CORE::CString& sessionName, const CDRNLeaderView& view, const CDRNLeaderNumber& number )
{GUCEF_TRACE;

    UInt8 commitment[ DRN_LEADER_DIGEST_SIZE ];
    CDRNLeaderView::MakeCommitment( sessionName, number.m_term, number.m_peerId, number.m_number, number.m_salt, commitment );
    return 0 == memcmp( commitment, view.m_commitment, sizeof( commitment ) );
}

/*-------------------------------------------------------------------------*/

/** For lists in ascending order of peer id, NULL when it is not there */
static const CDRNLeaderView*
FindView( const TDRNLeaderViewVector& views, UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<views.size(); ++i )
    {
        if ( views[ i ].m_peerId == peerId )
            return &views[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static const CDRNLeaderParticipant*
FindParticipant( const TDRNLeaderParticipantVector& participants, UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<participants.size(); ++i )
    {
        if ( participants[ i ].GetPeerId() == peerId )
            return &participants[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::CMember::CMember( void )
    : peerId( 0 )
    , isHeard( false )
    , isCaught( false )
    , hasView( false )
    , hasDirectView( false )
    , hasBallot( false )
    , isBallotDirect( false )
    , hasNumber( false )
    , isNumberDirect( false )
    , isNumberGood( false )
    , isNumberFalse( false )
    , wasComplete( false )
    , hasCheck( false )
    , fetchesServed( 0 )
    , view()
    , viewReference()
    , ballot()
    , number()
    , check()
{GUCEF_TRACE;

    memset( directViewDigest, 0, sizeof( directViewDigest ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::CMember::IsComplete( void ) const
{GUCEF_TRACE;

    return hasView && hasBallot && isNumberGood;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::CFetch::CFetch( void )
    : ofPeerId( 0 )
    , toPeerId( 0 )
    , isAnswered( false )
    , count( 0 )
    , askedMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::COffer::COffer( void )
    : isHere( false )
    , isDirect( false )
    , doesAddUp( false )
    , asked()
    , aggregate()
{GUCEF_TRACE;

    memset( digest, 0, sizeof( digest ) );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::CDRNLeaderElection( void )
    : m_sessionName()
    , m_roster()
    , m_localPeerId( 0 )
    , m_gatherMs( 0 )
    , m_voteTimeoutMs( 0 )
    , m_phase( PHASE_IDLE )
    , m_term( 0 )
    , m_beginMs( 0 )
    , m_phaseMs( 0 )
    , m_newsMs( 0 )
    , m_fetchMs( 0 )
    , m_acceptedMs( 0 )
    , m_witnessMs( 0 )
    , m_isNumbersEnded( false )
    , m_hasAccepted( false )
    , m_hasResult( false )
    , m_isWitnessNeeded( false )
    , m_isWitnessAnswered( false )
    , m_isWitnessGiven( false )
    , m_number( 0 )
    , m_members()
    , m_fetches()
    , m_offers()
    , m_outputs()
    , m_outputsTaken( 0 )
    , m_aggregate()
    , m_checks()
    , m_caught()
    , m_notElectable()
    , m_roundCaught()
{GUCEF_TRACE;

    memset( m_salt, 0, sizeof( m_salt ) );
    memset( m_digest, 0, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::~CDRNLeaderElection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::SetExclusions( const TDRNPeerIdVector& caught, const TDRNPeerIdVector& notElectable )
{GUCEF_TRACE;

    m_caught.clear();
    for ( UInt32 i=0; i<caught.size(); ++i )
        AddPeerId( m_caught, caught[ i ] );
    m_notElectable.clear();
    for ( UInt32 i=0; i<notElectable.size(); ++i )
        AddPeerId( m_notElectable, notElectable[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::GetNextExclusions( TDRNPeerIdVector& caught, TDRNPeerIdVector& notElectable ) const
{GUCEF_TRACE;

    // the lists asked for can be the ones that were set
    TDRNPeerIdVector nextCaught( m_caught );
    TDRNPeerIdVector nextNotElectable( m_notElectable );
    for ( UInt32 i=0; i<m_roundCaught.size(); ++i )
        AddPeerId( nextCaught, m_roundCaught[ i ] );
    for ( UInt32 i=0; i<m_members.size() && m_isNumbersEnded; ++i )
    {
        // who takes part in the aggregate has opened its commitment, also when that did not get here
        const CMember& member = m_members[ i ];
        if ( member.peerId == m_localPeerId )
            continue;
        if ( member.isNumberFalse )
            AddPeerId( nextCaught, member.peerId );
        else
        if ( member.hasView && !member.hasNumber &&
             ( !m_hasResult || GUCEF_NULL == FindParticipant( m_aggregate.m_participants, member.peerId ) ) )
            AddPeerId( nextNotElectable, member.peerId );
    }
    caught = nextCaught;
    notElectable = nextNotElectable;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Begin( const CORE::CString& sessionName            ,
                           const CDRNLeaderElectionSettings& settings  ,
                           UInt32 localPeerId                          ,
                           const CDRNLeaderRoster& roster              ,
                           UInt32 term                                 ,
                           const CDRNLeaderView& ownView               ,
                           UInt32 number                               ,
                           const UInt8* salt                           ,
                           UInt64 nowMs                                )
{GUCEF_TRACE;

    m_sessionName = sessionName;
    m_roster = roster;
    m_localPeerId = localPeerId;
    m_gatherMs = settings.m_gatherMs;
    m_voteTimeoutMs = settings.m_voteTimeoutMs;
    m_term = term;
    m_beginMs = nowMs;
    m_phaseMs = nowMs;
    m_newsMs = nowMs;
    m_fetchMs = 0;
    m_acceptedMs = 0;
    m_witnessMs = 0;
    m_isNumbersEnded = false;
    m_hasAccepted = false;
    m_hasResult = false;
    m_isWitnessNeeded = false;
    m_isWitnessAnswered = false;
    m_isWitnessGiven = false;
    m_number = number;
    memcpy( m_salt, salt, sizeof( m_salt ) );
    memset( m_digest, 0, sizeof( m_digest ) );
    m_fetches.clear();
    m_offers.clear();
    m_outputs.clear();
    m_outputsTaken = 0;
    m_aggregate = CDRNLeaderAggregate();
    m_checks.clear();
    m_roundCaught.clear();

    m_members.clear();
    m_members.resize( roster.m_members.size() );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        CMember& member = m_members[ i ];
        member.peerId = roster.m_members[ i ].m_peerId;
        member.isHeard = member.peerId != localPeerId && Contains( ownView.m_heard, member.peerId );
        member.isCaught = member.peerId != localPeerId && Contains( m_caught, member.peerId );
    }

    m_phase = PHASE_VIEWS;
    CMember* self = FindMember( localPeerId );
    if ( GUCEF_NULL == self )
    {
        Fail( "this member is not in the roster" );
        return;
    }
    if ( 0 == number )
    {
        Fail( "a number is from 1" );
        return;
    }

    CDRNLeaderView view( ownView );
    view.m_term = term;
    view.m_rosterVersion = roster.m_version;
    view.m_peerId = localPeerId;
    view.m_figures.m_peerId = localPeerId;
    view.m_heard.clear();
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( member.isHeard && !member.isCaught && !Contains( m_notElectable, member.peerId ) )
            view.m_heard.push_back( member.peerId );
    }
    CDRNLeaderView::MakeCommitment( sessionName, term, localPeerId, number, m_salt, view.m_commitment );
    SetView( *self, view );
    self->hasDirectView = true;
    view.GetDigest( self->directViewDigest );
    Send( 0, DRN_SESSION_VIEW, view );
    Advance( nowMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader, UInt64 nowMs )
{GUCEF_TRACE;

    if ( PHASE_IDLE == m_phase || fromPeerId == m_localPeerId || GUCEF_NULL == FindMember( fromPeerId ) )
        return false;

    bool isGood = false;
    switch ( opcode )
    {
        case DRN_SESSION_VIEW:
        {
            CDRNLeaderView view;
            isGood = view.Read( reader ) && IsOfThisRound( view.m_term, view.m_rosterVersion ) && OnView( fromPeerId, view );
            break;
        }
        case DRN_SESSION_BALLOT:
        {
            CDRNLeaderBallot ballot;
            isGood = ballot.Read( reader ) && IsOfThisRound( ballot.m_term, ballot.m_rosterVersion ) && OnBallot( fromPeerId, ballot );
            break;
        }
        case DRN_SESSION_NUMBER:
        {
            CDRNLeaderNumber number;
            isGood = number.Read( reader ) && IsOfThisRound( number.m_term, number.m_rosterVersion ) && OnNumber( fromPeerId, number );
            break;
        }
        case DRN_SESSION_FETCH:
        {
            CDRNLeaderFetch fetch;
            return fetch.Read( reader ) && IsOfThisRound( fetch.m_term, fetch.m_rosterVersion ) && OnFetch( fromPeerId, fetch );
        }
        case DRN_SESSION_AGGREGATE:
        {
            CDRNLeaderAggregate aggregate;
            isGood = aggregate.Read( reader ) && IsOfThisRound( aggregate.m_term, aggregate.m_rosterVersion ) && OnAggregate( fromPeerId, aggregate );
            break;
        }
        case DRN_SESSION_CHECK:
        {
            CDRNLeaderCheck check;
            isGood = check.Read( reader ) && IsOfThisRound( check.m_term, check.m_rosterVersion ) && OnCheck( fromPeerId, check );
            break;
        }
        default:
            return false;
    }
    if ( isGood && ( DRN_SESSION_VIEW == opcode || DRN_SESSION_BALLOT == opcode || DRN_SESSION_NUMBER == opcode ) )
        m_newsMs = nowMs;
    Advance( nowMs );
    return isGood;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::OnTime( UInt64 nowMs )
{GUCEF_TRACE;

    Advance( nowMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::TakeOutput( CDRNElectionOutput& output )
{GUCEF_TRACE;

    if ( m_outputsTaken >= m_outputs.size() )
        return false;
    output = m_outputs[ m_outputsTaken++ ];
    if ( m_outputsTaken == m_outputs.size() )
    {
        m_outputs.clear();
        m_outputsTaken = 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::NeedsWitness( void ) const
{GUCEF_TRACE;

    return PHASE_CHECKS == m_phase && m_isWitnessNeeded;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::OnWitnessVote( UInt32 term, const UInt8* digest, bool isGiven, UInt64 nowMs )
{GUCEF_TRACE;

    if ( PHASE_CHECKS != m_phase || term != m_term || !m_hasResult || GUCEF_NULL == digest || !m_roster.IsWitnessCounted() ||
         m_isWitnessAnswered || 0 != memcmp( digest, m_digest, sizeof( m_digest ) ) )
        return;
    m_isWitnessAnswered = true;
    m_isWitnessGiven = isGiven;
    Advance( nowMs );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::TPhase
CDRNLeaderElection::GetPhase( void ) const
{GUCEF_TRACE;

    return m_phase;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderElection::GetTerm( void ) const
{GUCEF_TRACE;

    return m_term;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderElection::GetWinner( void ) const
{GUCEF_TRACE;

    return PHASE_DONE == m_phase ? m_aggregate.m_result.m_winnerPeerId : 0;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderAggregate&
CDRNLeaderElection::GetAggregate( void ) const
{GUCEF_TRACE;

    return m_aggregate;
}

/*-------------------------------------------------------------------------*/

const TDRNLeaderCheckVector&
CDRNLeaderElection::GetChecks( void ) const
{GUCEF_TRACE;

    return m_checks;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::CMember*
CDRNLeaderElection::FindMember( UInt32 peerId )
{GUCEF_TRACE;

    return const_cast< CMember* >( static_cast< const CDRNLeaderElection* >( this )->FindMember( peerId ) );
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderElection::CMember*
CDRNLeaderElection::FindMember( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].peerId == peerId )
            return &m_members[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

template < class T >
void
CDRNLeaderElection::Send( UInt32 toPeerId, UInt32 opcode, const T& message )
{GUCEF_TRACE;

    m_outputs.push_back( CDRNElectionOutput() );
    CDRNElectionOutput& output = m_outputs.back();
    output.m_toPeerId = toPeerId;
    output.m_opcode = opcode;
    Encode( message, output.m_payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Fail( const char* reason )
{GUCEF_TRACE;

    m_phase = PHASE_FAILED;
    m_isWitnessNeeded = false;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderElection: The round of term " << m_term << " has no result: " << reason );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::IsOfThisRound( UInt32 term, UInt32 rosterVersion ) const
{GUCEF_TRACE;

    return term == m_term && rosterVersion == m_roster.m_version;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::IsAsked( UInt32 ofPeerId, UInt32 toPeerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_fetches.size(); ++i )
    {
        if ( m_fetches[ i ].ofPeerId == ofPeerId && m_fetches[ i ].toPeerId == toPeerId )
            return !m_fetches[ i ].isAnswered;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::CheckNumber( CMember& member ) const
{GUCEF_TRACE;

    if ( !member.hasView || !member.hasNumber )
        return;
    member.isNumberGood = IsOpenedBy( m_sessionName, member.view, member.number );
    if ( !member.isNumberGood && member.isNumberDirect && member.hasDirectView &&
         0 == memcmp( member.viewReference.m_digest, member.directViewDigest, sizeof( member.viewReference.m_digest ) ) )
        member.isNumberFalse = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::SetView( CMember& member, const CDRNLeaderView& view ) const
{GUCEF_TRACE;

    member.hasView = true;
    member.view = view;
    member.viewReference = view.GetReference();
    CheckNumber( member );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnView( UInt32 fromPeerId, const CDRNLeaderView& view )
{GUCEF_TRACE;

    CMember* member = FindMember( view.m_peerId );
    if ( GUCEF_NULL == member || view.m_figures.m_peerId != view.m_peerId )
        return false;

    if ( fromPeerId == view.m_peerId )
    {
        UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
        view.GetDigest( digest );
        if ( member->hasDirectView )
            return 0 == memcmp( digest, member->directViewDigest, sizeof( digest ) );
        member->hasDirectView = true;
        memcpy( member->directViewDigest, digest, sizeof( digest ) );
        if ( !member->hasView )
            SetView( *member, view );
        return true;
    }

    // the VIEW is the last message of an answer
    if ( !IsAsked( view.m_peerId, fromPeerId ) )
        return false;
    for ( UInt32 i=0; i<m_fetches.size(); ++i )
    {
        if ( m_fetches[ i ].ofPeerId == view.m_peerId && m_fetches[ i ].toPeerId == fromPeerId )
            m_fetches[ i ].isAnswered = true;
    }
    const CDRNLeaderViewReference* betterView = GetBetterView( *member );
    if ( GUCEF_NULL != betterView ? IsSameReference( *betterView, view.GetReference() ) : !member->hasView )
        SetView( *member, view );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnBallot( UInt32 fromPeerId, const CDRNLeaderBallot& ballot )
{GUCEF_TRACE;

    CMember* member = FindMember( ballot.m_peerId );
    if ( GUCEF_NULL == member )
        return false;

    bool isDirect = fromPeerId == ballot.m_peerId;
    if ( !isDirect && !IsAsked( ballot.m_peerId, fromPeerId ) )
        return false;
    if ( isDirect && member->isBallotDirect )
        return IsSame( ballot, member->ballot );
    if ( isDirect || !member->hasBallot )
    {
        member->hasBallot = true;
        member->isBallotDirect = isDirect;
        member->ballot = ballot;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnNumber( UInt32 fromPeerId, const CDRNLeaderNumber& number )
{GUCEF_TRACE;

    CMember* member = FindMember( number.m_peerId );
    if ( GUCEF_NULL == member || 0 == number.m_number )
        return false;

    bool isDirect = fromPeerId == number.m_peerId;
    if ( !isDirect && !IsAsked( number.m_peerId, fromPeerId ) )
        return false;
    if ( isDirect && member->isNumberDirect )
        return IsSame( number, member->number );

    // only the member itself can open its commitment, whoever passes the number on
    bool isTaken = !member->hasNumber || ( isDirect ? !member->isNumberGood || IsSame( number, member->number )
                                                    : !member->isNumberGood && member->hasView && IsOpenedBy( m_sessionName, member->view, number ) );
    if ( isTaken )
    {
        member->hasNumber = true;
        member->isNumberDirect = isDirect;
        member->number = number;
        CheckNumber( *member );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnFetch( UInt32 fromPeerId, const CDRNLeaderFetch& fetch )
{GUCEF_TRACE;

    // an answer is larger than the question, so a member gets a limited number of them
    CMember* asker = FindMember( fromPeerId );
    if ( fetch.m_peerId != fromPeerId || asker->fetchesServed >= 2 * m_members.size() + MaxParallelFetches )
        return false;
    ++asker->fetchesServed;

    if ( CDRNLeaderFetch::FETCH_AGGREGATE == fetch.m_what )
    {
        const COffer* offer = FindOffer( fetch.m_digest );
        if ( GUCEF_NULL != offer && offer->isHere )
            Send( fromPeerId, DRN_SESSION_AGGREGATE, offer->aggregate );
        return true;
    }

    // of this member only what all members got: the number is not in the member before it is sent
    const CMember* member = FindMember( fetch.m_ofPeerId );
    if ( GUCEF_NULL == member )
        return false;
    if ( member->hasNumber )
        Send( fromPeerId, DRN_SESSION_NUMBER, member->number );
    if ( member->hasBallot )
        Send( fromPeerId, DRN_SESSION_BALLOT, member->ballot );
    if ( member->hasView )
        Send( fromPeerId, DRN_SESSION_VIEW, member->view );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnAggregate( UInt32 fromPeerId, const CDRNLeaderAggregate& aggregate )
{GUCEF_TRACE;

    if ( aggregate.m_peerId == m_localPeerId || GUCEF_NULL == FindMember( aggregate.m_peerId ) )
        return false;

    UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
    aggregate.GetDigest( digest );
    COffer* offer = FindOffer( digest );
    bool isDirect = fromPeerId == aggregate.m_peerId;
    if ( isDirect )
    {
        for ( UInt32 i=0; i<m_offers.size(); ++i )
        {
            if ( m_offers[ i ].isDirect && m_offers[ i ].aggregate.m_peerId == fromPeerId && &m_offers[ i ] != offer )
                return false;
        }
        if ( GUCEF_NULL == offer )
        {
            m_offers.push_back( COffer() );
            offer = &m_offers.back();
            memcpy( offer->digest, digest, sizeof( digest ) );
        }
    }
    else
    if ( GUCEF_NULL == offer || !Contains( offer->asked, fromPeerId ) )
        return false;

    offer->isDirect = offer->isDirect || isDirect;
    if ( !offer->isHere )
    {
        CDRNLeaderCheck check;
        offer->isHere = true;
        offer->aggregate = aggregate;
        offer->doesAddUp = DoesAddUp( aggregate, check );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::OnCheck( UInt32 fromPeerId, const CDRNLeaderCheck& check )
{GUCEF_TRACE;

    CMember* member = FindMember( fromPeerId );
    if ( check.m_peerId != fromPeerId )
        return false;
    if ( member->hasCheck )
        return IsSame( check, member->check );
    member->hasCheck = true;
    member->check = check;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Advance( UInt64 nowMs )
{GUCEF_TRACE;

    // a member that goes through the steps late has less time for them, so that what it sends is not too late for the others
    if ( PHASE_VIEWS == m_phase )
    {
        bool isComplete = true;
        for ( UInt32 i=0; i<m_members.size() && isComplete; ++i )
            isComplete = !m_members[ i ].isHeard || m_members[ i ].isCaught || m_members[ i ].hasView;
        if ( isComplete || nowMs >= m_beginMs + m_gatherMs )
        {
            SendBallot();
            m_phase = PHASE_BALLOTS;
        }
    }
    if ( PHASE_BALLOTS == m_phase )
    {
        bool isComplete = true;
        for ( UInt32 i=0; i<m_members.size() && isComplete; ++i )
            isComplete = !m_members[ i ].hasView || m_members[ i ].isCaught || m_members[ i ].hasBallot;
        if ( isComplete || nowMs >= m_beginMs + 2 * (UInt64) m_gatherMs )
        {
            SendNumber();
            m_phase = PHASE_NUMBERS;
        }
    }
    if ( PHASE_NUMBERS == m_phase && AreNumbersComplete( nowMs ) )
        EndNumbers( nowMs );
    if ( PHASE_CHECKS == m_phase )
        Resolve( nowMs );
    if ( PHASE_CHECKS == m_phase || PHASE_DONE == m_phase )
        Tally( nowMs );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::SendBallot( void )
{GUCEF_TRACE;

    CDRNLeaderBallot ballot;
    ballot.m_term = m_term;
    ballot.m_rosterVersion = m_roster.m_version;
    ballot.m_peerId = m_localPeerId;
    TDRNLeaderFiguresVector figures;
    figures.reserve( m_members.size() );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].hasView )
        {
            figures.push_back( m_members[ i ].view.m_figures );
            ballot.m_views.push_back( m_members[ i ].viewReference );
        }
    }
    TDRNLeaderScoreVector ranking;
    CDRNLeaderRanking::Compute( m_roster, figures, ranking );
    for ( UInt32 i=0; i<ranking.size(); ++i )
        ballot.m_ranking.push_back( ranking[ i ].m_peerId );

    CMember* self = FindMember( m_localPeerId );
    self->hasBallot = true;
    self->isBallotDirect = true;
    self->ballot = ballot;
    Send( 0, DRN_SESSION_BALLOT, ballot );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::SendNumber( void )
{GUCEF_TRACE;

    CDRNLeaderNumber number;
    number.m_term = m_term;
    number.m_rosterVersion = m_roster.m_version;
    number.m_peerId = m_localPeerId;
    number.m_number = m_number;
    memcpy( number.m_salt, m_salt, sizeof( m_salt ) );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].peerId != m_localPeerId && m_members[ i ].hasView && m_members[ i ].hasBallot )
            number.m_held.push_back( m_members[ i ].peerId );
    }

    CMember* self = FindMember( m_localPeerId );
    self->hasNumber = true;
    self->isNumberDirect = true;
    self->number = number;
    CheckNumber( *self );
    Send( 0, DRN_SESSION_NUMBER, number );
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderViewReference*
CDRNLeaderElection::GetBetterView( const CMember& member ) const
{GUCEF_TRACE;

    const CDRNLeaderViewReference* best = GUCEF_NULL;
    UInt32 bestCount = 0;
    UInt32 ownCount = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( !m_members[ i ].hasBallot )
            continue;
        const TDRNLeaderViewReferenceVector& views = m_members[ i ].ballot.m_views;
        for ( UInt32 n=0; n<views.size(); ++n )
        {
            if ( views[ n ].m_peerId != member.peerId )
                continue;
            UInt32 count = 0;
            for ( UInt32 m=0; m<m_members.size(); ++m )
            {
                if ( m_members[ m ].hasBallot && IsViewNamed( m_members[ m ].ballot, member.peerId, &views[ n ] ) )
                    ++count;
            }
            if ( member.hasView && IsSameReference( views[ n ], member.viewReference ) )
                ownCount = count;
            if ( count > bestCount || ( count == bestCount && memcmp( views[ n ].m_digest, best->m_digest, sizeof( best->m_digest ) ) < 0 ) )
            {
                best = &views[ n ];
                bestCount = count;
            }
            break;
        }
    }
    return bestCount > ownCount ? best : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::IsViewNamed( const CDRNLeaderBallot& ballot, UInt32 peerId, const CDRNLeaderViewReference* reference )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ballot.m_views.size(); ++i )
    {
        // a second entry for a member does not count
        if ( ballot.m_views[ i ].m_peerId == peerId )
            return IsSameReference( ballot.m_views[ i ], *reference );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::HasWhatIsMissing( const CMember& holder, const CMember& member, const CDRNLeaderViewReference* betterView )
{GUCEF_TRACE;

    if ( holder.peerId == member.peerId )
        return false;
    if ( GUCEF_NULL != betterView && holder.hasBallot && IsViewNamed( holder.ballot, member.peerId, betterView ) )
        return true;
    return !member.IsComplete() && holder.hasNumber && Contains( holder.number.m_held, member.peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::CanBeFetched( const CMember& member ) const
{GUCEF_TRACE;

    const CDRNLeaderViewReference* betterView = GetBetterView( member );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].peerId != m_localPeerId && HasWhatIsMissing( m_members[ i ], member, betterView ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::FetchMissing( UInt64 nowMs )
{GUCEF_TRACE;

    bool canStillCome = false;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( member.peerId == m_localPeerId || member.isCaught )
            continue;
        const CDRNLeaderViewReference* betterView = GetBetterView( member );
        if ( GUCEF_NULL == betterView && member.IsComplete() )
            continue;

        UInt32 open = 0;
        for ( UInt32 n=0; n<m_fetches.size(); ++n )
        {
            if ( m_fetches[ n ].ofPeerId == member.peerId && !m_fetches[ n ].isAnswered )
                ++open;
        }
        for ( UInt32 n=0; n<m_members.size() && open < MaxParallelFetches; ++n )
        {
            const CMember& holder = m_members[ n ];
            if ( holder.peerId == m_localPeerId || !HasWhatIsMissing( holder, member, betterView ) )
                continue;
            UInt32 place = 0;
            while ( place < m_fetches.size() && ( m_fetches[ place ].ofPeerId != member.peerId || m_fetches[ place ].toPeerId != holder.peerId ) )
                ++place;
            if ( place == m_fetches.size() )
            {
                m_fetches.push_back( CFetch() );
                m_fetches[ place ].ofPeerId = member.peerId;
                m_fetches[ place ].toPeerId = holder.peerId;
            }
            else
            if ( !m_fetches[ place ].isAnswered || m_fetches[ place ].count >= MaxFetchCount || nowMs < m_fetches[ place ].askedMs + m_voteTimeoutMs / 4 )
                continue;
            m_fetches[ place ].isAnswered = false;
            m_fetches[ place ].askedMs = nowMs;
            ++m_fetches[ place ].count;
            CDRNLeaderFetch fetch;
            fetch.m_term = m_term;
            fetch.m_rosterVersion = m_roster.m_version;
            fetch.m_peerId = m_localPeerId;
            fetch.m_what = CDRNLeaderFetch::FETCH_MEMBER;
            fetch.m_ofPeerId = member.peerId;
            Send( holder.peerId, DRN_SESSION_FETCH, fetch );
            ++open;
        }
        canStillCome = canStillCome || open > 0;
    }
    return canStillCome;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::AreNumbersComplete( UInt64 nowMs )
{GUCEF_TRACE;

    // an aggregator that has all this member could have knows more than this member
    for ( UInt32 i=0; i<m_offers.size(); ++i )
    {
        if ( m_offers[ i ].doesAddUp && IsOfferInOrder( m_offers[ i ] ) && !Contains( m_caught, m_offers[ i ].aggregate.m_peerId ) &&
             IsCovering( m_offers[ i ].aggregate, false ) )
            return true;
    }

    bool isTimeUp = nowMs >= m_beginMs + 3 * (UInt64) m_gatherMs;
    bool isAllHere = true;
    bool isFetchTime = nowMs >= m_newsMs + m_voteTimeoutMs / 4;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( member.hasView && member.hasBallot && !member.hasNumber && !member.isCaught )
        {
            isAllHere = false;
            // waiting is of no use when others have it, and asking is of none when nobody does
            isFetchTime = isFetchTime && CanBeFetched( member );
        }
    }
    if ( !isAllHere && !isFetchTime && !isTimeUp )
        return false;

    if ( !FetchMissing( nowMs ) )
        return isAllHere || isTimeUp;
    if ( 0 == m_fetchMs )
        m_fetchMs = nowMs;
    return ( isAllHere || isTimeUp ) && nowMs >= m_fetchMs + m_voteTimeoutMs / 2;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::EndNumbers( UInt64 nowMs )
{GUCEF_TRACE;

    m_isNumbersEnded = true;
    m_phase = PHASE_CHECKS;
    m_phaseMs = nowMs;
    for ( UInt32 i=0; i<m_members.size(); ++i )
        m_members[ i ].wasComplete = m_members[ i ].IsComplete();
    if ( GUCEF_NULL == ChooseOffer( nowMs ) && GetAggregator() == m_localPeerId )
        SendAggregate( nowMs );
}

/*-------------------------------------------------------------------------*/

/** What decides who aggregates: the number, turned by the sum of all numbers, which nobody knows when it draws */
static UInt32
GetLot( UInt32 number, UInt64 sumOfNumbers )
{GUCEF_TRACE;

    return (UInt32) ( ( number + sumOfNumbers ) & 0xFFFFFFFF );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderElection::GetAggregator( void ) const
{GUCEF_TRACE;

    UInt64 sum = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].wasComplete && !m_members[ i ].isCaught )
            sum += m_members[ i ].number.m_number;
    }
    UInt32 aggregator = 0;
    UInt32 highest = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( !m_members[ i ].wasComplete || m_members[ i ].isCaught )
            continue;
        UInt32 lot = GetLot( m_members[ i ].number.m_number, sum );
        if ( 0 == aggregator || lot > highest )
        {
            aggregator = m_members[ i ].peerId;
            highest = lot;
        }
    }
    return aggregator;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderElection::GetAggregator( const TDRNLeaderParticipantVector& participants )
{GUCEF_TRACE;

    UInt64 sum = 0;
    for ( UInt32 i=0; i<participants.size(); ++i )
        sum += participants[ i ].m_number.m_number;
    UInt32 aggregator = 0;
    UInt32 highest = 0;
    for ( UInt32 i=0; i<participants.size(); ++i )
    {
        UInt32 lot = GetLot( participants[ i ].m_number.m_number, sum );
        if ( 0 == aggregator || lot > highest )
        {
            aggregator = participants[ i ].GetPeerId();
            highest = lot;
        }
    }
    return aggregator;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::SendAggregate( UInt64 nowMs )
{GUCEF_TRACE;

    m_offers.push_back( COffer() );
    COffer& offer = m_offers.back();
    CDRNLeaderAggregate& aggregate = offer.aggregate;
    aggregate.m_term = m_term;
    aggregate.m_rosterVersion = m_roster.m_version;
    aggregate.m_peerId = m_localPeerId;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( !m_members[ i ].wasComplete || m_members[ i ].isCaught )
            continue;
        CDRNLeaderParticipant participant;
        participant.m_ballot = m_members[ i ].ballot;
        participant.m_number = m_members[ i ].number;
        aggregate.m_participants.push_back( participant );
    }
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        bool isNeeded = member.wasComplete && !member.isCaught;
        for ( UInt32 n=0; n<aggregate.m_participants.size() && member.hasView && !isNeeded; ++n )
            isNeeded = IsViewNamed( aggregate.m_participants[ n ].m_ballot, member.peerId, &member.viewReference );
        if ( isNeeded )
            aggregate.m_views.push_back( member.view );
    }
    ComputeResult( aggregate, aggregate.m_result );
    aggregate.GetDigest( offer.digest );
    offer.isHere = true;
    offer.isDirect = true;
    offer.doesAddUp = true;
    Send( 0, DRN_SESSION_AGGREGATE, aggregate );
    Accept( offer, nowMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::ComputeResult( const CDRNLeaderAggregate& aggregate, CDRNRunoffResult& result ) const
{GUCEF_TRACE;

    // a counted witness hears nobody, but it has one of the votes of the quorum
    UInt32 heardNeeded = m_roster.GetQuorum() - ( m_roster.IsWitnessCounted() ? 1 : 0 );
    TDRNPeerIdVector candidates;
    for ( UInt32 i=0; i<aggregate.m_participants.size(); ++i )
    {
        UInt32 peerId = aggregate.m_participants[ i ].GetPeerId();
        const CDRNLeaderView* view = FindView( aggregate.m_views, peerId );
        const CDRNLeaderRosterMember* member = m_roster.FindMember( peerId );
        if ( GUCEF_NULL == view || !view->m_figures.m_isEligible || GUCEF_NULL == member || !member->m_isEligible )
            continue;
        UInt32 heardBy = 1;
        for ( UInt32 n=0; n<aggregate.m_views.size(); ++n )
        {
            if ( aggregate.m_views[ n ].m_peerId != peerId && Contains( aggregate.m_views[ n ].m_heard, peerId ) )
                ++heardBy;
        }
        if ( heardBy >= heardNeeded )
            candidates.push_back( peerId );
    }

    TDRNLeaderViewReferenceVector references;
    references.reserve( aggregate.m_views.size() );
    for ( UInt32 i=0; i<aggregate.m_views.size(); ++i )
        references.push_back( aggregate.m_views[ i ].GetReference() );

    TDRNLeaderBallotVector ballots;
    const TDRNLeaderViewReferenceVector* rankedViews = GUCEF_NULL;
    TDRNPeerIdVector ranked;
    for ( UInt32 i=0; i<aggregate.m_participants.size(); ++i )
    {
        const CDRNLeaderBallot& ballot = aggregate.m_participants[ i ].m_ballot;

        // most ballots name the same VIEWs, and the list that follows is the same one then
        bool isRanked = GUCEF_NULL != rankedViews && rankedViews->size() == ballot.m_views.size();
        for ( UInt32 n=0; n<ballot.m_views.size() && isRanked; ++n )
            isRanked = IsSameReference( ballot.m_views[ n ], (*rankedViews)[ n ] );
        if ( !isRanked )
        {
            TDRNLeaderFiguresVector figures;
            figures.reserve( ballot.m_views.size() );
            UInt32 place = 0;
            for ( UInt32 n=0; n<ballot.m_views.size(); ++n )
            {
                while ( place < references.size() && references[ place ].m_peerId < ballot.m_views[ n ].m_peerId )
                    ++place;
                if ( place == references.size() || !IsSameReference( references[ place ], ballot.m_views[ n ] ) )
                    break;
                figures.push_back( aggregate.m_views[ place++ ].m_figures );
            }
            if ( figures.size() != ballot.m_views.size() )
                continue;
            TDRNLeaderScoreVector ranking;
            CDRNLeaderRanking::Compute( m_roster, figures, ranking );
            ranked.clear();
            for ( UInt32 n=0; n<ranking.size(); ++n )
                ranked.push_back( ranking[ n ].m_peerId );
            rankedViews = &ballot.m_views;
        }
        if ( ranked == ballot.m_ranking )
            ballots.push_back( ballot );
    }
    return CDRNInstantRunoff::Count( ballots, candidates, aggregate.GetSumOfNumbers(), result );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::DoesAddUp( const CDRNLeaderAggregate& aggregate, CDRNLeaderCheck& check ) const
{GUCEF_TRACE;

    check.m_code = DRN_LEADERCHECK_WRONG_RESULT;
    check.m_concernsPeerId = aggregate.m_peerId;

    const TDRNLeaderParticipantVector& participants = aggregate.m_participants;
    for ( UInt32 i=0; i<participants.size(); ++i )
    {
        const CDRNLeaderBallot& ballot = participants[ i ].m_ballot;
        const CDRNLeaderNumber& number = participants[ i ].m_number;
        if ( ballot.m_peerId != number.m_peerId || 0 == number.m_number || GUCEF_NULL == FindMember( ballot.m_peerId ) ||
             !IsOfThisRound( ballot.m_term, ballot.m_rosterVersion ) || !IsOfThisRound( number.m_term, number.m_rosterVersion ) ||
             ( i > 0 && participants[ i ].GetPeerId() <= participants[ i-1 ].GetPeerId() ) )
            return false;
    }
    for ( UInt32 i=0; i<aggregate.m_views.size(); ++i )
    {
        const CDRNLeaderView& view = aggregate.m_views[ i ];
        if ( view.m_peerId != view.m_figures.m_peerId || GUCEF_NULL == FindMember( view.m_peerId ) || !IsOfThisRound( view.m_term, view.m_rosterVersion ) ||
             ( i > 0 && view.m_peerId <= aggregate.m_views[ i-1 ].m_peerId ) )
            return false;

        // who hears whom is counted over the VIEWs, so there are none but those that belong to the set
        bool isNeeded = GUCEF_NULL != FindParticipant( participants, view.m_peerId );
        if ( !isNeeded )
        {
            CDRNLeaderViewReference reference = view.GetReference();
            for ( UInt32 n=0; n<participants.size() && !isNeeded; ++n )
                isNeeded = IsViewNamed( participants[ n ].m_ballot, view.m_peerId, &reference );
        }
        if ( !isNeeded )
            return false;
    }
    for ( UInt32 i=0; i<participants.size(); ++i )
    {
        const CDRNLeaderView* view = FindView( aggregate.m_views, participants[ i ].GetPeerId() );
        if ( GUCEF_NULL == view )
            return false;
        if ( !IsOpenedBy( m_sessionName, *view, participants[ i ].m_number ) )
        {
            check.m_code = DRN_LEADERCHECK_BAD_COMMITMENT;
            check.m_concernsPeerId = participants[ i ].GetPeerId();
            return false;
        }
    }
    CDRNRunoffResult result;
    ComputeResult( aggregate, result );
    if ( participants.empty() || GetAggregator( participants ) != aggregate.m_peerId || result != aggregate.m_result )
        return false;

    check.m_code = DRN_LEADERCHECK_AGREES;
    check.m_concernsPeerId = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Examine( const CDRNLeaderAggregate& aggregate, CDRNLeaderCheck& check ) const
{GUCEF_TRACE;

    if ( !DoesAddUp( aggregate, check ) )
        return;

    for ( UInt32 own=0; own<2; ++own )
    {
        // the own messages first: about them there is no doubt
        for ( UInt32 i=0; i<m_members.size(); ++i )
        {
            const CMember& member = m_members[ i ];
            if ( ( member.peerId == m_localPeerId ) != ( 0 == own ) )
                continue;
            bool isChanged = false;
            const CDRNLeaderView* view = FindView( aggregate.m_views, member.peerId );
            if ( GUCEF_NULL != view && member.hasDirectView )
            {
                UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
                view->GetDigest( digest );
                isChanged = 0 != memcmp( digest, member.directViewDigest, sizeof( digest ) );
            }
            const CDRNLeaderParticipant* participant = FindParticipant( aggregate.m_participants, member.peerId );
            if ( GUCEF_NULL != participant && !isChanged )
                isChanged = ( member.isBallotDirect && !IsSame( participant->m_ballot, member.ballot ) ) ||
                            ( member.isNumberDirect && member.isNumberGood && !IsSame( participant->m_number, member.number ) );
            if ( isChanged )
            {
                check.m_code = 0 == own ? DRN_LEADERCHECK_OWN_CHANGED : DRN_LEADERCHECK_OTHER_CHANGED;
                check.m_concernsPeerId = member.peerId;
                return;
            }
        }
    }

    const CMember* self = FindMember( m_localPeerId );
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        bool isLeftOut = false;
        if ( member.wasComplete && !member.isCaught && GUCEF_NULL == FindParticipant( aggregate.m_participants, member.peerId ) )
        {
            // the aggregator could know of it when a number in the set says that its messages are there
            for ( UInt32 n=0; n<aggregate.m_participants.size() && !isLeftOut; ++n )
                isLeftOut = Contains( aggregate.m_participants[ n ].m_number.m_held, member.peerId );
        }
        if ( !isLeftOut && GUCEF_NULL != FindParticipant( aggregate.m_participants, m_localPeerId ) && GUCEF_NULL == FindView( aggregate.m_views, member.peerId ) )
        {
            for ( UInt32 n=0; n<self->ballot.m_views.size() && !isLeftOut; ++n )
                isLeftOut = self->ballot.m_views[ n ].m_peerId == member.peerId;
        }
        if ( isLeftOut )
        {
            check.m_code = DRN_LEADERCHECK_LEFT_OUT;
            check.m_concernsPeerId = member.peerId;
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::IsCovering( const CDRNLeaderAggregate& aggregate, bool isNumberNeeded ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( ( isNumberNeeded ? member.wasComplete : member.hasView && member.hasBallot ) && !member.isCaught &&
             GUCEF_NULL == FindParticipant( aggregate.m_participants, member.peerId ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::COffer*
CDRNLeaderElection::FindOffer( const UInt8* digest )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_offers.size(); ++i )
    {
        if ( 0 == memcmp( m_offers[ i ].digest, digest, sizeof( m_offers[ i ].digest ) ) )
            return &m_offers[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::IsOfferInOrder( const COffer& offer ) const
{GUCEF_TRACE;

    const CMember* author = offer.isDirect ? FindMember( offer.aggregate.m_peerId ) : GUCEF_NULL;
    return GUCEF_NULL != author && author->hasNumber && !author->isNumberFalse;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderElection::COffer*
CDRNLeaderElection::ChooseOffer( UInt64 nowMs )
{GUCEF_TRACE;

    UInt32 expected = GetAggregator();
    COffer* best = GUCEF_NULL;
    UInt32 bestVotes = 0;
    for ( UInt32 i=0; i<m_offers.size(); ++i )
    {
        COffer& offer = m_offers[ i ];
        UInt32 author = offer.aggregate.m_peerId;
        if ( !offer.isHere || Contains( m_caught, author ) )
            continue;

        // of the one that has to do it also when it does not add up: the others have to know
        if ( offer.isDirect && author == expected )
            return &offer;
        if ( !offer.doesAddUp )
            continue;
        UInt32 votes = CountVotes( offer.digest );
        if ( votes >= m_roster.GetQuorum() || ( IsOfferInOrder( offer ) && IsCovering( offer.aggregate, true ) ) )
            return &offer;

        // every member chooses alike among the others
        bool isBetter = GUCEF_NULL == best || votes > bestVotes;
        if ( !isBetter && votes == bestVotes )
        {
            const TDRNLeaderParticipantVector& participants = offer.aggregate.m_participants;
            const TDRNLeaderParticipantVector& bestParticipants = best->aggregate.m_participants;
            UInt32 number = FindParticipant( participants, author )->m_number.m_number;
            UInt32 bestNumber = FindParticipant( bestParticipants, best->aggregate.m_peerId )->m_number.m_number;
            if ( participants.size() != bestParticipants.size() )
                isBetter = participants.size() > bestParticipants.size();
            else
                isBetter = number > bestNumber || ( number == bestNumber && author < best->aggregate.m_peerId );
        }
        if ( isBetter )
        {
            best = &offer;
            bestVotes = votes;
        }
    }
    return nowMs >= m_phaseMs + m_voteTimeoutMs / 2 ? best : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::SetResult( const COffer& offer )
{GUCEF_TRACE;

    m_hasResult = true;
    m_aggregate = offer.aggregate;
    memcpy( m_digest, offer.digest, sizeof( m_digest ) );
    m_isWitnessNeeded = false;
    m_isWitnessAnswered = false;
    m_isWitnessGiven = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Accept( COffer& offer, UInt64 nowMs )
{GUCEF_TRACE;

    m_hasAccepted = true;
    m_acceptedMs = nowMs;
    SetResult( offer );

    CMember* self = FindMember( m_localPeerId );
    CDRNLeaderCheck& check = self->check;
    check = CDRNLeaderCheck();
    if ( offer.aggregate.m_peerId != m_localPeerId )
        Examine( offer.aggregate, check );
    check.m_term = m_term;
    check.m_rosterVersion = m_roster.m_version;
    check.m_peerId = m_localPeerId;
    memcpy( check.m_digest, offer.digest, sizeof( check.m_digest ) );
    self->hasCheck = true;
    Send( 0, DRN_SESSION_CHECK, check );

    if ( DRN_LEADERCHECK_AGREES != check.m_code )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderElection: The aggregate of member " << offer.aggregate.m_peerId << " in term " << m_term <<
            " does not add up: " << CDRNLeadershipProtocol::CheckCodeToString( check.m_code ) << ", member " << check.m_concernsPeerId );

    // another member that passes an aggregate on could have made it
    if ( offer.isDirect && ( DRN_LEADERCHECK_WRONG_RESULT == check.m_code || DRN_LEADERCHECK_BAD_COMMITMENT == check.m_code ) )
        AddPeerId( m_roundCaught, offer.aggregate.m_peerId );
    if ( 0 == m_aggregate.m_result.m_winnerPeerId )
        Fail( "nobody can be elected" );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderElection::CountVotes( const UInt8* digest ) const
{GUCEF_TRACE;

    UInt32 votes = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].hasCheck && 0 == memcmp( m_members[ i ].check.m_digest, digest, sizeof( m_members[ i ].check.m_digest ) ) )
            ++votes;
    }
    return votes;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::FetchAggregates( UInt64 nowMs )
{GUCEF_TRACE;

    // the CHECK of a member can overtake the aggregate it is about
    if ( nowMs < m_phaseMs + m_voteTimeoutMs / 4 )
        return;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( !member.hasCheck || member.peerId == m_localPeerId )
            continue;
        COffer* offer = FindOffer( member.check.m_digest );
        if ( ( GUCEF_NULL != offer && ( offer->isHere || offer->asked.size() >= MaxAggregateFetches || Contains( offer->asked, member.peerId ) ) ) ||
             ( m_hasAccepted && CountVotes( member.check.m_digest ) < m_roster.GetQuorum() ) )
            continue;
        if ( GUCEF_NULL == offer )
        {
            m_offers.push_back( COffer() );
            offer = &m_offers.back();
            memcpy( offer->digest, member.check.m_digest, sizeof( offer->digest ) );
        }
        offer->asked.push_back( member.peerId );
        CDRNLeaderFetch fetch;
        fetch.m_term = m_term;
        fetch.m_rosterVersion = m_roster.m_version;
        fetch.m_peerId = m_localPeerId;
        fetch.m_what = CDRNLeaderFetch::FETCH_AGGREGATE;
        memcpy( fetch.m_digest, member.check.m_digest, sizeof( fetch.m_digest ) );
        Send( member.peerId, DRN_SESSION_FETCH, fetch );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::FollowQuorum( UInt64 nowMs )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_offers.size(); ++i )
    {
        const COffer& offer = m_offers[ i ];
        if ( offer.isHere && 0 != offer.aggregate.m_result.m_winnerPeerId && CountVotes( offer.digest ) >= m_roster.GetQuorum() &&
             ( !m_hasResult || ( 0 != memcmp( offer.digest, m_digest, sizeof( m_digest ) ) && CountVotes( m_digest ) < m_roster.GetQuorum() ) ) )
        {
            if ( !m_hasResult )
                m_acceptedMs = nowMs;
            SetResult( offer );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Resolve( UInt64 nowMs )
{GUCEF_TRACE;

    if ( !m_hasAccepted )
    {
        COffer* offer = ChooseOffer( nowMs );
        if ( GUCEF_NULL != offer )
            Accept( *offer, nowMs );
        if ( PHASE_CHECKS != m_phase )
            return;
    }
    FetchAggregates( nowMs );
    FollowQuorum( nowMs );
    if ( !m_hasResult && nowMs >= m_phaseMs + m_voteTimeoutMs )
        Fail( "there is no aggregate" );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderElection::AreAllChecksHere( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( !member.hasCheck && !member.isCaught &&
             ( member.wasComplete || GUCEF_NULL != FindParticipant( m_aggregate.m_participants, member.peerId ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderElection::Tally( UInt64 nowMs )
{GUCEF_TRACE;

    if ( !m_hasResult )
        return;

    m_checks.clear();
    UInt32 reports = 0;
    UInt32 checkers = 0;
    UInt32 mostOthers = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        const CMember& member = m_members[ i ];
        if ( !member.hasCheck )
            continue;
        if ( 0 != memcmp( member.check.m_digest, m_digest, sizeof( m_digest ) ) )
        {
            UInt32 others = CountVotes( member.check.m_digest );
            if ( others > mostOthers )
                mostOthers = others;
            continue;
        }
        m_checks.push_back( member.check );
        if ( DRN_LEADERCHECK_AGREES != member.check.m_code )
            ++reports;
        if ( member.peerId != m_aggregate.m_peerId )
            ++checkers;
    }
    if ( checkers + 1 < m_aggregate.m_participants.size() )
        checkers = (UInt32) m_aggregate.m_participants.size() - 1;
    if ( reports > 1 || ( 1 == reports && checkers <= 1 ) )
    {
        Fail( "members report that the result does not add up" );
        return;
    }

    // with one member that names both, the others could be a quorum as well
    UInt32 needed = m_roster.GetQuorum();
    if ( mostOthers > 0 && mostOthers + 1 >= needed )
        ++needed;

    UInt32 votes = (UInt32) m_checks.size();
    if ( votes + ( m_isWitnessGiven ? 1 : 0 ) >= needed )
    {
        if ( PHASE_DONE == m_phase )
            return;
        if ( m_isWitnessGiven || AreAllChecksHere() || !m_hasAccepted || nowMs >= m_acceptedMs + m_voteTimeoutMs )
        {
            m_phase = PHASE_DONE;
            m_isWitnessNeeded = false;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderElection: Member " << m_aggregate.m_result.m_winnerPeerId << " is elected in term " << m_term <<
                " with " << votes << " of " << (UInt32) m_members.size() << " members" );
        }
        return;
    }
    if ( PHASE_DONE == m_phase )
    {
        Fail( "members accepted another aggregate" );
        return;
    }

    bool isNeeded = m_roster.IsWitnessCounted() && !m_isWitnessAnswered && votes + 1 == needed &&
                    ( m_isWitnessNeeded || AreAllChecksHere() || nowMs >= m_acceptedMs + m_voteTimeoutMs / 2 );
    if ( isNeeded && !m_isWitnessNeeded )
        m_witnessMs = nowMs;
    m_isWitnessNeeded = isNeeded;
    if ( nowMs >= ( isNeeded ? m_witnessMs : m_acceptedMs ) + m_voteTimeoutMs )
        Fail( "there is no quorum" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
