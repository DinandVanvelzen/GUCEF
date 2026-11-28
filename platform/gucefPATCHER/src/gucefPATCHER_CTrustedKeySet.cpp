/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#include "gucefPATCHER_CTrustedKeySet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CTrustedKeySet::PublicKeySize;
const UInt32 CTrustedKeySet::KeyIdSize;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTrustedKeySet::STrustedKey::STrustedKey( void )
    : keyId()
    , publicKeyHex()
    , validFromUtc( 0 )
    , validToUtc( 0 )
{GUCEF_TRACE;

    memset( publicKey, 0, PublicKeySize );
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::STrustedKey::IsValidAt( UInt64 atUtc ) const
{GUCEF_TRACE;

    return atUtc >= validFromUtc && ( 0 == validToUtc || atUtc < validToUtc );
}

/*-------------------------------------------------------------------------*/

CTrustedKeySet::CTrustedKeySet( void )
    : m_keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CTrustedKeySet::ComputeKeyId( const UInt8* publicKey )
{GUCEF_TRACE;

    if ( GUCEF_NULL == publicKey )
        return CORE::CString::Empty;
    UInt8 digest[ DRN::CDRNCrypto::HashSize ];
    DRN::CDRNCrypto::Sha256( publicKey, PublicKeySize, digest );
    return DRN::CDRNCrypto::ToHex( digest, KeyIdSize );
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::ComputeKeyId( const CORE::CString& publicKeyHex, CORE::CString& keyId )
{GUCEF_TRACE;

    UInt8 publicKey[ PublicKeySize ];
    if ( !DRN::CDRNCrypto::FromHex( publicKeyHex, publicKey, PublicKeySize ) )
        return false;
    keyId = ComputeKeyId( publicKey );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::AddKey( const CORE::CString& publicKeyHex ,
                        UInt64 validFromUtc               ,
                        UInt64 validToUtc                 ,
                        CORE::CString* keyId              )
{GUCEF_TRACE;

    if ( 0 != validToUtc && validToUtc <= validFromUtc )
        return false;

    STrustedKey key;
    if ( !DRN::CDRNCrypto::FromHex( publicKeyHex, key.publicKey, PublicKeySize ) )
        return false;
    key.publicKeyHex = DRN::CDRNCrypto::ToHex( key.publicKey, PublicKeySize );
    key.keyId = ComputeKeyId( key.publicKey );
    key.validFromUtc = validFromUtc;
    key.validToUtc = validToUtc;

    TKeyMap::iterator existing = m_keys.find( key.keyId );
    if ( existing != m_keys.end() && 0 != memcmp( (*existing).second.publicKey, key.publicKey, PublicKeySize ) )
        return false;   // another key with the same id: an id must name one key

    m_keys[ key.keyId ] = key;
    if ( GUCEF_NULL != keyId )
        *keyId = key.keyId;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::RemoveKey( const CORE::CString& keyId )
{GUCEF_TRACE;

    return m_keys.erase( keyId ) > 0;
}

/*-------------------------------------------------------------------------*/

const CTrustedKeySet::STrustedKey*
CTrustedKeySet::FindKey( const CORE::CString& keyId ) const
{GUCEF_TRACE;

    TKeyMap::const_iterator i = m_keys.find( keyId );
    if ( i == m_keys.end() )
        return GUCEF_NULL;
    return &(*i).second;
}

/*-------------------------------------------------------------------------*/

UInt32
CTrustedKeySet::GetKeyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_keys.size();
}

/*-------------------------------------------------------------------------*/

void
CTrustedKeySet::Clear( void )
{GUCEF_TRACE;

    m_keys.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
