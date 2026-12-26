/*
 *  AssetConverterLib: the protection of a pack configuration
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackBuildSecurityConfiguration.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildSecurityConfiguration::CPackBuildSecurityConfiguration( void )
    : m_protection( PACKPROTECTION_PROTECTED )
    , m_signingKey()
    , m_signingPublicKey()
    , m_contentKey()
    , m_contentKeyId()
    , m_contentDomain()
    , m_contentKeyGeneration( 1 )
    , m_channel( 0 )
    , m_isDevelopment( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSecurityConfiguration::ReadHex( const char* text, UInt32 textSize, UInt8* bytes, UInt32 size )
{GUCEF_TRACE;

    if ( textSize != 2 * size )
        return false;
    for ( UInt32 i=0; i<textSize; ++i )
    {
        const char c = text[ i ];
        UInt8 value = 0;
        if ( c >= '0' && c <= '9' )
            value = (UInt8) ( c - '0' );
        else
        if ( c >= 'a' && c <= 'f' )
            value = (UInt8) ( c - 'a' + 10 );
        else
        if ( c >= 'A' && c <= 'F' )
            value = (UInt8) ( c - 'A' + 10 );
        else
            return false;
        bytes[ i / 2 ] = 0 == i % 2 ? (UInt8) ( value << 4 ) : (UInt8) ( bytes[ i / 2 ] | value );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSecurityConfiguration::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "profile", CORE::CString( PackProtectionToString( m_protection ) ) );
    if ( !m_signingKey.IsNULLOrEmpty() )
    {
        CORE::CDataNode* signing = node.AddChild( "signing", GUCEF_DATATYPE_OBJECT );
        signing->SetAttribute( "key", m_signingKey );
        CPackProject::WriteText( *signing, "publicKey", m_signingPublicKey );
        if ( 0 != m_channel )
            signing->SetAttribute( "channel", m_channel );
    }
    if ( !m_contentKey.IsNULLOrEmpty() )
    {
        CORE::CDataNode* content = node.AddChild( "content", GUCEF_DATATYPE_OBJECT );
        content->SetAttribute( "key", m_contentKey );
        CPackProject::WriteText( *content, "keyId", m_contentKeyId );
        CPackProject::WriteText( *content, "domain", m_contentDomain );
        content->SetAttribute( "keyGeneration", m_contentKeyGeneration );
    }
    if ( m_isDevelopment )
        node.SetAttribute( "development", m_isDevelopment );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildSecurityConfiguration::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    bool success = true;
    const CORE::CString profile = CPackProject::ReadText( node, "profile" );
    if ( !profile.IsNULLOrEmpty() )
        success = PackProtectionFromString( profile, m_protection );
    const CORE::CDataNode* signing = node.FindChild( "signing" );
    if ( GUCEF_NULL != signing )
    {
        m_signingKey = CPackProject::ReadText( *signing, "key" );
        m_signingPublicKey = CPackProject::ReadText( *signing, "publicKey" );
        m_channel = (UInt32) CPackProject::ReadNumber( *signing, "channel", 0 );
    }
    const CORE::CDataNode* content = node.FindChild( "content" );
    if ( GUCEF_NULL != content )
    {
        m_contentKey = CPackProject::ReadText( *content, "key" );
        m_contentKeyId = CPackProject::ReadText( *content, "keyId" );
        m_contentDomain = CPackProject::ReadText( *content, "domain" );
        m_contentKeyGeneration = (UInt32) CPackProject::ReadNumber( *content, "keyGeneration", 1 );
    }
    m_isDevelopment = CPackProject::ReadFlag( node, "development", m_isDevelopment );
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
