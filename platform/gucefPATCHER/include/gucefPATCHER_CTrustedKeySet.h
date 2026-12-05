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

class CSignedDocument;

/**
 *  The Ed25519 public keys a client accepts signatures of (design section 5.4): shipped with the installer or the
 *  launcher. Each key is known by its key id, the first 8 bytes of the SHA-256 of the 32 byte public key as 16 lower
 *  case hex digits, and may be limited to a period of validity (milliseconds since 1970-01-01 UTC, from inclusive,
 *  to exclusive, 0 for no limit).
 *
 *  The set also takes the key statements of the rotation of keys (CKeyStatement, design section 5.4): a statement
 *  signed by a key that is trusted at the time introduces another key (rotate), narrows the validity of the signer, or
 *  revokes a key. ApplyStatement() verifies the statement against the set as it is, so a chain of statements from a
 *  key that the installer shipped reaches every key that the chain names, and only those. A revoked key stays revoked:
 *  AddKey() does not bring it back.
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
        bool revoked;                               /**< a statement has revoked the key */
        UInt64 revokedFromUtc;                      /**< refused from this time; 0: for all time */
        UInt64 introducedBySequence;                /**< the sequence of the statement that introduced the key; 0: it was added by the caller */
        CORE::CString introducedByKeyId;            /**< the signer of that statement; empty when added by the caller */

        STrustedKey( void );

        /** Whether the key is trusted at the time: inside its period and not revoked for it */
        bool IsValidAt( UInt64 atUtc ) const;

        /** Whether a statement revoked the key for the time */
        bool IsRevokedAt( UInt64 atUtc ) const;
    };

    /** What ApplyStatement() did with a statement */
    enum TStatementVerdict
    {
        STATEMENT_APPLIED = 0           ,   /**< the set changed: a key was added, the validity of a key was narrowed or a key was revoked */
        STATEMENT_ALREADY_KNOWN         ,   /**< valid, and the set held its effect already */
        STATEMENT_SIGNATURE_REFUSED     ,   /**< the signature does not verify with a key trusted at this time (the detail says why) */
        STATEMENT_MALFORMED             ,   /**< not a statement of this format, or a rule of its fields is broken */
        STATEMENT_SIGNER_MISMATCH       ,   /**< the signer the statement names is not the key that signed it */
        STATEMENT_EXPIRED               ,   /**< the expiry of the statement has passed */
        STATEMENT_SEQUENCE_REFUSED      ,   /**< the sequence is not above the one of the statement that introduced the signer */
        STATEMENT_KEY_REVOKED           ,   /**< the statement introduces a key that is revoked */
        STATEMENT_KEY_CONFLICT              /**< the new key has the key id of another key */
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

    /** The text of a verdict */
    static const char* StatementVerdictToString( TStatementVerdict verdict );

    /**
     *  Applies a key statement: a signed document of the kind "keystatement". It is verified first, as of the time,
     *  with the keys of this set (so the signer has to be trusted and not revoked at that time), then read and checked:
     *  the signer it names is the key that signed it, it has not expired, and its sequence is above the one of the
     *  statement that introduced the signer. A rotate statement adds the new key with its period (a key that is there
     *  already is not widened) and, when it says so, ends the validity of the signer at the time it names (never
     *  later than it ended before). A revoke statement marks the key revoked from its time, for good: a later
     *  statement does not move the time later. Applying a statement again changes nothing.
     *
     *  @param detail   what the refusal was about, or the key that the statement is about
     */
    TStatementVerdict ApplyStatement( const CSignedDocument& statement ,
                                      UInt64 atUtc                     ,
                                      CORE::CString& detail            ,
                                      const CORE::CString& documentCodec = "json" );

    /** Whether the key id is revoked, by a statement that named it before or after the key was added */
    bool IsKeyRevoked( const CORE::CString& keyId ) const;

    /** The key of the id, GUCEF_NULL when it is not trusted */
    const STrustedKey* FindKey( const CORE::CString& keyId ) const;

    UInt32 GetKeyCount( void ) const;

    /** The keys, in the order of their ids, for a caller that lists them */
    void GetKeyIds( CORE::CString::StringVector& keyIds ) const;

    void Clear( void );

    private:

    typedef GUCEF::map< CORE::CString, STrustedKey > TKeyMap;
    typedef GUCEF::map< CORE::CString, UInt64 > TRevocationMap;     /**< key id to the time it is refused from, 0 for all time */

    TKeyMap m_keys;
    TRevocationMap m_revocations;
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
