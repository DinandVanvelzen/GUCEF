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
    : version( 0 )
    , term( 1 )
    , leaderPeerId( 0 )
    , nextPeerId( 2 )
    , maxMembers( 0 )
    , hasWitness( false )
    , allowRelayOnly( true )
    , suspectAfterMs( CDRNLeaderElectionSettings::DefaultSuspectAfterMs )
    , takeOverTimeoutMs( CDRNLeaderElectionSettings::DefaultTakeOverTimeoutMs )
    , progress( 0 )
    , userNames()
    , ranking()
    , choices()
    , undecidedChoice()
    , twoMembers( CDRNLeaderElectionSettings::TWOMEMBERS_ASK )
    , members()
    , dropped()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRoster::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( version );
    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( leaderPeerId );
    writer.WriteVarUInt32( nextPeerId );
    writer.WriteVarUInt32( maxMembers );
    writer.WriteBool( hasWitness );
    writer.WriteBool( allowRelayOnly );
    writer.WriteVarUInt32( suspectAfterMs );
    writer.WriteVarUInt32( takeOverTimeoutMs );
    writer.WriteVarUInt64( progress );
    CDRNLeadershipProtocol::WriteStrings( writer, userNames );
    ranking.Write( writer );
    writer.WriteVarUInt32( (UInt32) choices.size() );
    for ( UInt32 i=0; i<choices.size(); ++i )
        choices[ i ].Write( writer );
    writer.WriteString( undecidedChoice );
    writer.WriteUInt8( (UInt8) twoMembers );
    writer.WriteVarUInt32( (UInt32) members.size() );
    for ( UInt32 i=0; i<members.size(); ++i )
        members[ i ].Write( writer );
    writer.WriteVarUInt32( (UInt32) dropped.size() );
    for ( UInt32 i=0; i<dropped.size(); ++i )
        dropped[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRoster::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( version ) ||
         !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( leaderPeerId ) ||
         !reader.ReadVarUInt32( nextPeerId ) ||
         !reader.ReadVarUInt32( maxMembers ) ||
         !reader.ReadBool( hasWitness ) ||
         !reader.ReadBool( allowRelayOnly ) ||
         !reader.ReadVarUInt32( suspectAfterMs ) ||
         !reader.ReadVarUInt32( takeOverTimeoutMs ) ||
         !CDRNLeaderElectionSettings::AreTimesValid( suspectAfterMs, takeOverTimeoutMs ) ||
         !reader.ReadVarUInt64( progress ) ||
         !CDRNLeadershipProtocol::ReadStrings( reader, userNames, DRN_MAX_LEADERSHIP_USERS, DRN_MAX_LEADERSHIP_NAME ) ||
         !ranking.Read( reader ) )
        return false;
    UInt32 choicesCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, choicesCount, DRN_MAX_VOTE_CHOICES ) )
        return false;
    choices.clear();
    choices.reserve( choicesCount );
    for ( UInt32 i=0; i<choicesCount; ++i )
    {
        CDRNMemberVoteChoice entry;
        if ( !entry.Read( reader ) )
            return false;
        choices.push_back( entry );
    }
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, undecidedChoice, DRN_MAX_LEADERSHIP_NAME ) )
        return false;
    UInt8 twoMembersCode = 0;
    if ( !reader.ReadUInt8( twoMembersCode ) || twoMembersCode > CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE )
        return false;
    twoMembers = (CDRNLeaderElectionSettings::TTwoMembers) twoMembersCode;
    UInt32 membersCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, membersCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    members.clear();
    members.reserve( membersCount );
    for ( UInt32 i=0; i<membersCount; ++i )
    {
        CDRNLeaderRosterMember entry;
        if ( !entry.Read( reader ) )
            return false;
        members.push_back( entry );
    }
    UInt32 droppedCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, droppedCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    dropped.clear();
    dropped.reserve( droppedCount );
    for ( UInt32 i=0; i<droppedCount; ++i )
    {
        CDRNDroppedMemberInfo entry;
        if ( !entry.Read( reader ) )
            return false;
        dropped.push_back( entry );
    }
    for ( UInt32 i=0; i<members.size(); ++i )
    {
        if ( 0 == members[ i ].peerId || members[ i ].peerId > DRN_MAX_PEER_ID || ( i > 0 && members[ i ].peerId <= members[ i-1 ].peerId ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRoster::SetSettings( const CDRNLeaderElectionSettings& settings )
{GUCEF_TRACE;

    suspectAfterMs = settings.suspectAfterMs;
    takeOverTimeoutMs = settings.takeOverTimeoutMs;
    ranking = settings.ranking;
    choices = settings.missingChoices;
    undecidedChoice = settings.undecidedChoice;
    twoMembers = settings.twoMembers;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderRosterMember*
CDRNLeaderRoster::FindMember( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<members.size(); ++i )
    {
        if ( members[ i ].peerId == peerId )
            return &members[ i ];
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

    return hasWitness && 0 == members.size() % 2;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetQuorum( void ) const
{GUCEF_TRACE;

    // with an even number a witness makes it odd, and more than half stays the same number
    return (UInt32) members.size() / 2 + 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetLeaderMinimum( void ) const
{GUCEF_TRACE;

    return IsWitnessCounted() ? GetQuorum() : ( (UInt32) members.size() + 1 ) / 2;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderRoster::GetVoterCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<members.size(); ++i )
    {
        if ( members[ i ].hasVote )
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
