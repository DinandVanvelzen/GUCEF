/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#include "gucefMULTIPLAY_CLobbyHostReport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxChecks = DRN::DRN_MAX_ROSTER_MEMBERS;

}

/*-------------------------------------------------------------------------*/

CLobbyHostReport::CLobbyHostReport( void )
    : term( 0 )
    , hostMemberId()
    , hostPeerId( 0 )
    , digest()
    , checks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyHostReport
CLobbyHostReport::FromLeaderChange( const DRN::CDRNLeaderChangeInfo& info, const CORE::CString& memberId )
{GUCEF_TRACE;

    CLobbyHostReport report;
    report.term = info.term;
    report.hostMemberId = memberId;
    report.hostPeerId = info.newLeaderPeerId;
    report.checks = info.checks;
    for ( UInt32 i=0; i<DRN::DRN_LEADER_DIGEST_SIZE; ++i )
    {
        // all zeros stand for a change without an election
        if ( 0 != info.digest[ i ] )
        {
            report.digest = CORE::ConvertBytesToLowerHexString( info.digest, DRN::DRN_LEADER_DIGEST_SIZE );
            break;
        }
    }
    return report;
}

/*-------------------------------------------------------------------------*/

UInt32
CLobbyHostReport::CountAgreeingChecks( void ) const
{GUCEF_TRACE;

    GUCEF::set< UInt32 > peers;
    for ( size_t i=0; i<checks.size(); ++i )
    {
        const DRN::CDRNLeaderCheck& check = checks[ i ];
        if ( DRN::DRN_LEADERCHECK_AGREES == check.code && check.term == term &&
             CORE::ConvertBytesToLowerHexString( check.digest, DRN::DRN_LEADER_DIGEST_SIZE ) == digest )
            peers.insert( check.peerId );
    }
    return (UInt32) peers.size();
}

/*-------------------------------------------------------------------------*/

bool
CLobbyHostReport::IsSameChange( const CLobbyHostReport& other ) const
{GUCEF_TRACE;

    return term == other.term && hostPeerId == other.hostPeerId && hostMemberId == other.hostMemberId && digest == other.digest;
}

/*-------------------------------------------------------------------------*/

void
CLobbyHostReport::SaveTo( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "term", term );
    node.SetAttribute( "host", hostMemberId );
    node.SetAttribute( "hostPeer", hostPeerId );
    node.SetAttribute( "digest", digest );

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( (UInt32) checks.size() );
    for ( size_t i=0; i<checks.size(); ++i )
        checks[ i ].Write( writer );
    node.SetAttribute( "checks", CORE::ConvertBytesToLowerHexString( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset() ) );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyHostReport::LoadFrom( const CORE::CDataNode& node )
{GUCEF_TRACE;

    term = node.GetAttributeValueOrChildValueByName( "term" ).AsUInt32( 0, true );
    hostMemberId = node.GetAttributeValueOrChildValueByName( "host" ).AsString( CORE::CString::Empty, true );
    hostPeerId = node.GetAttributeValueOrChildValueByName( "hostPeer" ).AsUInt32( 0, true );
    digest = node.GetAttributeValueOrChildValueByName( "digest" ).AsString( CORE::CString::Empty, true ).Lowercase();
    checks.clear();
    if ( 0 == term || 0 == hostPeerId || hostMemberId.IsNULLOrEmpty() )
        return false;

    UInt8 bytes[ DRN::DRN_LEADER_DIGEST_SIZE ];
    if ( !digest.IsNULLOrEmpty() && !DRN::CDRNCrypto::FromHex( digest, bytes, sizeof( bytes ) ) )
        return false;

    CORE::CString hex = node.GetAttributeValueOrChildValueByName( "checks" ).AsString( CORE::CString::Empty, true );
    UInt32 size = ( hex.ByteSize() > 0 ? hex.ByteSize() - 1 : 0 ) / 2;
    if ( 0 == size )
        return true;
    // a CHECK takes a few dozen bytes
    if ( size > MaxChecks * 64 )
        return false;
    CORE::CDynamicBuffer buffer( size );
    buffer.SetDataSize( size );
    if ( !DRN::CDRNCrypto::FromHex( hex, static_cast< UInt8* >( buffer.GetBufferPtr() ), size ) )
        return false;

    DRN::CDRNWireReader reader( buffer );
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( count ) || count > MaxChecks )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        DRN::CDRNLeaderCheck check;
        if ( !check.Read( reader ) )
            return false;
        checks.push_back( check );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
