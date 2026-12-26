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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNDroppedMemberInfo.h"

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

CDRNDroppedMemberInfo::CDRNDroppedMemberInfo( void )
    : peerId( 0 )
    , nodeId()
    , userId()
    , term( 0 )
    , reason( REASON_VOTED )
{GUCEF_TRACE;

    memset( ticketHash, 0, sizeof( ticketHash ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNDroppedMemberInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( peerId );
    writer.WriteString( nodeId );
    writer.WriteString( userId );
    writer.WriteVarUInt32( term );
    writer.WriteUInt8( (UInt8) reason );
    writer.WriteBytes( ticketHash, sizeof( ticketHash ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDroppedMemberInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( peerId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, nodeId, 256 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, userId, 256 ) ||
         !reader.ReadVarUInt32( term ) )
        return false;
    UInt8 reasonCode = 0;
    if ( !reader.ReadUInt8( reasonCode ) || reasonCode > REASON_ALONE )
        return false;
    reason = (TReason) reasonCode;
    if ( !reader.ReadBytes( ticketHash, sizeof( ticketHash ) ) )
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
