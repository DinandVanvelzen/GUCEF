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

#include "gucefDRN_CDRNMemberVoteResult.h"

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

CDRNMemberVoteResult::CDRNMemberVoteResult( void )
    : voteId( 0 )
    , subject()
    , isDecided( false )
    , choice()
    , votes()
    , votesNeeded( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteResult::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( voteId );
    writer.WriteString( subject );
    writer.WriteBool( isDecided );
    choice.Write( writer );
    writer.WriteVarUInt32( (UInt32) votes.size() );
    for ( UInt32 i=0; i<votes.size(); ++i )
        votes[ i ].Write( writer );
    writer.WriteVarUInt32( votesNeeded );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteResult::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( voteId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, subject, 256 ) ||
         !reader.ReadBool( isDecided ) ||
         !choice.Read( reader ) )
        return false;
    UInt32 votesCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, votesCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    votes.clear();
    votes.reserve( votesCount );
    for ( UInt32 i=0; i<votesCount; ++i )
    {
        CDRNMemberVoteCast entry;
        if ( !entry.Read( reader ) )
            return false;
        votes.push_back( entry );
    }
    if ( !reader.ReadVarUInt32( votesNeeded ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
