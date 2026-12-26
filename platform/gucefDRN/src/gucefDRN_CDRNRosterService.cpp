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

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#include "gucefDRN_CDRNMeshLinks.h"
#define GUCEF_DRN_CDRNMESHLINKS_H
#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */

#ifndef GUCEF_DRN_CDRNNODE_H
#include "gucefDRN_CDRNNode.h"
#define GUCEF_DRN_CDRNNODE_H
#endif /* GUCEF_DRN_CDRNNODE_H ? */

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#include "gucefDRN_CDRNReconnector.h"
#define GUCEF_DRN_CDRNRECONNECTOR_H
#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#include "gucefDRN_CDRNRosterService.h"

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

/** The most a tick adds to the time in which this node worked: who was frozen does not blame the others */
static const UInt64 MaxWorkPerTickUs = 250000;

/** A pause of the node of the leader does not count against the others by so much. Less than what a new leader waits */
static const UInt64 PauseMarginMs = 250;

/** A version without its quorum goes again to who is heard and did not acknowledge it */
static const UInt64 GiveAgainUs = 2000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNRosterService::CMemberState::CMemberState( void )
    : lastReceiveTime( 0 )
    , heardAtWorkTime( 0 )
    , cameAfter( 0 )
    , wasHeard( false )
    , isTrying( false )
    , isAnnounced( false )
    , isMissing( false )
    , missingSince( 0 )
    , timesMissing( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRosterService::CDRNRosterService( CDRNSession& session )
    : CIDRNSessionPart()
    , m_session( &session )
    , m_roster()
    , m_states()
    , m_workTime( 0 )
    , m_lastTick( 0 )
    , m_tickBefore( 0 )
    , m_given()
    , m_isGiven( false )
    , m_givenTime( 0 )
    , m_acks()
    , m_leftMembers()
    , m_toDrop()
    , m_noRelayOnly()
    , m_isChangeWanted( false )
    , m_isAckOwed( false )
    , m_untoldDrops()
    , m_untoldReturns()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNRosterService::~CDRNRosterService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader )
{GUCEF_TRACE;

    switch ( opcode )
    {
        case DRN_SESSION_ROSTER:        return OnRoster( fromPeerId, reader );
        case DRN_SESSION_ROSTER_ACK:    return OnRosterAck( fromPeerId, reader );
        default:                        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::OnPartTick( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( 0 != m_lastTick && nodeNow > m_lastTick )
        m_workTime += nodeNow - m_lastTick < MaxWorkPerTickUs ? nodeNow - m_lastTick : MaxWorkPerTickUs;
    CheckHeard( nodeNow );
    m_tickBefore = m_lastTick;
    m_lastTick = nodeNow;
    TellChanges();
    CheckMissing( nodeNow );
    if ( !m_session->IsElectionOn() )
        return;     // whoever was told ended the session
    if ( m_session->IsSequencer() )
    {
        CheckNewcomers();
        if ( !m_session->IsElectionOn() )
            return;
        GiveNext();
        GiveAgain( nodeNow );
    }
    else
    if ( m_isAckOwed )
        SendAck();
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::OnPartReset( void )
{GUCEF_TRACE;

    m_roster = CDRNLeaderRoster();
    m_states.clear();
    m_workTime = 0;
    m_lastTick = 0;
    m_tickBefore = 0;
    m_given = CDRNLeaderRoster();
    m_isGiven = false;
    m_givenTime = 0;
    m_acks.clear();
    m_leftMembers.clear();
    m_toDrop.clear();
    m_noRelayOnly.clear();
    m_isChangeWanted = false;
    m_isAckOwed = false;
    m_untoldDrops.clear();
    m_untoldReturns.clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::OnMemberAdmitted( UInt32 peerId )
{GUCEF_TRACE;

    GetOrAddState( peerId );
    m_isChangeWanted = true;
    // with a version under way the member gets that one, which does not name it, and the next one after
    if ( !GiveNext() )
        SendRoster( peerId, m_isGiven ? m_given : m_roster );
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::OnMemberJoined( UInt32 peerId )
{GUCEF_TRACE;

    GetOrAddState( peerId ).isAnnounced = true;
    if ( m_isAckOwed )
        SendAck();
    TellChanges();
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::OnMemberRemoved( UInt32 peerId, UInt32 reason )
{GUCEF_TRACE;

    TMemberStateMap::iterator found = m_states.find( peerId );
    if ( m_states.end() != found )
    {
        if ( (*found).second.isTrying )
            m_session->m_reconnector->Stop( peerId );
        m_states.erase( found );
    }
    for ( UInt32 i=0; i<m_noRelayOnly.size(); ++i )
    {
        if ( peerId == m_noRelayOnly[ i ] )
        {
            m_noRelayOnly.erase( m_noRelayOnly.begin() + i );
            break;
        }
    }
    if ( !m_session->IsSequencer() )
        return;
    if ( DRN_LEAVE_LEFT == reason && ( GUCEF_NULL != m_roster.FindMember( peerId ) || ( m_isGiven && GUCEF_NULL != m_given.FindMember( peerId ) ) ) )
        m_leftMembers.push_back( peerId );
    m_isChangeWanted = true;
    CheckConsent();
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::OnMemberLinkUp( UInt32 peerId )
{GUCEF_TRACE;

    // a new member gets it when it is admitted. One that returns may have missed versions
    if ( m_session->IsSequencer() && m_states.end() != m_states.find( peerId ) )
        SendRoster( peerId, m_isGiven ? m_given : m_roster );
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderRoster&
CDRNRosterService::GetRoster( void ) const
{GUCEF_TRACE;

    return m_roster;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderRoster*
CDRNRosterService::GetRosterUnderWay( void ) const
{GUCEF_TRACE;

    return m_isGiven ? &m_given : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::BuildRoster( CDRNLeaderRoster& roster ) const
{GUCEF_TRACE;

    const CDRNSessionSettings& settings = m_session->m_settings;
    roster = m_roster;
    if ( m_isGiven && m_given.m_version > roster.m_version )
        roster.m_version = m_given.m_version;
    ++roster.m_version;
    roster.m_leaderPeerId = m_session->m_sequencerPeerId;
    roster.m_maxMembers = settings.m_maxMembers;
    roster.m_allowRelayOnly = settings.m_allowRelayOnlyMembers;
    roster.SetSettings( settings.m_leaderElection );
    m_session->m_leadershipUsers->GetNames( roster.m_userNames );
    roster.m_progress = m_session->m_leadershipUsers->GetProgress();
    roster.m_members.clear();
    const bool isNewcomerMissing = IsNewcomerMissing();
    for ( UInt32 i=0; i<m_session->m_members.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->m_members[ i ];
        if ( GUCEF_NULL == member || !member->known || ( !member->isLocal && !IsNamed( member->peerId ) && !MayBeNamed( member->peerId, isNewcomerMissing ) ) )
            continue;
        CDRNLeaderRosterMember entry;
        entry.m_peerId = member->peerId;
        entry.m_nodeId = member->nodeId;
        if ( member->isLocal )
        {
            entry.m_isEligible = settings.m_leaderElection.m_eligible;
            entry.m_hasVote = settings.m_leaderElection.m_hasMemberVote;
            entry.m_isRelayOnly = settings.m_relayOnly;
        }
        else
        {
            // the leader has it from the JOIN, the others from the roster before
            const CDRNLeaderRosterMember* known = m_roster.FindMember( member->peerId );
            entry.m_isMissing = IsMissing( member->peerId );
            entry.m_userId = m_session->GetMemberAuthResult( member->peerId ).userId;
            entry.m_isEligible = GUCEF_NULL != known ? known->m_isEligible : 0 == ( member->joinFlags & DRN_JOIN_FLAG_NOT_ELIGIBLE );
            entry.m_hasVote = GUCEF_NULL != known ? known->m_hasVote : 0 == ( member->joinFlags & DRN_JOIN_FLAG_NO_VOTE );
            entry.m_isRelayOnly = !Contains( m_noRelayOnly, member->peerId ) &&
                                ( GUCEF_NULL != known ? known->m_isRelayOnly : 0 != ( member->joinFlags & DRN_JOIN_FLAG_RELAY_ONLY ) );
            if ( GUCEF_NULL != known && entry.m_userId.IsNULLOrEmpty() )
                entry.m_userId = known->m_userId;
        }
        roster.m_members.push_back( entry );
        if ( roster.m_nextPeerId <= member->peerId )
            roster.m_nextPeerId = member->peerId + 1;
    }
    if ( roster.m_nextPeerId < m_session->m_nextPeerId )
        roster.m_nextPeerId = m_session->m_nextPeerId;
}

/*-------------------------------------------------------------------------*/

const CDRNPeerLink*
CDRNRosterService::GetLink( UInt32 peerId ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    return GUCEF_NULL == member || member->isLocal ? GUCEF_NULL : m_session->GetAnyLink( *member );
}

/*-------------------------------------------------------------------------*/

CDRNRosterService::CMemberState&
CDRNRosterService::GetOrAddState( UInt32 peerId )
{GUCEF_TRACE;

    TMemberStateMap::iterator found = m_states.find( peerId );
    if ( m_states.end() != found )
        return (*found).second;
    CMemberState& state = m_states[ peerId ];
    state.heardAtWorkTime = m_workTime;
    return state;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::Contains( const TDRNPeerIdVector& peerIds, UInt32 peerId )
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
CDRNRosterService::IsHeard( UInt32 peerId ) const
{GUCEF_TRACE;

    if ( peerId == m_session->m_localPeerId )
        return true;
    const CDRNPeerLink* link = GetLink( peerId );
    if ( GUCEF_NULL == link )
        return false;
    TMemberStateMap::const_iterator found = m_states.find( peerId );
    if ( m_states.end() == found || link->GetLastReceiveTime() != (*found).second.lastReceiveTime )
        return true;
    UInt64 silentAfterMs = m_session->m_settings.m_leaderElection.m_suspectAfterMs;
    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    UInt64 echoesMs = (UInt64) link->GetEchoInterval() * StandbyEchoesUntilSilent;
    if ( member->link.IsNULL() && echoesMs > silentAfterMs )
        silentAfterMs = echoesMs;
    return m_workTime - (*found).second.heardAtWorkTime <= silentAfterMs * 1000;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::IsHeardByClock( UInt32 peerId, UInt64 nodeNow ) const
{GUCEF_TRACE;

    if ( !IsHeard( peerId ) )
        return false;
    const UInt64 suspectAfterMs = m_session->m_settings.m_leaderElection.m_suspectAfterMs;
    const CDRNPeerLink* link = GetLink( peerId );
    if ( GUCEF_NULL != link )
    {
        const UInt64 limitMs = CDRNLeaderElectionSettings::GetFollowerWayLimitMs( (UInt32) suspectAfterMs, m_session->m_node->GetSettings().m_echoIntervalMs );
        if ( nodeNow > link->GetLastSentThatArrived() + limitMs * 1000 )
            return false;
    }
    TMemberStateMap::const_iterator found = m_states.find( peerId );
    if ( m_states.end() == found || 0 == (*found).second.cameAfter )
        return true;
    return nodeNow <= (*found).second.cameAfter + ( suspectAfterMs + PauseMarginMs ) * 1000;
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::TakeTimes( const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    if ( 0 != m_roster.m_version || m_session->IsSequencer() )
        return;
    m_session->m_settings.m_leaderElection.m_suspectAfterMs = roster.m_suspectAfterMs;
    m_session->m_settings.m_leaderElection.m_takeOverTimeoutMs = roster.m_takeOverTimeoutMs;
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::CheckHeard( UInt64 /* nodeNow */ )
{GUCEF_TRACE;

    for ( TMemberStateMap::iterator i=m_states.begin(); i!=m_states.end(); ++i )
    {
        const CDRNPeerLink* link = GetLink( (*i).first );
        CMemberState& state = (*i).second;
        if ( GUCEF_NULL == link || link->GetLastReceiveTime() == state.lastReceiveTime )
            continue;
        state.lastReceiveTime = link->GetLastReceiveTime();
        // the links read between the last tick and this one what came since they read before, which is after the tick before
        state.cameAfter = 0 != m_tickBefore && m_tickBefore < state.lastReceiveTime ? m_tickBefore : state.lastReceiveTime;
        state.heardAtWorkTime = m_workTime;
        state.wasHeard = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::CheckMissing( UInt64 nodeNow )
{GUCEF_TRACE;

    // who is told can change the members, so the changes are found first. Both lists are in ascending order
    TDRNPeerIdVector changed;
    TDRNPeerIdVector toTry;
    TDRNPeerIdVector toStop;
    bool isLeaderHeard = IsHeard( m_session->m_sequencerPeerId );
    UInt32 n = 0;
    for ( TMemberStateMap::iterator i=m_states.begin(); i!=m_states.end(); ++i )
    {
        UInt32 peerId = (*i).first;
        CMemberState& state = (*i).second;
        const CDRNSession::CMember* member = m_session->GetMember( peerId );
        if ( GUCEF_NULL == member || !member->known )
            continue;
        while ( n < m_roster.m_members.size() && m_roster.m_members[ n ].m_peerId < peerId )
            ++n;
        bool isHeard = IsHeard( peerId );
        bool isMissing = !isHeard;
        bool isInRoster = n < m_roster.m_members.size() && m_roster.m_members[ n ].m_peerId == peerId;
        if ( !m_session->IsSequencer() && peerId != m_session->m_sequencerPeerId && isLeaderHeard )
            isMissing = isInRoster ? m_roster.m_members[ n ].m_isMissing : state.isMissing;     // the leader is about to say that it left, or was dropped
        if ( isMissing != state.isMissing )
            changed.push_back( peerId );
        // a link that is made for the first time is the matter of CDRNMeshLinks
        bool isToTry = isInRoster && !isHeard && ( state.wasHeard || isMissing );
        if ( isToTry != state.isTrying )
        {
            state.isTrying = isToTry;
            ( isToTry ? toTry : toStop ).push_back( peerId );
        }
    }

    for ( UInt32 i=0; i<toStop.size(); ++i )
        m_session->m_reconnector->Stop( toStop[ i ] );
    for ( UInt32 i=0; i<toTry.size(); ++i )
        m_session->m_reconnector->Start( toTry[ i ] );
    for ( UInt32 i=0; i<changed.size() && m_session->IsElectionOn(); ++i )
    {
        TMemberStateMap::iterator found = m_states.find( changed[ i ] );
        if ( m_states.end() == found )
            continue;
        CMemberState& state = (*found).second;
        state.isMissing = !state.isMissing;
        m_isChangeWanted = true;
        if ( state.isMissing )
        {
            const CDRNPeerLink* link = GetLink( changed[ i ] );
            state.missingSince = GUCEF_NULL != link && link->GetLastReceiveTime() < nodeNow ? link->GetLastReceiveTime() : nodeNow;
            ++state.timesMissing;
            CDRNMissingMemberInfo info;
            info.m_peerId = changed[ i ];
            info.m_missingForMs = (UInt32) ( ( nodeNow - state.missingSince ) / 1000 );
            info.m_timesMissing = state.timesMissing;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRosterService: Member " << info.m_peerId << " is missing" );
            m_session->NotifyMemberMissing( info );
        }
        else
        {
            CDRNMemberReturnInfo info;
            info.m_oldPeerId = changed[ i ];
            info.m_peerId = changed[ i ];
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRosterService: Member " << info.m_peerId << " is back" );
            m_session->NotifyMemberBack( info );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRosterService::GetHeardCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<m_roster.m_members.size(); ++i )
    {
        if ( IsHeard( m_roster.m_members[ i ].m_peerId ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::HasQuorum( void ) const
{GUCEF_TRACE;

    return !m_roster.m_members.empty() && GetHeardCount() >= m_roster.GetQuorum();
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::IsMissing( UInt32 peerId ) const
{GUCEF_TRACE;

    TMemberStateMap::const_iterator found = m_states.find( peerId );
    if ( m_states.end() != found )
        return (*found).second.isMissing;
    const CDRNLeaderRosterMember* member = m_roster.FindMember( peerId );
    return GUCEF_NULL != member && member->m_isMissing;
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::GetMissing( TDRNMissingMemberInfoVector& missing ) const
{GUCEF_TRACE;

    missing.clear();
    UInt64 now = CDRNClock::NowInMicroseconds();
    for ( TMemberStateMap::const_iterator i=m_states.begin(); i!=m_states.end(); ++i )
    {
        const CMemberState& state = (*i).second;
        if ( !state.isMissing )
            continue;
        CDRNMissingMemberInfo info;
        info.m_peerId = (*i).first;
        info.m_missingForMs = now > state.missingSince ? (UInt32) ( ( now - state.missingSince ) / 1000 ) : 0;
        info.m_timesMissing = state.timesMissing;
        missing.push_back( info );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNRosterService::GetConsentCount( const CDRNLeaderRoster& roster ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        UInt32 peerId = roster.m_members[ i ].m_peerId;
        if ( peerId == m_session->m_localPeerId || Contains( m_acks, peerId ) || Contains( m_leftMembers, peerId ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::MayChange( void ) const
{GUCEF_TRACE;

    // a leader without a quorum changes nothing, and neither does one that did not take over completely yet
    if ( !m_session->IsSequencer() || m_isGiven || m_session->m_leadershipUsers->IsSuspended() )
        return false;
    UInt32 count = 0;
    for ( UInt32 i=0; i<m_roster.m_members.size(); ++i )
    {
        if ( IsHeard( m_roster.m_members[ i ].m_peerId ) || Contains( m_leftMembers, m_roster.m_members[ i ].m_peerId ) )
            ++count;
    }
    return count >= m_roster.GetQuorum();
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::IsNamed( UInt32 peerId ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_roster.FindMember( peerId ) || ( m_isGiven && GUCEF_NULL != m_given.FindMember( peerId ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::IsNewcomerMissing( void ) const
{GUCEF_TRACE;

    const UInt64 newForUs = (UInt64) m_session->m_settings.m_leaderElection.m_askAfterMs * 1000;
    for ( UInt32 i=0; i<m_roster.m_members.size(); ++i )
    {
        const CDRNSession::CMember* member = m_session->GetMember( m_roster.m_members[ i ].m_peerId );
        if ( GUCEF_NULL == member || member->isLocal || 0 == member->joinedTime || IsHeard( member->peerId ) )
            continue;
        const CDRNPeerLink* link = m_session->GetAnyLink( *member );
        const UInt64 heardTime = GUCEF_NULL != link && link->GetLastReceiveTime() > member->heardTime ? link->GetLastReceiveTime() : member->heardTime;
        if ( heardTime <= member->joinedTime + newForUs )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::MayBeNamed( UInt32 peerId, bool isNewcomerMissing ) const
{GUCEF_TRACE;

    const CDRNSession::CMember* member = m_session->GetMember( peerId );
    if ( GUCEF_NULL == member || !member->known )
        return false;
    if ( 0 == member->joinedTime )
        return true;        // the leader before admitted it
    return IsHeard( peerId ) &&
           ( !isNewcomerMissing || CDRNClock::NowInMicroseconds() > member->joinedTime + (UInt64) m_session->m_settings.m_leaderElection.m_askAfterMs * 1000 );
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::CheckNewcomers( void )
{GUCEF_TRACE;

    if ( 0 == m_roster.m_version || m_session->m_memberCount <= m_roster.m_members.size() )
        return;
    m_session->RemoveLostNewcomers( false );
    if ( !m_session->IsElectionOn() || m_isGiven || m_isChangeWanted )
        return;
    const bool isNewcomerMissing = IsNewcomerMissing();
    for ( TMemberStateMap::const_iterator i=m_states.begin(); i!=m_states.end() && !m_isChangeWanted; ++i )
        m_isChangeWanted = !IsNamed( (*i).first ) && MayBeNamed( (*i).first, isNewcomerMissing );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::MakeNext( CDRNLeaderRoster& next ) const
{GUCEF_TRACE;

    // what the session is, and of the members that differ only one
    BuildRoster( next );
    TDRNLeaderRosterMemberVector wanted;
    wanted.swap( next.m_members );
    UInt32 dropPeerId = m_toDrop.empty() ? 0 : m_toDrop[ 0 ].m_peerId;
    bool isTaken = 0 != dropPeerId;
    bool isMore = m_toDrop.size() > 1;
    const CDRNLeaderRosterMember* added = GUCEF_NULL;
    UInt32 o = 0;
    UInt32 w = 0;
    while ( o < m_roster.m_members.size() || w < wanted.size() )
    {
        const CDRNLeaderRosterMember* before = o < m_roster.m_members.size() ? &m_roster.m_members[ o ] : GUCEF_NULL;
        const CDRNLeaderRosterMember* now = w < wanted.size() ? &wanted[ w ] : GUCEF_NULL;
        if ( GUCEF_NULL != before && GUCEF_NULL != now && before->m_peerId == now->m_peerId )
        {
            if ( now->m_peerId != dropPeerId )
                next.m_members.push_back( *now );
            ++o;
            ++w;
        }
        else
        if ( GUCEF_NULL == now || ( GUCEF_NULL != before && before->m_peerId < now->m_peerId ) )
        {
            // it left
            if ( before->m_peerId != dropPeerId )
            {
                if ( isTaken )
                {
                    next.m_members.push_back( *before );
                    isMore = true;
                }
                isTaken = true;
            }
            ++o;
        }
        else
        {
            if ( isTaken )
                isMore = true;
            else
            {
                next.m_members.push_back( *now );
                added = now;
            }
            isTaken = true;
            ++w;
        }
    }

    if ( 0 != dropPeerId )
    {
        next.m_dropped.push_back( m_toDrop[ 0 ] );
        if ( next.m_dropped.size() > DRN_MAX_ROSTER_MEMBERS )
            next.m_dropped.erase( next.m_dropped.begin() );
    }
    if ( GUCEF_NULL != added )
    {
        // a dropped member that is there again: with its old id, which only its ticket gives it, or known by its user id
        for ( UInt32 i=0; i<next.m_dropped.size(); ++i )
        {
            if ( next.m_dropped[ i ].m_peerId != added->m_peerId && ( added->m_userId.IsNULLOrEmpty() || next.m_dropped[ i ].m_userId != added->m_userId ) )
                continue;
            next.m_dropped.erase( next.m_dropped.begin() + i );
            break;
        }
    }
    return isMore;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::HasSameContent( const CDRNLeaderRoster& a, const CDRNLeaderRoster& b )
{GUCEF_TRACE;

    // the progress moves on all the time and is no reason for a version of its own
    CDRNLeaderRoster other( b );
    other.m_version = a.m_version;
    other.m_progress = a.m_progress;
    CORE::CDynamicBuffer bytesA;
    CORE::CDynamicBuffer bytesB;
    CDRNWireWriter writerA( bytesA );
    CDRNWireWriter writerB( bytesB );
    a.Write( writerA );
    other.Write( writerB );
    return writerA.GetOffset() == writerB.GetOffset() && 0 == memcmp( bytesA.GetConstBufferPtr(), bytesB.GetConstBufferPtr(), writerA.GetOffset() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::GiveNext( void )
{GUCEF_TRACE;

    if ( ( !m_isChangeWanted && m_toDrop.empty() ) || !MayChange() )
        return false;
    CDRNLeaderRoster next;
    m_isChangeWanted = MakeNext( next );
    if ( HasSameContent( m_roster, next ) )
        return false;
    if ( next.m_members.size() > DRN_MAX_ROSTER_MEMBERS )
    {
        m_isChangeWanted = false;       // the next change of the members asks again
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNRosterService: More members than a roster can have" );
        return false;
    }
    Give( next );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::SendRoster( UInt32 toPeerId, const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    if ( 0 == roster.m_version )
        return false;
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    roster.Write( writer );
    payload.SetDataSize( writer.GetOffset() );
    return 0 == toPeerId ? m_session->SendPartMessageToAll( DRN_SESSION_ROSTER, payload ) > 0
                         : m_session->SendPartMessage( toPeerId, DRN_SESSION_ROSTER, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::Give( const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    m_given = roster;
    m_isGiven = true;
    m_givenTime = CDRNClock::NowInMicroseconds();
    m_acks.clear();
    SendRoster( 0, m_given );
    CheckConsent();
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::GiveAgain( UInt64 nodeNow )
{GUCEF_TRACE;

    if ( !m_isGiven || nodeNow < m_givenTime + GiveAgainUs )
        return;
    m_givenTime = nodeNow;
    for ( TMemberStateMap::const_iterator i=m_states.begin(); i!=m_states.end(); ++i )
    {
        if ( !Contains( m_acks, (*i).first ) && IsHeard( (*i).first ) )
            SendRoster( (*i).first, m_given );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::CheckConsent( void )
{GUCEF_TRACE;

    if ( !m_isGiven || GetConsentCount( m_roster ) < m_roster.GetQuorum() )
        return;
    if ( m_roster.m_members.size() > 1 && GetConsentCount( m_given ) < m_given.GetQuorum() )
        return;
    TakeEffect();
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::TakeEffect( void )
{GUCEF_TRACE;

    CDRNLeaderRoster previous( m_roster );
    m_roster = m_given;
    m_isGiven = false;
    m_acks.clear();
    for ( UInt32 i=0; i<m_leftMembers.size(); )
    {
        if ( GUCEF_NULL == m_roster.FindMember( m_leftMembers[ i ] ) )
            m_leftMembers.erase( m_leftMembers.begin() + i );
        else
            ++i;
    }
    for ( UInt32 i=0; i<m_toDrop.size(); )
    {
        if ( GUCEF_NULL == m_roster.FindMember( m_toDrop[ i ].m_peerId ) )
            m_toDrop.erase( m_toDrop.begin() + i );
        else
            ++i;
    }
    CollectChanges( previous );
    TellChanges();
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::OnRosterAck( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt32 term = 0;
    UInt32 version = 0;
    if ( !m_session->IsSequencer() || !reader.ReadVarUInt32( term ) || !reader.ReadVarUInt32( version ) )
        return false;
    if ( !m_isGiven || term != m_given.m_term || version != m_given.m_version )
        return term < m_roster.m_term || ( term == m_roster.m_term && version <= m_roster.m_version );     // late, or nobody gave that one
    if ( !Contains( m_acks, fromPeerId ) )
        m_acks.push_back( fromPeerId );
    CheckConsent();
    if ( m_session->IsElectionOn() )
        GiveNext();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::HasUsersOf( const CDRNLeaderRoster& roster, CORE::CString& lacking ) const
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    m_session->m_leadershipUsers->GetNames( names );
    for ( UInt32 i=0; i<roster.m_userNames.size(); ++i )
    {
        bool isHere = false;
        for ( UInt32 n=0; n<names.size() && !isHere; ++n )
            isHere = names[ n ] == roster.m_userNames[ i ];
        if ( !isHere )
        {
            lacking = roster.m_userNames[ i ];
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::OnRoster( UInt32 fromPeerId, CDRNWireReader& reader )
{GUCEF_TRACE;

    // the link of the leader says who gives it, so it needs no proof of its own
    CDRNLeaderRoster roster;
    if ( m_session->IsSequencer() || fromPeerId != m_session->m_sequencerPeerId || !roster.Read( reader ) )
        return false;
    if ( 0 == roster.m_version || roster.m_leaderPeerId != fromPeerId || GUCEF_NULL == roster.FindMember( fromPeerId ) ||
         roster.m_nextPeerId <= roster.m_members[ roster.m_members.size() - 1 ].m_peerId )
        return false;

    bool isFirst = 0 == m_roster.m_version;
    if ( !isFirst && ( roster.m_term != m_roster.m_term || roster.m_version < m_roster.m_version ) )
        return false;
    if ( isFirst )
    {
        CORE::CString lacking;
        if ( !HasUsersOf( roster, lacking ) )
        {
            // it goes in good order, so that nobody waits for it
            CDRNPeerLink* link = m_session->GetSequencerLink();
            if ( GUCEF_NULL != link )
            {
                UInt8 payload[ 16 ];
                UInt32 size = CDRNWireWriter::EncodeVarUInt64( m_session->m_localPeerId, payload );
                size += CDRNWireWriter::EncodeVarUInt64( DRN_LEAVE_LEFT, payload + size );
                link->Send( DRN_LANE_RELIABLE_ORDERED, DRN_MSGCLASS_SESSION, DRN_SESSION_LEAVE, payload, size );
            }
            m_session->FailJoin( "this member lacks the user of the leadership \"" + lacking + "\"" );
            return true;
        }
    }
    // a member that takes part in a later term can have promised another leader: the one before does not get its consent
    // any more. It goes on in a new term, with a roster of that
    if ( !isFirst && m_session->m_leaderService->IsPastRoster() )
        return true;
    if ( isFirst || roster.m_version > m_roster.m_version )
    {
        CDRNLeaderRoster previous( m_roster );
        TakeTimes( roster );
        m_roster = roster;
        CollectChanges( previous );
    }
    SendAck();
    TellChanges();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::SendAck( void )
{GUCEF_TRACE;

    // the first roster comes before the leader is known as a member: the acknowledgement waits until it is
    CORE::CDynamicBuffer payload;
    CDRNWireWriter writer( payload );
    writer.WriteVarUInt32( m_roster.m_term );
    writer.WriteVarUInt32( m_roster.m_version );
    payload.SetDataSize( writer.GetOffset() );
    m_isAckOwed = !m_session->SendPartMessage( m_session->m_sequencerPeerId, DRN_SESSION_ROSTER_ACK, payload );
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::CollectChanges( const CDRNLeaderRoster& previous )
{GUCEF_TRACE;

    if ( 0 == previous.m_version )
        return;     // it was so before this member came
    for ( UInt32 i=0; i<m_roster.m_dropped.size(); ++i )
    {
        const CDRNDroppedMemberInfo& info = m_roster.m_dropped[ i ];
        if ( GUCEF_NULL != previous.FindMember( info.m_peerId ) && GUCEF_NULL == m_roster.FindMember( info.m_peerId ) )
            m_untoldDrops.push_back( info );
    }
    for ( UInt32 i=0; i<previous.m_dropped.size(); ++i )
    {
        const CDRNDroppedMemberInfo& info = previous.m_dropped[ i ];
        bool isThere = false;
        for ( UInt32 n=0; n<m_roster.m_dropped.size() && !isThere; ++n )
            isThere = m_roster.m_dropped[ n ].m_peerId == info.m_peerId;
        for ( UInt32 n=0; n<m_roster.m_members.size() && !isThere; ++n )
        {
            const CDRNLeaderRosterMember& member = m_roster.m_members[ n ];
            if ( GUCEF_NULL != previous.FindMember( member.m_peerId ) ||
                 ( member.m_peerId != info.m_peerId && ( info.m_userId.IsNULLOrEmpty() || member.m_userId != info.m_userId ) ) )
                continue;
            CDRNMemberReturnInfo returned;
            returned.m_oldPeerId = info.m_peerId;
            returned.m_peerId = member.m_peerId;
            returned.m_wasDropped = true;
            m_untoldReturns.push_back( returned );
            isThere = true;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::TellChanges( void )
{GUCEF_TRACE;

    while ( !m_untoldDrops.empty() && m_session->IsElectionOn() )
    {
        CDRNDroppedMemberInfo info( m_untoldDrops[ 0 ] );
        m_untoldDrops.erase( m_untoldDrops.begin() );
        if ( info.m_peerId == m_session->m_localPeerId )
            continue;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRosterService: Member " << info.m_peerId << " is dropped" );
        m_session->NotifyMemberDropped( info );
        if ( m_session->IsElectionOn() && m_session->IsSequencer() )
            m_session->RemoveMember( info.m_peerId, DRN_LEAVE_BY_VOTE, true );
    }
    for ( UInt32 i=0; i<m_untoldReturns.size() && m_session->IsElectionOn(); )
    {
        CDRNMemberReturnInfo info( m_untoldReturns[ i ] );
        TMemberStateMap::const_iterator found = m_states.find( info.m_peerId );
        bool isGone = GUCEF_NULL == m_roster.FindMember( info.m_peerId );
        if ( !isGone && ( m_states.end() == found || !(*found).second.isAnnounced ) )
        {
            ++i;        // the session tells of the member first
            continue;
        }
        m_untoldReturns.erase( m_untoldReturns.begin() + i );
        if ( isGone )
            continue;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DRNRosterService: Member " << info.m_oldPeerId << " returned as " << info.m_peerId );
        m_session->NotifyMemberBack( info );
        i = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::KeepEndOfRelayOnly( const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    if ( !m_session->IsSequencer() || roster.m_term != m_roster.m_term || roster.m_leaderPeerId != m_session->m_localPeerId )
        return;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        const CDRNLeaderRosterMember& member = roster.m_members[ i ];
        const CDRNLeaderRosterMember* holds = m_roster.FindMember( member.m_peerId );
        const CDRNLeaderRosterMember* given = m_isGiven ? m_given.FindMember( member.m_peerId ) : GUCEF_NULL;
        bool isRelayOnly = ( GUCEF_NULL != holds && holds->m_isRelayOnly ) || ( GUCEF_NULL != given && given->m_isRelayOnly );
        if ( member.m_isRelayOnly || !isRelayOnly || member.m_peerId == m_session->m_localPeerId || Contains( m_noRelayOnly, member.m_peerId ) )
            continue;
        m_noRelayOnly.push_back( member.m_peerId );
        m_isChangeWanted = true;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::ChangeRoster( const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    KeepEndOfRelayOnly( roster );
    if ( !MayChange() || roster.m_term != m_roster.m_term || roster.m_version <= m_roster.m_version || roster.m_leaderPeerId != m_session->m_localPeerId ||
         GUCEF_NULL == roster.FindMember( m_session->m_localPeerId ) || roster.m_members.size() > DRN_MAX_ROSTER_MEMBERS )
        return false;
    UInt32 same = 0;
    for ( UInt32 i=0; i<roster.m_members.size(); ++i )
    {
        if ( GUCEF_NULL != m_roster.FindMember( roster.m_members[ i ].m_peerId ) )
            ++same;
    }
    if ( ( roster.m_members.size() - same ) + ( m_roster.m_members.size() - same ) > 1 )
        return false;
    Give( roster );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRosterService::DropMembers( const TDRNPeerIdVector& peerIds, CDRNDroppedMemberInfo::TReason reason )
{GUCEF_TRACE;

    bool isAlone = CDRNDroppedMemberInfo::REASON_ALONE == reason;
    if ( !m_session->IsSequencer() || peerIds.empty() || ( isAlone && ( 1 != peerIds.size() || m_roster.GetVoterCount() > 2 ) ) )
        return false;
    TDRNDroppedMemberInfoVector records;
    for ( UInt32 i=0; i<peerIds.size(); ++i )
    {
        const CDRNLeaderRosterMember* member = m_roster.FindMember( peerIds[ i ] );
        if ( GUCEF_NULL == member || peerIds[ i ] == m_session->m_localPeerId || GUCEF_NULL == m_session->GetMember( peerIds[ i ] ) )
            return false;
        CDRNDroppedMemberInfo info;
        info.m_peerId = member->m_peerId;
        info.m_nodeId = member->m_nodeId;
        info.m_userId = member->m_userId;
        info.m_term = m_roster.m_term;
        info.m_reason = reason;
        m_session->m_meshLinks->GetTicketHash( info.m_peerId, info.m_ticketHash );
        records.push_back( info );
    }
    for ( UInt32 i=0; i<records.size(); ++i )
    {
        bool isDecided = false;
        for ( UInt32 n=0; n<m_toDrop.size() && !isDecided; ++n )
        {
            isDecided = m_toDrop[ n ].m_peerId == records[ i ].m_peerId;
            if ( isDecided && isAlone )
                m_toDrop.erase( m_toDrop.begin() + n );
        }
        if ( isAlone )
            m_toDrop.insert( m_toDrop.begin(), records[ i ] );
        else
        if ( !isDecided )
            m_toDrop.push_back( records[ i ] );
    }
    if ( !isAlone )
    {
        GiveNext();
        return true;
    }

    // the one case without a quorum: of two members the other one cannot consent
    CDRNLeaderRoster next;
    MakeNext( next );
    m_given = next;
    m_isGiven = true;
    m_isChangeWanted = true;
    SendRoster( 0, m_given );
    TakeEffect();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNRosterService::AdoptRoster( const CDRNLeaderRoster& roster )
{GUCEF_TRACE;

    CDRNLeaderRoster previous( m_roster );
    TakeTimes( roster );
    m_roster = roster;
    m_isGiven = false;
    m_acks.clear();
    if ( previous.m_leaderPeerId != roster.m_leaderPeerId )
        m_leftMembers.clear();
    for ( UInt32 i=0; i<m_leftMembers.size(); )
    {
        // the leader goes on in a new term: who left cannot consent in this one either
        if ( GUCEF_NULL == m_roster.FindMember( m_leftMembers[ i ] ) )
            m_leftMembers.erase( m_leftMembers.begin() + i );
        else
            ++i;
    }
    m_toDrop.clear();
    m_isAckOwed = false;
    // a new leader compares it with what it hears; what changed is told with the next tick, when the session has changed too
    m_isChangeWanted = true;
    CollectChanges( previous );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
