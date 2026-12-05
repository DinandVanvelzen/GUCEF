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

#ifndef GUCEF_PATCHER_CKEYSTATEMENT_H
#define GUCEF_PATCHER_CKEYSTATEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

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
 *  A statement about the keys a client trusts (design section 5.4, key rotation): a small document that a key which is
 *  trusted already signs (CSignedDocument of the kind "keystatement"), published in the repository under keys/
 *  (CKeyStatementStore). Two actions exist.
 *
 *  rotate: the signer introduces a new public key. The statement holds the new public key and its key id, the time
 *  from which the new key is valid and optionally the time at which it stops, and whether the signer is retired and
 *  until when. A client that trusts the signer trusts the new key from then on, and so trusts what the new key signs.
 *
 *  revoke: the signer declares another key untrustworthy, from a time on, or for all time (0). A revoked key is
 *  refused for every document and statement from that time on. The signer of a revocation is never the key revoked.
 *
 *  The sequence of a statement is above the sequence of the statement that introduced its signer (0 for a key the
 *  client holds from its installer), so a chain only goes forward and cannot be replayed backwards or around in a
 *  circle. A statement has an optional expiry after which it is no longer accepted as an introduction: it bounds how
 *  long a stolen key can still introduce keys to clients that were offline.
 *
 *  The document is an inert, declarative one, read as strictly as the other release documents: Deserialize() refuses
 *  malformed fields, Validate() every rule of the fields.
 */
class GUCEF_PATCHER_EXPORT_CPP CKeyStatement : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-patcher-keystatement-v1" */
    static const CORE::CString ActionRotate;        /**< "rotate" */
    static const CORE::CString ActionRevoke;        /**< "revoke" */

    CORE::CString format;
    CORE::CString action;                           /**< ActionRotate or ActionRevoke */
    CORE::CString signerKeyId;                      /**< the key that signs: 16 lower case hex digits */
    UInt64 sequence;                                /**< at least 1 */
    UInt64 createdUtc;                              /**< milliseconds since 1970-01-01 UTC */
    UInt64 expiresUtc;                              /**< no longer accepted from this time; 0 = never */
    CORE::CString reason;                           /**< display text, may be empty */

    // rotate
    CORE::CString newPublicKeyHex;                  /**< 64 lower case hex digits */
    CORE::CString newKeyId;                         /**< the key id of the new public key */
    UInt64 newKeyValidFromUtc;                      /**< 0: from the beginning of time */
    UInt64 newKeyValidToUtc;                        /**< exclusive; 0: never ends */
    bool retireSigner;                              /**< the signer is trusted no longer from signerValidToUtc */
    UInt64 signerValidToUtc;                        /**< with retireSigner: exclusive end of the validity of the signer */

    // revoke
    CORE::CString revokedKeyId;
    UInt64 revokedFromUtc;                          /**< the key is refused from this time; 0: for all time */

    CKeyStatement( void );

    CKeyStatement( const CKeyStatement& src );

    virtual ~CKeyStatement();

    CKeyStatement& operator=( const CKeyStatement& src );

    bool operator==( const CKeyStatement& other ) const;

    bool IsRotate( void ) const;

    bool IsRevoke( void ) const;

    /** Every rule of the fields of the action; the problem says the first that is broken */
    bool Validate( CORE::CString& problem ) const;

    bool IsValid( void ) const;

    /** Makes the rotate statement of a signer for a new public key; the key id of the new key is derived from it */
    bool MakeRotate( const CORE::CString& signerKeyIdToUse ,
                     UInt64 statementSequence               ,
                     UInt64 created                         ,
                     const CORE::CString& newPublicKey      );

    /** Makes the revoke statement of a signer for the key of the id */
    bool MakeRevoke( const CORE::CString& signerKeyIdToUse  ,
                     UInt64 statementSequence               ,
                     UInt64 created                         ,
                     const CORE::CString& keyToRevoke       ,
                     UInt64 fromUtc                         );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CKEYSTATEMENT_H ? */
