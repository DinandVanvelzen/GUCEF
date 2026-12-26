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

#include "gucefDRN_CDRNLeaderView.h"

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

CDRNLeaderView::CDRNLeaderView( void )
    : term( 0 )
    , rosterVersion( 0 )
    , peerId( 0 )
    , heard()
    , figures()
{GUCEF_TRACE;

    memset( commitment, 0, sizeof( commitment ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderView::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( rosterVersion );
    writer.WriteVarUInt32( peerId );
    CDRNLeadershipProtocol::WriteNumbers( writer, heard );
    figures.Write( writer );
    writer.WriteBytes( commitment, sizeof( commitment ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderView::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( rosterVersion ) ||
         !reader.ReadVarUInt32( peerId ) ||
         !CDRNLeadershipProtocol::ReadNumbers( reader, heard, DRN_MAX_ROSTER_MEMBERS ) ||
         !figures.Read( reader ) ||
         !reader.ReadBytes( commitment, sizeof( commitment ) ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderView::GetDigest( UInt8* digest ) const
{GUCEF_TRACE;

    CORE::CDynamicBuffer encoded;
    CDRNWireWriter writer( encoded );
    Write( writer );
    CDRNCrypto::Sha256( encoded.GetConstBufferPtr(), writer.GetOffset(), digest );
}

/*-------------------------------------------------------------------------*/

CDRNLeaderViewReference
CDRNLeaderView::GetReference( void ) const
{GUCEF_TRACE;

    UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
    GetDigest( digest );
    CDRNLeaderViewReference reference;
    reference.peerId = peerId;
    memcpy( reference.digest, digest, DRN_LEADER_VIEW_DIGEST_SIZE );
    return reference;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderView::IsNamedBy( const CDRNLeaderViewReference& reference ) const
{GUCEF_TRACE;

    if ( reference.peerId != peerId )
        return false;
    UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
    GetDigest( digest );
    return 0 == memcmp( reference.digest, digest, DRN_LEADER_VIEW_DIGEST_SIZE );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderView::MakeCommitment( const CORE::CString& sessionName, UInt32 term, UInt32 peerId, UInt32 number, const UInt8* salt, UInt8* commitment )
{GUCEF_TRACE;

    CORE::CDynamicBuffer committed;
    CDRNWireWriter writer( committed );
    writer.WriteString( sessionName );
    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( peerId );
    writer.WriteUInt32( number );
    writer.WriteBytes( salt, DRN_LEADER_SALT_SIZE );
    CDRNCrypto::Sha256( committed.GetConstBufferPtr(), writer.GetOffset(), commitment );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
