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
    : m_voteId( 0 )
    , m_subject()
    , m_isDecided( false )
    , m_choice()
    , m_votes()
    , m_votesNeeded( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteResult::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_voteId );
    writer.WriteString( m_subject );
    writer.WriteBool( m_isDecided );
    m_choice.Write( writer );
    writer.WriteVarUInt32( (UInt32) m_votes.size() );
    for ( UInt32 i=0; i<m_votes.size(); ++i )
        m_votes[ i ].Write( writer );
    writer.WriteVarUInt32( m_votesNeeded );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteResult::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_voteId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_subject, 256 ) ||
         !reader.ReadBool( m_isDecided ) ||
         !m_choice.Read( reader ) )
        return false;
    UInt32 votesCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, votesCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_votes.clear();
    m_votes.reserve( votesCount );
    for ( UInt32 i=0; i<votesCount; ++i )
    {
        CDRNMemberVoteCast entry;
        if ( !entry.Read( reader ) )
            return false;
        m_votes.push_back( entry );
    }
    if ( !reader.ReadVarUInt32( m_votesNeeded ) )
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
