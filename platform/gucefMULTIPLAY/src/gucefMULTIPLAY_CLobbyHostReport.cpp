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
    : m_term( 0 )
    , m_hostMemberId()
    , m_hostPeerId( 0 )
    , m_digest()
    , m_checks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyHostReport
CLobbyHostReport::FromLeaderChange( const DRN::CDRNLeaderChangeInfo& info, const CORE::CString& memberId )
{GUCEF_TRACE;

    CLobbyHostReport report;
    report.m_term = info.m_term;
    report.m_hostMemberId = memberId;
    report.m_hostPeerId = info.m_newLeaderPeerId;
    report.m_checks = info.m_checks;
    for ( UInt32 i=0; i<DRN::DRN_LEADER_DIGEST_SIZE; ++i )
    {
        // all zeros stand for a change without an election
        if ( 0 != info.m_digest[ i ] )
        {
            report.m_digest = CORE::ConvertBytesToLowerHexString( info.m_digest, DRN::DRN_LEADER_DIGEST_SIZE );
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
    for ( size_t i=0; i<m_checks.size(); ++i )
    {
        const DRN::CDRNLeaderCheck& check = m_checks[ i ];
        if ( DRN::DRN_LEADERCHECK_AGREES == check.m_code && check.m_term == m_term &&
             CORE::ConvertBytesToLowerHexString( check.m_digest, DRN::DRN_LEADER_DIGEST_SIZE ) == m_digest )
            peers.insert( check.m_peerId );
    }
    return (UInt32) peers.size();
}

/*-------------------------------------------------------------------------*/

bool
CLobbyHostReport::IsSameChange( const CLobbyHostReport& other ) const
{GUCEF_TRACE;

    return m_term == other.m_term && m_hostPeerId == other.m_hostPeerId && m_hostMemberId == other.m_hostMemberId && m_digest == other.m_digest;
}

/*-------------------------------------------------------------------------*/

void
CLobbyHostReport::SaveTo( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "term", m_term );
    node.SetAttribute( "host", m_hostMemberId );
    node.SetAttribute( "hostPeer", m_hostPeerId );
    node.SetAttribute( "digest", m_digest );

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( (UInt32) m_checks.size() );
    for ( size_t i=0; i<m_checks.size(); ++i )
        m_checks[ i ].Write( writer );
    node.SetAttribute( "checks", CORE::ConvertBytesToLowerHexString( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset() ) );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyHostReport::LoadFrom( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_term = node.GetAttributeValueOrChildValueByName( "term" ).AsUInt32( 0, true );
    m_hostMemberId = node.GetAttributeValueOrChildValueByName( "host" ).AsString( CORE::CString::Empty, true );
    m_hostPeerId = node.GetAttributeValueOrChildValueByName( "hostPeer" ).AsUInt32( 0, true );
    m_digest = node.GetAttributeValueOrChildValueByName( "digest" ).AsString( CORE::CString::Empty, true ).Lowercase();
    m_checks.clear();
    if ( 0 == m_term || 0 == m_hostPeerId || m_hostMemberId.IsNULLOrEmpty() )
        return false;

    UInt8 bytes[ DRN::DRN_LEADER_DIGEST_SIZE ];
    if ( !m_digest.IsNULLOrEmpty() && !DRN::CDRNCrypto::FromHex( m_digest, bytes, sizeof( bytes ) ) )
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
        m_checks.push_back( check );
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
