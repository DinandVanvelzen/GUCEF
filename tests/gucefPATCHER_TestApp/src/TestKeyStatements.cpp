/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENT_H
#include "gucefPATCHER_CKeyStatement.h"
#define GUCEF_PATCHER_CKEYSTATEMENT_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENT_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#include "gucefPATCHER_CKeyStatementStore.h"
#define GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTSTORE_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#include "gucefPATCHER_CKeyStatementResolver.h"
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "TestPatcherUtils.h"
#include "TestPublisherFixture.h"
#include "TestClientView.h"
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestKeyStatements.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

namespace {

typedef CSignedDocument TDoc;
typedef CTrustedKeySet TKeys;

/** The time of the statements of the tests: all of them are made at CreatedMs and judged at NowMs */
const UInt64 CreatedMs = 1764000000000ULL;
const UInt64 NowMs = CreatedMs + 100000;

/*-------------------------------------------------------------------------*/

struct SKey
{
    UInt8 seed[ CSignedDocument::PrivateKeySeedSize ];
    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    CORE::CString hex;
    CORE::CString id;

    SKey( void ) : hex(), id() { ::memset( seed, 0, sizeof( seed ) ); ::memset( publicKey, 0, sizeof( publicKey ) ); }

    bool Make( void )
    {
        if ( !DRN::CDRNCrypto::GenerateSignatureKeyPair( seed, publicKey ) )
            return false;
        hex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
        id = TKeys::ComputeKeyId( publicKey );
        return true;
    }

    /** The key of a seed that is known already */
    bool FromSeed( const UInt8* knownSeed )
    {
        ::memcpy( seed, knownSeed, sizeof( seed ) );
        if ( !DRN::CDRNCrypto::GetSignaturePublicKey( seed, publicKey ) )
            return false;
        hex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
        id = TKeys::ComputeKeyId( publicKey );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

CKeyStatement
Rotate( const SKey& signer, const SKey& next, UInt64 sequence )
{GUCEF_TRACE;
    CKeyStatement statement;
    statement.MakeRotate( signer.id, sequence, CreatedMs, next.hex );
    statement.newKeyValidFromUtc = CreatedMs;
    return statement;
}

/*-------------------------------------------------------------------------*/

CKeyStatement
Revoke( const SKey& signer, const SKey& revoked, UInt64 sequence, UInt64 fromUtc )
{GUCEF_TRACE;
    CKeyStatement statement;
    statement.MakeRevoke( signer.id, sequence, CreatedMs, revoked.id, fromUtc );
    return statement;
}

/*-------------------------------------------------------------------------*/

TDoc
Sign( const CKeyStatement& statement, const SKey& signer, TDoc::TDocumentKind kind = TDoc::DOCUMENTKIND_KEYSTATEMENT )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    CReleaseRepository::DocumentToBytes( statement, "json", bytes );
    TDoc document;
    document.SetDocument( bytes );
    document.Sign( kind, signer.seed );
    return document;
}

/*-------------------------------------------------------------------------*/

TDoc
SignText( const CORE::CString& text, const SKey& signer, TDoc::TDocumentKind kind )
{GUCEF_TRACE;
    TDoc document;
    document.SetDocument( text.C_String(), text.ByteSize() - 1 );
    document.Sign( kind, signer.seed );
    return document;
}

/*-------------------------------------------------------------------------*/

bool
Applies( TKeys& keys, const TDoc& document, TKeys::TStatementVerdict expected, UInt64 atUtc = NowMs )
{GUCEF_TRACE;
    CORE::CString detail;
    const TKeys::TStatementVerdict verdict = keys.ApplyStatement( document, atUtc, detail );
    if ( verdict != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "KeyStatementTest: the verdict is " << TKeys::StatementVerdictToString( verdict ) << " (" << detail << "), expected " << TKeys::StatementVerdictToString( expected ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

TDoc::TVerifyResult
VerifiesAs( const TKeys& keys, const SKey& signer, UInt64 atUtc )
{GUCEF_TRACE;
    const TDoc document = SignText( "a release document", signer, TDoc::DOCUMENTKIND_MANIFEST );
    return document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, atUtc );
}

/*-------------------------------------------------------------------------*/

bool
Has( const CORE::CString& text, const char* part )
{GUCEF_TRACE;
    return text.HasSubstr( part ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
TrustsOnly( TKeys& keys, const SKey& key )
{GUCEF_TRACE;
    return keys.AddKey( key.hex );
}

}

/*-------------------------------------------------------------------------*/

void
PerformKeyStatementTests( void )
{GUCEF_TRACE;
    GUCEF_TESTFW_SUITE_SCOPE( "KeyStatements" );

    if ( !IsSignatureCodecAvailable() || !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "KeyStatement tests: the ed25519 or the json codec is not there, the tests are not run" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "a statement is written and read back, and every rule of its fields is kept" )
    try
    {
        SKey a, b;
        ASSERT_TRUE( a.Make() && b.Make() );

        CKeyStatement rotate = Rotate( a, b, 1 );
        rotate.expiresUtc = CreatedMs + 5000;
        rotate.newKeyValidToUtc = CreatedMs + 90000;
        rotate.retireSigner = true;
        rotate.signerValidToUtc = CreatedMs + 50000;
        rotate.reason = "yearly rotation";
        CORE::CString problem;
        ASSERT_TRUE( rotate.Validate( problem ) && rotate.IsRotate() && !rotate.IsRevoke() );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( ToBytes( rotate, JsonCodec, bytes ) );
        CKeyStatement back;
        ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), JsonCodec, back ) );
        ASSERT_TRUE( back == rotate && back.Validate( problem ) );

        CKeyStatement revoke = Revoke( b, a, 2, CreatedMs + 10 );
        ASSERT_TRUE( revoke.Validate( problem ) && revoke.IsRevoke() );
        ASSERT_TRUE( ToBytes( revoke, JsonCodec, bytes ) );
        ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), JsonCodec, back ) && back == revoke );

        CKeyStatement broken = rotate;
        broken.signerKeyId = "abc";
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = rotate;
        broken.sequence = 0;
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = rotate;
        broken.createdUtc = 0;
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = rotate;
        broken.expiresUtc = broken.createdUtc;
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = rotate;
        broken.newKeyId = a.id;
        ASSERT_FALSE( broken.Validate( problem ) );         // not the key id of the new key
        broken = rotate;
        broken.newKeyId = rotate.signerKeyId;
        broken.newPublicKeyHex = a.hex;
        ASSERT_FALSE( broken.Validate( problem ) );         // the signer cannot introduce itself
        broken = rotate;
        broken.newKeyValidToUtc = broken.newKeyValidFromUtc;
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = rotate;
        broken.signerValidToUtc = 0;
        ASSERT_FALSE( broken.Validate( problem ) );         // retired without a time
        broken = rotate;
        broken.retireSigner = false;
        ASSERT_FALSE( broken.Validate( problem ) );         // a time without retiring
        broken = rotate;
        broken.revokedKeyId = a.id;
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = rotate;
        broken.action = "delete";
        ASSERT_FALSE( broken.Validate( problem ) );
        broken = revoke;
        broken.revokedKeyId = revoke.signerKeyId;
        ASSERT_FALSE( broken.Validate( problem ) );         // a key does not revoke itself
        broken = revoke;
        broken.retireSigner = true;
        ASSERT_FALSE( broken.Validate( problem ) );

        // fields that are not what they say are refused when read
        CORE::CDataNode root;
        CORE::CDataNodeSerializableSettings settings;
        ASSERT_TRUE( rotate.Serialize( root, settings ) );
        root.SetAttribute( "sequence", "12x" );
        ASSERT_FALSE( back.Deserialize( root, settings ) );
        ASSERT_TRUE( rotate.Serialize( root, settings ) );
        root.SetAttribute( "format", "gucef-patcher-pointer-v1" );
        ASSERT_FALSE( back.Deserialize( root, settings ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a chain of statements from the key of the installer is accepted, and what the new keys sign verifies" )
    try
    {
        SKey a, b, c;
        ASSERT_TRUE( a.Make() && b.Make() && c.Make() );
        TKeys keys;
        ASSERT_TRUE( TrustsOnly( keys, a ) );
        ASSERT_TRUE( TDoc::VERIFY_UNKNOWN_KEY == VerifiesAs( keys, b, NowMs ) );

        CKeyStatement toB = Rotate( a, b, 1 );
        toB.newKeyValidFromUtc = CreatedMs + 1000;
        CKeyStatement toC = Rotate( b, c, 2 );
        toC.newKeyValidFromUtc = CreatedMs + 2000;
        toC.newKeyValidToUtc = CreatedMs + 200000;

        // out of order: the signer is not trusted yet
        ASSERT_TRUE( Applies( keys, Sign( toC, b ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );

        ASSERT_TRUE( Applies( keys, Sign( toB, a ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( 2 == keys.GetKeyCount() );
        const TKeys::STrustedKey* keyB = keys.FindKey( b.id );
        ASSERT_TRUE( GUCEF_NULL != keyB && keyB->publicKeyHex == b.hex && keyB->validFromUtc == CreatedMs + 1000 && 1 == keyB->introducedBySequence && a.id == keyB->introducedByKeyId );
        ASSERT_TRUE( Applies( keys, Sign( toC, b ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( 3 == keys.GetKeyCount() );

        // again: no change
        ASSERT_TRUE( Applies( keys, Sign( toB, a ), TKeys::STATEMENT_ALREADY_KNOWN ) );
        ASSERT_TRUE( Applies( keys, Sign( toC, b ), TKeys::STATEMENT_ALREADY_KNOWN ) );
        ASSERT_TRUE( 3 == keys.GetKeyCount() );

        // what the keys of the chain sign, in their periods
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keys, a, NowMs ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keys, b, NowMs ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keys, c, NowMs ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == VerifiesAs( keys, b, CreatedMs + 500 ) );        // before it is valid
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == VerifiesAs( keys, c, CreatedMs + 1500 ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == VerifiesAs( keys, c, CreatedMs + 200000 ) );     // after it ended

        // a statement is a statement and no other kind of document
        ASSERT_TRUE( TDoc::VERIFY_OK == Sign( toB, a ).Verify( TDoc::DOCUMENTKIND_KEYSTATEMENT, keys, NowMs ) );
        ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == Sign( toB, a ).Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, NowMs ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a statement of the wrong signer, of another kind, tampered, expired or out of sequence is refused" )
    try
    {
        SKey a, b, c, other;
        ASSERT_TRUE( a.Make() && b.Make() && c.Make() && other.Make() );
        TKeys keys;
        ASSERT_TRUE( TrustsOnly( keys, a ) );

        // signed by a key that is not trusted
        ASSERT_TRUE( Applies( keys, Sign( Rotate( other, b, 1 ), other ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );

        // the statement names the trusted key as its signer, another key signed it
        ASSERT_TRUE( TrustsOnly( keys, other ) );
        ASSERT_TRUE( Applies( keys, Sign( Rotate( a, b, 1 ), other ), TKeys::STATEMENT_SIGNER_MISMATCH ) );
        ASSERT_TRUE( keys.RemoveKey( other.id ) );

        // a signature of another kind of document over the same bytes
        ASSERT_TRUE( Applies( keys, Sign( Rotate( a, b, 1 ), a, TDoc::DOCUMENTKIND_POINTER ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );
        ASSERT_TRUE( Applies( keys, Sign( Rotate( a, b, 1 ), a, TDoc::DOCUMENTKIND_MANIFEST ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );

        // tampered bytes
        TDoc good = Sign( Rotate( a, b, 1 ), a );
        CORE::CDynamicBuffer bytes( good.GetDocument() );
        static_cast< UInt8* >( bytes.GetBufferPtr() )[ 40 ] ^= 0x01;
        TDoc tampered;
        tampered.SetDocument( bytes );
        tampered.SetSignature( good.GetKeyId(), good.GetSignatureHex() );
        ASSERT_TRUE( Applies( keys, tampered, TKeys::STATEMENT_SIGNATURE_REFUSED ) );

        // not a statement at all, and a statement that breaks a rule
        ASSERT_TRUE( Applies( keys, SignText( "{\"hello\": \"world\"}", a, TDoc::DOCUMENTKIND_KEYSTATEMENT ), TKeys::STATEMENT_MALFORMED ) );
        CKeyStatement noSequence = Rotate( a, b, 1 );
        noSequence.sequence = 0;
        ASSERT_TRUE( Applies( keys, Sign( noSequence, a ), TKeys::STATEMENT_MALFORMED ) );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );

        // the expiry
        CKeyStatement expiring = Rotate( a, b, 1 );
        expiring.expiresUtc = CreatedMs + 3000;
        ASSERT_TRUE( Applies( keys, Sign( expiring, a ), TKeys::STATEMENT_EXPIRED, CreatedMs + 3000 ) );
        ASSERT_TRUE( Applies( keys, Sign( expiring, a ), TKeys::STATEMENT_EXPIRED, CreatedMs + 99999 ) );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );
        ASSERT_TRUE( Applies( keys, Sign( expiring, a ), TKeys::STATEMENT_APPLIED, CreatedMs + 2999 ) );
        ASSERT_TRUE( 2 == keys.GetKeyCount() );

        // the sequence: b was introduced by a statement of sequence 1: b's own statements are above it
        ASSERT_TRUE( Applies( keys, Sign( Rotate( b, c, 1 ), b ), TKeys::STATEMENT_SEQUENCE_REFUSED ) );
        ASSERT_TRUE( Applies( keys, Sign( Rotate( b, c, 2 ), b ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( 3 == keys.GetKeyCount() );
        // a trusted root has the sequence 0: its first statement has the sequence 1, and so a replay of an older statement has no effect on a client that is further on
        TKeys later;
        ASSERT_TRUE( later.AddKey( c.hex ) );
        ASSERT_TRUE( Applies( later, Sign( Rotate( a, b, 1 ), a ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a signer is retired at the time of its statement and never later than it was" )
    try
    {
        SKey a, b;
        ASSERT_TRUE( a.Make() && b.Make() );
        TKeys keys;
        ASSERT_TRUE( keys.AddKey( a.hex, 0, CreatedMs + 80000 ) );

        CKeyStatement retiring = Rotate( a, b, 1 );
        retiring.retireSigner = true;
        retiring.signerValidToUtc = CreatedMs + 90000;     // later than a was trusted until
        ASSERT_TRUE( Applies( keys, Sign( retiring, a ), TKeys::STATEMENT_APPLIED, CreatedMs + 10 ) );
        ASSERT_TRUE( keys.FindKey( a.id )->validToUtc == CreatedMs + 80000 );

        TKeys keysTwo;
        ASSERT_TRUE( keysTwo.AddKey( a.hex ) );
        retiring.signerValidToUtc = CreatedMs + 20000;
        ASSERT_TRUE( Applies( keysTwo, Sign( retiring, a ), TKeys::STATEMENT_APPLIED, CreatedMs + 10 ) );
        ASSERT_TRUE( keysTwo.FindKey( a.id )->validToUtc == CreatedMs + 20000 );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keysTwo, a, CreatedMs + 19999 ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == VerifiesAs( keysTwo, a, CreatedMs + 20000 ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keysTwo, b, CreatedMs + 20000 ) );

        // a client that comes back after the retirement cannot take the statement of the retired key: it needs a key that is valid
        TKeys late;
        ASSERT_TRUE( late.AddKey( a.hex, 0, CreatedMs + 20000 ) );
        ASSERT_TRUE( Applies( late, Sign( retiring, a ), TKeys::STATEMENT_SIGNATURE_REFUSED, CreatedMs + 30000 ) );
        ASSERT_TRUE( 1 == late.GetKeyCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a revoked key is refused from its time, for every document and statement, and stays revoked" )
    try
    {
        SKey a, b, c;
        ASSERT_TRUE( a.Make() && b.Make() && c.Make() );
        TKeys keys;
        ASSERT_TRUE( TrustsOnly( keys, a ) );
        ASSERT_TRUE( Applies( keys, Sign( Rotate( a, b, 1 ), a ), TKeys::STATEMENT_APPLIED ) );

        // b revokes a from a time on
        ASSERT_TRUE( Applies( keys, Sign( Revoke( b, a, 2, CreatedMs + 6000 ), b ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( keys.IsKeyRevoked( a.id ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keys, a, CreatedMs + 5999 ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_REVOKED == VerifiesAs( keys, a, CreatedMs + 6000 ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_REVOKED == VerifiesAs( keys, a, NowMs ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keys, b, NowMs ) );

        // a statement of the revoked key is refused too
        ASSERT_TRUE( Applies( keys, Sign( Rotate( a, c, 3 ), a ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );
        ASSERT_TRUE( 2 == keys.GetKeyCount() );

        // a revocation only gets stricter
        ASSERT_TRUE( Applies( keys, Sign( Revoke( b, a, 3, CreatedMs + 9000 ), b ), TKeys::STATEMENT_ALREADY_KNOWN ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( keys, a, CreatedMs + 5999 ) );
        ASSERT_TRUE( Applies( keys, Sign( Revoke( b, a, 4, CreatedMs + 4000 ), b ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_REVOKED == VerifiesAs( keys, a, CreatedMs + 4000 ) );
        ASSERT_TRUE( Applies( keys, Sign( Revoke( b, a, 5, 0 ), b ), TKeys::STATEMENT_APPLIED ) );          // for all time
        ASSERT_TRUE( TDoc::VERIFY_KEY_REVOKED == VerifiesAs( keys, a, 1 ) );

        // it cannot be brought back: not by adding it, not by a statement
        ASSERT_FALSE( keys.AddKey( a.hex ) );
        CKeyStatement back = Rotate( b, a, 6 );
        ASSERT_TRUE( Applies( keys, Sign( back, b ), TKeys::STATEMENT_KEY_REVOKED ) );

        // the revoked key does not revoke others
        TKeys other;
        ASSERT_TRUE( TrustsOnly( other, a ) );
        ASSERT_TRUE( Applies( other, Sign( Rotate( a, b, 1 ), a ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( Applies( other, Sign( Revoke( b, a, 2, 0 ), b ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( Applies( other, Sign( Revoke( a, b, 3, 0 ), a ), TKeys::STATEMENT_SIGNATURE_REFUSED ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == VerifiesAs( other, b, NowMs ) );

        // a revocation of a key that is not in the set is remembered: the key cannot be introduced later
        TKeys fresh;
        ASSERT_TRUE( TrustsOnly( fresh, a ) );
        ASSERT_TRUE( Applies( fresh, Sign( Revoke( a, c, 1, 0 ), a ), TKeys::STATEMENT_APPLIED ) );
        ASSERT_TRUE( fresh.IsKeyRevoked( c.id ) && 1 == fresh.GetKeyCount() );
        ASSERT_TRUE( Applies( fresh, Sign( Rotate( a, c, 2 ), a ), TKeys::STATEMENT_KEY_REVOKED ) );
        ASSERT_TRUE( 1 == fresh.GetKeyCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the store writes statements once, lists them and names the next sequence of a signer" )
    try
    {
        CPublisherFixture fixture( "patcher_keys_store" );
        ASSERT_TRUE( fixture.IsReady() );
        SKey a, b, c;
        ASSERT_TRUE( a.FromSeed( fixture.GetSeed() ) && b.Make() && c.Make() );
        CKeyStatementStore store( fixture.GetRepository() );

        CORE::CString path;
        CORE::CString error;
        ASSERT_TRUE( 1 == store.GetNextSequence( a.id ) );
        ASSERT_TRUE( store.WriteStatement( Rotate( a, b, 1 ), a.seed, path, error ) );
        ASSERT_TRUE( "keys/" + a.id + ".rotate.json" == path );
        ASSERT_TRUE( fixture.GetRepository().FileExists( path ) && fixture.GetRepository().FileExists( path + ".sig" ) );

        // the same statement again is no change, another one for the slot is refused
        ASSERT_TRUE( store.WriteStatement( Rotate( a, b, 1 ), a.seed, path, error ) );
        ASSERT_FALSE( store.WriteStatement( Rotate( a, c, 1 ), a.seed, path, error ) );
        ASSERT_TRUE( Has( error, "never replaced" ) );

        // the key of the seed must be the signer, and the statement must be valid
        ASSERT_FALSE( store.WriteStatement( Rotate( b, c, 2 ), a.seed, path, error ) );
        ASSERT_TRUE( Has( error, "signer" ) );
        CKeyStatement invalid = Rotate( b, c, 2 );
        invalid.sequence = 0;
        ASSERT_FALSE( store.WriteStatement( invalid, b.seed, path, error ) );

        ASSERT_TRUE( 2 == store.GetNextSequence( b.id ) );
        ASSERT_TRUE( store.WriteStatement( Rotate( b, c, 2 ), b.seed, path, error ) );
        ASSERT_TRUE( store.WriteStatement( Revoke( c, a, 3, 0 ), c.seed, path, error ) );
        ASSERT_TRUE( "keys/" + a.id + ".revoke.json" == path );
        ASSERT_TRUE( 3 == store.GetNextSequence( c.id ) );

        CORE::CString::StringVector paths;
        ASSERT_TRUE( store.ListStatementPaths( paths ) && 3 == paths.size() );
        CKeyStatement read;
        ASSERT_TRUE( store.ReadStatement( "keys/" + b.id + ".rotate.json", read ) && read.newKeyId == c.id && 2 == read.sequence );
        ASSERT_FALSE( store.ReadStatement( "keys/" + c.id + ".rotate.json", read ) );

        // the repository still lists one product at most: keys/ is no product
        CORE::CString::StringVector products;
        ASSERT_TRUE( fixture.GetRepository().ListProducts( products ) && products.empty() );
        CORE::CString reserved;
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "keys", "live", reserved ) );
        ASSERT_FALSE( CRepositoryLayout::GetPointerPath( "blobs", "live", reserved ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the resolver follows a chain whatever the order, applies a revocation signed by a later key and reports what it refuses" )
    try
    {
        CPublisherFixture fixture( "patcher_keys_resolver" );
        ASSERT_TRUE( fixture.IsReady() );
        SKey a, b, c, d;
        ASSERT_TRUE( a.FromSeed( fixture.GetSeed() ) && b.Make() && c.Make() && d.Make() );
        CKeyStatementStore store( fixture.GetRepository() );
        CORE::CString path;
        CORE::CString error;
        ASSERT_TRUE( store.WriteStatement( Rotate( a, b, 1 ), a.seed, path, error ) );
        ASSERT_TRUE( store.WriteStatement( Rotate( b, c, 2 ), b.seed, path, error ) );

        TKeys keys;
        ASSERT_TRUE( TrustsOnly( keys, a ) );
        CKeyStatementResolver::SReport report;
        ASSERT_TRUE( CKeyStatementResolver::Resolve( store, keys, NowMs, report ) );
        ASSERT_TRUE( 2 == report.statementsFound && 2 == report.statementsApplied && 2 == report.keysAdded && 0 == report.statementsRefused );
        ASSERT_TRUE( 3 == keys.GetKeyCount() && TDoc::VERIFY_OK == VerifiesAs( keys, c, NowMs ) );

        // a second resolution changes nothing
        ASSERT_TRUE( CKeyStatementResolver::Resolve( store, keys, NowMs, report ) );
        ASSERT_TRUE( 0 == report.statementsApplied && 0 == report.keysAdded );

        // the revocation of a is signed by c, which only the chain makes trusted: found in a later round
        ASSERT_TRUE( store.WriteStatement( Revoke( c, a, 3, 0 ), c.seed, path, error ) );
        TKeys client;
        ASSERT_TRUE( TrustsOnly( client, a ) );
        ASSERT_TRUE( CKeyStatementResolver::Resolve( store, client, NowMs, report ) );
        ASSERT_TRUE( 3 == report.statementsApplied && 1 == report.keysRevoked );
        ASSERT_TRUE( client.IsKeyRevoked( a.id ) && TDoc::VERIFY_KEY_REVOKED == VerifiesAs( client, a, NowMs ) && TDoc::VERIFY_OK == VerifiesAs( client, c, NowMs ) );

        // a statement that is refused is reported and the others are applied
        CKeyStatement expiring = Rotate( c, d, 4 );
        expiring.expiresUtc = CreatedMs + 10;
        ASSERT_TRUE( store.WriteStatement( expiring, c.seed, path, error ) );
        TKeys other;
        ASSERT_TRUE( TrustsOnly( other, b ) );          // a client further on: it holds b
        ASSERT_FALSE( CKeyStatementResolver::Resolve( store, other, NowMs, report ) );
        ASSERT_TRUE( 1 == report.statementsRefused && report.IsRefused( path ) );
        ASSERT_TRUE( 1 == report.statementsApplied && 2 == other.GetKeyCount() );
        ASSERT_TRUE( TDoc::VERIFY_UNKNOWN_KEY == VerifiesAs( other, d, NowMs ) );

        // nothing is found for a key that no statement names, and a source that is not there is no failure
        TKeys stranger;
        SKey x;
        ASSERT_TRUE( x.Make() && TrustsOnly( stranger, x ) );
        ASSERT_TRUE( CKeyStatementResolver::Resolve( store, stranger, NowMs, report ) );
        ASSERT_TRUE( 0 == report.statementsFound && 1 == stranger.GetKeyCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a client that holds only the old key updates after the rotation; verify-repo understands the statements" )
    try
    {
        CPublisherFixture fixture( "patcher_keys_end_to_end" );
        ASSERT_TRUE( fixture.IsReady() );
        SKey a, b;
        ASSERT_TRUE( a.FromSeed( fixture.GetSeed() ) && b.Make() );
        TKeys oldKeyOnly;
        ASSERT_TRUE( TrustsOnly( oldKeyOnly, a ) );

        // release 1 with the old key; the client installs it
        ASSERT_TRUE( fixture.WriteSourceFile( "readme.txt", "release one" ) && fixture.WriteSourceFile( "data/level.dat", "level one" ) );
        CReleasePublishResult first;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.rot", "live", 1 ), first ) );
        CScratchInstall install( "KeysInstall" );
        ASSERT_TRUE( install.IsMounted() );
        {
            CClientView view( "KeysOne" );
            CORE::CString error;
            ASSERT_TRUE( view.Prepare( fixture.GetRepository(), "game.rot", "live", oldKeyOnly, true, error ) );
            CProductUpdater::SJobResult result;
            ASSERT_TRUE( view.UpdateInstall( install, result ) && 1 == result.targetSequence );
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
        }

        // the statement of the old key, then release 2 signed with the new key alone
        CKeyStatementStore store( fixture.GetRepository() );
        CORE::CString path;
        CORE::CString error;
        ASSERT_TRUE( store.WriteStatement( Rotate( a, b, 1 ), a.seed, path, error ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "readme.txt", "release two, signed with the new key" ) && fixture.WriteSourceFile( "data/more.dat", "more" ) );
        CReleasePublisher publisher( VFS::CVfsGlobal::Instance()->GetVfs() );
        CReleasePublishResult second;
        ASSERT_TRUE( publisher.Publish( fixture.MakeSettings( "game.rot", "live", 2 ), b.seed, second ) );

        // without the statements the client refuses the new release, with them it updates
        {
            CClientView view( "KeysRefused" );
            ASSERT_TRUE( !view.Prepare( fixture.GetRepository(), "game.rot", "live", oldKeyOnly, false, error ) && Has( error, "unknown key" ) );
        }
        {
            CClientView view( "KeysTwo" );
            ASSERT_TRUE( view.Prepare( fixture.GetRepository(), "game.rot", "live", oldKeyOnly, true, error ) );
            CProductUpdater::SJobResult result;
            ASSERT_TRUE( view.UpdateInstall( install, result ) && result.success && 2 == result.targetSequence );
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
            CORE::CString text;
            ASSERT_TRUE( install.ReadFile( "readme.txt", text ) && "release two, signed with the new key" == text );
        }

        // verify-repo with the old key only: the statements make the new documents verify; deep too
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( 1 == report.statementsChecked && 1 == report.keysFromStatements );

        // the same repository without the statement is not sound for that client
        CORE::CDynamicBuffer savedStatement;
        CORE::CDynamicBuffer savedSignature;
        ASSERT_TRUE( fixture.ReadRepositoryFile( path, savedStatement ) && fixture.ReadRepositoryFile( path + ".sig", savedSignature ) );
        ASSERT_TRUE( fixture.DeleteRepositoryFile( path ) && fixture.DeleteRepositoryFile( path + ".sig" ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_SIGNATURE_INVALID ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( path, savedStatement ) && fixture.WriteRepositoryFile( path + ".sig", savedSignature ) );
        ASSERT_TRUE( fixture.VerifyRepository( false, report ) );

        // a statement that no trusted key leads to, and a tampered one, are issues
        SKey x, y;
        ASSERT_TRUE( x.Make() && y.Make() );
        CKeyStatementStore sameStore( fixture.GetRepository() );
        ASSERT_TRUE( sameStore.WriteStatement( Rotate( x, y, 1 ), x.seed, path, error ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( 1 == report.Count( CRepositoryVerifier::ISSUE_KEY_STATEMENT_INVALID ) );
        ASSERT_TRUE( fixture.DeleteRepositoryFile( path ) && fixture.DeleteRepositoryFile( path + ".sig" ) );
        ASSERT_TRUE( fixture.VerifyRepository( false, report ) );

        // the revocation of the old key by the new one: the release that the old key signed does not verify any more
        ASSERT_TRUE( store.WriteStatement( Revoke( b, a, 2, 0 ), b.seed, path, error ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( 1 == report.Count( CRepositoryVerifier::ISSUE_SIGNATURE_INVALID ) && 2 == report.statementsChecked );     // the manifest of release 1, signed by the revoked key
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
