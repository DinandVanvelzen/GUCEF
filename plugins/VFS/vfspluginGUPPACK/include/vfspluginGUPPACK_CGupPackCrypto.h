/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#include "vfspluginGUPPACK_CGupPackFormat.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The keys that are derived from one content key (spec section 5.3), each for one purpose only */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackKeySet
{
    SGupPackKeySet( void );
    ~SGupPackKeySet();
    void Wipe( void );

    bool valid;
    UInt8 keyId[ 16 ];
    UInt8 contentDomainId[ 16 ];
    UInt32 keyGeneration;
    CORE::CString cipherTypeName;
    UInt8 blockKey[ 32 ];           /**< "blk-enc" */
    UInt8 blockSivKey[ 32 ];        /**< "blk-siv": the nonces of blocks and of sections */
    UInt8 sectionKey[ 32 ];         /**< "sec-enc" */
    UInt8 pathTagKey[ 32 ];         /**< "path-tag" */
    UInt8 digestKey[ 32 ];          /**< "entry-digest" */
};

/**
 *  The cryptographic constructions of the format (spec sections 4.3, 5.3 to 5.5): key schedule, deterministic
 *  nonces, associated data, sealing and opening with the AEAD of the codec registry, and Ed25519 through the signature
 *  codec. All of them are built from the codecs and primitives of gucefCORE, there is no cryptography of its own here.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackCrypto
{
    public:

    enum ESizes
    {
        KeySize         = 32,
        NonceSize       = 24,
        TagSize         = 16,
        SignatureSize   = 64
    };

    /** the cipher that this implementation seals with */
    static const char* CipherTypeName( void );

    /** derives the keys of a content key; the salt is the title id and the content domain id */
    static bool DeriveKeys( const UInt8* contentKey32      ,
                            const UInt8* titleId16         ,
                            const UInt8* keyId16           ,
                            const UInt8* domainId16        ,
                            UInt32 keyGeneration           ,
                            const CORE::CString& cipherType,
                            SGupPackKeySet& keys           );

    /** the associated data of a block (spec section 5.5) */
    static void MakeBlockAad( CORE::CDynamicBuffer& aad          ,
                              const SGupPackKeySet& keys         ,
                              const CORE::CString& codecName     ,
                              const UInt8* codecParamsDigest32   ,
                              UInt16 dictIdx                     ,
                              UInt32 plainSize                   ,
                              UInt32 blockFlags                  );

    /** the associated data of a protected section (spec section 5.5) */
    static void MakeSectionAad( CORE::CDynamicBuffer& aad          ,
                                const SGupPackKeySet& keys         ,
                                const UInt8* packId16              ,
                                UInt64 generation                  ,
                                UInt32 typeId                      ,
                                UInt16 sectionVersion              ,
                                UInt32 recordSize                  );

    /** the deterministic nonce of sealed bytes (spec section 5.4) */
    static void MakeSivNonce( const UInt8* sivKey32 ,
                              const void* aad       ,
                              UInt32 aadSize        ,
                              const void* sealed    ,
                              UInt32 sealedSize     ,
                              UInt8* nonce24        );

    /** seals the bytes: the output is nonce, ciphertext and tag. The nonce is the deterministic one of MakeSivNonce */
    static bool Seal( const UInt8* encKey32       ,
                      const UInt8* sivKey32       ,
                      const void* aad             ,
                      UInt32 aadSize              ,
                      const void* plain           ,
                      UInt32 plainSize            ,
                      CORE::CDynamicBuffer& output );

    /** opens bytes that were sealed with Seal(); false if they do not authenticate */
    static bool Open( const UInt8* encKey32       ,
                      const void* aad             ,
                      UInt32 aadSize              ,
                      const void* sealed          ,
                      UInt32 sealedSize           ,
                      CORE::CDynamicBuffer& output );

    static bool SignaturePublicKey( const UInt8* seed32, UInt8* publicKey32 );
    static bool Sign( const UInt8* seed32, const void* message, UInt32 messageSize, UInt8* signature64 );
    static bool Verify( const UInt8* publicKey32, const void* message, UInt32 messageSize, const UInt8* signature64 );

    /** the digest that is signed: SHA-256 of the signed root, framed with the context of the specification */
    static void MakeSignatureInput( const void* signedRoot, UInt32 signedRootSize, UInt8* input, UInt32& inputSize );

    private:

    CGupPackCrypto( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */
