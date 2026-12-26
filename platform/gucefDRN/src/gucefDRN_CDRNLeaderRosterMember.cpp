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
    : peerId( 0 )
    , nodeId()
    , userId()
    , isEligible( true )
    , hasVote( true )
    , isMissing( false )
    , isRelayOnly( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderRosterMember::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( peerId );
    writer.WriteString( nodeId );
    writer.WriteString( userId );
    writer.WriteBool( isEligible );
    writer.WriteBool( hasVote );
    writer.WriteBool( isMissing );
    writer.WriteBool( isRelayOnly );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderRosterMember::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( peerId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, nodeId, 256 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, userId, 256 ) ||
         !reader.ReadBool( isEligible ) ||
         !reader.ReadBool( hasVote ) ||
         !reader.ReadBool( isMissing ) ||
         !reader.ReadBool( isRelayOnly ) )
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
