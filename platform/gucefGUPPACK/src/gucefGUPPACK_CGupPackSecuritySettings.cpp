/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include <string.h>

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#include "gucefGUPPACK_CGupPackSecuritySettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackSecuritySettings::CGupPackSecuritySettings( void )
    : m_sign( false )
    , m_signer( GUCEF_NULL )
    , m_channel( 0 )
    , m_claimedProfile( 0 )
    , m_encryptBlocks( false )
    , m_protectSections( false )
    , m_hiddenNames( false )
    , m_listable( false )
    , m_keyGeneration( 1 )
{GUCEF_TRACE;

    memset( m_signingSeed, 0, sizeof( m_signingSeed ) );
    memset( m_keyId, 0, sizeof( m_keyId ) );
    memset( m_contentDomainId, 0, sizeof( m_contentDomainId ) );
    memset( m_contentKey, 0, sizeof( m_contentKey ) );
}

/*-------------------------------------------------------------------------*/

CGupPackSecuritySettings::CGupPackSecuritySettings( const CGupPackSecuritySettings& src )
    : m_sign( src.m_sign )
    , m_signer( src.m_signer )
    , m_channel( src.m_channel )
    , m_claimedProfile( src.m_claimedProfile )
    , m_encryptBlocks( src.m_encryptBlocks )
    , m_protectSections( src.m_protectSections )
    , m_hiddenNames( src.m_hiddenNames )
    , m_listable( src.m_listable )
    , m_keyGeneration( src.m_keyGeneration )
{GUCEF_TRACE;

    memcpy( m_signingSeed, src.m_signingSeed, sizeof( m_signingSeed ) );
    memcpy( m_keyId, src.m_keyId, sizeof( m_keyId ) );
    memcpy( m_contentDomainId, src.m_contentDomainId, sizeof( m_contentDomainId ) );
    memcpy( m_contentKey, src.m_contentKey, sizeof( m_contentKey ) );
}

/*-------------------------------------------------------------------------*/

CGupPackSecuritySettings&
CGupPackSecuritySettings::operator=( const CGupPackSecuritySettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_sign = src.m_sign;
        memcpy( m_signingSeed, src.m_signingSeed, sizeof( m_signingSeed ) );
        m_signer = src.m_signer;
        m_channel = src.m_channel;
        m_claimedProfile = src.m_claimedProfile;
        m_encryptBlocks = src.m_encryptBlocks;
        m_protectSections = src.m_protectSections;
        m_hiddenNames = src.m_hiddenNames;
        m_listable = src.m_listable;
        memcpy( m_keyId, src.m_keyId, sizeof( m_keyId ) );
        memcpy( m_contentDomainId, src.m_contentDomainId, sizeof( m_contentDomainId ) );
        m_keyGeneration = src.m_keyGeneration;
        memcpy( m_contentKey, src.m_contentKey, sizeof( m_contentKey ) );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackSecuritySettings::~CGupPackSecuritySettings()
{GUCEF_TRACE;

    Wipe();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSecuritySettings::GetSign( void ) const
{GUCEF_TRACE;

    return m_sign;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetSign( bool value )
{GUCEF_TRACE;

    m_sign = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackSecuritySettings::GetSigningSeed( void ) const
{GUCEF_TRACE;

    return m_signingSeed;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetSigningSeed( const UInt8* value32 )
{GUCEF_TRACE;

    if ( value32 != m_signingSeed )
        memcpy( m_signingSeed, value32, sizeof( m_signingSeed ) );
}

/*-------------------------------------------------------------------------*/

IGupPackSigner*
CGupPackSecuritySettings::GetSigner( void ) const
{GUCEF_TRACE;

    return m_signer;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetSigner( IGupPackSigner* value )
{GUCEF_TRACE;

    m_signer = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackSecuritySettings::GetChannel( void ) const
{GUCEF_TRACE;

    return m_channel;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetChannel( UInt32 value )
{GUCEF_TRACE;

    m_channel = value;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackSecuritySettings::GetClaimedProfile( void ) const
{GUCEF_TRACE;

    return m_claimedProfile;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetClaimedProfile( UInt32 value )
{GUCEF_TRACE;

    m_claimedProfile = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSecuritySettings::GetEncryptBlocks( void ) const
{GUCEF_TRACE;

    return m_encryptBlocks;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetEncryptBlocks( bool value )
{GUCEF_TRACE;

    m_encryptBlocks = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSecuritySettings::GetProtectSections( void ) const
{GUCEF_TRACE;

    return m_protectSections;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetProtectSections( bool value )
{GUCEF_TRACE;

    m_protectSections = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSecuritySettings::GetHiddenNames( void ) const
{GUCEF_TRACE;

    return m_hiddenNames;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetHiddenNames( bool value )
{GUCEF_TRACE;

    m_hiddenNames = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackSecuritySettings::GetListable( void ) const
{GUCEF_TRACE;

    return m_listable;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetListable( bool value )
{GUCEF_TRACE;

    m_listable = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackSecuritySettings::GetKeyId( void ) const
{GUCEF_TRACE;

    return m_keyId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetKeyId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_keyId )
        memcpy( m_keyId, value16, sizeof( m_keyId ) );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackSecuritySettings::GetContentDomainId( void ) const
{GUCEF_TRACE;

    return m_contentDomainId;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetContentDomainId( const UInt8* value16 )
{GUCEF_TRACE;

    if ( value16 != m_contentDomainId )
        memcpy( m_contentDomainId, value16, sizeof( m_contentDomainId ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackSecuritySettings::GetKeyGeneration( void ) const
{GUCEF_TRACE;

    return m_keyGeneration;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetKeyGeneration( UInt32 value )
{GUCEF_TRACE;

    m_keyGeneration = value;
}

/*-------------------------------------------------------------------------*/

const UInt8*
CGupPackSecuritySettings::GetContentKey( void ) const
{GUCEF_TRACE;

    return m_contentKey;
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::SetContentKey( const UInt8* value32 )
{GUCEF_TRACE;

    if ( value32 != m_contentKey )
        memcpy( m_contentKey, value32, sizeof( m_contentKey ) );
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::WipeContentKey( void )
{GUCEF_TRACE;

    CORE::SecureWipe( m_contentKey, sizeof( m_contentKey ) );
}

/*-------------------------------------------------------------------------*/

void
CGupPackSecuritySettings::Wipe( void )
{GUCEF_TRACE;

    CORE::SecureWipe( m_signingSeed, sizeof( m_signingSeed ) );
    WipeContentKey();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
