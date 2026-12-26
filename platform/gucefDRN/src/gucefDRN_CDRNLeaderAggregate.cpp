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

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#include "gucefDRN_CDRNLeaderAggregate.h"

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

CDRNLeaderAggregate::CDRNLeaderAggregate( void )
    : term( 0 )
    , rosterVersion( 0 )
    , peerId( 0 )
    , views()
    , participants()
    , result()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderAggregate::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( rosterVersion );
    writer.WriteVarUInt32( peerId );
    writer.WriteVarUInt32( (UInt32) views.size() );
    for ( UInt32 i=0; i<views.size(); ++i )
        views[ i ].Write( writer );
    writer.WriteVarUInt32( (UInt32) participants.size() );
    for ( UInt32 i=0; i<participants.size(); ++i )
        participants[ i ].Write( writer );
    result.Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderAggregate::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( rosterVersion ) ||
         !reader.ReadVarUInt32( peerId ) )
        return false;
    UInt32 viewsCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, viewsCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    views.clear();
    views.reserve( viewsCount );
    for ( UInt32 i=0; i<viewsCount; ++i )
    {
        CDRNLeaderView entry;
        if ( !entry.Read( reader ) )
            return false;
        views.push_back( entry );
    }
    UInt32 participantsCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, participantsCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    participants.clear();
    participants.reserve( participantsCount );
    for ( UInt32 i=0; i<participantsCount; ++i )
    {
        CDRNLeaderParticipant entry;
        if ( !entry.Read( reader ) )
            return false;
        participants.push_back( entry );
    }
    if ( !result.Read( reader ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderAggregate::GetDigest( UInt8* digest ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer encoded;
    CDRNWireWriter writer( encoded );
    Write( writer );
    CDRNCrypto::Sha256( encoded.GetConstBufferPtr(), writer.GetOffset(), digest );
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLeaderAggregate::GetSumOfNumbers( void ) const
{GUCEF_TRACE;

    UInt64 sum = 0;
    for ( UInt32 i=0; i<participants.size(); ++i )
        sum += participants[ i ].number.number;
    return sum;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
