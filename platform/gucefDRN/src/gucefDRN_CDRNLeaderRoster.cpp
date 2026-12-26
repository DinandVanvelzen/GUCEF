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

#include "gucefDRN_CDRNLeaderRoster.h"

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

CDRNLeaderRoster::CDRNLeaderRoster( void )
    : m_version( 0 )
    , m_term( 1 )
    , m_leaderPeerId( 0 )
    , m_nextPeerId( 2 )
    , m_maxMembers( 0 )
    , m_hasWitness( false )
    , m_allowRelayOnly( true )
    , m_suspectAfterMs( CDRNLeaderElectionSettings::DefaultSuspectAfterMs )
    , m_takeOverTimeoutMs( CDRNLeaderElectionSettings::DefaultTakeOverTimeoutMs )
    , m_progress( 0 )
    , m_userNames()
    , m_ranking()
    , m_choices()
    , m_undecidedChoice()
    , m_twoMembers( CDRNLeaderElectionSettings::TWOMEMBERS_ASK )
    , m_members()
    , m_dropped()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRoster::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_version );
    writer.WriteVarUInt32( m_term );
    writer.WriteVarUInt32( m_leaderPeerId );
    writer.WriteVarUInt32( m_nextPeerId );
    writer.WriteVarUInt32( m_maxMembers );
    writer.WriteBool( m_hasWitness );
    writer.WriteBool( m_allowRelayOnly );
    writer.WriteVarUInt32( m_suspectAfterMs );
    writer.WriteVarUInt32( m_takeOverTimeoutMs );
    writer.WriteVarUInt64( m_progress );
    CDRNLeadershipProtocol::WriteStrings( writer, m_userNames );
    m_ranking.Write( writer );
    writer.WriteVarUInt32( (UInt32) m_choices.size() );
    for ( UInt32 i=0; i<m_choices.size(); ++i )
        m_choices[ i ].Write( writer );
    writer.WriteString( m_undecidedChoice );
    writer.WriteUInt8( (UInt8) m_twoMembers );
    writer.WriteVarUInt32( (UInt32) m_members.size() );
    for ( UInt32 i=0; i<m_members.size(); ++i )
        m_members[ i ].Write( writer );
    writer.WriteVarUInt32( (UInt32) m_dropped.size() );
    for ( UInt32 i=0; i<m_dropped.size(); ++i )
        m_dropped[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRoster::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_version ) ||
         !reader.ReadVarUInt32( m_term ) ||
         !reader.ReadVarUInt32( m_leaderPeerId ) ||
         !reader.ReadVarUInt32( m_nextPeerId ) ||
         !reader.ReadVarUInt32( m_maxMembers ) ||
         !reader.ReadBool( m_hasWitness ) ||
         !reader.ReadBool( m_allowRelayOnly ) ||
         !reader.ReadVarUInt32( m_suspectAfterMs ) ||
         !reader.ReadVarUInt32( m_takeOverTimeoutMs ) ||
         !CDRNLeaderElectionSettings::AreTimesValid( m_suspectAfterMs, m_takeOverTimeoutMs ) ||
         !reader.ReadVarUInt64( m_progress ) ||
         !CDRNLeadershipProtocol::ReadStrings( reader, m_userNames, DRN_MAX_LEADERSHIP_USERS, DRN_MAX_LEADERSHIP_NAME ) ||
         !m_ranking.Read( reader ) )
        return false;
    UInt32 choicesCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, choicesCount, DRN_MAX_VOTE_CHOICES ) )
        return false;
    m_choices.clear();
    m_choices.reserve( choicesCount );
    for ( UInt32 i=0; i<choicesCount; ++i )
    {
        CDRNMemberVoteChoice entry;
        if ( !entry.Read( reader ) )
            return false;
        m_choices.push_back( entry );
    }
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, m_undecidedChoice, DRN_MAX_LEADERSHIP_NAME ) )
        return false;
    UInt8 twoMembersCode = 0;
    if ( !reader.ReadUInt8( twoMembersCode ) || twoMembersCode > CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE )
        return false;
    m_twoMembers = (CDRNLeaderElectionSettings::TTwoMembers) twoMembersCode;
    UInt32 membersCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, membersCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_members.clear();
    m_members.reserve( membersCount );
    for ( UInt32 i=0; i<membersCount; ++i )
    {
        CDRNLeaderRosterMember entry;
        if ( !entry.Read( reader ) )
            return false;
        m_members.push_back( entry );
    }
    UInt32 droppedCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, droppedCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_dropped.clear();
    m_dropped.reserve( droppedCount );
    for ( UInt32 i=0; i<droppedCount; ++i )
    {
        CDRNDroppedMemberInfo entry;
        if ( !entry.Read( reader ) )
            return false;
        m_dropped.push_back( entry );
    }
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( 0 == m_members[ i ].m_peerId || m_members[ i ].m_peerId > DRN_MAX_PEER_ID || ( i > 0 && m_members[ i ].m_peerId <= m_members[ i-1 ].m_peerId ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRoster::SetSettings( const CDRNLeaderElectionSettings& settings )
{GUCEF_TRACE;

    m_suspectAfterMs = settings.m_suspectAfterMs;
    m_takeOverTimeoutMs = settings.m_takeOverTimeoutMs;
    m_ranking = settings.m_ranking;
    m_choices = settings.m_missingChoices;
    m_undecidedChoice = settings.m_undecidedChoice;
    m_twoMembers = settings.m_twoMembers;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderRosterMember*
CDRNLeaderRoster::FindMember( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].m_peerId == peerId )
            return &m_members[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDRNLeaderRosterMember*
CDRNLeaderRoster::FindMember( UInt32 peerId )
{GUCEF_TRACE;

    return const_cast< CDRNLeaderRosterMember* >( static_cast< const CDRNLeaderRoster* >( this )->FindMember( peerId ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRoster::IsWitnessCounted( void ) const
{GUCEF_TRACE;

    return m_hasWitness && 0 == m_members.size() % 2;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetQuorum( void ) const
{GUCEF_TRACE;

    // with an even number a witness makes it odd, and more than half stays the same number
    return (UInt32) m_members.size() / 2 + 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetLeaderMinimum( void ) const
{GUCEF_TRACE;

    return IsWitnessCounted() ? GetQuorum() : ( (UInt32) m_members.size() + 1 ) / 2;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetVoterCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<m_members.size(); ++i )
    {
        if ( m_members[ i ].m_hasVote )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetVoterMajority( void ) const
{GUCEF_TRACE;

    return GetVoterCount() / 2 + 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
