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

#include "gucefDRN_CDRNLeaderTakeOverAck.h"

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

CDRNLeaderTakeOverAck::CDRNLeaderTakeOverAck( void )
    : term( 0 )
    , rosterVersion( 0 )
    , peerId( 0 )
    , isAccepted( false )
    , highestTerm( 0 )
    , hasPromisedOther( false )
    , blocks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderTakeOverAck::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( rosterVersion );
    writer.WriteVarUInt32( peerId );
    writer.WriteBool( isAccepted );
    writer.WriteVarUInt32( highestTerm );
    writer.WriteBool( hasPromisedOther );
    writer.WriteVarUInt32( (UInt32) blocks.size() );
    for ( UInt32 i=0; i<blocks.size(); ++i )
        blocks[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderTakeOverAck::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( rosterVersion ) ||
         !reader.ReadVarUInt32( peerId ) ||
         !reader.ReadBool( isAccepted ) ||
         !reader.ReadVarUInt32( highestTerm ) ||
         !reader.ReadBool( hasPromisedOther ) )
        return false;
    UInt32 blocksCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, blocksCount, DRN_MAX_LEADERSHIP_USERS ) )
        return false;
    blocks.clear();
    blocks.reserve( blocksCount );
    for ( UInt32 i=0; i<blocksCount; ++i )
    {
        CDRNLeadershipBlock entry;
        if ( !entry.Read( reader ) )
            return false;
        blocks.push_back( entry );
    }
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
