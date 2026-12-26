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

#include "gucefDRN_CDRNLeaderFigures.h"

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

CDRNLeaderFigures::CDRNLeaderFigures( void )
    : peerId( 0 )
    , isEligible( true )
    , links()
    , ramMiB( 0 )
    , cores( 0 )
    , slowMHz( 0 )
    , fastMHz( 0 )
    , added()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderFigures::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( peerId );
    writer.WriteBool( isEligible );
    writer.WriteVarUInt32( (UInt32) links.size() );
    for ( UInt32 i=0; i<links.size(); ++i )
        links[ i ].Write( writer );
    writer.WriteVarUInt32( ramMiB );
    writer.WriteVarUInt32( cores );
    writer.WriteVarUInt32( slowMHz );
    writer.WriteVarUInt32( fastMHz );
    CDRNLeadershipProtocol::WriteNamedNumbers( writer, added );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderFigures::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( peerId ) ||
         !reader.ReadBool( isEligible ) )
        return false;
    UInt32 linksCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, linksCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    links.clear();
    links.reserve( linksCount );
    for ( UInt32 i=0; i<linksCount; ++i )
    {
        CDRNLeaderLinkFigures entry;
        if ( !entry.Read( reader ) )
            return false;
        links.push_back( entry );
    }
    if ( !reader.ReadVarUInt32( ramMiB ) ||
         !reader.ReadVarUInt32( cores ) ||
         !reader.ReadVarUInt32( slowMHz ) ||
         !reader.ReadVarUInt32( fastMHz ) ||
         !CDRNLeadershipProtocol::ReadNamedNumbers( reader, added, DRN_MAX_LEADER_FIGURES ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderLinkFigures*
CDRNLeaderFigures::FindLink( UInt32 toPeerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<links.size(); ++i )
    {
        if ( links[ i ].peerId == toPeerId )
            return &links[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
