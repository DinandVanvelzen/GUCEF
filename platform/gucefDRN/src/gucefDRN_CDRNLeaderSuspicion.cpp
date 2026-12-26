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
    : term( 0 )
    , rosterVersion( 0 )
    , peerId( 0 )
    , leaderPeerId( 0 )
    , state( STATE_SUSPECTED )
    , reason()
    , silenceMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderSuspicion::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( rosterVersion );
    writer.WriteVarUInt32( peerId );
    writer.WriteVarUInt32( leaderPeerId );
    writer.WriteUInt8( (UInt8) state );
    writer.WriteString( reason );
    writer.WriteVarUInt32( silenceMs );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderSuspicion::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( rosterVersion ) ||
         !reader.ReadVarUInt32( peerId ) ||
         !reader.ReadVarUInt32( leaderPeerId ) )
        return false;
    UInt8 stateCode = 0;
    if ( !reader.ReadUInt8( stateCode ) || stateCode > STATE_WITHDRAWN )
        return false;
    state = (TState) stateCode;
    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, reason, 256 ) ||
         !reader.ReadVarUInt32( silenceMs ) )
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
