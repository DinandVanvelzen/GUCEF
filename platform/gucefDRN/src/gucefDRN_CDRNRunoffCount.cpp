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

#include "gucefDRN_CDRNRunoffCount.h"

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

CDRNRunoffCount::CDRNRunoffCount( void )
    : candidates()
    , votes()
    , exhausted( 0 )
    , outPeerId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffCount::operator==( const CDRNRunoffCount& other ) const
{GUCEF_TRACE;

    return candidates == other.candidates && votes == other.votes && exhausted == other.exhausted && outPeerId == other.outPeerId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffCount::operator!=( const CDRNRunoffCount& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CDRNRunoffCount::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    CDRNLeadershipProtocol::WriteNumbers( writer, candidates );
    CDRNLeadershipProtocol::WriteNumbers( writer, votes );
    writer.WriteVarUInt32( exhausted );
    writer.WriteVarUInt32( outPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffCount::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !CDRNLeadershipProtocol::ReadNumbers( reader, candidates, DRN_MAX_ROSTER_MEMBERS ) ||
         !CDRNLeadershipProtocol::ReadNumbers( reader, votes, DRN_MAX_ROSTER_MEMBERS ) ||
         !reader.ReadVarUInt32( exhausted ) ||
         !reader.ReadVarUInt32( outPeerId ) )
        return false;
    if ( candidates.size() != votes.size() )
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
