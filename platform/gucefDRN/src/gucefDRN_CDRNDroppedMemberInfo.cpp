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
    : m_peerId( 0 )
    , m_nodeId()
    , m_userId()
    , m_term( 0 )
    , m_reason( REASON_VOTED )
{GUCEF_TRACE;

    memset( m_ticketHash, 0, sizeof( m_ticketHash ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNDroppedMemberInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_peerId );
    writer.WriteString( m_nodeId );
    writer.WriteString( m_userId );
    writer.WriteVarUInt32( m_term );
    writer.WriteUInt8( (UInt8) m_reason );
    writer.WriteBytes( m_ticketHash, sizeof( m_ticketHash ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNDroppedMemberInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_peerId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_nodeId, 256 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_userId, 256 ) ||
         !reader.ReadVarUInt32( m_term ) )
        return false;
    UInt8 reasonCode = 0;
    if ( !reader.ReadUInt8( reasonCode ) || reasonCode > REASON_ALONE )
        return false;
    m_reason = (TReason) reasonCode;
    if ( !reader.ReadBytes( m_ticketHash, sizeof( m_ticketHash ) ) )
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
