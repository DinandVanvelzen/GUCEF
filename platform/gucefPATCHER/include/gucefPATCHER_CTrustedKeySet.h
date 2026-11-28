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

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Ed25519 public keys a client accepts signatures of (design section 5.4): shipped with the installer or the
 *  launcher. Each key is known by its key id, the first 8 bytes of the SHA-256 of the 32 byte public key as 16 lower
 *  case hex digits, and may be limited to a period of validity (milliseconds since 1970-01-01 UTC, from inclusive,
 *  to exclusive, 0 for no limit).
 *
 *  Const use from several threads at once is safe; changes need exclusive access.
 */
class GUCEF_PATCHER_EXPORT_CPP CTrustedKeySet
{
    public:

    static const UInt32 PublicKeySize = 32;
    static const UInt32 KeyIdSize = 8;              /**< bytes of the SHA-256 of the public key */

    struct GUCEF_PATCHER_EXPORT_CPP STrustedKey
    {
        CORE::CString keyId;
        CORE::CString publicKeyHex;
        UInt8 publicKey[ PublicKeySize ];
        UInt64 validFromUtc;                        /**< 0: always was */
        UInt64 validToUtc;                          /**< exclusive; 0: never ends */

        STrustedKey( void );

        bool IsValidAt( UInt64 atUtc ) const;
    };

    CTrustedKeySet( void );

    /** The key id of a public key: the first 8 bytes of its SHA-256 as 16 lower case hex digits */
    static CORE::CString ComputeKeyId( const UInt8* publicKey );

    /** The key id of a public key given as 64 hex digits; false for anything else */
    static bool ComputeKeyId( const CORE::CString& publicKeyHex, CORE::CString& keyId );

    /**
     *  Trusts the public key (64 hex digits, either case) for the period. False for a malformed key, a period that ends
     *  before it starts, or another key with the same key id. Adding a key that is there again replaces its period
     */
    bool AddKey( const CORE::CString& publicKeyHex     ,
                 UInt64 validFromUtc = 0               ,
                 UInt64 validToUtc = 0                 ,
                 CORE::CString* keyId = GUCEF_NULL     );

    bool RemoveKey( const CORE::CString& keyId );

    /** The key of the id, GUCEF_NULL when it is not trusted */
    const STrustedKey* FindKey( const CORE::CString& keyId ) const;

    UInt32 GetKeyCount( void ) const;

    void Clear( void );

    private:

    typedef GUCEF::map< CORE::CString, STrustedKey > TKeyMap;

    TKeyMap m_keys;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */
