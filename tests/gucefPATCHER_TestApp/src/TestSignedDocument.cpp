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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#include "TestPatcherUtils.h"
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestSignedDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CSignedDocument TDoc;

/** RFC 8032 section 7.1, test 1 */
static const char* Rfc8032Seed = "9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60";
static const char* Rfc8032PublicKey = "d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a";
static const char* Rfc8032EmptyMessageSignature = "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b";

/** The key ids of the vectors: the first 8 bytes of SHA-256( public key ), computed with sha256sum */
static const char* KeyIdOfZeroKey = "66687aadf862bd77";
static const char* KeyIdOfRfc8032Key = "21fe31dfa154a261";

/*-------------------------------------------------------------------------*/

/** A key pair of a fixed seed */
struct STestKey
{
    UInt8 seed[ TDoc::PrivateKeySeedSize ];
    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    CORE::CString publicKeyHex;

    explicit STestKey( UInt8 fill )
    {
        for ( UInt32 i=0; i<sizeof( seed ); ++i )
            seed[ i ] = (UInt8) ( fill + i * 7 );
        memset( publicKey, 0, sizeof( publicKey ) );
        if ( DRN::CDRNCrypto::GetSignaturePublicKey( seed, publicKey ) )
            publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
    }
};

/*-------------------------------------------------------------------------*/

static CORE::CString
SampleDocument( void )
{
    return "{ \"format\": \"gucef-patcher-manifest-v1\", \"product\": \"product.one\", \"sequence\": \"7\" }";
}

/*-------------------------------------------------------------------------*/

static TDoc
SignedSample( const STestKey& key, TDoc::TDocumentKind kind )
{
    TDoc document;
    CORE::CString text = SampleDocument();
    document.SetDocument( text.C_String(), text.ByteSize() - 1 );
    document.Sign( kind, key.seed );
    return document;
}

/*-------------------------------------------------------------------------*/

static TDoc
WithDocument( const TDoc& signedDocument, const CORE::CDynamicBuffer& bytes )
{
    TDoc changed;
    changed.SetDocument( bytes );
    changed.SetSignature( signedDocument.GetKeyId(), signedDocument.GetSignatureHex() );
    return changed;
}

/*-------------------------------------------------------------------------*/

static void
TestKeyIdsAndKeySet( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "KeyIdsAndKeySet" );

    GUCEF_TESTFW_TESTCASE( "key id against known SHA-256 vectors" )
    try
    {
        UInt8 zeroKey[ CTrustedKeySet::PublicKeySize ];
        memset( zeroKey, 0, sizeof( zeroKey ) );
        ASSERT_TRUE( KeyIdOfZeroKey == CTrustedKeySet::ComputeKeyId( zeroKey ) );

        CORE::CString keyId;
        ASSERT_TRUE( CTrustedKeySet::ComputeKeyId( Rfc8032PublicKey, keyId ) );
        ASSERT_TRUE( KeyIdOfRfc8032Key == keyId );
        ASSERT_TRUE( CTrustedKeySet::ComputeKeyId( CORE::CString( Rfc8032PublicKey ).Uppercase(), keyId ) );
        ASSERT_TRUE( KeyIdOfRfc8032Key == keyId );
        ASSERT_FALSE( CTrustedKeySet::ComputeKeyId( CORE::CString( Rfc8032PublicKey ).CutChars( 2, false ), keyId ) );
        ASSERT_FALSE( CTrustedKeySet::ComputeKeyId( "zz" + CORE::CString( Rfc8032PublicKey ).CutChars( 2, true ), keyId ) );
        ASSERT_TRUE( CTrustedKeySet::ComputeKeyId( GUCEF_NULL ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "trusted key set" )
    try
    {
        CTrustedKeySet keys;
        ASSERT_TRUE( 0 == keys.GetKeyCount() );
        CORE::CString keyId;
        ASSERT_TRUE( keys.AddKey( Rfc8032PublicKey, 0, 0, &keyId ) );
        ASSERT_TRUE( KeyIdOfRfc8032Key == keyId );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );
        const CTrustedKeySet::STrustedKey* key = keys.FindKey( keyId );
        ASSERT_TRUE( GUCEF_NULL != key && Rfc8032PublicKey == key->publicKeyHex );
        ASSERT_TRUE( GUCEF_NULL == keys.FindKey( KeyIdOfZeroKey ) );

        // malformed keys and periods
        ASSERT_FALSE( keys.AddKey( "abc" ) );
        ASSERT_FALSE( keys.AddKey( CORE::CString( Rfc8032PublicKey ) + "00" ) );
        ASSERT_FALSE( keys.AddKey( KeyIdOfZeroKey, 0, 0 ) );
        ASSERT_FALSE( keys.AddKey( Rfc8032PublicKey, 200, 100 ) );
        ASSERT_FALSE( keys.AddKey( Rfc8032PublicKey, 100, 100 ) );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );

        // the same key again replaces its period, the key set holds it once
        ASSERT_TRUE( keys.AddKey( CORE::CString( Rfc8032PublicKey ).Uppercase(), 100, 200 ) );
        ASSERT_TRUE( 1 == keys.GetKeyCount() );
        key = keys.FindKey( keyId );
        ASSERT_TRUE( GUCEF_NULL != key && 100 == key->validFromUtc && 200 == key->validToUtc );
        ASSERT_FALSE( key->IsValidAt( 99 ) );
        ASSERT_TRUE( key->IsValidAt( 100 ) );
        ASSERT_TRUE( key->IsValidAt( 199 ) );
        ASSERT_FALSE( key->IsValidAt( 200 ) );

        ASSERT_TRUE( keys.AddKey( "0000000000000000000000000000000000000000000000000000000000000000" ) );
        ASSERT_TRUE( 2 == keys.GetKeyCount() );
        ASSERT_TRUE( GUCEF_NULL != keys.FindKey( KeyIdOfZeroKey ) && keys.FindKey( KeyIdOfZeroKey )->IsValidAt( 0 ) );
        ASSERT_TRUE( keys.RemoveKey( KeyIdOfZeroKey ) );
        ASSERT_FALSE( keys.RemoveKey( KeyIdOfZeroKey ) );
        keys.Clear();
        ASSERT_TRUE( 0 == keys.GetKeyCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestSignAndVerify( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "SignAndVerify" );

    GUCEF_TESTFW_TESTCASE( "the ed25519 codec matches RFC 8032" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        UInt8 seed[ 32 ];
        UInt8 publicKey[ 32 ];
        UInt8 signature[ 64 ];
        ASSERT_TRUE( DRN::CDRNCrypto::FromHex( Rfc8032Seed, seed, 32 ) );
        ASSERT_TRUE( DRN::CDRNCrypto::GetSignaturePublicKey( seed, publicKey ) );
        ASSERT_TRUE( Rfc8032PublicKey == CORE::ConvertBytesToLowerHexString( publicKey, 32 ) );
        ASSERT_TRUE( DRN::CDRNCrypto::Sign( seed, "", 0, signature ) );
        ASSERT_TRUE( Rfc8032EmptyMessageSignature == CORE::ConvertBytesToLowerHexString( signature, 64 ) );

        // signing a document with the vector key gives the key id of the vector
        TDoc document;
        document.SetDocument( "x", 1 );
        ASSERT_TRUE( document.Sign( TDoc::DOCUMENTKIND_POINTER, seed ) );
        ASSERT_TRUE( KeyIdOfRfc8032Key == document.GetKeyId() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "signed bytes are the domain prefix, the kind and the document" )
    try
    {
        CORE::CDynamicBuffer signedBytes;
        ASSERT_TRUE( TDoc::BuildSignedBytes( TDoc::DOCUMENTKIND_MANIFEST, "abc", 3, signedBytes ) );
        const char expected[] = "gucef-patcher-v1\0manifest\0abc";
        ASSERT_TRUE( sizeof( expected ) - 1 == signedBytes.GetDataSize() );
        ASSERT_TRUE( 0 == memcmp( expected, signedBytes.GetConstBufferPtr(), sizeof( expected ) - 1 ) );
        ASSERT_TRUE( TDoc::BuildSignedBytes( TDoc::DOCUMENTKIND_CATALOGUE, GUCEF_NULL, 0, signedBytes ) );
        ASSERT_TRUE( 0 == memcmp( "gucef-patcher-v1\0catalogue\0", signedBytes.GetConstBufferPtr(), 27 ) && 27 == signedBytes.GetDataSize() );
        ASSERT_FALSE( TDoc::BuildSignedBytes( (TDoc::TDocumentKind) 99, "abc", 3, signedBytes ) );

        TDoc::TDocumentKind kind = TDoc::DOCUMENTKIND_MANIFEST;
        ASSERT_TRUE( TDoc::DocumentKindFromString( "pointer", kind ) && TDoc::DOCUMENTKIND_POINTER == kind );
        ASSERT_TRUE( TDoc::DocumentKindFromString( "catalogue", kind ) && TDoc::DOCUMENTKIND_CATALOGUE == kind );
        ASSERT_TRUE( TDoc::DocumentKindFromString( "manifest", kind ) && TDoc::DOCUMENTKIND_MANIFEST == kind );
        ASSERT_TRUE( TDoc::DocumentKindFromString( "content", kind ) && TDoc::DOCUMENTKIND_CONTENT == kind );
        ASSERT_TRUE( TDoc::BuildSignedBytes( TDoc::DOCUMENTKIND_CONTENT, "abc", 3, signedBytes ) );
        const char expectedContent[] = "gucef-patcher-v1\0content\0abc";
        ASSERT_TRUE( sizeof( expectedContent ) - 1 == signedBytes.GetDataSize() && 0 == memcmp( expectedContent, signedBytes.GetConstBufferPtr(), sizeof( expectedContent ) - 1 ) );
        ASSERT_TRUE( CORE::CString( "content" ) == TDoc::DocumentKindToString( TDoc::DOCUMENTKIND_CONTENT ) );
        ASSERT_FALSE( TDoc::DocumentKindFromString( "Manifest", kind ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "every kind signs and verifies" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        STestKey key( 1 );
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( key.publicKeyHex ) );
        TDoc::TDocumentKind kinds[] = { TDoc::DOCUMENTKIND_MANIFEST, TDoc::DOCUMENTKIND_POINTER, TDoc::DOCUMENTKIND_CATALOGUE, TDoc::DOCUMENTKIND_KEYSTATEMENT, TDoc::DOCUMENTKIND_CONTENT };
        for ( UInt32 k=0; k<5; ++k )
        {
            TDoc document = SignedSample( key, kinds[ k ] );
            ASSERT_TRUE( 16 == document.GetKeyId().Length() && 128 == document.GetSignatureHex().Length() );
            ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( kinds[ k ], keys, 1 ) );
        }

        // no bytes at all is a document too
        TDoc empty;
        ASSERT_TRUE( empty.Sign( TDoc::DOCUMENTKIND_POINTER, key.seed ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == empty.Verify( TDoc::DOCUMENTKIND_POINTER, keys, 1 ) );

        // copies verify the same
        TDoc copy( SignedSample( key, TDoc::DOCUMENTKIND_MANIFEST ) );
        TDoc assigned;
        assigned = copy;
        ASSERT_TRUE( TDoc::VERIFY_OK == assigned.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );

        // signing fails without a key, and leaves no envelope
        ASSERT_FALSE( assigned.Sign( TDoc::DOCUMENTKIND_MANIFEST, GUCEF_NULL ) );
        ASSERT_TRUE( assigned.GetKeyId().IsNULLOrEmpty() && assigned.GetSignatureHex().IsNULLOrEmpty() );
        ASSERT_FALSE( assigned.Sign( (TDoc::TDocumentKind) 0, key.seed ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "tampered bytes are refused" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        STestKey key( 2 );
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( key.publicKeyHex ) );
        TDoc original = SignedSample( key, TDoc::DOCUMENTKIND_MANIFEST );
        const CORE::CDynamicBuffer& bytes = original.GetDocument();
        const UInt32 size = bytes.GetDataSize();

        UInt32 positions[] = { 0, size / 2, size - 1 };
        for ( UInt32 p=0; p<3; ++p )
        {
            CORE::CDynamicBuffer changed( bytes );
            static_cast< UInt8* >( changed.GetBufferPtr() )[ positions[ p ] ] ^= 0x20;
            ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == WithDocument( original, changed ).Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        }
        CORE::CDynamicBuffer longer( bytes );
        longer.Append( " ", 1 );
        ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == WithDocument( original, longer ).Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        CORE::CDynamicBuffer shorter( bytes );
        shorter.SetDataSize( size - 1 );
        ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == WithDocument( original, shorter ).Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );

        // a changed signature
        CORE::CString signature = original.GetSignatureHex();
        char* chars = signature.C_String();
        chars[ 10 ] = '0' == chars[ 10 ] ? '1' : '0';
        TDoc forged;
        forged.SetDocument( bytes );
        forged.SetSignature( original.GetKeyId(), signature );
        ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == forged.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );

        // the signature of Ed25519 over the bare document does not verify: the domain prefix is part of what is signed
        UInt8 bare[ 64 ];
        ASSERT_TRUE( DRN::CDRNCrypto::Sign( key.seed, bytes.GetConstBufferPtr(), size, bare ) );
        forged.SetSignature( original.GetKeyId(), CORE::ConvertBytesToLowerHexString( bare, 64 ) );
        ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == forged.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "wrong and unknown keys" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        STestKey signer( 3 );
        STestKey other( 4 );
        TDoc document = SignedSample( signer, TDoc::DOCUMENTKIND_POINTER );

        CTrustedKeySet onlyOther;
        ASSERT_TRUE( onlyOther.AddKey( other.publicKeyHex ) );
        ASSERT_TRUE( TDoc::VERIFY_UNKNOWN_KEY == document.Verify( TDoc::DOCUMENTKIND_POINTER, onlyOther, 1 ) );
        CTrustedKeySet none;
        ASSERT_TRUE( TDoc::VERIFY_UNKNOWN_KEY == document.Verify( TDoc::DOCUMENTKIND_POINTER, none, 1 ) );

        // the signature of one key under the id of another, trusted key
        TDoc relabelled;
        relabelled.SetDocument( document.GetDocument() );
        relabelled.SetSignature( CTrustedKeySet::ComputeKeyId( other.publicKey ), document.GetSignatureHex() );
        ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == relabelled.Verify( TDoc::DOCUMENTKIND_POINTER, onlyOther, 1 ) );

        CTrustedKeySet both;
        ASSERT_TRUE( both.AddKey( other.publicKeyHex ) );
        ASSERT_TRUE( both.AddKey( signer.publicKeyHex ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( TDoc::DOCUMENTKIND_POINTER, both, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "domain separation between kinds" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        STestKey key( 5 );
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( key.publicKeyHex ) );
        TDoc::TDocumentKind kinds[] = { TDoc::DOCUMENTKIND_MANIFEST, TDoc::DOCUMENTKIND_POINTER, TDoc::DOCUMENTKIND_CATALOGUE, TDoc::DOCUMENTKIND_KEYSTATEMENT, TDoc::DOCUMENTKIND_CONTENT };
        for ( UInt32 s=0; s<5; ++s )
        {
            TDoc document = SignedSample( key, kinds[ s ] );
            for ( UInt32 v=0; v<5; ++v )
            {
                TDoc::TVerifyResult result = document.Verify( kinds[ v ], keys, 1 );
                ASSERT_TRUE( s == v ? TDoc::VERIFY_OK == result : TDoc::VERIFY_BAD_SIGNATURE == result );
            }
            ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( (TDoc::TDocumentKind) 99, keys, 1 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "key validity period and document size" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        STestKey key( 6 );
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( key.publicKeyHex, 1000, 2000 ) );
        TDoc document = SignedSample( key, TDoc::DOCUMENTKIND_MANIFEST );
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 999 ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1000 ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1999 ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 2000 ) );
        ASSERT_TRUE( TDoc::VERIFY_KEY_NOT_VALID == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 0 ) );

        UInt32 size = document.GetDocument().GetDataSize();
        ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1500, size ) );
        ASSERT_TRUE( TDoc::VERIFY_DOCUMENT_TOO_LARGE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1500, size - 1 ) );
        ASSERT_TRUE( TDoc::VERIFY_DOCUMENT_TOO_LARGE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1500, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "malformed envelopes" )
    try
    {
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( Rfc8032PublicKey ) );
        TDoc document;
        document.SetDocument( "abc", 3 );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );

        CORE::CString signature( Rfc8032EmptyMessageSignature );
        document.SetSignature( CORE::CString( KeyIdOfRfc8032Key ).CutChars( 1, false ), signature );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        document.SetSignature( CORE::CString( KeyIdOfRfc8032Key ).Uppercase(), signature );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        document.SetSignature( KeyIdOfRfc8032Key, signature.CutChars( 1, false ) );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        document.SetSignature( KeyIdOfRfc8032Key, signature.Uppercase() );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        document.SetSignature( KeyIdOfRfc8032Key, signature + "00" );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );

        // well formed, of a known key, but not over these bytes
        document.SetSignature( KeyIdOfRfc8032Key, signature );
        if ( IsSignatureCodecAvailable() )
            ASSERT_TRUE( TDoc::VERIFY_BAD_SIGNATURE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );

        // setting the document clears the envelope
        document.SetDocument( "abcd", 4 );
        ASSERT_TRUE( document.GetKeyId().IsNULLOrEmpty() );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestSignatureFile( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "SignatureFile" );

    GUCEF_TESTFW_TESTCASE( "round trip and exact form" )
    try
    {
        TDoc document;
        document.SetDocument( "abc", 3 );
        CORE::CDynamicBuffer file;
        ASSERT_FALSE( document.SerializeSignatureFile( file ) );     // nothing to write

        document.SetSignature( KeyIdOfRfc8032Key, Rfc8032EmptyMessageSignature );
        ASSERT_TRUE( document.SerializeSignatureFile( file ) );
        CORE::CString expected = CORE::CString( "gucef-patcher-sig-v1\nkey " ) + KeyIdOfRfc8032Key + "\nsig " + Rfc8032EmptyMessageSignature + "\n";
        ASSERT_TRUE( file.GetDataSize() == expected.ByteSize() - 1 );
        ASSERT_TRUE( 0 == memcmp( file.GetConstBufferPtr(), expected.C_String(), file.GetDataSize() ) );

        TDoc read;
        ASSERT_TRUE( read.DeserializeSignatureFile( file.GetConstBufferPtr(), file.GetDataSize() ) );
        ASSERT_TRUE( KeyIdOfRfc8032Key == read.GetKeyId() && Rfc8032EmptyMessageSignature == read.GetSignatureHex() );

        // CR LF line ends and a missing last line end are taken
        CORE::CString crlf = CORE::CString( "gucef-patcher-sig-v1\r\nkey " ) + KeyIdOfRfc8032Key + "\r\nsig " + Rfc8032EmptyMessageSignature + "\r\n";
        ASSERT_TRUE( read.DeserializeSignatureFile( crlf.C_String(), crlf.ByteSize() - 1 ) );
        ASSERT_TRUE( KeyIdOfRfc8032Key == read.GetKeyId() );
        ASSERT_TRUE( read.DeserializeSignatureFile( expected.C_String(), expected.ByteSize() - 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "truncated and malformed signature files" )
    try
    {
        CORE::CString valid = CORE::CString( "gucef-patcher-sig-v1\nkey " ) + KeyIdOfRfc8032Key + "\nsig " + Rfc8032EmptyMessageSignature + "\n";
        UInt32 size = valid.ByteSize() - 1;
        TDoc read;
        for ( UInt32 length=0; length+1<size; ++length )
        {
            ASSERT_FALSE( read.DeserializeSignatureFile( valid.C_String(), length ) );
            ASSERT_TRUE( read.GetKeyId().IsNULLOrEmpty() && read.GetSignatureHex().IsNULLOrEmpty() );
        }
        ASSERT_FALSE( read.DeserializeSignatureFile( GUCEF_NULL, size ) );

        const char* malformed[] =
        {
            "gucef-patcher-sig-v2\nkey 21fe31dfa154a261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\n",
            "gucef-patcher-sig-v1\nkey 21FE31DFA154A261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\n",
            "gucef-patcher-sig-v1\nkey  21fe31dfa154a261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\n",
            "gucef-patcher-sig-v1\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\nkey 21fe31dfa154a261\n",
            "gucef-patcher-sig-v1\nkey 21fe31dfa154a261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100\n",
            "gucef-patcher-sig-v1\nkey 21fe31dfa154a261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\nextra\n",
            "gucef-patcher-sig-v1\nkey 21fe31dfa154a261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\n\n",
            " gucef-patcher-sig-v1\nkey 21fe31dfa154a261\nsig e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b\n",
            "\n\n\n"
        };
        for ( UInt32 i=0; i<sizeof( malformed ) / sizeof( malformed[ 0 ] ); ++i )
            ASSERT_FALSE( read.DeserializeSignatureFile( malformed[ i ], (UInt32) strlen( malformed[ i ] ) ) );

        // a NUL inside, and a file larger than any signature file
        CORE::CDynamicBuffer withNul;
        withNul.Append( valid.C_String(), size );
        static_cast< char* >( withNul.GetBufferPtr() )[ 30 ] = '\0';
        ASSERT_FALSE( read.DeserializeSignatureFile( withNul.GetConstBufferPtr(), withNul.GetDataSize() ) );
        CORE::CDynamicBuffer huge;
        huge.Append( valid.C_String(), size );
        for ( UInt32 i=0; i<TDoc::MaxSignatureFileSize; ++i )
            huge.Append( " ", 1 );
        ASSERT_FALSE( read.DeserializeSignatureFile( huge.GetConstBufferPtr(), huge.GetDataSize() ) );

        // what a refused file leaves verifies as a malformed envelope
        CTrustedKeySet keys;
        keys.AddKey( Rfc8032PublicKey );
        read.SetDocument( "", 0 );
        ASSERT_TRUE( read.DeserializeSignatureFile( valid.C_String(), size ) );
        ASSERT_FALSE( read.DeserializeSignatureFile( valid.C_String(), size / 2 ) );
        ASSERT_TRUE( TDoc::VERIFY_MALFORMED_ENVELOPE == read.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "sign, publish the signature file, read and verify" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec" );
    try
    {
        STestKey key( 7 );
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( key.publicKeyHex ) );
        TDoc published = SignedSample( key, TDoc::DOCUMENTKIND_CATALOGUE );
        CORE::CDynamicBuffer signatureFile;
        ASSERT_TRUE( published.SerializeSignatureFile( signatureFile ) );

        TDoc fetched;
        fetched.SetDocument( published.GetDocument() );
        ASSERT_TRUE( fetched.DeserializeSignatureFile( signatureFile.GetConstBufferPtr(), signatureFile.GetDataSize() ) );
        ASSERT_TRUE( TDoc::VERIFY_OK == fetched.Verify( TDoc::DOCUMENTKIND_CATALOGUE, keys, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/** Without the signature codec: the registrations of "ed25519" are taken out for as long as the object lives */
class CScopedNoSignatureCodec
{
    public:

    CScopedNoSignatureCodec( void )
        : m_codecs()
        , m_priorities()
    {
        CORE::CCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
        registry.GetCodecs( CORE::CoreCodecTypes::SignatureCodec, "ed25519", m_codecs );
        for ( size_t i=0; i<m_codecs.size(); ++i )
        {
            Int32 priority = CORE::CCodecRegistry::PluginCodecPriority;
            registry.TryGetCodecPriority( CORE::CoreCodecTypes::SignatureCodec, "ed25519", m_codecs[ i ].GetPointerAlways(), priority );
            m_priorities.push_back( priority );
        }
        for ( size_t i=0; i<m_codecs.size(); ++i )
            registry.UnregisterCodec( m_codecs[ i ] );
    }

    ~CScopedNoSignatureCodec()
    {
        CORE::CCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetCodecRegistry();
        for ( size_t i=0; i<m_codecs.size(); ++i )
            registry.RegisterCodec( CORE::CoreCodecTypes::SignatureCodec, "ed25519", m_codecs[ i ], m_priorities[ i ] );
    }

    private:

    CORE::CCodecRegistry::TICodecPtrVector m_codecs;
    GUCEF::vector< Int32 > m_priorities;
};

/*-------------------------------------------------------------------------*/

static void
TestWithoutCodec( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "WithoutCodec" );

    GUCEF_TESTFW_TESTCASE( "no signature codec" )
    GUCEF_TESTFW_SKIP_IF( !IsSignatureCodecAvailable(), "no ed25519 signature codec to take away" );
    try
    {
        STestKey key( 8 );
        CTrustedKeySet keys;
        ASSERT_TRUE( keys.AddKey( key.publicKeyHex ) );
        TDoc document = SignedSample( key, TDoc::DOCUMENTKIND_MANIFEST );
        ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
        {
            CScopedNoSignatureCodec noCodec;
            ASSERT_FALSE( IsSignatureCodecAvailable() );
            ASSERT_TRUE( TDoc::VERIFY_NO_CODEC == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
            TDoc unsigned_document;
            unsigned_document.SetDocument( "abc", 3 );
            ASSERT_FALSE( unsigned_document.Sign( TDoc::DOCUMENTKIND_MANIFEST, key.seed ) );
            ASSERT_TRUE( unsigned_document.GetKeyId().IsNULLOrEmpty() );
        }
        ASSERT_TRUE( IsSignatureCodecAvailable() );
        ASSERT_TRUE( TDoc::VERIFY_OK == document.Verify( TDoc::DOCUMENTKIND_MANIFEST, keys, 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformSignedDocumentTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "SignedDocument" );

    TestKeyIdsAndKeySet();
    TestSignAndVerify();
    TestSignatureFile();
    TestWithoutCodec();
}

/*-------------------------------------------------------------------------*/
