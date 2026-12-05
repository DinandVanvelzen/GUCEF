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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCIPHER_H
#include "gucefGUPPACK_CGupPackCipher.h"
#define GUCEF_GUPPACK_CGUPPACKCIPHER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCIPHER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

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

SGupPackKeySet::SGupPackKeySet( void )
    : valid( false )
    , keyGeneration( 0 )
    , cipherTypeName()
{GUCEF_TRACE;

    memset( keyId, 0, sizeof( keyId ) );
    memset( contentDomainId, 0, sizeof( contentDomainId ) );
    memset( blockKey, 0, sizeof( blockKey ) );
    memset( blockSivKey, 0, sizeof( blockSivKey ) );
    memset( sectionKey, 0, sizeof( sectionKey ) );
    memset( pathTagKey, 0, sizeof( pathTagKey ) );
    memset( digestKey, 0, sizeof( digestKey ) );
}

/*-------------------------------------------------------------------------*/

SGupPackKeySet::~SGupPackKeySet()
{GUCEF_TRACE;

    Wipe();
}

/*-------------------------------------------------------------------------*/

void
SGupPackKeySet::Wipe( void )
{GUCEF_TRACE;

    CORE::SecureWipe( blockKey, sizeof( blockKey ) );
    CORE::SecureWipe( blockSivKey, sizeof( blockSivKey ) );
    CORE::SecureWipe( sectionKey, sizeof( sectionKey ) );
    CORE::SecureWipe( pathTagKey, sizeof( pathTagKey ) );
    CORE::SecureWipe( digestKey, sizeof( digestKey ) );
    valid = false;
}

/*-------------------------------------------------------------------------*/

const char*
CGupPackCrypto::CipherTypeName( void )
{GUCEF_TRACE;

    return "xchacha20-poly1305";
}

/*-------------------------------------------------------------------------*/

static bool
DeriveOne( const UInt8* ikm, const UInt8* salt32, const char* label, const CORE::CString& cipherType, UInt32 generation, UInt8* out32 )
{GUCEF_TRACE;

    // info = "GUPPACK1/" label 0x00 cipherTypeName 0x00 u32 keyGeneration
    CORE::CDynamicBuffer info;
    const CORE::CString prefix = "GUPPACK1/";
    CGupPackFormat::PutBytes( info, prefix.C_String(), ( prefix.ByteSize() > 0 ? prefix.ByteSize() - 1 : 0 ) );
    CGupPackFormat::PutBytes( info, label, (UInt32) strlen( label ) );
    CGupPackFormat::PutU8( info, 0 );
    CGupPackFormat::PutBytes( info, cipherType.C_String(), ( cipherType.ByteSize() > 0 ? cipherType.ByteSize() - 1 : 0 ) );
    CGupPackFormat::PutU8( info, 0 );
    CGupPackFormat::PutU32( info, generation );
    return CORE::CHkdfSha256::Derive( salt32, 32, ikm, CGupPackCrypto::KeySize, info.GetConstBufferPtr(), info.GetDataSize(), out32, CGupPackCrypto::KeySize );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCrypto::DeriveKeys( const UInt8* contentKey32       ,
                            const UInt8* titleId16          ,
                            const UInt8* keyId16            ,
                            const UInt8* domainId16         ,
                            UInt32 keyGeneration            ,
                            const CORE::CString& cipherType ,
                            SGupPackKeySet& keys            )
{GUCEF_TRACE;

    keys.Wipe();
    UInt8 salt[ 32 ];
    memcpy( salt, titleId16, 16 );
    memcpy( salt + 16, domainId16, 16 );

    const bool ok = DeriveOne( contentKey32, salt, "blk-enc", cipherType, keyGeneration, keys.blockKey ) &&
                    DeriveOne( contentKey32, salt, "blk-siv", cipherType, keyGeneration, keys.blockSivKey ) &&
                    DeriveOne( contentKey32, salt, "sec-enc", cipherType, keyGeneration, keys.sectionKey ) &&
                    DeriveOne( contentKey32, salt, "path-tag", cipherType, keyGeneration, keys.pathTagKey ) &&
                    DeriveOne( contentKey32, salt, "entry-digest", cipherType, keyGeneration, keys.digestKey );
    if ( !ok )
    {
        keys.Wipe();
        return false;
    }
    memcpy( keys.keyId, keyId16, 16 );
    memcpy( keys.contentDomainId, domainId16, 16 );
    keys.keyGeneration = keyGeneration;
    keys.cipherTypeName = cipherType;
    keys.valid = true;
    return true;
}

/*-------------------------------------------------------------------------*/

static void
PutLp( CORE::CDynamicBuffer& buffer, const char* data, UInt32 size )
{
    CGupPackFormat::PutU32( buffer, size );
    CGupPackFormat::PutBytes( buffer, data, size );
}

/*-------------------------------------------------------------------------*/

void
CGupPackCrypto::MakeBlockAad( CORE::CDynamicBuffer& aad         ,
                              const SGupPackKeySet& keys        ,
                              const CORE::CString& codecName    ,
                              const UInt8* codecParamsDigest32  ,
                              UInt16 dictIdx                    ,
                              UInt32 plainSize                  ,
                              UInt32 blockFlags                 )
{GUCEF_TRACE;

    aad.Clear( true );
    PutLp( aad, "GUPPACK1/blk", 12 );
    PutLp( aad, keys.cipherTypeName.C_String(), ( keys.cipherTypeName.ByteSize() > 0 ? keys.cipherTypeName.ByteSize() - 1 : 0 ) );
    CGupPackFormat::PutU32( aad, keys.keyGeneration );
    PutLp( aad, codecName.C_String(), ( codecName.ByteSize() > 0 ? codecName.ByteSize() - 1 : 0 ) );
    CGupPackFormat::PutBytes( aad, codecParamsDigest32, 32 );
    CGupPackFormat::PutU16( aad, dictIdx );
    CGupPackFormat::PutU32( aad, plainSize );
    CGupPackFormat::PutU32( aad, blockFlags );
    CGupPackFormat::PutBytes( aad, keys.contentDomainId, 16 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackCrypto::MakeSectionAad( CORE::CDynamicBuffer& aad   ,
                                const SGupPackKeySet& keys  ,
                                const UInt8* packId16       ,
                                UInt64 generation           ,
                                UInt32 typeId               ,
                                UInt16 sectionVersion       ,
                                UInt32 recordSize           )
{GUCEF_TRACE;

    aad.Clear( true );
    PutLp( aad, "GUPPACK1/sec", 12 );
    CGupPackFormat::PutBytes( aad, packId16, 16 );
    CGupPackFormat::PutU64( aad, generation );
    CGupPackFormat::PutU32( aad, typeId );
    CGupPackFormat::PutU16( aad, sectionVersion );
    CGupPackFormat::PutU32( aad, recordSize );
    PutLp( aad, keys.cipherTypeName.C_String(), ( keys.cipherTypeName.ByteSize() > 0 ? keys.cipherTypeName.ByteSize() - 1 : 0 ) );
    CGupPackFormat::PutU32( aad, keys.keyGeneration );
    CGupPackFormat::PutBytes( aad, keys.contentDomainId, 16 );
}

/*-------------------------------------------------------------------------*/

void
CGupPackCrypto::MakeSivNonce( const UInt8* sivKey32 ,
                              const void* aad       ,
                              UInt32 aadSize        ,
                              const void* sealed    ,
                              UInt32 sealedSize     ,
                              UInt8* nonce24        )
{GUCEF_TRACE;

    // nonce = first 24 bytes of HMAC-SHA256( K_siv, "GUPPACK1/siv" aad LP( sealed ) )
    CORE::CHmacSha256 mac( sivKey32, KeySize );
    mac.Update( "GUPPACK1/siv", 12 );
    mac.Update( aad, aadSize );
    UInt8 length[ 4 ];
    CGupPackFormat::WriteU32( length, sealedSize );
    mac.Update( length, 4 );
    mac.Update( sealed, sealedSize );
    UInt8 digest[ 32 ];
    mac.Final( digest );
    memcpy( nonce24, digest, NonceSize );
    CORE::SecureWipe( digest, sizeof( digest ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CCodecRegistry::TICodecPtr
GetCodec( const CORE::CString& family, const CORE::CString& type )
{
    return CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( family, type );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCrypto::Seal( const UInt8* encKey32        ,
                      const UInt8* sivKey32        ,
                      const void* aad              ,
                      UInt32 aadSize               ,
                      const void* plain            ,
                      UInt32 plainSize             ,
                      CORE::CDynamicBuffer& output )
{GUCEF_TRACE;

    CGupPackCipher cipher;
    if ( !cipher.Init( encKey32 ) )
        return false;
    return cipher.Seal( sivKey32, aad, aadSize, plain, plainSize, output );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCrypto::Open( const UInt8* encKey32        ,
                      const void* aad              ,
                      UInt32 aadSize               ,
                      const void* sealed           ,
                      UInt32 sealedSize            ,
                      CORE::CDynamicBuffer& output )
{GUCEF_TRACE;

    CGupPackCipher cipher;
    if ( !cipher.Init( encKey32 ) )
        return false;
    return cipher.Open( aad, aadSize, sealed, sealedSize, output );
}

/*-------------------------------------------------------------------------*/

static bool
RunSignatureCodec( bool encode, const CORE::CValueList& params, const void* input, UInt32 inputSize, CORE::CDynamicBuffer& output, CORE::TCodecStatus* status )
{
    CORE::CCodecRegistry::TICodecPtr codec = GetCodec( CORE::CoreCodecTypes::SignatureCodec, "ed25519" );
    if ( codec.IsNULL() )
        return false;
    CORE::CICodecInstancePtr instance;
    if ( !codec->CreateInstance( params, instance ) || instance.IsNULL() )
        return false;
    const bool ok = instance->Process( encode ? GUCEF_CODEC_PROCESS_ENCODE_MESSAGE : GUCEF_CODEC_PROCESS_DECODE_MESSAGE, input, inputSize, GUCEF_NULL, output );
    if ( GUCEF_NULL != status )
        *status = instance->GetLastStatus();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCrypto::SignaturePublicKey( const UInt8* seed32, UInt8* publicKey32 )
{GUCEF_TRACE;

    CORE::CValueList params;
    params.Set( "privateKey", CORE::CVariant( seed32, KeySize ) );
    params.Set( "output", CORE::CVariant( "publicKey" ) );
    CORE::CDynamicBuffer output;
    if ( !RunSignatureCodec( true, params, GUCEF_NULL, 0, output, GUCEF_NULL ) || output.GetDataSize() != (UInt32) KeySize )
        return false;
    memcpy( publicKey32, output.GetConstBufferPtr(), KeySize );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCrypto::Sign( const UInt8* seed32, const void* message, UInt32 messageSize, UInt8* signature64 )
{GUCEF_TRACE;

    CORE::CValueList params;
    params.Set( "privateKey", CORE::CVariant( seed32, KeySize ) );
    CORE::CDynamicBuffer output;
    if ( !RunSignatureCodec( true, params, message, messageSize, output, GUCEF_NULL ) || output.GetDataSize() != (UInt32) SignatureSize )
        return false;
    memcpy( signature64, output.GetConstBufferPtr(), SignatureSize );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCrypto::Verify( const UInt8* publicKey32, const void* message, UInt32 messageSize, const UInt8* signature64 )
{GUCEF_TRACE;

    CORE::CValueList params;
    params.Set( "publicKey", CORE::CVariant( publicKey32, KeySize ) );
    params.Set( "signature", CORE::CVariant( signature64, SignatureSize ) );
    CORE::CDynamicBuffer output;
    CORE::TCodecStatus status = CORE::GUCEF_CODEC_STATUS_FAILED;
    return RunSignatureCodec( false, params, message, messageSize, output, &status ) && CORE::GUCEF_CODEC_STATUS_OK == status;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCrypto::MakeSignatureInput( const void* signedRoot, UInt32 signedRootSize, UInt8* input, UInt32& inputSize )
{GUCEF_TRACE;

    // "GUPPACK1-INDEX-SIG\0" followed by the SHA-256 of the signed root
    static const char context[ 19 ] = { 'G','U','P','P','A','C','K','1','-','I','N','D','E','X','-','S','I','G','\0' };
    memcpy( input, context, sizeof( context ) );
    CORE::CSha256::Hash( signedRoot, signedRootSize, input + sizeof( context ) );
    inputSize = (UInt32) sizeof( context ) + CORE::CSha256::DigestSize;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
