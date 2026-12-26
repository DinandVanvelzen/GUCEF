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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepSequencer.h"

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

CDRNLockstepSequencer::CDRNLockstepSequencer( void )
    : m_settings()
    , m_members()
    , m_hostMemberId( CDRNLockstepProtocol::HostMemberId )
    , m_started( false )
    , m_nextTurn( 0 )
    , m_inputDelay( 1 )
    , m_newInputDelay( 0 )
    , m_changes()
    , m_inputRingSize( 0 )
    , m_hashRingSize( 0 )
    , m_nextRound( 0 )
    , m_desyncFound( false )
    , m_desyncTaken( false )
    , m_desync()
    , m_compared()
    , m_windowStart( 0 )
    , m_windowMinSpare( GUCEF_UINT32MAX )
    , m_windowWaited( false )
    , m_calmWindows( 0 )
    , m_settledAtTurn( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencer::~CDRNLockstepSequencer()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        GUCEF_DELETE m_members[ i ];
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::Reset( const CDRNLockstepSettings& settings )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        GUCEF_DELETE m_members[ i ];
    m_settings = settings;
    m_members.clear();
    m_members.resize( settings.GetMaxMembers(), GUCEF_NULL );
    m_hostMemberId = CDRNLockstepProtocol::HostMemberId;
    m_started = false;
    m_nextTurn = 0;
    m_inputDelay = 1;
    m_newInputDelay = 0;
    m_changes.clear();
    // a member is at most the input delay beyond the turn to seal
    m_inputRingSize = settings.GetMaxInputDelayTurns() + 1;
    m_hashRingSize = 0 == settings.GetHashIntervalTurns() ? 0 : settings.GetMaxInputDelayTurns() / settings.GetHashIntervalTurns() + 4;
    m_nextRound = 0;
    m_desyncFound = false;
    m_desyncTaken = false;
    m_desync.Clear();
    m_windowStart = 0;
    m_windowMinSpare = GUCEF_UINT32MAX;
    m_windowWaited = false;
    m_calmWindows = 0;
    m_settledAtTurn = 0;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember*
CDRNLockstepSequencer::CreateMember( UInt32 memberId )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = GUCEF_NEW CDRNLockstepSequencerMember();
    member->GetInfo().SetMemberId( memberId );
    member->GetInputs().resize( m_inputRingSize );
    member->GetHashes().resize( m_hashRingSize, 0 );
    m_members[ memberId - 1 ] = member;
    return member;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember*
CDRNLockstepSequencer::AddMember( const CORE::CString& name, const CORE::CString& userId, UInt32 peerId )
{GUCEF_TRACE;

    if ( m_started )
        return GUCEF_NULL;
    for ( size_t i=0; i<m_members.size(); ++i )
    {
        if ( GUCEF_NULL != m_members[ i ] )
            continue;
        CDRNLockstepSequencerMember* member = CreateMember( (UInt32) i + 1 );
        member->GetInfo().SetName( name );
        member->GetInfo().SetPeerId( peerId );
        member->GetInfo().SetEpoch( 1 );
        member->SetUserId( userId );
        member->SetIsConnected( true );
        return member;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::RemoveMember( UInt32 memberId )
{GUCEF_TRACE;

    if ( m_started || GUCEF_NULL == FindMember( memberId ) )
        return false;
    GUCEF_DELETE m_members[ memberId - 1 ];
    m_members[ memberId - 1 ] = GUCEF_NULL;
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember*
CDRNLockstepSequencer::FindMember( UInt32 memberId )
{GUCEF_TRACE;

    return memberId >= 1 && memberId <= m_members.size() ? m_members[ memberId - 1 ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepSequencerMember*
CDRNLockstepSequencer::FindMember( UInt32 memberId ) const
{GUCEF_TRACE;

    return memberId >= 1 && memberId <= m_members.size() ? m_members[ memberId - 1 ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember*
CDRNLockstepSequencer::FindMemberByPeer( UInt32 peerId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && m_members[ i ]->IsConnected() && m_members[ i ]->GetInfo().GetPeerId() == peerId )
            return m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepSequencerMember*
CDRNLockstepSequencer::FindMemberByPeer( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && m_members[ i ]->IsConnected() && m_members[ i ]->GetInfo().GetPeerId() == peerId )
            return m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember*
CDRNLockstepSequencer::FindMemberByToken( const UInt8* token, UInt32 size )
{GUCEF_TRACE;

    if ( CDRNLockstepProtocol::TokenSize != size )
        return GUCEF_NULL;
    UInt8 hash[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( token, size, hash );
    CDRNLockstepSequencerMember* found = GUCEF_NULL;
    for ( size_t i=0; i<m_members.size(); ++i )
    {
        CDRNLockstepSequencerMember* member = m_members[ i ];
        // nobody joins again as the host
        if ( GUCEF_NULL != member && m_hostMemberId != member->GetInfo().GetMemberId() && CORE::CSha256::ConstantTimeEquals( member->GetInfo().GetTokenHash(), hash, sizeof( hash ) ) )
            found = member;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember*
CDRNLockstepSequencer::FindMemberByUserId( const CORE::CString& userId )
{GUCEF_TRACE;

    if ( userId.IsNULLOrEmpty() )
        return GUCEF_NULL;
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && m_hostMemberId != i + 1 && m_members[ i ]->GetUserId() == userId )
            return m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::GetMemberIds( TMemberIdVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] )
            ids.push_back( (UInt32) i + 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSequencer::GetMemberCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::Start( UInt32 inputDelayTurns )
{GUCEF_TRACE;

    m_started = true;
    m_inputDelay = inputDelayTurns;
    m_settledAtTurn = inputDelayTurns;
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] )
            m_members[ i ]->GetInfo().SetIsActive( true );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::Resume( const CDRNLockstepSettings& settings, const CDRNLockstepRunInfo::TMemberInfoVector& members, UInt32 hostMemberId, UInt32 nextTurn, UInt32 inputDelayTurns, bool isDesyncKnown )
{GUCEF_TRACE;

    Reset( settings );
    m_hostMemberId = hostMemberId;
    m_started = true;
    m_nextTurn = nextTurn;
    m_inputDelay = inputDelayTurns;
    m_settledAtTurn = nextTurn + inputDelayTurns;
    m_nextRound = GetResumeRound( settings, nextTurn );
    m_desyncFound = isDesyncKnown;
    m_desyncTaken = isDesyncKnown;
    for ( size_t i=0; i<members.size(); ++i )
    {
        const UInt32 memberId = members[ i ].GetMemberId();
        if ( memberId < 1 || memberId > m_members.size() || GUCEF_NULL != m_members[ memberId - 1 ] )
            continue;
        CDRNLockstepSequencerMember* member = CreateMember( memberId );
        member->SetInfo( members[ i ] );
        member->SetNextInputTurn( members[ i ].GetActiveFromTurn() > nextTurn ? members[ i ].GetActiveFromTurn() : nextTurn );
        member->SetFirstHashRound( m_nextRound );
        member->SetNextHashRound( m_nextRound );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSequencer::GetResumeRound( const CDRNLockstepSettings& settings, UInt32 nextTurn )
{GUCEF_TRACE;

    const UInt32 interval = settings.GetHashIntervalTurns();
    return 0 == interval || nextTurn <= settings.GetMaxInputDelayTurns() ? 0 : ( nextTurn - settings.GetMaxInputDelayTurns() ) / interval;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::OnResumed( UInt32 memberId, UInt32 epoch, UInt32 firstRound, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL != member && ( epoch < member->GetInfo().GetEpoch() || !member->GetInfo().IsActive() ) )
        return true;
    const UInt32 lastRound = FirstRoundFrom( m_nextTurn ) + 2 * m_hashRingSize;
    if ( GUCEF_NULL == member || !m_started || epoch != member->GetInfo().GetEpoch() || member->HasResumed() || firstRound < member->GetNextHashRound() || firstRound > lastRound )
    {
        whyNot = "going on where it cannot";
        return false;
    }
    member->SetHasResumed( true );
    member->SetFirstHashRound( firstRound );
    member->SetNextHashRound( firstRound );
    CompareHashes();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSequencer::GetHostMemberId( void ) const
{GUCEF_TRACE;

    return m_hostMemberId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::HasStarted( void ) const
{GUCEF_TRACE;

    return m_started;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::GetRoster( CDRNLockstepRunInfo::TMemberInfoVector& members ) const
{GUCEF_TRACE;

    members.clear();
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] )
            members.push_back( m_members[ i ]->GetInfo() );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSequencer::GetNextTurn( void ) const
{GUCEF_TRACE;

    return m_nextTurn;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSequencer::GetInputDelay( void ) const
{GUCEF_TRACE;

    return m_inputDelay;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::IsNeeded( const CDRNLockstepSequencerMember& member, UInt32 turn )
{GUCEF_TRACE;

    return member.GetInfo().IsActive() && member.GetInfo().GetActiveFromTurn() <= turn;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::OnInput( UInt32 memberId, UInt32 epoch, UInt32 turn, const UInt8* commands, UInt32 size, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL == member || !m_started )
    {
        whyNot = "input before the run";
        return false;
    }
    if ( epoch > member->GetInfo().GetEpoch() )
    {
        whyNot = "input of an epoch to come";
        return false;
    }
    if ( epoch < member->GetInfo().GetEpoch() || !member->GetInfo().IsActive() )
        return true;    // sent before the member knew that it was dropped or added again
    if ( turn != member->GetNextInputTurn() )
    {
        whyNot = "input for turn " + CORE::ToString( turn ) + " instead of " + CORE::ToString( member->GetNextInputTurn() );
        return false;
    }
    // a member that was added again sends from its first turn on, which is a little further ahead
    UInt32 base = member->GetInfo().GetActiveFromTurn() > m_nextTurn ? member->GetInfo().GetActiveFromTurn() : m_nextTurn;
    if ( turn - base >= m_settings.GetMaxInputDelayTurns() )
    {
        whyNot = "input for a turn too far ahead";
        return false;
    }
    if ( !CDRNLockstepProtocol::AreCommandsValid( commands, size, m_settings.GetMaxCommandsPerTurn(), m_settings.GetMaxCommandBytes(), m_settings.GetMaxInputBytes() ) )
    {
        whyNot = "commands that are malformed or beyond the limits";
        return false;
    }
    CORE::CDynamicBuffer& slot = member->GetInputs()[ turn % m_inputRingSize ];
    slot.SetDataSize( 0 );
    slot.CopyFrom( 0, size, commands );
    member->SetNextInputTurn( member->GetNextInputTurn() + 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::IsHashTurn( UInt32 turn, UInt32& round ) const
{GUCEF_TRACE;

    if ( 0 == m_settings.GetHashIntervalTurns() || 0 != ( turn + 1 ) % m_settings.GetHashIntervalTurns() )
        return false;
    round = ( turn + 1 ) / m_settings.GetHashIntervalTurns() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepSequencer::FirstRoundFrom( UInt32 turn ) const
{GUCEF_TRACE;

    // round r belongs to turn ( r + 1 ) * interval - 1
    return 0 == m_settings.GetHashIntervalTurns() ? 0 : turn / m_settings.GetHashIntervalTurns();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::OnHash( UInt32 memberId, UInt32 epoch, UInt32 turn, UInt64 hash, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    UInt32 round = 0;
    if ( GUCEF_NULL == member || !m_started || epoch > member->GetInfo().GetEpoch() || turn >= m_nextTurn || !IsHashTurn( turn, round ) )
    {
        whyNot = "a hash for a turn that has none";
        return false;
    }
    if ( epoch < member->GetInfo().GetEpoch() || !member->GetInfo().IsActive() )
        return true;
    if ( round != member->GetNextHashRound() || ( round >= m_nextRound && round - m_nextRound >= m_hashRingSize ) )
    {
        whyNot = "a hash out of turn";
        return false;
    }
    member->GetHashes()[ round % m_hashRingSize ] = hash;
    member->SetNextHashRound( member->GetNextHashRound() + 1 );
    CompareHashes();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::CompareHashes( void )
{GUCEF_TRACE;

    while ( m_hashRingSize > 0 )
    {
        // the host takes part, so this ends at the latest where the host is
        m_compared.Clear();
        UInt32 laterRound = GUCEF_UINT32MAX;
        for ( size_t i=0; i<m_members.size(); ++i )
        {
            const CDRNLockstepSequencerMember* member = m_members[ i ];
            if ( GUCEF_NULL == member || !member->GetInfo().IsActive() )
                continue;
            if ( member->GetFirstHashRound() > m_nextRound )
            {
                if ( member->GetFirstHashRound() < laterRound )
                    laterRound = member->GetFirstHashRound();
                continue;
            }
            if ( member->GetNextHashRound() <= m_nextRound )
                return;
            m_compared.Add( member->GetInfo().GetMemberId(), member->GetHashes()[ m_nextRound % m_hashRingSize ] );
        }
        if ( 0 == m_compared.GetMemberIds().size() )
        {
            // after a change of host nobody may have the oldest hashes
            if ( GUCEF_UINT32MAX == laterRound )
                return;
            m_nextRound = laterRound;
            continue;
        }
        if ( !m_desyncFound && m_compared.HasDifference() )
        {
            m_desyncFound = true;
            m_desync = m_compared;
            m_desync.SetTurn( ( m_nextRound + 1 ) * m_settings.GetHashIntervalTurns() - 1 );
        }
        ++m_nextRound;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::TakeDesync( CDRNLockstepDesyncInfo& desync )
{GUCEF_TRACE;

    if ( !m_desyncFound || m_desyncTaken )
        return false;
    m_desyncTaken = true;
    desync = m_desync;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::OnLoaded( UInt32 memberId, UInt32 epoch, UInt32 nextTurn, UInt64 hash, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL != member && epoch < member->GetInfo().GetEpoch() )
        return true;
    if ( GUCEF_NULL == member || !member->IsJoining() || epoch != member->GetInfo().GetEpoch() || nextTurn != member->GetJoinTurn() || member->GetProgress() != GUCEF_UINT32MAX )
    {
        whyNot = "loaded a state it was not given";
        return false;
    }
    member->SetProgress( nextTurn );
    if ( member->GetInfo().IsActive() )
        member->SetIsJoining( false );
    if ( hash != member->GetJoinHash() && !m_desyncFound )
    {
        m_desyncFound = true;
        m_desync.Clear();
        m_desync.SetTurn( nextTurn > 0 ? nextTurn - 1 : 0 );
        m_desync.Add( m_hostMemberId, member->GetJoinHash() );
        m_desync.Add( memberId, hash );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::OnProgress( UInt32 memberId, UInt32 epoch, UInt32 nextTurn, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL != member && ( epoch < member->GetInfo().GetEpoch() || !member->IsJoining() ) )
        return true;    // added again in the meantime
    if ( GUCEF_NULL == member || epoch != member->GetInfo().GetEpoch() || GUCEF_UINT32MAX == member->GetProgress() || nextTurn <= member->GetProgress() || nextTurn > m_nextTurn )
    {
        whyNot = "progress that cannot be";
        return false;
    }
    member->SetProgress( nextTurn );
    if ( member->GetInfo().IsActive() || (UInt64) nextTurn + 2 * m_inputDelay + 8 < m_nextTurn )
        return true;
    // within a turn returns come before drops: a member whose drop is not sealed yet comes back in a later turn
    for ( size_t i=0; i<m_changes.size(); ++i )
        if ( m_changes[ i ].GetMemberId() == memberId && CDRNLockstepRosterChange::KIND_DROPPED == m_changes[ i ].GetKind() )
            return true;

    member->SetIsJoining( false );
    member->GetInfo().SetIsActive( true );
    member->GetInfo().SetEpoch( member->GetInfo().GetEpoch() + 1 );
    member->GetInfo().SetActiveFromTurn( m_nextTurn + ( m_newInputDelay > m_inputDelay ? m_newInputDelay : m_inputDelay ) + 1 );
    member->SetNextInputTurn( member->GetInfo().GetActiveFromTurn() );
    member->SetFirstHashRound( FirstRoundFrom( member->GetInfo().GetActiveFromTurn() ) );
    member->SetNextHashRound( member->GetFirstHashRound() );

    CDRNLockstepRosterChange change;
    change.SetKind( CDRNLockstepRosterChange::KIND_ADDED );
    change.SetMemberId( memberId );
    change.SetPeerId( member->GetInfo().GetPeerId() );
    change.SetEpoch( member->GetInfo().GetEpoch() );
    change.SetActiveFromTurn( member->GetInfo().GetActiveFromTurn() );
    AddChange( change );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::OnVote( UInt32 memberId, UInt32 aboutMemberId, bool goOn, CORE::CString& whyNot )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    CDRNLockstepSequencerMember* about = FindMember( aboutMemberId );
    if ( GUCEF_NULL == member || GUCEF_NULL == about || !m_started || member->CountVote() > CDRNLockstepProtocol::MaxVotesPerStall )
    {
        whyNot = "a vote that cannot be";
        return false;
    }
    if ( !member->GetInfo().IsActive() || !IsNeeded( *about, m_nextTurn ) || about->GetNextInputTurn() > m_nextTurn || m_hostMemberId == aboutMemberId )
        return true;    // the run does not wait for that member (any more)
    UInt32 bit = (UInt32) 1 << ( memberId - 1 );
    if ( goOn )
        about->SetVotesAgainst( about->GetVotesAgainst() | bit );
    else
        about->SetVotesAgainst( about->GetVotesAgainst() & ~bit );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::ApplyVotes( TMemberIdVector& dropped, const TMemberIdVector& exempt )
{GUCEF_TRACE;

    dropped.clear();
    UInt32 voters = 0;
    UInt32 voterCount = 0;
    for ( size_t i=0; i<m_members.size(); ++i )
    {
        const CDRNLockstepSequencerMember* member = m_members[ i ];
        if ( GUCEF_NULL != member && IsNeeded( *member, m_nextTurn ) && member->GetNextInputTurn() > m_nextTurn )
        {
            voters |= (UInt32) 1 << i;
            ++voterCount;
        }
    }
    for ( size_t i=0; i<m_members.size(); ++i )
    {
        const CDRNLockstepSequencerMember* member = m_members[ i ];
        if ( GUCEF_NULL == member || !IsNeeded( *member, m_nextTurn ) || member->GetNextInputTurn() > m_nextTurn )
            continue;
        bool isExempt = false;
        for ( size_t e=0; e<exempt.size() && !isExempt; ++e )
            isExempt = exempt[ e ] == member->GetInfo().GetMemberId();
        if ( isExempt )
            continue;
        UInt32 votes = 0;
        for ( UInt32 bits = member->GetVotesAgainst() & voters; 0 != bits; bits &= bits - 1 )
            ++votes;
        if ( votes * 2 > voterCount )
            dropped.push_back( member->GetInfo().GetMemberId() );
    }
    for ( size_t i=0; i<dropped.size(); ++i )
        DropMember( dropped[ i ], DRN_LOCKSTEP_DROP_VOTED );
    return !dropped.empty();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::CanSeal( void ) const
{GUCEF_TRACE;

    if ( !m_started || GUCEF_UINT32MAX == m_nextTurn )
        return false;
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && IsNeeded( *m_members[ i ], m_nextTurn ) && m_members[ i ]->GetNextInputTurn() <= m_nextTurn )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::Seal( CDRNLockstepTurn& turn )
{GUCEF_TRACE;

    turn.Clear( m_nextTurn );
    for ( size_t i=0; i<m_changes.size(); ++i )
        turn.AddRosterChange( m_changes[ i ] );
    m_changes.clear();
    if ( 0 != m_newInputDelay )
    {
        turn.SetNewInputDelay( m_newInputDelay );
        m_inputDelay = m_newInputDelay;
        m_newInputDelay = 0;
    }

    for ( size_t i=0; i<m_members.size(); ++i )
    {
        CDRNLockstepSequencerMember* member = m_members[ i ];
        if ( GUCEF_NULL == member )
            continue;
        member->SetVotesAgainst( 0 );
        member->SetVotesCast( 0 );
        if ( !IsNeeded( *member, m_nextTurn ) )
            continue;
        const CORE::CDynamicBuffer& input = member->GetInputs()[ m_nextTurn % m_inputRingSize ];
        CDRNWireReader reader( input.GetConstBufferPtr(), input.GetDataSize() );
        UInt32 count = 0;
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0;
        reader.ReadVarUInt32( count );
        for ( UInt32 n=0; n<count && reader.ReadSizedBytes( data, size ); ++n )
            turn.AddCommand( member->GetInfo().GetMemberId(), data, size );
    }
    ++m_nextTurn;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::GetWaitedFor( TMemberIdVector& memberIds ) const
{GUCEF_TRACE;

    memberIds.clear();
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( GUCEF_NULL != m_members[ i ] && IsNeeded( *m_members[ i ], m_nextTurn ) && m_members[ i ]->GetNextInputTurn() <= m_nextTurn )
            memberIds.push_back( (UInt32) i + 1 );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::AddChange( const CDRNLockstepRosterChange& change )
{GUCEF_TRACE;

    const bool isDrop = CDRNLockstepRosterChange::KIND_DROPPED == change.GetKind();
    size_t place = m_changes.size();
    while ( place > 0 )
    {
        const CDRNLockstepRosterChange& before = m_changes[ place - 1 ];
        const bool beforeIsDrop = CDRNLockstepRosterChange::KIND_DROPPED == before.GetKind();
        if ( beforeIsDrop != isDrop ? isDrop : before.GetMemberId() <= change.GetMemberId() )
            break;
        --place;
    }
    m_changes.insert( m_changes.begin() + place, change );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::DropMember( UInt32 memberId, TDRNLockstepDropReason reason )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL == member || m_hostMemberId == memberId || !member->GetInfo().IsActive() )
        return false;
    member->GetInfo().SetIsActive( false );
    member->SetVotesAgainst( 0 );

    CDRNLockstepRosterChange change;
    change.SetKind( CDRNLockstepRosterChange::KIND_DROPPED );
    change.SetMemberId( memberId );
    change.SetReason( reason );
    AddChange( change );
    CompareHashes();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSequencer::BeginRejoin( UInt32 memberId, UInt32 peerId, UInt64 nowUs )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL == member || !m_started || member->IsShut() || m_hostMemberId == memberId )
        return false;
    member->GetInfo().SetPeerId( peerId );
    member->GetInfo().SetEpoch( member->GetInfo().GetEpoch() + 1 );
    member->SetIsConnected( true );
    member->SetIsJoining( true );
    member->SetHasJoinedAgain( true );
    member->SetNeedsState( true );
    member->SetLastJoinTime( nowUs );
    member->SetProgress( GUCEF_UINT32MAX );
    if ( member->GetInfo().IsActive() )
    {
        // it goes on with the first input that is missing
        member->SetFirstHashRound( FirstRoundFrom( member->GetNextInputTurn() ) );
        member->SetNextHashRound( member->GetFirstHashRound() );
    }

    CDRNLockstepRosterChange change;
    change.SetKind( CDRNLockstepRosterChange::KIND_CONNECTED );
    change.SetMemberId( memberId );
    change.SetPeerId( peerId );
    change.SetEpoch( member->GetInfo().GetEpoch() );
    AddChange( change );
    CompareHashes();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::SetRejoinState( UInt32 memberId, UInt32 nextTurn, UInt64 hash )
{GUCEF_TRACE;

    CDRNLockstepSequencerMember* member = FindMember( memberId );
    if ( GUCEF_NULL == member )
        return;
    member->SetJoinTurn( nextTurn );
    member->SetJoinHash( hash );
    member->SetNeedsState( false );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::SetNewDelay( UInt32 inputDelayTurns )
{GUCEF_TRACE;

    if ( inputDelayTurns < m_settings.GetMinInputDelayTurns() )
        inputDelayTurns = m_settings.GetMinInputDelayTurns();
    if ( inputDelayTurns > m_settings.GetMaxInputDelayTurns() )
        inputDelayTurns = m_settings.GetMaxInputDelayTurns();
    if ( inputDelayTurns == m_inputDelay )
        return;
    m_newInputDelay = inputDelayTurns;
    // the change is in the next turn, and what it does to the inputs shows one input delay later
    m_settledAtTurn = m_nextTurn + ( inputDelayTurns > m_inputDelay ? inputDelayTurns : m_inputDelay );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencer::OnTurnExecuted( UInt32 turn, UInt32 spareTurns, UInt64 waitedUs, UInt64 nowUs )
{GUCEF_TRACE;

    UInt64 turnUs = m_settings.GetTurnIntervalUs();
    if ( !m_settings.AdaptsInputDelay() || 0 == turnUs )
        return;
    bool settled = turn >= m_settledAtTurn && 0 == m_newInputDelay;

    if ( waitedUs > 0 )
    {
        m_windowWaited = true;
        if ( settled )
        {
            UInt64 grow = ( waitedUs + turnUs - 1 ) / turnUs;
            UInt32 most = m_inputDelay / 4 > 2 ? m_inputDelay / 4 : 2;
            SetNewDelay( m_inputDelay + ( grow < most ? (UInt32) grow : most ) );
        }
    }
    if ( spareTurns < m_windowMinSpare )
        m_windowMinSpare = spareTurns;

    if ( 0 == m_windowStart )
        m_windowStart = nowUs;
    if ( nowUs - m_windowStart < (UInt64) m_settings.GetAdaptWindowMs() * 1000 )
        return;
    // three windows in a row that had turns to spare, not one that was calm by chance
    if ( m_windowWaited || !settled || m_windowMinSpare < 3 )
        m_calmWindows = 0;
    else
    if ( ++m_calmWindows >= 3 )
    {
        UInt32 shrink = ( m_windowMinSpare - 1 ) / 2;
        SetNewDelay( m_inputDelay > shrink ? m_inputDelay - shrink : 1 );
        m_calmWindows = 0;
    }
    m_windowStart = nowUs;
    m_windowMinSpare = GUCEF_UINT32MAX;
    m_windowWaited = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
