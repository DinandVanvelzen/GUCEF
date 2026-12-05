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

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENT_H
#include "gucefPATCHER_CKeyStatement.h"
#define GUCEF_PATCHER_CKEYSTATEMENT_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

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
    , revoked( false )
    , revokedFromUtc( 0 )
    , introducedBySequence( 0 )
    , introducedByKeyId()
{GUCEF_TRACE;

    memset( publicKey, 0, PublicKeySize );
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::STrustedKey::IsRevokedAt( UInt64 atUtc ) const
{GUCEF_TRACE;

    return revoked && atUtc >= revokedFromUtc;
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::STrustedKey::IsValidAt( UInt64 atUtc ) const
{GUCEF_TRACE;

    return !IsRevokedAt( atUtc ) && atUtc >= validFromUtc && ( 0 == validToUtc || atUtc < validToUtc );
}

/*-------------------------------------------------------------------------*/

CTrustedKeySet::CTrustedKeySet( void )
    : m_keys()
    , m_revocations()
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
    return CORE::ConvertBytesToLowerHexString( digest, KeyIdSize );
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
    key.publicKeyHex = CORE::ConvertBytesToLowerHexString( key.publicKey, PublicKeySize );
    key.keyId = ComputeKeyId( key.publicKey );
    key.validFromUtc = validFromUtc;
    key.validToUtc = validToUtc;

    // a revoked key is never trusted again by adding it
    if ( m_revocations.find( key.keyId ) != m_revocations.end() )
        return false;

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

const char*
CTrustedKeySet::StatementVerdictToString( TStatementVerdict verdict )
{GUCEF_TRACE;

    switch ( verdict )
    {
        case STATEMENT_APPLIED:             return "applied";
        case STATEMENT_ALREADY_KNOWN:       return "already known";
        case STATEMENT_SIGNATURE_REFUSED:   return "signature refused";
        case STATEMENT_MALFORMED:           return "malformed";
        case STATEMENT_SIGNER_MISMATCH:     return "signer mismatch";
        case STATEMENT_EXPIRED:             return "expired";
        case STATEMENT_SEQUENCE_REFUSED:    return "sequence refused";
        case STATEMENT_KEY_REVOKED:         return "key revoked";
        case STATEMENT_KEY_CONFLICT:        return "key conflict";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CTrustedKeySet::IsKeyRevoked( const CORE::CString& keyId ) const
{GUCEF_TRACE;

    return m_revocations.find( keyId ) != m_revocations.end();
}

/*-------------------------------------------------------------------------*/

void
CTrustedKeySet::GetKeyIds( CORE::CString::StringVector& keyIds ) const
{GUCEF_TRACE;

    TKeyMap::const_iterator i = m_keys.begin();
    while ( i != m_keys.end() )
    {
        keyIds.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

CTrustedKeySet::TStatementVerdict
CTrustedKeySet::ApplyStatement( const CSignedDocument& statement ,
                                UInt64 atUtc                     ,
                                CORE::CString& detail            ,
                                const CORE::CString& documentCodec )
{GUCEF_TRACE;

    detail.Clear();
    const CSignedDocument::TVerifyResult verified = statement.Verify( CSignedDocument::DOCUMENTKIND_KEYSTATEMENT, *this, atUtc );
    if ( CSignedDocument::VERIFY_OK != verified )
    {
        detail = CSignedDocument::VerifyResultToString( verified );
        return STATEMENT_SIGNATURE_REFUSED;
    }

    CKeyStatement parsed;
    if ( !CReleaseRepository::DocumentFromBytes( statement.GetDocument(), documentCodec, parsed ) )
    {
        detail = "it is not a key statement";
        return STATEMENT_MALFORMED;
    }
    if ( !parsed.Validate( detail ) )
        return STATEMENT_MALFORMED;
    if ( parsed.signerKeyId != statement.GetKeyId() )
    {
        detail = "it names the signer " + parsed.signerKeyId + " and is signed by " + statement.GetKeyId();
        return STATEMENT_SIGNER_MISMATCH;
    }
    if ( 0 != parsed.expiresUtc && atUtc >= parsed.expiresUtc )
    {
        detail = "it expired";
        return STATEMENT_EXPIRED;
    }

    TKeyMap::iterator signer = m_keys.find( parsed.signerKeyId );
    if ( signer == m_keys.end() )
    {
        detail = "the signer is not in the set";
        return STATEMENT_SIGNATURE_REFUSED;
    }
    if ( parsed.sequence <= (*signer).second.introducedBySequence )
    {
        detail = "the sequence " + CORE::ToString( parsed.sequence ) + " is not above the sequence " +
                 CORE::ToString( (*signer).second.introducedBySequence ) + " of the statement that introduced the signer";
        return STATEMENT_SEQUENCE_REFUSED;
    }

    if ( parsed.IsRevoke() )
    {
        detail = parsed.revokedKeyId;
        bool changed = false;
        TRevocationMap::iterator known = m_revocations.find( parsed.revokedKeyId );
        if ( known == m_revocations.end() )
        {
            m_revocations[ parsed.revokedKeyId ] = parsed.revokedFromUtc;
            changed = true;
        }
        else
        if ( (*known).second > parsed.revokedFromUtc )
        {
            // a revocation only gets stricter: the earlier of the two times counts, and 0 is the earliest
            (*known).second = parsed.revokedFromUtc;
            changed = true;
        }
        TKeyMap::iterator revoked = m_keys.find( parsed.revokedKeyId );
        if ( revoked != m_keys.end() )
        {
            const UInt64 from = m_revocations[ parsed.revokedKeyId ];
            if ( !(*revoked).second.revoked || (*revoked).second.revokedFromUtc != from )
            {
                (*revoked).second.revoked = true;
                (*revoked).second.revokedFromUtc = from;
                changed = true;
            }
        }
        return changed ? STATEMENT_APPLIED : STATEMENT_ALREADY_KNOWN;
    }

    // rotate
    detail = parsed.newKeyId;
    if ( IsKeyRevoked( parsed.newKeyId ) )
        return STATEMENT_KEY_REVOKED;

    bool changed = false;
    TKeyMap::iterator existing = m_keys.find( parsed.newKeyId );
    if ( existing != m_keys.end() )
    {
        UInt8 statedKey[ PublicKeySize ];
        if ( !DRN::CDRNCrypto::FromHex( parsed.newPublicKeyHex, statedKey, PublicKeySize ) ||
             0 != memcmp( (*existing).second.publicKey, statedKey, PublicKeySize ) )
            return STATEMENT_KEY_CONFLICT;
    }
    else
    {
        if ( !AddKey( parsed.newPublicKeyHex, parsed.newKeyValidFromUtc, parsed.newKeyValidToUtc ) )
            return STATEMENT_KEY_CONFLICT;
        existing = m_keys.find( parsed.newKeyId );
        (*existing).second.introducedBySequence = parsed.sequence;
        (*existing).second.introducedByKeyId = parsed.signerKeyId;
        changed = true;
    }

    if ( parsed.retireSigner )
    {
        // narrowing only: the end of the validity of the signer never moves later
        STrustedKey& signerKey = (*signer).second;
        if ( parsed.signerValidToUtc <= signerKey.validFromUtc )
        {
            detail = "the signer would end before it starts";
            return STATEMENT_MALFORMED;
        }
        if ( 0 == signerKey.validToUtc || parsed.signerValidToUtc < signerKey.validToUtc )
        {
            signerKey.validToUtc = parsed.signerValidToUtc;
            changed = true;
        }
    }
    return changed ? STATEMENT_APPLIED : STATEMENT_ALREADY_KNOWN;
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
    m_revocations.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
