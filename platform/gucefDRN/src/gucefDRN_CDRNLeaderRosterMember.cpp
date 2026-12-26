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

#include "gucefDRN_CDRNLeaderRosterMember.h"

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

CDRNLeaderRosterMember::CDRNLeaderRosterMember( void )
    : m_peerId( 0 )
    , m_nodeId()
    , m_userId()
    , m_isEligible( true )
    , m_hasVote( true )
    , m_isMissing( false )
    , m_isRelayOnly( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRosterMember::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_peerId );
    writer.WriteString( m_nodeId );
    writer.WriteString( m_userId );
    writer.WriteBool( m_isEligible );
    writer.WriteBool( m_hasVote );
    writer.WriteBool( m_isMissing );
    writer.WriteBool( m_isRelayOnly );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRosterMember::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_peerId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_nodeId, 256 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_userId, 256 ) ||
         !reader.ReadBool( m_isEligible ) ||
         !reader.ReadBool( m_hasVote ) ||
         !reader.ReadBool( m_isMissing ) ||
         !reader.ReadBool( m_isRelayOnly ) )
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
