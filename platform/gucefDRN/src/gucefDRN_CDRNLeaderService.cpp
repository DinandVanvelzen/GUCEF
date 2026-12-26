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

#include <string.h>

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNFIGURESERVICE_H
#include "gucefDRN_CDRNFigureService.h"
#define GUCEF_DRN_CDRNFIGURESERVICE_H
#endif /* GUCEF_DRN_CDRNFIGURESERVICE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#include "gucefDRN_CDRNLeaderChangeInfo.h"
#define GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#endif /* GUCEF_DRN_CDRNLEADERCHANGEINFO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#include "gucefDRN_CDRNLeadershipUsers.h"
#define GUCEF_DRN_CDRNLEADERSHIPUSERS_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPUSERS_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTESERVICE_H
#include "gucefDRN_CDRNMemberVoteService.h"
#define GUCEF_DRN_CDRNMEMBERVOTESERVICE_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTESERVICE_H ? */

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#include "gucefDRN_CDRNMeshLinks.h"
#define GUCEF_DRN_CDRNMESHLINKS_H
#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#include "gucefDRN_CDRNReconnector.h"
#define GUCEF_DRN_CDRNRECONNECTOR_H
#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNROSTERSERVICE_H
#include "gucefDRN_CDRNRosterService.h"
#define GUCEF_DRN_CDRNROSTERSERVICE_H
#endif /* GUCEF_DRN_CDRNROSTERSERVICE_H ? */

#ifndef GUCEF_DRN_CIDRNELECTIONWITNESS_H
#include "gucefDRN_CIDRNElectionWitness.h"
#define GUCEF_DRN_CIDRNELECTIONWITNESS_H
#endif /* GUCEF_DRN_CIDRNELECTIONWITNESS_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNLeaderService.h"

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

/** In the version of the roster in SUSPECT and the messages of a round: the leader stopped by itself and is not counted */
static const UInt32 LeaderStoppedFlag = 0x80000000;

/** How far a term of another member can be ahead */
static const UInt32 MaxTermStep = 1000;

/** Rounds a member can end by going ahead, per election */
static const UInt32 MaxJumpsPerMember = 3;

/** Messages of rounds that did not begin here yet */
static const UInt32 MaxHeldPerMember = 64;
static const UInt32 MaxHeldBytes = 4 * 1024 * 1024;

/** The most a tick adds to the time in which this node worked */
static const UInt64 MaxWorkPerTickUs = 250000;

static const UInt64 SuspectIntervalMs = 1000;
static const UInt64 TakeOverIntervalMs = 500;
static const UInt64 AskIntervalMs = 500;
static const UInt64 FollowersIntervalMs = 2000;   // ask who did not say that it follows

/** The time members have to say that they follow another leader, before one that stopped asks to go on */
static const UInt64 AnswerMs = 300;

/** What the application has to save what is about to be lost, or to leave, before this side joins the one that stays */
static const UInt64 OtherSideNoticeMs = 1000;
static const UInt64 MinResumeIntervalMs = 250;
static const UInt64 MinPauseMs = 50;
static const UInt64 RenewalPauseMs = 500;

/** A member that is in a later term makes the leader begin a new term not more often than this */
static const UInt64 MinRenewalIntervalMs = 5000;

/** Another member ranks first for so long before a leader with CDRNLeaderElectionSettings::rebalance hands over */
static const UInt64 BetterMemberMs = 30000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

template < class T >
static void
Encode( const T& message, CORE::CDynamicBuffer& encoded )
{GUCEF_TRACE;

    CDRNWireWriter writer( encoded );
    message.Write( writer );
    encoded.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

static bool
IsZero( const UInt8* digest )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_LEADER_DIGEST_SIZE; ++i )
    {
        if ( 0 != digest[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
HasPeerId( const TDRNPeerIdVector& peerIds, UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<peerIds.size(); ++i )
    {
        if ( peerIds[ i ] == peerId )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static void
WriteBlocks( CDRNWireWriter& writer, const TDRNLeadershipBlockVector& blocks )
{GUCEF_TRACE;

    writer.WriteVarUInt32( (UInt32) blocks.size() );
    for ( UInt32 i=0; i<blocks.size(); ++i )
        blocks[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

static bool
ReadBlocks( CDRNWireReader& reader, TDRNLeadershipBlockVector& blocks )
{GUCEF_TRACE;

    UInt32 count = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, count, DRN_MAX_LEADERSHIP_USERS ) )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        blocks.push_back( CDRNLeadershipBlock() );
        if ( !blocks.back().Read( reader ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderService::CPeer::CPeer( void )
    : isSuspecting( false )
    , isLeaderStopped( false )
    , rosterVersion( 0 )
    , electionTerm( 0 )
    , jumps( 0 )
    , ledTerm( 0 )
    , ledBy( 0 )
    , isDeparted( false )
    , offeredVersion( 0 )
    , resumeSentMs( 0 )
    , knownTerm( 0 )
    , heldCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderService::CHeldMessage::CHeldMessage( void )
    : fromPeerId( 0 )
    , opcode( 0 )
    , term( 0 )
    , payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeaderService::CDRNLeaderService( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_election( GUCEF_NEW CDRNLeaderElection() )
    , m_witness( GUCEF_NULL )
    , m_state( STATE_LED )
    , m_nodeNow( 0 )
    , m_workUs( 0 )
    , m_nowMs( 1 )
    , m_stateMs( 0 )
    , m_pauseMs( 0 )
    , m_rosterTerm( 0 )
    , m_term( 0 )
    , m_promisedTerm( 0 )
    , m_promisedTo( 0 )
    , m_promises()
    , m_rounds( 0 )
    , m_isNobodyElectable( false )
    , m_isSuspecting( false )
    , m_isStalled( false )
    , m_reason()
    , m_suspectedMs( 0 )
    , m_nextSuspectMs( 0 )
    , m_isLeaderStopped( false )
    , m_hasLeaderLeft( false )
    , m_leaderBlocks()
    , m_peers()
    , m_held()
    , m_heldBytes( 0 )
    , m_left()
    , m_leftFollowers()
    , m_offeredRoster()
    , m_offeredBy()
    , m_ballotRoster()
    , m_caught()
    , m_notElectable()
    , m_notReady()
    , m_takeOver()
    , m_hasTakeOver( false )
    , m_nextTakeOverMs( 0 )
    , m_isRenewal( false )
    , m_isOtherPossible( false )
    , m_isTaken( false )
    , m_takeOverNodeTime( 0 )
    , m_enoughNodeTime( 0 )
    , m_readyMs( 0 )
    , m_acks()
    , m_isCut( false )
    , m_isRenewalWanted( false )
    , m_isHandedOver( false )
    , m_isLeaving( false )
    , m_handedOverMs( 0 )
    , m_nextRenewalMs( 0 )
    , m_askedMs( 0 )
    , m_lastChangeMs( 0 )
    , m_wasChanged( false )
    , m_deposedMs( 0 )
    , m_wasDeposed( false )
    , m_betterSinceMs( 0 )
    , m_nextRankingMs( 0 )
    , m_nextAskMs( 0 )
    , m_nextFollowersMs( 0 )
    , m_laterSinceMs( 0 )
    , m_otherSideConnector()
    , m_otherSideLink()
    , m_otherSideToldMs( 0 )
    , m_nextOtherSideMs( 0 )
    , m_newcomerSinceMs( 0 )
    , m_needsWitness( false )
    , m_isWitnessGiven( false )
    , m_isWitnessRefused( false )
    , m_witnessTerm( 0 )
    , m_witnessWinner( 0 )
    , m_isWitnessAsked( false )
    , m_witnessAskedMs( 0 )
    , m_witnessSentMs( 0 )
    , m_witnessGivenMs( 0 )
    , m_witnessLeaseMs( 0 )
    , m_hasResume( false )
    , m_resumeBlocks()
{GUCEF_TRACE;

    memset( m_witnessDigest, 0, sizeof( m_witnessDigest ) );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderService::~CDRNLeaderService()
{GUCEF_TRACE;

    GUCEF_DELETE m_election;
    m_election = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderRoster&
CDRNLeaderService::GetRoster( void ) const
{GUCEF_TRACE;

    return m_session->m_rosterService->GetRoster();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::HasParts( void ) const
{GUCEF_TRACE;

    // without it there is no word on who is a member. A test can put a part of its own in either place
    return m_session->m_parts[ CDRNSession::PART_ROSTER ] == m_session->m_rosterService && m_session->m_parts[ CDRNSession::PART_LEADER ] == this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::CanTakePart( void ) const
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    return 0 != roster.m_version && GUCEF_NULL != roster.FindMember( m_session->m_localPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsHeard( UInt32 peerId ) const
{GUCEF_TRACE;

    return m_session->m_rosterService->IsHeard( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsLeaderHeard( void ) const
{GUCEF_TRACE;

    return IsHeard( m_session->m_sequencerPeerId );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderService::CPeer*
CDRNLeaderService::GetPeer( UInt32 peerId )
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    return GUCEF_NULL == member || member->isLocal || !member->known ? GUCEF_NULL : &m_peers[ peerId ];
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderService::CPeer*
CDRNLeaderService::FindPeer( UInt32 peerId ) const
{GUCEF_TRACE;

    TPeerMap::const_iterator found = m_peers.find( peerId );
    return m_peers.end() == found ? GUCEF_NULL : &(*found).second;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsPlausibleTerm( UInt32 term ) const
{GUCEF_TRACE;

    // one member cannot use up the terms
    UInt32 highest = m_term > GetRoster().m_term ? m_term : GetRoster().m_term;
    return 0 != term && ( term <= highest || term - highest <= MaxTermStep );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLeaderService::Random( UInt64 limit ) const
{GUCEF_TRACE;

    UInt8 random[ 4 ] = { 0, 0, 0, 0 };
    CDRNCrypto::RandomBytes( random, sizeof( random ) );
    return ( ( (UInt64) random[ 0 ] << 24 ) | ( (UInt64) random[ 1 ] << 16 ) | ( (UInt64) random[ 2 ] << 8 ) | random[ 3 ] ) % limit;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsElecting( void ) const
{GUCEF_TRACE;

    return STATE_LED != m_state && STATE_FAILED != m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsTakingOver( void ) const
{GUCEF_TRACE;

    return STATE_TAKING_OVER == m_state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsLeaderToBe( UInt32 peerId ) const
{GUCEF_TRACE;

    return STATE_WAITING == m_state && m_promisedTo == peerId && m_promisedTerm == m_term;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsLed( void ) const
{GUCEF_TRACE;

    return STATE_LED == m_state && !m_isCut && !m_isHandedOver && !m_session->m_leadershipUsers->IsSuspended();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsPastRoster( void ) const
{GUCEF_TRACE;

    return m_term > GetRoster().m_term;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::HasPromisedOther( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_promises.size(); ++i )
    {
        if ( m_promises[ i ] != peerId )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnTermOfRoster( UInt32 term )
{GUCEF_TRACE;

    // the leader of this term went on when nobody of a term before could lead any more
    m_rosterTerm = term;
    m_promises.clear();
    m_isOtherPossible = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderService::GetTerm( void ) const
{GUCEF_TRACE;

    UInt32 term = GetRoster().m_term;
    return STATE_TAKING_OVER == m_state && m_term > term ? m_term : term;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SetWitness( CIDRNElectionWitness* witness )
{GUCEF_TRACE;

    m_witness = witness;
}

/*-------------------------------------------------------------------------*/

CIDRNElectionWitness*
CDRNLeaderService::GetWitness( void ) const
{GUCEF_TRACE;

    return m_witness;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::GetHeard( TDRNPeerIdVector& heard, bool withDeparted ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->m_members[ i ];
        if ( GUCEF_NULL == member || !member->known || !IsHeard( member->peerId ) )
            continue;
        const CPeer* peer = FindPeer( member->peerId );
        if ( withDeparted || ( ( GUCEF_NULL == peer || ( !peer->isDeparted && peer->ledTerm <= GetRoster().m_term ) ) &&
                               m_session->m_rosterService->IsHeardByClock( member->peerId, m_nodeNow ) ) )
            heard.push_back( member->peerId );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsEnough( const TDRNPeerIdVector& peerIds, UInt32 witnessVotes, bool withQuorum ) const
{GUCEF_TRACE;

    const CDRNLeaderRoster* rosters[ 2 ] = { &GetRoster(), m_session->m_rosterService->GetRosterUnderWay() };
    for ( UInt32 r=0; r<2; ++r )
    {
        if ( GUCEF_NULL == rosters[ r ] )
            continue;
        const CDRNLeaderRoster& roster = *rosters[ r ];
        UInt32 votes = roster.IsWitnessCounted() ? witnessVotes : 0;
        for ( UInt32 i=0; i<peerIds.size(); ++i )
        {
            if ( GUCEF_NULL != roster.FindMember( peerIds[ i ] ) )
                ++votes;
        }
        for ( UInt32 i=0; i<m_leftFollowers.size(); ++i )
        {
            if ( GUCEF_NULL != roster.FindMember( m_leftFollowers[ i ] ) && !HasPeerId( peerIds, m_leftFollowers[ i ] ) )
                ++votes;
        }
        if ( votes < ( withQuorum ? roster.GetQuorum() : roster.GetLeaderMinimum() ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Say( UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload )
{GUCEF_TRACE;

    if ( 0 == toPeerId )
        m_session->SendPartMessageToAll( opcode, payload );
    else
        m_session->SendPartMessage( toPeerId, opcode, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SendSuspicion( UInt32 toPeerId, CDRNLeaderSuspicion::TState state )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    CDRNLeaderSuspicion suspicion;
    suspicion.m_term = roster.m_term;
    suspicion.m_rosterVersion = roster.m_version | ( m_isLeaderStopped ? LeaderStoppedFlag : 0 );
    suspicion.m_peerId = m_session->m_localPeerId;
    suspicion.m_leaderPeerId = roster.m_leaderPeerId;
    suspicion.m_state = state;
    if ( CDRNLeaderSuspicion::STATE_SUSPECTED == state )
    {
        suspicion.m_reason = m_reason;
        // 0 says that the leader is heard
        suspicion.m_silenceMs = m_isStalled ? 0 : m_session->m_settings.m_leaderElection.m_suspectAfterMs + (UInt32) ( m_nowMs - m_suspectedMs );
    }
    CORE::CDynamicBuffer payload;
    Encode( suspicion, payload );
    Say( toPeerId, DRN_SESSION_SUSPECT, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Refuse( UInt32 toPeerId, UInt32 term )
{GUCEF_TRACE;

    CDRNLeaderTakeOverAck ack;
    ack.m_term = term;
    ack.m_rosterVersion = GetRoster().m_version;
    ack.m_peerId = m_session->m_localPeerId;
    ack.m_isAccepted = false;
    ack.m_highestTerm = m_term > GetRoster().m_term ? m_term : GetRoster().m_term;
    if ( ack.m_highestTerm < m_promisedTerm )
        ack.m_highestTerm = m_promisedTerm;
    CORE::CDynamicBuffer payload;
    Encode( ack, payload );
    Say( toPeerId, DRN_SESSION_TAKEOVER_ACK, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SendRosterTo( UInt32 peerId )
{GUCEF_TRACE;

    // a HAND_OVER of a member that is not the leader: no more than what it knows of the members
    const CDRNLeaderRoster& roster = GetRoster();
    CPeer* peer = GetPeer( peerId );
    if ( GUCEF_NULL == peer || peer->offeredVersion >= roster.m_version || m_session->IsSequencer() )
        return;
    peer->offeredVersion = roster.m_version;
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( roster.m_term );
    writer.WriteVarUInt32( roster.m_version );
    roster.Write( writer );
    WriteBlocks( writer, TDRNLeadershipBlockVector() );
    payload.SetDataSize( writer.GetOffset() );
    Say( peerId, DRN_SESSION_HAND_OVER, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SendResumeTo( UInt32 peerId )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    CPeer* peer = GetPeer( peerId );
    if ( GUCEF_NULL == peer || !m_session->IsSequencer() || !m_hasResume ||
         ( 0 != peer->resumeSentMs && m_nowMs < peer->resumeSentMs + MinResumeIntervalMs ) )
        return;
    peer->resumeSentMs = m_nowMs;
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( roster.m_term );
    writer.WriteVarUInt32( roster.m_version );
    roster.Write( writer );
    writer.WriteVarUInt64( m_session->GetSessionTime() );
    WriteBlocks( writer, m_resumeBlocks );
    payload.SetDataSize( writer.GetOffset() );
    Say( peerId, DRN_SESSION_RESUME, payload );
    if ( m_isHandedOver && STATE_LED == m_state )
        SayHandOver( peerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !HasParts() || 0 == GetRoster().m_version || GUCEF_NULL == GetPeer( fromPeerId ) )
        return false;
    switch ( opcode )
    {
        case DRN_SESSION_SUSPECT:       return OnSuspicion( fromPeerId, reader );
        case DRN_SESSION_TAKEOVER:      return OnTakeOver( fromPeerId, reader );
        case DRN_SESSION_TAKEOVER_ACK:  return OnTakeOverAck( fromPeerId, reader );
        case DRN_SESSION_RESUME:        return OnResume( fromPeerId, reader );
        case DRN_SESSION_HAND_OVER:     return OnHandOver( fromPeerId, reader );
        default:                        return OnRoundMessage( fromPeerId, opcode, reader );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnSuspicion( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNLeaderSuspicion suspicion;
    const CDRNLeaderRoster& roster = GetRoster();
    if ( !suspicion.Read( reader ) || suspicion.m_peerId != fromPeerId || 0 == suspicion.m_leaderPeerId || !IsPlausibleTerm( suspicion.m_term ) )
        return false;
    CPeer& peer = *GetPeer( fromPeerId );
    if ( CDRNLeaderSuspicion::STATE_HEARD == suspicion.m_state )
    {
        peer.ledTerm = suspicion.m_term;
        peer.ledBy = suspicion.m_leaderPeerId;
    }
    if ( suspicion.m_term > roster.m_term )
        return true;        // CheckLaterLeadership() sees it
    if ( suspicion.m_term < roster.m_term )
    {
        // it missed a change. Only the leader can take it along, the others confirm who that is
        if ( m_session->IsSequencer() ? IsLed() : IsLeaderHeard() )
            SendSuspicion( fromPeerId, CDRNLeaderSuspicion::STATE_HEARD );
        // one that stopped as well: without them it can lack the quorum it needs to go on
        SendResumeTo( fromPeerId );
        return true;
    }
    if ( suspicion.m_leaderPeerId != roster.m_leaderPeerId )
        return false;
    peer.knownTerm = suspicion.m_term;

    UInt32 version = suspicion.m_rosterVersion & ~LeaderStoppedFlag;
    peer.rosterVersion = version;
    if ( fromPeerId == roster.m_leaderPeerId )
    {
        // the leader asks who follows whom
        if ( CDRNLeaderSuspicion::STATE_HEARD == suspicion.m_state )
            SayFollowing();
        return true;
    }
    peer.isSuspecting = CDRNLeaderSuspicion::STATE_SUSPECTED == suspicion.m_state;
    if ( CDRNLeaderSuspicion::STATE_HEARD == suspicion.m_state && m_session->IsSequencer() )
        peer.isDeparted = false;        // it was in a round of a later term, which ended, and follows this one
    peer.isLeaderStopped = peer.isSuspecting && 0 != ( suspicion.m_rosterVersion & LeaderStoppedFlag );
    if ( !peer.isSuspecting )
        return true;

    if ( !m_isSuspecting && !m_isLeaderStopped && IsLed() && IsLeaderHeard() )
        SendSuspicion( fromPeerId, CDRNLeaderSuspicion::STATE_HEARD );
    else
    if ( version < roster.m_version )
        SendRosterTo( fromPeerId );
    CheckStart();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnRoundMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNWireReader ahead( reader );
    UInt32 term = 0;
    UInt32 version = 0;
    const CDRNLeaderRoster& roster = GetRoster();
    if ( !ahead.ReadVarUInt32( term ) || !ahead.ReadVarUInt32( version ) || !IsPlausibleTerm( term ) || GUCEF_NULL == roster.FindMember( fromPeerId ) )
        return false;
    if ( term <= roster.m_term )
        return true;        // late

    CPeer& peer = *GetPeer( fromPeerId );
    if ( term < peer.electionTerm )
        return true;
    peer.electionTerm = term;
    peer.isSuspecting = true;
    peer.isLeaderStopped = 0 != ( version & LeaderStoppedFlag );
    peer.rosterVersion = version & ~LeaderStoppedFlag;
    peer.isDeparted = true;
    if ( peer.rosterVersion < roster.m_version && ( m_isSuspecting || m_isLeaderStopped ) )
        SendRosterTo( fromPeerId );

    bool hasRound = STATE_VOTING == m_state || ( ( STATE_WAITING == m_state || STATE_TAKING_OVER == m_state ) && !m_isRenewal );
    if ( hasRound && term == m_election->GetTerm() )
    {
        bool isTaken = m_election->OnMessage( fromPeerId, opcode, reader, m_nowMs );
        Advance();
        return isTaken;
    }
    if ( term <= m_term )
        return true;

    Hold( fromPeerId, opcode, term, reader.GetCurrentPtr(), reader.GetRemaining() );
    if ( STATE_VOTING == m_state && peer.jumps < MaxJumpsPerMember )
    {
        // the rounds of all have to be the same one. A member that goes ahead all the time is not followed
        ++peer.jumps;
        m_state = STATE_PAUSE;
        m_pauseMs = 0;
    }
    else
    if ( IsElecting() && STATE_PAUSE != m_state )
    {
        UInt32 later = 0;
        for ( TPeerMap::const_iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
        {
            if ( (*i).second.electionTerm > m_term && GUCEF_NULL != m_ballotRoster.FindMember( (*i).first ) )
                ++later;
        }
        if ( later < m_ballotRoster.GetQuorum() )
            return true;
        m_state = STATE_PAUSE;
        m_pauseMs = 0;
    }
    CheckStart();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Hold( UInt32 fromPeerId, UInt32 opcode, UInt32 term, const UInt8* data, UInt32 dataSize )
{GUCEF_TRACE;

    CPeer& peer = *GetPeer( fromPeerId );
    if ( peer.heldCount >= MaxHeldPerMember || dataSize > MaxHeldBytes || m_heldBytes > MaxHeldBytes - dataSize )
        return;
    ++peer.heldCount;
    m_heldBytes += dataSize;
    m_held.push_back( CHeldMessage() );
    CHeldMessage& held = m_held.back();
    held.fromPeerId = fromPeerId;
    held.opcode = opcode;
    held.term = term;
    if ( dataSize > 0 )
        held.payload.CopyFrom( 0, dataSize, data );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::ReleaseHeld( void )
{GUCEF_TRACE;

    THeldMessageVector held;
    held.swap( m_held );
    m_heldBytes = 0;
    for ( TPeerMap::iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
        (*i).second.heldCount = 0;
    for ( UInt32 i=0; i<held.size(); ++i )
    {
        const CHeldMessage& message = held[ i ];
        const UInt8* data = static_cast< const UInt8* >( message.payload.GetConstBufferPtr() );
        if ( message.term > m_term )
        {
            if ( GUCEF_NULL != GetPeer( message.fromPeerId ) )
                Hold( message.fromPeerId, message.opcode, message.term, data, message.payload.GetDataSize() );
        }
        else
        if ( message.term == m_term )
        {
            CDRNWireReader reader( message.payload );
            m_election->OnMessage( message.fromPeerId, message.opcode, reader, m_nowMs );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Suspect( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( !HasParts() || !CanTakePart() || STATE_LED != m_state || m_session->IsSequencer() || m_isSuspecting ||
         ( m_wasChanged && m_nowMs < m_lastChangeMs + m_session->m_settings.m_leaderElection.m_cooldownMs ) )
        return;
    StartSuspecting( reason, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnLeaderLinkLost( void )
{GUCEF_TRACE;

    // the others are asked without waiting for the next tick
    if ( HasParts() && CanTakePart() && !m_isSuspecting && STATE_LED == m_state && !m_session->IsSequencer() )
        StartSuspecting( "the link with the leader closed", false );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnLeaderLeft( void )
{GUCEF_TRACE;

    if ( !HasParts() || !CanTakePart() )
        return false;
    const CDRNLeaderRoster& roster = GetRoster();
    bool isAnyEligible = false;
    for ( UInt32 i=0; i<roster.m_members.size() && !isAnyEligible; ++i )
        isAnyEligible = roster.m_members[ i ].m_peerId != roster.m_leaderPeerId && roster.m_members[ i ].m_isEligible;
    if ( !isAnyEligible )
        return false;
    m_isLeaderStopped = true;
    m_hasLeaderLeft = true;
    StartSuspecting( "the leader left", false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnOtherLeft( UInt32 peerId )
{GUCEF_TRACE;

    m_left.push_back( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::StartSuspecting( const CORE::CString& reason, bool isStalled )
{GUCEF_TRACE;

    if ( !m_isSuspecting )
        m_suspectedMs = m_nowMs;
    m_isSuspecting = true;
    m_isStalled = isStalled;
    m_reason = reason;
    m_nextSuspectMs = m_nowMs + SuspectIntervalMs;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: Member " << m_session->m_localPeerId << " misses the leader " << m_session->m_sequencerPeerId << ": " << reason );
    SendSuspicion( 0, CDRNLeaderSuspicion::STATE_SUSPECTED );

    CDRNLeaderSuspicionEventData eventData;
    CDRNLeaderSuspicion& suspicion = eventData.GetData();
    suspicion.m_term = GetRoster().m_term;
    suspicion.m_rosterVersion = GetRoster().m_version;
    suspicion.m_peerId = m_session->m_localPeerId;
    suspicion.m_leaderPeerId = GetRoster().m_leaderPeerId;
    suspicion.m_state = CDRNLeaderSuspicion::STATE_SUSPECTED;
    suspicion.m_reason = reason;
    m_session->Emit( CDRNSession::LeaderSuspectedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckSuspicion( void )
{GUCEF_TRACE;

    if ( m_session->IsSequencer() )
        return;
    bool isHeard = IsLeaderHeard();
    if ( !isHeard && !m_isSuspecting )
        StartSuspecting( "nothing is heard of the leader", false );

    // once an aggregate is accepted this member stays with the new term
    bool canWithdraw = STATE_LED == m_state || STATE_PAUSE == m_state || STATE_FAILED == m_state ||
                       ( STATE_VOTING == m_state && m_election->GetPhase() < CDRNLeaderElection::PHASE_CHECKS );
    bool isOver = m_isStalled ? STATE_LED == m_state && m_nowMs > m_suspectedMs + m_session->m_settings.m_leaderElection.m_askAfterMs : isHeard;
    if ( m_isSuspecting && !m_isLeaderStopped && isOver && canWithdraw )
    {
        m_isSuspecting = false;
        m_isStalled = false;
        SendSuspicion( 0, CDRNLeaderSuspicion::STATE_WITHDRAWN );
        CDRNLeaderRoster ballotRoster;
        if ( STATE_LED != m_state && !IsRoundWanted( ballotRoster ) )
            EndRounds();
    }

    if ( m_nowMs < m_nextSuspectMs || STATE_WAITING == m_state || STATE_TAKING_OVER == m_state )
        return;
    m_nextSuspectMs = m_nowMs + SuspectIntervalMs;
    if ( m_isSuspecting )
        SendSuspicion( 0, CDRNLeaderSuspicion::STATE_SUSPECTED );
    else
    if ( STATE_LED == m_state && IsPastRoster() )
        Refuse( m_session->m_sequencerPeerId, GetRoster().m_term );       // the leader is there, and this member can only go on in a new term
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsRoundWanted( CDRNLeaderRoster& ballotRoster ) const
{GUCEF_TRACE;

    // a leader that handed over is not counted, and does not vote
    if ( m_isHandedOver || !CanTakePart() )
        return false;
    const CDRNLeaderRoster& roster = GetRoster();
    bool isLeader = m_session->IsSequencer();
    UInt32 missing = !isLeader && m_isSuspecting ? 1 : 0;
    UInt32 stopped = !isLeader && m_isLeaderStopped ? 1 : 0;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        UInt32 peerId = roster.m_members[ i ].m_peerId;
        const CPeer* peer = FindPeer( peerId );
        if ( GUCEF_NULL == peer || peerId == roster.m_leaderPeerId || !peer->isSuspecting || peer->rosterVersion != roster.m_version )
            continue;
        ++missing;
        if ( peer->isLeaderStopped )
            ++stopped;
    }

    // one member cannot make the others count without the leader: a quorum has to have it from the leader itself, and this
    // member as well. What another one said of it can be older than a promise that the leader goes on
    if ( !isLeader && m_isLeaderStopped )
    {
        ballotRoster = roster;
        for ( UInt32 i=0; i<ballotRoster.m_members.size(); ++i )
        {
            if ( ballotRoster.m_members[ i ].m_peerId == roster.m_leaderPeerId )
            {
                ballotRoster.m_members.erase( ballotRoster.m_members.begin() + i );
                break;
            }
        }
        ballotRoster.m_version |= LeaderStoppedFlag;
        // a leader that stopped and stays is in the roster yet, and can go on with a quorum of that: the witness and members
        // that are none of those would be a quorum without it
        if ( !m_hasLeaderLeft )
            ballotRoster.m_hasWitness = false;
        if ( stopped >= ballotRoster.GetQuorum() - ( ballotRoster.IsWitnessCounted() ? 1 : 0 ) )
            return true;
    }
    ballotRoster = roster;
    return missing >= roster.GetQuorum() - ( roster.IsWitnessCounted() ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckStart( void )
{GUCEF_TRACE;

    if ( STATE_VOTING == m_state || STATE_WAITING == m_state || STATE_TAKING_OVER == m_state || STATE_FAILED == m_state ||
         ( STATE_PAUSE == m_state && m_nowMs < m_stateMs + m_pauseMs ) )
        return;
    CDRNLeaderRoster ballotRoster;
    if ( !IsRoundWanted( ballotRoster ) )
    {
        if ( STATE_PAUSE == m_state )
            EndRounds();
        return;
    }
    UInt32 term = ( m_term > GetRoster().m_term ? m_term : GetRoster().m_term ) + 1;
    for ( TPeerMap::const_iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
    {
        if ( (*i).second.electionTerm > term && IsPlausibleTerm( (*i).second.electionTerm ) )
            term = (*i).second.electionTerm;
    }
    BeginRound( ballotRoster, term );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::BeginRound( const CDRNLeaderRoster& ballotRoster, UInt32 term )
{GUCEF_TRACE;

    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    m_state = STATE_VOTING;
    m_stateMs = m_nowMs;
    m_term = term;
    m_ballotRoster = ballotRoster;
    m_isRenewal = false;
    m_hasTakeOver = false;
    m_acks.clear();
    m_isWitnessGiven = false;
    if ( m_session->IsSequencer() )
        m_isCut = true;
    m_session->SetOnlyRelayFailures( true );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: Member " << m_session->m_localPeerId << " takes part in the election of term " << term );
    m_session->m_leadershipUsers->Suspend();
    CORE::TCloneableUInt32 eventData( term );
    m_session->Emit( CDRNSession::LeaderElectionStartedEvent, &eventData );
    if ( !m_session->IsElectionOn() || STATE_VOTING != m_state || m_term != term )
        return;

    CDRNLeaderView view;
    m_session->m_figureService->GetLocalFigures( view.m_figures );
    // who lost the leadership a moment ago is passed over, unless a round found nobody else
    view.m_figures.m_isEligible = settings.m_eligible && !( m_wasDeposed && !m_isNobodyElectable && m_nowMs < m_deposedMs + settings.m_cooldownMs ) && !HasPeerId( m_notReady, m_session->m_localPeerId );
    for ( UInt32 i=0; i<ballotRoster.m_members.size(); ++i )
    {
        UInt32 peerId = ballotRoster.m_members[ i ].m_peerId;
        if ( peerId != m_session->m_localPeerId && IsHeard( peerId ) )
            view.m_heard.push_back( peerId );
    }
    TDRNPeerIdVector notElectable( m_notElectable );
    notElectable.insert( notElectable.end(), m_notReady.begin(), m_notReady.end() );
    if ( m_isStalled )
        notElectable.push_back( ballotRoster.m_leaderPeerId );
    UInt32 number = 0;
    UInt8 random[ DRN_LEADER_SALT_SIZE + 4 ];
    while ( 0 == number )
    {
        if ( !CDRNCrypto::RandomBytes( random, sizeof( random ) ) )
        {
            OnRoundFailed( "there are no random numbers" );
            return;
        }
        number = ( (UInt32) random[ 0 ] << 24 ) | ( (UInt32) random[ 1 ] << 16 ) | ( (UInt32) random[ 2 ] << 8 ) | random[ 3 ];
    }
    m_election->SetExclusions( m_caught, notElectable );
    m_election->Begin( m_session->m_settings.m_sessionName, settings, m_session->m_localPeerId, m_ballotRoster, term, view, number, random + 4, m_nowMs );
    ReleaseHeld();
    Advance();
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::FlushElection( void )
{GUCEF_TRACE;

    CDRNElectionOutput output;
    while ( m_election->TakeOutput( output ) )
        Say( output.m_toPeerId, output.m_opcode, output.m_payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Advance( void )
{GUCEF_TRACE;

    if ( STATE_TAKING_OVER == m_state )
    {
        AdvanceTakeOver();
        return;
    }
    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    bool isPromised = STATE_WAITING == m_state && m_promisedTerm == m_term;
    if ( STATE_VOTING == m_state || ( STATE_WAITING == m_state && !isPromised ) )
    {
        m_election->OnTime( m_nowMs );
        FlushElection();
        if ( CDRNLeaderElection::PHASE_FAILED == m_election->GetPhase() )
        {
            OnRoundFailed( "the round has no result" );
            return;
        }
    }
    if ( STATE_VOTING == m_state )
    {
        if ( m_election->NeedsWitness() )
        {
            UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
            m_election->GetAggregate().GetDigest( digest );
            if ( m_witnessTerm != m_term || 0 != memcmp( digest, m_witnessDigest, sizeof( digest ) ) )
                AskWitness( m_term, m_election->GetAggregate().m_result.m_winnerPeerId, digest );
        }
        if ( CDRNLeaderElection::PHASE_DONE != m_election->GetPhase() )
            return;
        if ( m_election->GetWinner() == m_session->m_localPeerId )
        {
            BeginTakeOver();
            return;
        }
        m_state = STATE_WAITING;
        m_stateMs = m_nowMs;
        if ( m_hasTakeOver )
            AnswerTakeOver();
        return;
    }
    if ( STATE_WAITING != m_state )
        return;

    // longer than the one that is elected may take, so that it cannot go on when this member promises somebody else
    UInt64 timeoutMs = settings.m_takeOverTimeoutMs + GetSafeWaitMs() + settings.m_voteTimeoutMs + ( GetRoster().m_hasWitness ? 2 * (UInt64) settings.m_suspectAfterMs : 0 );
    if ( m_nowMs > m_stateMs + timeoutMs )
        OnRoundFailed( "the elected member does not go on" );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnRoundFailed( const char* reason )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: No new leader in term " << m_term << " on member " << m_session->m_localPeerId << ": " << reason );
    m_acks.clear();
    m_isTaken = false;
    m_hasTakeOver = false;
    m_stateMs = m_nowMs;
    if ( m_promisedTerm == m_term )
        m_promisedTo = 0;       // it cannot go on in this term any more. Another one can lead in it, by the word of others
    if ( m_isRenewal )
    {
        m_isRenewal = false;
        m_state = STATE_LED;
        m_nextRenewalMs = m_nowMs + RenewalPauseMs + Random( RenewalPauseMs );
        m_nextSuspectMs = m_nowMs;
        // who promised that it goes on counts it again
        if ( m_isHandedOver && m_session->IsSequencer() )
            SayHandOver( 0 );
        return;
    }
    if ( m_election->GetTerm() == m_term )
    {
        const CDRNLeaderAggregate& aggregate = m_election->GetAggregate();
        if ( 0 != aggregate.m_peerId && 0 == aggregate.m_result.m_winnerPeerId )
            m_isNobodyElectable = true;
        m_election->GetNextExclusions( m_caught, m_notElectable );
        if ( 0 != m_election->GetWinner() )
            LeaveOut( m_election->GetWinner() );
    }
    for ( TPeerMap::iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
        (*i).second.offeredVersion = 0;
    ++m_rounds;
    m_nextSuspectMs = m_nowMs;
    m_state = STATE_PAUSE;
    m_pauseMs = MinPauseMs + Random( MinPauseMs * 4 );
    if ( m_rounds < m_session->m_settings.m_leaderElection.m_maxRounds )
        return;

    m_state = STATE_FAILED;
    m_rounds = 0;
    m_caught.clear();
    m_notElectable.clear();
    m_notReady.clear();
    m_session->SetOnlyRelayFailures( false );
    m_session->m_memberVoteService->OnElectionFailed();
    CORE::TCloneableUInt32 eventData( m_term );
    m_session->Emit( CDRNSession::LeaderElectionFailedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::LeaveOut( UInt32 peerId )
{GUCEF_TRACE;

    // it was elected and did not go on: another one has its turn, until all had it
    if ( !HasPeerId( m_notReady, peerId ) )
        m_notReady.push_back( peerId );
    for ( UInt32 i=0; i<m_ballotRoster.m_members.size(); ++i )
    {
        const CDRNLeaderRosterMember& member = m_ballotRoster.m_members[ i ];
        if ( member.m_isEligible && IsHeard( member.m_peerId ) && !HasPeerId( m_notReady, member.m_peerId ) )
            return;
    }
    m_notReady.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::EndRounds( void )
{GUCEF_TRACE;

    m_state = STATE_LED;
    m_stateMs = m_nowMs;
    m_rounds = 0;
    m_isNobodyElectable = false;
    m_isRenewal = false;
    m_isTaken = false;
    m_hasTakeOver = false;
    m_acks.clear();
    m_held.clear();
    m_heldBytes = 0;
    m_caught.clear();
    m_notElectable.clear();
    m_notReady.clear();
    m_offeredBy.clear();
    for ( TPeerMap::iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
    {
        CPeer& peer = (*i).second;
        peer.electionTerm = 0;
        peer.jumps = 0;
        peer.heldCount = 0;
        peer.offeredVersion = 0;
    }
    m_session->SetOnlyRelayFailures( false );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::AskWitness( UInt32 term, UInt32 winnerPeerId, const UInt8* digest )
{GUCEF_TRACE;

    UInt64 now = CDRNClock::NowInMilliseconds();
    if ( term != m_witnessTerm || 0 != memcmp( m_witnessDigest, digest, sizeof( m_witnessDigest ) ) )
    {
        m_witnessTerm = term;
        m_witnessWinner = winnerPeerId;
        memmove( m_witnessDigest, digest, sizeof( m_witnessDigest ) );
        m_isWitnessAsked = false;
        m_isWitnessGiven = false;
        m_isWitnessRefused = false;
        m_witnessGivenMs = 0;
        m_witnessLeaseMs = 0;
    }
    if ( !m_isWitnessAsked )
        m_witnessAskedMs = now;
    m_isWitnessAsked = true;
    m_witnessSentMs = now;
    if ( GUCEF_NULL != m_witness )
        m_witness->RequestVote( *m_session, term, m_witnessWinner, m_witnessDigest );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::KeepWitnessLease( void )
{GUCEF_TRACE;

    if ( m_isWitnessRefused || 0 == m_witnessTerm || CDRNClock::NowInMilliseconds() < m_witnessSentMs + m_session->m_settings.m_leaderElection.m_suspectAfterMs / 4 )
        return;
    AskWitness( m_witnessTerm, m_witnessWinner, m_witnessDigest );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsWitnessLeaseValid( void ) const
{GUCEF_TRACE;

    return m_isWitnessGiven && !m_isWitnessRefused && CDRNClock::NowInMilliseconds() < m_witnessLeaseMs;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnWitnessVote( UInt32 term, const UInt8* digest, bool isGiven )
{GUCEF_TRACE;

    if ( !m_isWitnessAsked || term != m_witnessTerm || 0 != memcmp( digest, m_witnessDigest, sizeof( m_witnessDigest ) ) )
        return;
    m_isWitnessAsked = false;
    if ( isGiven )
    {
        // from the moment of the question: the vote can be older than its answer
        m_witnessLeaseMs = m_witnessAskedMs + m_session->m_settings.m_leaderElection.m_suspectAfterMs;
        if ( !m_isWitnessGiven )
            m_witnessGivenMs = CDRNClock::NowInMilliseconds();
    }
    else
        m_isWitnessRefused = true;
    m_isWitnessGiven = isGiven;
    m_election->OnWitnessVote( term, digest, isGiven, m_nowMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnTakeOver( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNLeaderTakeOver takeOver;
    if ( !takeOver.Read( reader ) || takeOver.m_peerId != fromPeerId || !IsPlausibleTerm( takeOver.m_term ) || !CanTakePart() )
        return false;
    if ( STATE_WAITING == m_state && m_promisedTerm == m_term && takeOver.m_term == m_term && m_promisedTo == fromPeerId )
    {
        Promise( !m_isRenewal );        // the answer did not arrive
        return true;
    }

    if ( IsZero( takeOver.m_digest ) )
    {
        // the leader goes on in a new term. Who promised another one the leadership waits until that one cannot go on
        // is over. The leader itself gave up the term it asked for before when it asks for a later one
        bool isBound = STATE_TAKING_OVER == m_state ||
                       ( STATE_WAITING == m_state && m_promisedTerm == m_term && !( m_isRenewal && m_promisedTo == fromPeerId ) );
        if ( m_session->IsSequencer() || fromPeerId != GetRoster().m_leaderPeerId || takeOver.m_term <= m_term || takeOver.m_term <= GetRoster().m_term ||
             takeOver.m_term <= m_promisedTerm || isBound || m_hasLeaderLeft )
        {
            Refuse( fromPeerId, takeOver.m_term );
            return true;
        }
        m_term = takeOver.m_term;
        m_takeOver = takeOver;
        m_ballotRoster = GetRoster();
        Promise( false );
        return true;
    }

    if ( takeOver.m_term < m_term || takeOver.m_term <= GetRoster().m_term )
    {
        Refuse( fromPeerId, takeOver.m_term );
        return true;
    }
    if ( takeOver.m_term != m_term || ( STATE_VOTING != m_state && STATE_WAITING != m_state ) || m_isRenewal )
        return true;        // it comes again
    if ( m_hasTakeOver && fromPeerId != m_election->GetAggregate().m_result.m_winnerPeerId )
        return true;
    m_takeOver = takeOver;
    m_hasTakeOver = true;
    Advance();
    if ( STATE_WAITING == m_state && m_hasTakeOver && m_promisedTerm != m_term )
        AnswerTakeOver();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::AnswerTakeOver( void )
{GUCEF_TRACE;

    // the result this member has itself decides, not what the message says
    UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
    m_election->GetAggregate().GetDigest( digest );
    m_hasTakeOver = false;
    if ( m_election->GetWinner() == m_takeOver.m_peerId && 0 != m_takeOver.m_peerId && 0 == memcmp( digest, m_takeOver.m_digest, sizeof( digest ) ) )
        Promise( true );
    else
        Refuse( m_takeOver.m_peerId, m_takeOver.m_term );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::Promise( bool isElected )
{GUCEF_TRACE;

    if ( STATE_WAITING != m_state || m_promisedTerm != m_term )
        m_stateMs = m_nowMs;
    m_state = STATE_WAITING;
    m_isRenewal = !isElected;
    m_promisedTerm = m_term;
    m_promisedTo = m_takeOver.m_peerId;
    if ( !isElected )
    {
        // it can lead again: it counts, and has a vote
        m_isLeaderStopped = false;
        m_leaderBlocks = CDRNLeaderTakeOverAck();
    }
    m_session->m_leadershipUsers->Suspend();
    CDRNLeaderTakeOverAck ack;
    ack.m_hasPromisedOther = HasPromisedOther( m_promisedTo );
    if ( !HasPeerId( m_promises, m_promisedTo ) )
        m_promises.push_back( m_promisedTo );
    ack.m_term = m_term;
    ack.m_rosterVersion = m_ballotRoster.m_version;
    ack.m_peerId = m_session->m_localPeerId;
    ack.m_highestTerm = m_term;
    ack.m_isAccepted = m_session->m_leadershipUsers->WriteContributions( ack.m_blocks );
    if ( !ack.m_isAccepted )
        ack.m_blocks.clear();
    CORE::CDynamicBuffer payload;
    Encode( ack, payload );
    Say( m_promisedTo, DRN_SESSION_TAKEOVER_ACK, payload );
    // no message of a round said it: one that was elected before and counts on this member has to hear it
    if ( !isElected )
        Refuse( 0, m_term );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::BeginTakeOver( void )
{GUCEF_TRACE;

    m_state = STATE_TAKING_OVER;
    m_stateMs = m_nowMs;
    m_isTaken = false;
    m_readyMs = 0;
    m_takeOverNodeTime = CDRNClock::NowInMilliseconds();
    m_enoughNodeTime = 0;
    m_nextTakeOverMs = m_nowMs + TakeOverIntervalMs;
    m_promisedTerm = m_term;
    m_promisedTo = m_session->m_localPeerId;
    m_acks.clear();
    m_takeOver = CDRNLeaderTakeOver();
    m_takeOver.m_term = m_term;
    m_takeOver.m_rosterVersion = m_ballotRoster.m_version;
    m_takeOver.m_peerId = m_session->m_localPeerId;
    m_takeOver.m_sessionTime = m_session->GetSessionTime();
    if ( !m_isRenewal )
    {
        m_election->GetAggregate().GetDigest( m_takeOver.m_digest );
        m_takeOver.m_checks = m_election->GetChecks();
        m_needsWitness = m_takeOver.m_checks.size() < m_ballotRoster.GetQuorum();
    }
    m_session->m_leadershipUsers->Suspend();
    CDRNLeaderTakeOverAck own;
    own.m_term = m_term;
    own.m_rosterVersion = m_ballotRoster.m_version;
    own.m_peerId = m_session->m_localPeerId;
    own.m_isAccepted = true;
    own.m_highestTerm = m_term;
    own.m_hasPromisedOther = HasPromisedOther( own.m_peerId );
    if ( !m_session->m_leadershipUsers->WriteContributions( own.m_blocks ) )
    {
        OnRoundFailed( "the state of this member is too large" );
        return;
    }
    m_acks.push_back( own );
    m_isOtherPossible = own.m_hasPromisedOther;
    CORE::CDynamicBuffer payload;
    Encode( m_takeOver, payload );
    Say( 0, DRN_SESSION_TAKEOVER, payload );
    if ( m_isRenewal && m_needsWitness )
    {
        UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
        CDRNCrypto::Sha256( payload.GetConstBufferPtr(), payload.GetDataSize(), digest );
        AskWitness( m_term, m_session->m_localPeerId, digest );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::BeginRenewal( void )
{GUCEF_TRACE;

    UInt32 term = m_term > GetRoster().m_term ? m_term : GetRoster().m_term;
    for ( TPeerMap::const_iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
    {
        if ( (*i).second.electionTerm > term && IsPlausibleTerm( (*i).second.electionTerm ) )
            term = (*i).second.electionTerm;
    }
    m_term = term + 1;
    m_ballotRoster = GetRoster();
    m_isRenewal = true;
    m_isCut = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: The leader " << m_session->m_localPeerId << " asks to go on in term " << m_term );
    BeginTakeOver();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnTakeOverAck( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    CDRNLeaderTakeOverAck ack;
    if ( !ack.Read( reader ) || ack.m_peerId != fromPeerId )
        return false;
    CPeer& peer = *GetPeer( fromPeerId );
    if ( !ack.m_isAccepted )
    {
        if ( ack.m_term < GetRoster().m_term )
            SendResumeTo( fromPeerId );     // it waits for one that did not arrive
        if ( ack.m_highestTerm <= GetRoster().m_term )
            return true;
        if ( !IsPlausibleTerm( ack.m_highestTerm ) )
            return false;
        if ( peer.electionTerm < ack.m_highestTerm )
            peer.electionTerm = ack.m_highestTerm;
        if ( m_session->IsSequencer() && STATE_LED == m_state && GUCEF_NULL != GetRoster().FindMember( fromPeerId ) )
        {
            peer.isDeparted = true;
            m_isRenewalWanted = true;
        }
        return true;
    }
    if ( STATE_TAKING_OVER != m_state || ack.m_term != m_term )
        return true;        // late
    // in a renewal a member can have another version: IsEnough() counts it in each one it is in
    if ( !m_isRenewal && ( ack.m_rosterVersion != m_ballotRoster.m_version || GUCEF_NULL == m_ballotRoster.FindMember( fromPeerId ) ) )
        return true;
    for ( UInt32 i=0; i<m_acks.size(); ++i )
    {
        if ( m_acks[ i ].m_peerId == fromPeerId )
            return true;
    }
    m_acks.push_back( ack );
    m_isOtherPossible = m_isOtherPossible || ack.m_hasPromisedOther;
    Advance();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::AdvanceTakeOver( void )
{GUCEF_TRACE;

    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    if ( !m_isRenewal )
    {
        m_election->OnTime( m_nowMs );
        FlushElection();
        if ( CDRNLeaderElection::PHASE_DONE != m_election->GetPhase() )
        {
            OnRoundFailed( "the result does not stand" );
            return;
        }
    }
    // by the clock of the node: the others count on it also when this node stood still
    UInt64 now = CDRNClock::NowInMilliseconds();
    const bool isTakenInTime = m_isTaken && m_session->m_leadershipUsers->AreReady();
    if ( now > m_takeOverNodeTime + settings.m_takeOverTimeoutMs + ( isTakenInTime ? GetSafeWaitMs() : m_needsWitness ? (UInt64) settings.m_suspectAfterMs : 0 ) )
    {
        OnRoundFailed( "taking over took too long" );
        return;
    }
    if ( m_needsWitness )
        KeepWitnessLease();

    TDRNPeerIdVector voters;
    for ( UInt32 i=0; i<m_acks.size(); ++i )
    {
        // who went on to a later term holds to nothing it promised in this one
        const CPeer* peer = FindPeer( m_acks[ i ].m_peerId );
        if ( GUCEF_NULL == peer || peer->electionTerm <= m_term )
            voters.push_back( m_acks[ i ].m_peerId );
    }
    if ( m_nowMs >= m_nextTakeOverMs )
    {
        m_nextTakeOverMs = m_nowMs + TakeOverIntervalMs;
        CORE::CDynamicBuffer payload;
        Encode( m_takeOver, payload );
        for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
        {
            const CDRNSession::CMember* member = m_session->m_members[ i ];
            if ( GUCEF_NULL != member && !member->isLocal && member->known && !HasPeerId( voters, member->peerId ) )
                Say( member->peerId, DRN_SESSION_TAKEOVER, payload );
        }
    }

    UInt32 votes = (UInt32) voters.size();
    const UInt32 witnessVotes = m_needsWitness && m_ballotRoster.IsWitnessCounted() && IsWitnessLeaseValid() ? 1 : 0;
    // half of the members do as long as no other one can have a quorum. A member that promised one could make that quorum
    const bool isQuorumNeeded = m_isHandedOver || m_isOtherPossible;
    const bool isWitnessUsed = m_isRenewal ? !IsEnough( voters, 0, isQuorumNeeded ) : votes < m_ballotRoster.GetQuorum();
    if ( isWitnessUsed && ( m_isRenewal ? !IsEnough( voters, witnessVotes, isQuorumNeeded ) : votes + witnessVotes < m_ballotRoster.GetQuorum() ) )
    {
        m_enoughNodeTime = 0;
        return;
    }
    if ( 0 == m_enoughNodeTime )
        m_enoughNodeTime = now;
    if ( !m_isTaken )
    {
        // what more members know is worth a moment
        if ( 0 == m_readyMs )
            m_readyMs = m_nowMs;
        UInt32 heard = 0;
        for ( UInt32 i=0; i<m_ballotRoster.m_members.size(); ++i )
        {
            if ( IsHeard( m_ballotRoster.m_members[ i ].m_peerId ) )
                ++heard;
        }
        if ( votes < heard && m_nowMs < m_readyMs + settings.m_gatherMs / 2 )
            return;
        TDRNLeaderTakeOverAckVector answers( m_acks );
        if ( 0 != m_leaderBlocks.m_peerId && !m_isRenewal )
            answers.push_back( m_leaderBlocks );
        if ( !m_session->m_leadershipUsers->Take( answers ) )
        {
            if ( m_session->IsElectionOn() )
                OnRoundFailed( "a user of the leadership cannot take it over" );
            return;
        }
        if ( !m_session->IsElectionOn() || STATE_TAKING_OVER != m_state )
            return;
        m_isTaken = true;
    }
    if ( !m_session->m_leadershipUsers->AreReady() )
        return;
    if ( !IsOldLeaderDone( now ) )
        return;
    // a leader before may still rest on the vote the witness gave it
    if ( isWitnessUsed && now < m_witnessGivenMs + settings.m_suspectAfterMs )
        return;
    CompleteTakeOver();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLeaderService::GetSafeWaitMs( void ) const
{GUCEF_TRACE;

    // the longest IsOldLeaderDone() and the vote of the witness can hold up a member that is ready
    return CDRNLeaderElectionSettings::GetNewLeaderWaitMs( m_session->m_settings.m_leaderElection.m_suspectAfterMs, m_session->m_node->GetSettings().m_echoIntervalMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsOldLeaderDone( UInt64 now ) const
{GUCEF_TRACE;

    // it said so, or takes part in this round, for which it stopped. Of a leader in a term between nothing is known
    const CDRNLeaderRoster& roster = GetRoster();
    const CPeer* leader = FindPeer( roster.m_leaderPeerId );
    if ( !m_isOtherPossible && ( m_isLeaderStopped || m_session->IsSequencer() || ( GUCEF_NULL != leader && leader->electionTerm >= m_term ) ) )
        return true;

    // it stops suspectAfterMs after it heard too few. Nobody else can tell since when that is so: the way to it can end later
    // than the way from it. Those that promised are heard by it as its followers until they promised, and not after that:
    // either their messages of the round reach it, or nothing of them does
    return 0 != m_enoughNodeTime && now >= m_enoughNodeTime + GetSafeWaitMs();
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CompleteTakeOver( void )
{GUCEF_TRACE;

    // a version under way that the members of this change are enough for holds with it
    const CDRNLeaderRoster* underWay = m_session->m_rosterService->GetRosterUnderWay();
    CDRNLeaderRoster roster( GUCEF_NULL != underWay ? *underWay : GetRoster() );
    const CDRNLeaderTakeOver result( m_takeOver );
    const UInt32 oldLeaderPeerId = roster.m_leaderPeerId;
    const bool wasLeader = m_session->IsSequencer();
    const bool isPlanned = m_isLeaderStopped;
    const bool hasLeft = m_hasLeaderLeft && !wasLeader;
    TDRNPeerIdVector left( m_left );
    roster.m_term = m_term;
    for ( UInt32 i=0; i<m_acks.size(); ++i )
    {
        if ( roster.m_version < m_acks[ i ].m_rosterVersion && 0 == ( m_acks[ i ].m_rosterVersion & LeaderStoppedFlag ) )
            roster.m_version = m_acks[ i ].m_rosterVersion;
    }
    ++roster.m_version;
    roster.m_leaderPeerId = m_session->m_localPeerId;
    roster.m_progress = m_session->m_leadershipUsers->GetProgress();
    for ( UInt32 i=0; i<roster.m_members.size(); )
    {
        if ( hasLeft && roster.m_members[ i ].m_peerId == oldLeaderPeerId )
        {
            roster.m_members.erase( roster.m_members.begin() + i );
            continue;
        }
        roster.m_members[ i ].m_isMissing = !IsHeard( roster.m_members[ i ].m_peerId );
        ++i;
    }
    if ( !wasLeader )
        roster.m_nextPeerId = m_session->GetNextPeerIdAfterChange( roster );

    if ( wasLeader )
        m_session->m_rosterService->AdoptRoster( roster );
    else
    if ( !m_session->BecomeLeader( roster, m_session->GetSessionTime() ) )
    {
        OnRoundFailed( "this member cannot lead" );
        return;
    }
    OnTermOfRoster( roster.m_term );
    TDRNLeadershipBlockVector blocks;
    if ( !m_session->m_leadershipUsers->WriteResumes( blocks ) )
    {
        // too large for the others: another one has to lead, and this one cannot follow with what it did
        LeaveNow( DRN_LEAVE_LEFT );
        return;
    }
    m_resumeBlocks = blocks;
    m_hasResume = true;
    for ( TPeerMap::iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
        (*i).second.isDeparted = (*i).second.electionTerm > roster.m_term;
    EndRounds();
    m_isCut = false;
    m_isRenewalWanted = false;
    m_isHandedOver = false;
    for ( TPeerMap::iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
    {
        CPeer& peer = (*i).second;
        peer.isSuspecting = false;
        peer.isLeaderStopped = false;
        peer.resumeSentMs = 0;
    }
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        // the order is that of the link: RESUME comes before what the users send from here on
        if ( roster.m_members[ i ].m_peerId != m_session->m_localPeerId )
            SendResumeTo( roster.m_members[ i ].m_peerId );
    }
    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        // members the roster does not have yet
        const CDRNSession::CMember* member = m_session->m_members[ i ];
        if ( GUCEF_NULL != member && !member->isLocal && member->known && GUCEF_NULL == roster.FindMember( member->peerId ) && ( !hasLeft || member->peerId != oldLeaderPeerId ) )
            SendResumeTo( member->peerId );
    }

    bool goesOn = m_session->m_leadershipUsers->Resume( blocks );
    if ( !m_session->IsElectionOn() )
        return;
    if ( !goesOn )
    {
        LeaveNow( DRN_LEAVE_LEFT );
        return;
    }
    TellChange( oldLeaderPeerId, false, isPlanned, result );
    if ( hasLeft && m_session->IsElectionOn() )
        m_session->RemoveMember( oldLeaderPeerId, DRN_LEAVE_LEFT, true );
    for ( UInt32 i=0; i<left.size() && m_session->IsElectionOn() && m_session->IsSequencer(); ++i )
    {
        if ( !IsHeard( left[ i ] ) )
            m_session->RemoveMember( left[ i ], DRN_LEAVE_LEFT, true );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::TellChange( UInt32 oldLeaderPeerId, bool wasLeader, bool isPlanned, const CDRNLeaderTakeOver& result )
{GUCEF_TRACE;

    m_wasChanged = true;
    m_lastChangeMs = m_nowMs;
    if ( wasLeader )
    {
        m_wasDeposed = true;
        m_deposedMs = m_nowMs;
    }
    m_isSuspecting = false;
    m_isStalled = false;
    m_isLeaderStopped = false;
    m_hasLeaderLeft = false;
    m_leaderBlocks = CDRNLeaderTakeOverAck();
    m_left.clear();
    m_laterSinceMs = 0;
    m_newcomerSinceMs = 0;
    m_betterSinceMs = 0;

    // who missed the change needs the word of more than one member
    SendSuspicion( 0, CDRNLeaderSuspicion::STATE_HEARD );
    m_session->OnLeadershipGoesOn();

    CDRNLeaderChangeInfoEventData eventData;
    CDRNLeaderChangeInfo& info = eventData.GetData();
    info.m_term = GetRoster().m_term;
    info.m_oldLeaderPeerId = oldLeaderPeerId;
    info.m_newLeaderPeerId = m_session->m_sequencerPeerId;
    info.m_isLocalLeader = m_session->IsSequencer();
    info.m_isPlanned = isPlanned;
    if ( result.m_term == info.m_term )
    {
        memcpy( info.m_digest, result.m_digest, sizeof( info.m_digest ) );
        info.m_checks = result.m_checks;
    }
    m_session->Emit( CDRNSession::LeaderChangedEvent, &eventData );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::IsConfirmed( UInt32 term, UInt32 leaderPeerId ) const
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    // the leader of this member goes on. It got its quorum, whoever of that left since, and its word counts for the roster as
    // well. Only while it is heard: a message in its name that another member passes on is not taken then
    if ( leaderPeerId == roster.m_leaderPeerId && !m_session->IsSequencer() && IsLeaderHeard() )
        return true;
    UInt32 self = GUCEF_NULL != roster.FindMember( m_session->m_localPeerId ) ? 1 : 0;
    UInt32 forIt = 0;
    UInt32 against = self;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        UInt32 peerId = roster.m_members[ i ].m_peerId;
        const CPeer* peer = FindPeer( peerId );
        if ( peerId == m_session->m_localPeerId || GUCEF_NULL == peer || !IsHeard( peerId ) )
            continue;
        if ( peerId == leaderPeerId || ( peer->ledTerm == term && peer->ledBy == leaderPeerId ) )
            ++forIt;
        else
        if ( peer->ledTerm == roster.m_term )
            ++against;
    }
    UInt32 quorum = roster.GetQuorum() - ( roster.IsWitnessCounted() ? 1 : 0 );
    if ( IsLed() && ( m_session->IsSequencer() || IsLeaderHeard() ) )
        return forIt >= quorum;     // nothing is missed here: it takes a quorum of others
    if ( forIt + self >= quorum )
        return true;
    // the others of the quorum can be gone by now
    return against < quorum && 0 != m_laterSinceMs && m_nowMs > m_laterSinceMs + m_session->m_settings.m_leaderElection.m_askAfterMs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnResume( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 term = 0;
    UInt32 version = 0;
    UInt64 sessionTime = 0;
    CDRNLeaderRoster roster;
    TDRNLeadershipBlockVector blocks;
    if ( !reader.ReadVarUInt32( term ) || !reader.ReadVarUInt32( version ) || !roster.Read( reader ) || !reader.ReadVarUInt64( sessionTime ) ||
         !ReadBlocks( reader, blocks ) || roster.m_term != term || roster.m_version != version || roster.m_leaderPeerId != fromPeerId ||
         GUCEF_NULL == roster.FindMember( fromPeerId ) || roster.m_nextPeerId <= roster.m_members[ roster.m_members.size() - 1 ].m_peerId ||
         sessionTime > CDRNLatencyMeter::MaxStatedTime || !IsPlausibleTerm( term ) )
        return false;
    if ( term <= GetRoster().m_term )
    {
        if ( term == GetRoster().m_term && fromPeerId == GetRoster().m_leaderPeerId )
            SayFollowing();     // this member has it
        return true;
    }
    // the one it promised a later term gave up, or went on without this member: only that promise binds, not its term
    const bool isEarlier = term < m_promisedTerm;
    if ( isEarlier && 0 != m_promisedTo )
    {
        Refuse( fromPeerId, term );
        return true;
    }

    CPeer& peer = *GetPeer( fromPeerId );
    peer.ledTerm = term;
    peer.ledBy = fromPeerId;
    const bool isPromised = m_promisedTerm == term && m_promisedTo == fromPeerId;
    const bool isElected = m_election->GetTerm() == term && m_election->GetWinner() == fromPeerId;
    // a promise to itself binds nobody: when another member leads in the term it cannot go on in it
    const bool isBound = m_promisedTerm == term && !isPromised && 0 != m_promisedTo && m_promisedTo != m_session->m_localPeerId;
    if ( isBound || ( !isPromised && !isElected && !IsConfirmed( term, fromPeerId ) ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNLeaderService: Member " << fromPeerId << " says that it leads in term " << term << ", which is not confirmed" );
        return true;        // CheckLaterLeadership() asks the others
    }

    UInt32 localPeerId = m_session->m_localPeerId;
    if ( GUCEF_NULL == roster.FindMember( localPeerId ) && CanTakePart() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: The session went on without this member" );
        LeaveNow( DRN_LEAVE_LINK_LOST );
        return true;
    }
    CDRNLeaderTakeOver result;
    if ( isElected )
    {
        result.m_term = term;
        m_election->GetAggregate().GetDigest( result.m_digest );
        result.m_checks = m_election->GetChecks();
    }
    const bool wasLeader = m_session->IsSequencer();
    const bool isPlanned = m_isLeaderStopped || m_isHandedOver;
    const UInt32 oldLeaderPeerId = GetRoster().m_leaderPeerId;
    m_session->m_leadershipUsers->Suspend();
    if ( !m_session->FollowLeader( roster, sessionTime ) )
        return false;
    const TDRNPeerIdVector promises( m_promises );
    OnTermOfRoster( term );
    m_leftFollowers.clear();
    if ( m_term < term )
        m_term = term;
    if ( isEarlier )
        m_promises = promises;      // the one it promised the later term can lead in it all the same
    else
    {
        m_promisedTerm = term;
        m_promisedTo = fromPeerId;
    }
    EndRounds();
    m_isCut = false;
    m_isRenewalWanted = false;
    m_isHandedOver = false;
    m_needsWitness = false;
    m_hasResume = false;
    m_resumeBlocks.clear();
    for ( TPeerMap::iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
    {
        (*i).second.isSuspecting = false;
        (*i).second.isLeaderStopped = false;
        (*i).second.isDeparted = false;
    }
    bool goesOn = m_session->m_leadershipUsers->Resume( blocks );
    if ( !m_session->IsElectionOn() )
        return true;
    if ( !goesOn )
    {
        LeaveNow( DRN_LEAVE_LEFT );
        return true;
    }
    SayFollowing();
    TellChange( oldLeaderPeerId, wasLeader, isPlanned, result );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SayFollowing( void )
{GUCEF_TRACE;

    // one that was in a later term says so instead, CheckSuspicion()
    if ( STATE_LED == m_state && !m_isSuspecting && !IsPastRoster() )
        SendSuspicion( GetRoster().m_leaderPeerId, CDRNLeaderSuspicion::STATE_HEARD );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckFollowers( void )
{GUCEF_TRACE;

    // RESUME goes over the link with the member only and is lost with it. Who still hears the leader before does not ask for
    // it, unless it hears of a later term
    if ( !m_session->IsSequencer() || !m_hasResume || m_nowMs < m_nextFollowersMs )
        return;
    m_nextFollowersMs = m_nowMs + FollowersIntervalMs;
    for ( TPeerMap::const_iterator i=m_peers.begin(); i!=m_peers.end(); ++i )
    {
        if ( (*i).second.knownTerm == GetRoster().m_term || !IsHeard( (*i).first ) )
            continue;
        if ( IsLed() )
            SendSuspicion( (*i).first, CDRNLeaderSuspicion::STATE_HEARD );
        else
            SendResumeTo( (*i).first );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::HandOver( void )
{GUCEF_TRACE;

    if ( !HasParts() || !CanTakePart() || !m_session->IsSequencer() || !IsLed() )
        return false;
    const CDRNLeaderRoster& roster = GetRoster();
    UInt32 heard = 0;
    bool isAnyEligible = false;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        if ( roster.m_members[ i ].m_peerId == m_session->m_localPeerId || !IsHeard( roster.m_members[ i ].m_peerId ) )
            continue;
        ++heard;
        isAnyEligible = isAnyEligible || roster.m_members[ i ].m_isEligible;
    }
    // more than half of the others, who elect without this member
    if ( !isAnyEligible || heard < ( roster.m_members.size() - 1 ) / 2 + 1 )
        return false;

    m_session->m_leadershipUsers->Suspend();
    m_isHandedOver = true;
    m_handedOverMs = m_nowMs;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: The leader " << m_session->m_localPeerId << " hands over" );
    SayHandOver( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::SayHandOver( UInt32 toPeerId )
{GUCEF_TRACE;

    const CDRNLeaderRoster& roster = GetRoster();
    TDRNLeadershipBlockVector blocks;
    if ( !m_session->m_leadershipUsers->WriteContributions( blocks ) )
        blocks.clear();
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( roster.m_term );
    writer.WriteVarUInt32( roster.m_version );
    roster.Write( writer );
    WriteBlocks( writer, blocks );
    payload.SetDataSize( writer.GetOffset() );
    Say( toPeerId, DRN_SESSION_HAND_OVER, payload );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::HandOverAndLeave( void )
{GUCEF_TRACE;

    if ( m_isLeaving && m_isHandedOver )
        return false;       // asked for the second time: at once
    if ( !m_isHandedOver && !HandOver() )
        return false;
    m_isLeaving = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderService::OnHandOver( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 term = 0;
    UInt32 version = 0;
    CDRNLeaderRoster roster;
    TDRNLeadershipBlockVector blocks;
    if ( !reader.ReadVarUInt32( term ) || !reader.ReadVarUInt32( version ) || !roster.Read( reader ) || !ReadBlocks( reader, blocks ) ||
         roster.m_term != term || roster.m_version != version || 0 != ( version & LeaderStoppedFlag ) || roster.m_leaderPeerId != GetRoster().m_leaderPeerId ||
         GUCEF_NULL == roster.FindMember( roster.m_leaderPeerId ) || roster.m_nextPeerId <= roster.m_members[ roster.m_members.size() - 1 ].m_peerId )
        return false;
    if ( term != GetRoster().m_term || m_session->IsSequencer() )
        return true;
    if ( fromPeerId != GetRoster().m_leaderPeerId )
    {
        OnOfferedRoster( fromPeerId, roster );
        return true;
    }
    if ( version > GetRoster().m_version )
        m_session->m_rosterService->AdoptRoster( roster );
    if ( !CanTakePart() )
        return true;
    m_leaderBlocks = CDRNLeaderTakeOverAck();
    m_leaderBlocks.m_term = term;
    m_leaderBlocks.m_rosterVersion = version;
    m_leaderBlocks.m_peerId = blocks.empty() ? 0 : fromPeerId;
    m_leaderBlocks.m_isAccepted = true;
    m_leaderBlocks.m_blocks = blocks;
    const bool isKnown = m_isLeaderStopped;
    m_isLeaderStopped = true;
    m_session->m_leadershipUsers->Suspend();
    if ( !isKnown )
        StartSuspecting( "the leader hands over", false );
    if ( m_session->IsElectionOn() )
        CheckStart();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnOfferedRoster( UInt32 fromPeerId, const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    const CDRNLeaderRoster& own = GetRoster();
    if ( !m_isSuspecting || roster.m_version <= own.m_version || STATE_WAITING == m_state || STATE_TAKING_OVER == m_state ||
         GUCEF_NULL == own.FindMember( fromPeerId ) || GUCEF_NULL == roster.FindMember( m_session->m_localPeerId ) )
        return;
    CORE::CDynamicBuffer offered;
    CORE::CDynamicBuffer before;
    Encode( roster, offered );
    Encode( m_offeredRoster, before );
    if ( m_offeredBy.empty() || offered.GetDataSize() != before.GetDataSize() || 0 != memcmp( offered.GetConstBufferPtr(), before.GetConstBufferPtr(), offered.GetDataSize() ) )
    {
        m_offeredRoster = roster;
        m_offeredBy.clear();
    }
    for ( UInt32 i=0; i<m_offeredBy.size(); ++i )
    {
        if ( m_offeredBy[ i ] == fromPeerId )
            return;
    }
    m_offeredBy.push_back( fromPeerId );

    // the word of one member does when it makes an election no easier: it cannot remove who would object
    bool isHarmless = roster.GetQuorum() >= own.GetQuorum() && roster.m_hasWitness == own.m_hasWitness;
    for ( UInt32 i=0; i<own.m_members.size() && isHarmless; ++i )
        isHarmless = GUCEF_NULL != roster.FindMember( own.m_members[ i ].m_peerId );
    if ( !isHarmless && m_offeredBy.size() < 2 )
        return;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: Member " << m_session->m_localPeerId << " takes roster version " << roster.m_version << " from another member" );
    m_offeredBy.clear();
    m_session->m_rosterService->AdoptRoster( roster );
    m_nextSuspectMs = m_nowMs;      // the others learn that it has it
    if ( STATE_VOTING == m_state )
    {
        m_state = STATE_PAUSE;
        m_stateMs = m_nowMs;
        m_pauseMs = MinPauseMs;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckLeadership( void )
{GUCEF_TRACE;

    if ( !m_session->IsSequencer() || STATE_LED != m_state )
        return;
    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    const CDRNLeaderRoster& roster = GetRoster();
    const bool isCounted = roster.IsWitnessCounted();
    TDRNPeerIdVector heard;
    GetHeard( heard, true );
    if ( m_isHandedOver )
    {
        // nobody took it: a quorum has to agree that this member goes on, as the others can elect without it
        if ( m_nowMs >= m_handedOverMs + 2 * (UInt64) settings.m_takeOverTimeoutMs )
        {
            if ( m_isLeaving )
                LeaveNow( DRN_LEAVE_SESSION_CLOSED );
            else
            if ( m_nowMs >= m_nextRenewalMs && 0 == m_laterSinceMs && IsEnough( heard, 0, true ) )
            {
                m_needsWitness = false;
                BeginRenewal();
            }
        }
        return;
    }

    TDRNPeerIdVector followers;
    GetHeard( followers, false );
    bool isEnough = IsEnough( followers, 0, false );
    if ( isEnough )
        m_needsWitness = false;
    else
    if ( isCounted && IsEnough( followers, 1, false ) && m_witnessTerm == roster.m_term && !m_isCut )
    {
        m_needsWitness = true;
        KeepWitnessLease();
        if ( !m_session->IsElectionOn() )
            return;
        isEnough = IsWitnessLeaseValid();
    }
    if ( !isEnough && !m_isCut )
    {
        m_isCut = true;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: The leader " << m_session->m_localPeerId << " hears " << followers.size() << " of the " << roster.GetLeaderMinimum() << " members it needs, and stops" );
        m_session->m_leadershipUsers->Suspend();
    }
    if ( ( !m_isCut && !m_isRenewalWanted ) || m_nowMs < m_nextRenewalMs || 0 != m_laterSinceMs ||
         ( !m_isCut && m_wasChanged && m_nowMs < m_lastChangeMs + MinRenewalIntervalMs ) )
        return;
    const bool canWitnessHelp = isCounted && GUCEF_NULL != m_witness && !( m_isWitnessRefused && m_witnessTerm >= roster.m_term );
    // it asked before, and there can be another leader
    if ( !IsEnough( heard, canWitnessHelp ? 1 : 0, m_isOtherPossible ) )
    {
        m_askedMs = 0;
        return;
    }
    if ( m_isCut )
    {
        // they can have another leader since: a term of its own would only disturb that one
        if ( 0 == m_askedMs )
        {
            m_askedMs = m_nowMs;
            SendSuspicion( 0, CDRNLeaderSuspicion::STATE_HEARD );
        }
        if ( m_nowMs < m_askedMs + AnswerMs )
            return;
        m_askedMs = 0;
    }
    m_needsWitness = !IsEnough( heard, 0, m_isOtherPossible );
    BeginRenewal();
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckLaterLeadership( void )
{GUCEF_TRACE;

    UInt32 term = GetRoster().m_term;
    bool isLater = false;
    for ( TPeerMap::const_iterator i=m_peers.begin(); i!=m_peers.end() && !isLater; ++i )
        isLater = (*i).second.ledTerm > term && (*i).second.ledBy != m_session->m_localPeerId && IsHeard( (*i).first );
    if ( isLater )
    {
        // one member that says so holds up nobody that has the word of a quorum for this term
        const CDRNLeaderRoster& roster = GetRoster();
        UInt32 against = 1;
        for ( UInt32 i=0; i<roster.m_members.size(); ++i )
        {
            const CPeer* peer = FindPeer( roster.m_members[ i ].m_peerId );
            if ( GUCEF_NULL != peer && peer->ledTerm == term && IsHeard( roster.m_members[ i ].m_peerId ) )
                ++against;
        }
        isLater = against < roster.GetQuorum() || ( !m_session->IsSequencer() && !IsLed() );
        // what the others said can be older than the later term: a member that follows asks them now and then all the same
        if ( !isLater && !m_session->IsSequencer() && m_nowMs >= m_nextAskMs )
        {
            m_nextAskMs = m_nowMs + FollowersIntervalMs;
            SendSuspicion( 0, m_isSuspecting ? CDRNLeaderSuspicion::STATE_SUSPECTED : CDRNLeaderSuspicion::STATE_HEARD );
        }
    }
    if ( !isLater )
    {
        m_laterSinceMs = 0;
        return;
    }
    if ( 0 == m_laterSinceMs )
        m_laterSinceMs = m_nowMs;
    if ( m_nowMs < m_nextAskMs )
        return;
    m_nextAskMs = m_nowMs + AskIntervalMs;
    SendSuspicion( 0, m_isSuspecting ? CDRNLeaderSuspicion::STATE_SUSPECTED : CDRNLeaderSuspicion::STATE_HEARD );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckRebalance( void )
{GUCEF_TRACE;

    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    if ( !settings.m_rebalance || !m_session->IsSequencer() || !IsLed() || ( m_wasChanged && m_nowMs < m_lastChangeMs + settings.m_cooldownMs ) )
    {
        m_betterSinceMs = 0;
        return;
    }
    if ( m_nowMs < m_nextRankingMs )
        return;
    m_nextRankingMs = m_nowMs + SuspectIntervalMs;
    TDRNLeaderScoreVector ranking;
    m_session->GetLeaderRanking( ranking );
    if ( ranking.empty() || ranking[ 0 ].m_peerId == m_session->m_localPeerId || !IsHeard( ranking[ 0 ].m_peerId ) )
        m_betterSinceMs = 0;
    else
    if ( 0 == m_betterSinceMs )
        m_betterSinceMs = m_nowMs;
    else
    if ( m_nowMs >= m_betterSinceMs + BetterMemberMs )
    {
        m_betterSinceMs = 0;
        HandOver();
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckNewcomer( void )
{GUCEF_TRACE;

    // no election counts a member that no roster names: without the leader that admitted it nobody knows it
    if ( m_session->IsSequencer() || IsLeaderHeard() )
    {
        m_newcomerSinceMs = 0;
        return;
    }
    if ( 0 == m_newcomerSinceMs )
        m_newcomerSinceMs = m_nowMs;
    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    if ( m_nowMs > m_newcomerSinceMs + settings.m_suspectAfterMs + 2 * (UInt64) settings.m_takeOverTimeoutMs )
        LeaveNow( DRN_LEAVE_LINK_LOST );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::CheckOtherSide( void )
{GUCEF_TRACE;

    CDRNReconnector::CMeeting meeting;
    if ( !m_session->m_reconnector->GetMeeting( meeting ) || !meeting.isOwnToEnd )
        return;
    if ( !m_otherSideLink.IsNULL() )
    {
        if ( m_otherSideLink->IsClosed() )
            m_otherSideLink.Unlink();       // again from the start, the application knows
        else
        if ( m_nowMs >= m_otherSideToldMs + OtherSideNoticeMs )
        {
            CDRNPeerLinkPtr link = m_otherSideLink;
            m_otherSideLink.Unlink();
            m_session->JoinOtherSide( link, meeting.peerId, meeting.ticket );
        }
        return;
    }
    if ( m_otherSideConnector.IsNULL() )
    {
        // nothing is given up before there is a link with the other one: it can be that only the other one gets through
        if ( m_nowMs < m_nextOtherSideMs )
            return;
        m_nextOtherSideMs = m_nowMs + m_session->m_settings.m_directLinkRetryMaxMs;
        CDRNEndpointList usable;
        m_session->m_meshLinks->GetUsableEndpoints( meeting.endpoints, usable );
        if ( !usable.IsEmpty() )
            m_otherSideConnector = m_session->m_node->ConnectToNamedEndpoints( usable, true );
        return;
    }
    if ( !m_otherSideConnector->IsDone() )
        return;
    if ( m_otherSideConnector->HasSucceeded() )
        m_otherSideLink = m_otherSideConnector->GetLink();
    m_otherSideConnector.Unlink();
    if ( m_otherSideLink.IsNULL() || 0 != m_otherSideToldMs )
        return;
    // the application hears of it before anything is lost, and can leave
    m_otherSideToldMs = m_nowMs;
    m_session->NotifyOtherSideStays( meeting.peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::EndOtherSide( void )
{GUCEF_TRACE;

    CDRNConnectorPtr connector = m_otherSideConnector;
    CDRNPeerLinkPtr link = m_otherSideLink;
    m_otherSideConnector.Unlink();
    m_otherSideLink.Unlink();
    if ( !connector.IsNULL() )
    {
        connector->Cancel();
        if ( link.IsNULL() )
            link = connector->GetLink();
    }
    if ( !link.IsNULL() && !link->IsClosed() )
        link->Close( DRN_LINKREASON_CLOSED_BY_APP, "the session ended" );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::LeaveNow( UInt32 reason )
{GUCEF_TRACE;

    // in good order, so that nobody waits for it
    CDRNSession& session = *m_session;
    session.SendLeave();
    session.CloseSession( reason, true );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnPartTick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( !HasParts() )
        return;
    const CDRNLeaderElectionSettings& settings = m_session->m_settings.m_leaderElection;
    UInt64 elapsed = 0 != m_nodeNow && nodeNow > m_nodeNow ? nodeNow - m_nodeNow : 0;
    m_nodeNow = nodeNow;
    m_workUs += elapsed < MaxWorkPerTickUs ? elapsed : MaxWorkPerTickUs;
    m_nowMs = 1 + m_workUs / 1000;

    const CDRNLeaderRoster& roster = GetRoster();
    if ( roster.m_term != m_rosterTerm )
    {
        // the first roster, or the members made another leader
        OnTermOfRoster( roster.m_term );
        if ( m_term < roster.m_term )
            m_term = roster.m_term;
        m_leftFollowers.clear();
        EndRounds();
        m_isSuspecting = false;
        m_isLeaderStopped = false;
        m_hasLeaderLeft = false;
        m_isCut = false;
        m_isRenewalWanted = false;
        m_isHandedOver = false;
        m_hasResume = false;
    }
    if ( !CanTakePart() )
    {
        if ( 0 != roster.m_version )
            CheckLaterLeadership();
        CheckNewcomer();
        return;
    }
    if ( m_isLeaving && !m_session->IsSequencer() && STATE_LED == m_state )
    {
        LeaveNow( DRN_LEAVE_LEFT );
        return;
    }
    if ( m_session->IsSequencer() && !m_isCut && roster.m_members.size() > 1 && elapsed > (UInt64) settings.m_suspectAfterMs * 1000 && STATE_LED == m_state )
    {
        // this node stood still for so long that the others can have another leader: they are asked first
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNLeaderService: The node of the leader stood still for " << elapsed / 1000 << " ms" );
        m_isCut = true;
        m_session->m_leadershipUsers->Suspend();
    }

    CheckSuspicion();
    CheckLaterLeadership();
    CheckLeadership();
    CheckFollowers();
    if ( !m_session->IsElectionOn() )
        return;
    Advance();
    if ( !m_session->IsElectionOn() )
        return;
    CheckStart();
    if ( m_session->IsElectionOn() )
        CheckRebalance();
    if ( m_session->IsElectionOn() && m_session->IsSequencer() && IsLed() )
        CheckOtherSide();
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnMemberRemoved( UInt32 peerId, UInt32 reason )
{GUCEF_TRACE;

    if ( DRN_LEAVE_LEFT == reason && m_session->IsSequencer() )
    {
        // it can vote for nobody any more. One that was in a later term can have promised something before it left
        const CPeer* peer = FindPeer( peerId );
        const UInt32 term = GetRoster().m_term;
        if ( GUCEF_NULL == peer || ( !peer->isDeparted && peer->electionTerm <= term && peer->ledTerm <= term ) )
            m_leftFollowers.push_back( peerId );
    }
    m_peers.erase( peerId );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnMemberLinkUp( UInt32 peerId )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_leftFollowers.size(); ++i )
    {
        if ( peerId != m_leftFollowers[ i ] )
            continue;
        m_leftFollowers.erase( m_leftFollowers.begin() + i );       // it came back with its peer id
        break;
    }
    if ( !HasParts() || 0 == GetRoster().m_version || GUCEF_NULL == GetPeer( peerId ) )
        return;
    // more members can hear each other: a new try
    if ( STATE_FAILED == m_state )
    {
        m_state = STATE_PAUSE;
        m_stateMs = m_nowMs;
        m_pauseMs = MinPauseMs;
    }
    if ( m_isSuspecting )
        SendSuspicion( peerId, CDRNLeaderSuspicion::STATE_SUSPECTED );
    else
    if ( GetRoster().m_term > 1 && ( m_session->IsSequencer() ? IsLed() : IsLeaderHeard() ) )
        SendSuspicion( peerId, CDRNLeaderSuspicion::STATE_HEARD );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderService::OnPartReset( void )
{GUCEF_TRACE;

    if ( IsElecting() )
        m_session->SetOnlyRelayFailures( false );
    GUCEF_DELETE m_election;
    m_election = GUCEF_NEW CDRNLeaderElection();
    m_state = STATE_LED;
    m_nodeNow = 0;
    m_workUs = 0;
    m_nowMs = 1;
    m_stateMs = 0;
    m_pauseMs = 0;
    m_rosterTerm = 0;
    m_term = 0;
    m_promisedTerm = 0;
    m_promisedTo = 0;
    m_promises.clear();
    m_rounds = 0;
    m_isNobodyElectable = false;
    m_isSuspecting = false;
    m_isStalled = false;
    m_reason = CORE::CString::Empty;
    m_suspectedMs = 0;
    m_nextSuspectMs = 0;
    m_isLeaderStopped = false;
    m_hasLeaderLeft = false;
    m_leaderBlocks = CDRNLeaderTakeOverAck();
    m_peers.clear();
    m_held.clear();
    m_heldBytes = 0;
    m_left.clear();
    m_leftFollowers.clear();
    m_offeredRoster = CDRNLeaderRoster();
    m_offeredBy.clear();
    m_ballotRoster = CDRNLeaderRoster();
    m_caught.clear();
    m_notElectable.clear();
    m_notReady.clear();
    m_takeOver = CDRNLeaderTakeOver();
    m_hasTakeOver = false;
    m_nextTakeOverMs = 0;
    m_isRenewal = false;
    m_isOtherPossible = false;
    m_isTaken = false;
    m_takeOverNodeTime = 0;
    m_enoughNodeTime = 0;
    m_readyMs = 0;
    m_acks.clear();
    m_isCut = false;
    m_isRenewalWanted = false;
    m_isHandedOver = false;
    m_isLeaving = false;
    m_handedOverMs = 0;
    m_nextRenewalMs = 0;
    m_askedMs = 0;
    m_lastChangeMs = 0;
    m_wasChanged = false;
    m_deposedMs = 0;
    m_wasDeposed = false;
    m_betterSinceMs = 0;
    m_nextRankingMs = 0;
    m_nextAskMs = 0;
    m_nextFollowersMs = 0;
    m_laterSinceMs = 0;
    EndOtherSide();
    m_otherSideToldMs = 0;
    m_nextOtherSideMs = 0;
    m_newcomerSinceMs = 0;
    m_needsWitness = false;
    m_isWitnessGiven = false;
    m_isWitnessRefused = false;
    memset( m_witnessDigest, 0, sizeof( m_witnessDigest ) );
    m_witnessTerm = 0;
    m_witnessWinner = 0;
    m_isWitnessAsked = false;
    m_witnessAskedMs = 0;
    m_witnessSentMs = 0;
    m_witnessGivenMs = 0;
    m_witnessLeaseMs = 0;
    m_hasResume = false;
    m_resumeBlocks.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
