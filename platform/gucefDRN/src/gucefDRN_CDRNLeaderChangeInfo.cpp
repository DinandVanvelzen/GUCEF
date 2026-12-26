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

#include "gucefDRN_CDRNLeaderChangeInfo.h"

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

CDRNLeaderChangeInfo::CDRNLeaderChangeInfo( void )
    : term( 0 )
    , oldLeaderPeerId( 0 )
    , newLeaderPeerId( 0 )
    , isLocalLeader( false )
    , isPlanned( false )
    , checks()
{GUCEF_TRACE;

    memset( digest, 0, sizeof( digest ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderChangeInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( oldLeaderPeerId );
    writer.WriteVarUInt32( newLeaderPeerId );
    writer.WriteBool( isLocalLeader );
    writer.WriteBool( isPlanned );
    writer.WriteBytes( digest, sizeof( digest ) );
    writer.WriteVarUInt32( (UInt32) checks.size() );
    for ( UInt32 i=0; i<checks.size(); ++i )
        checks[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderChangeInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( oldLeaderPeerId ) ||
         !reader.ReadVarUInt32( newLeaderPeerId ) ||
         !reader.ReadBool( isLocalLeader ) ||
         !reader.ReadBool( isPlanned ) ||
         !reader.ReadBytes( digest, sizeof( digest ) ) )
        return false;
    UInt32 checksCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, checksCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    checks.clear();
    checks.reserve( checksCount );
    for ( UInt32 i=0; i<checksCount; ++i )
    {
        CDRNLeaderCheck entry;
        if ( !entry.Read( reader ) )
            return false;
        checks.push_back( entry );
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
