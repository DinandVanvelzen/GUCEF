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

#include "gucefDRN_CDRNMemberVoteInfo.h"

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

CDRNMemberVoteInfo::CDRNMemberVoteInfo( void )
    : m_voteId( 0 )
    , m_subject()
    , m_missing()
    , m_choices()
    , m_votesNeeded( 0 )
    , m_votesPossible( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVoteInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_voteId );
    writer.WriteString( m_subject );
    writer.WriteVarUInt32( (UInt32) m_missing.size() );
    for ( UInt32 i=0; i<m_missing.size(); ++i )
        m_missing[ i ].Write( writer );
    writer.WriteVarUInt32( (UInt32) m_choices.size() );
    for ( UInt32 i=0; i<m_choices.size(); ++i )
        m_choices[ i ].Write( writer );
    writer.WriteVarUInt32( m_votesNeeded );
    writer.WriteVarUInt32( m_votesPossible );
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVoteInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_voteId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_subject, 256 ) )
        return false;
    UInt32 missingCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, missingCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_missing.clear();
    m_missing.reserve( missingCount );
    for ( UInt32 i=0; i<missingCount; ++i )
    {
        CDRNMissingMemberInfo entry;
        if ( !entry.Read( reader ) )
            return false;
        m_missing.push_back( entry );
    }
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
    if ( !reader.ReadVarUInt32( m_votesNeeded ) ||
         !reader.ReadVarUInt32( m_votesPossible ) )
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
