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

#include "gucefDRN_CDRNLeaderSuspicion.h"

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

CDRNLeaderSuspicion::CDRNLeaderSuspicion( void )
    : m_term( 0 )
    , m_rosterVersion( 0 )
    , m_peerId( 0 )
    , m_leaderPeerId( 0 )
    , m_state( STATE_SUSPECTED )
    , m_reason()
    , m_silenceMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderSuspicion::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_term );
    writer.WriteVarUInt32( m_rosterVersion );
    writer.WriteVarUInt32( m_peerId );
    writer.WriteVarUInt32( m_leaderPeerId );
    writer.WriteUInt8( (UInt8) m_state );
    writer.WriteString( m_reason );
    writer.WriteVarUInt32( m_silenceMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderSuspicion::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_term ) ||
         !reader.ReadVarUInt32( m_rosterVersion ) ||
         !reader.ReadVarUInt32( m_peerId ) ||
         !reader.ReadVarUInt32( m_leaderPeerId ) )
        return false;
    UInt8 stateCode = 0;
    if ( !reader.ReadUInt8( stateCode ) || stateCode > STATE_WITHDRAWN )
        return false;
    m_state = (TState) stateCode;
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, m_reason, 256 ) ||
         !reader.ReadVarUInt32( m_silenceMs ) )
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
