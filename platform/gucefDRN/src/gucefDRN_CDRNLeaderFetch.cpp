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

#include "gucefDRN_CDRNLeaderFetch.h"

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

CDRNLeaderFetch::CDRNLeaderFetch( void )
    : term( 0 )
    , rosterVersion( 0 )
    , peerId( 0 )
    , what( FETCH_MEMBER )
    , ofPeerId( 0 )
{GUCEF_TRACE;

    memset( digest, 0, sizeof( digest ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderFetch::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( rosterVersion );
    writer.WriteVarUInt32( peerId );
    writer.WriteUInt8( (UInt8) what );
    writer.WriteVarUInt32( ofPeerId );
    writer.WriteBytes( digest, sizeof( digest ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderFetch::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( rosterVersion ) ||
         !reader.ReadVarUInt32( peerId ) )
        return false;
    UInt8 whatCode = 0;
    if ( !reader.ReadUInt8( whatCode ) || whatCode > FETCH_AGGREGATE )
        return false;
    what = (TWhat) whatCode;
    if ( !reader.ReadVarUInt32( ofPeerId ) ||
         !reader.ReadBytes( digest, sizeof( digest ) ) )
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
